# SPDX-License-Identifier: MIT
"""
sc2_editor_ipc.py — SC2 Game<->Editor IPC shared-memory driver

Speaks the live SC2 Editor <-> game command protocol over two named 8 KB
mappings, impersonating the mode-1 "editor"/SC2Switcher counterpart:

    WRITE commands to "StarCraft II Editor Shared Memory"  (the game's read inbox)
    READ  replies  from "StarCraft II Game Shared Memory"  (the game's write outbox)

Full protocol and wire-format spec: game-editor-ipc.md (build 96921, S2C).

The command stream at mapped_view+8 is RAW little-endian (no compression, no framing):
a leading uint32 command_code, then per-code fields. See WIRE FORMAT below.

Usage:
    python sc2_editor_ipc.py status
    python sc2_editor_ipc.py minimize                 # code 8  (menu-safe)
    python sc2_editor_ipc.py gfx-reset                # code 0  (menu-safe)
    python sc2_editor_ipc.py enumerate [--mask 7]     # code 2
    python sc2_editor_ipc.py reverb-read              # code 10 -> reply 11 (live FMOD reverb)
    python sc2_editor_ipc.py reverb-read-cached       # code 12 -> reply 13 (committed cache)
    python sc2_editor_ipc.py reverb-apply --unsafe ...# code 11  MUTATION  (live FMOD channel)
    python sc2_editor_ipc.py reverb-commit --unsafe ..# code 13  MUTATION  (reverb cache)
    python sc2_editor_ipc.py camera-read [--cursor]   # code 3  -> reply 4  (in-game)
    python sc2_editor_ipc.py camera-set --unsafe ...  # code 4  MUTATION  (in-game)
    python sc2_editor_ipc.py map-load --unsafe ...    # code 1  DESTRUCTIVE (replaces session)
    python sc2_editor_ipc.py ui-edit --unsafe ...     # code 7  MUTATION  (UI editor)
    python sc2_editor_ipc.py scene-objects --unsafe --json F  # code 5  DESTRUCTIVE (CinematicReload)
    python sc2_editor_ipc.py send-raw CODE            # body-less code (0/8/10/12)
    python sc2_editor_ipc.py watch [--seconds N]      # decode game->editor outbound (6=map-loaded)
    python sc2_editor_ipc.py selftest                 # offline codec round-trip (no game); also --selftest

NOTE: on-target commands require SC2 running. Dispatch is gated: codes 0/8/10/2 work
at the main menu / offline; codes 3/4/5 require an active game session. Codes 1/5/7/13/14
are encodable via encode_command (round-tripped in selftest); code 5 (scene objects) and
code 14 have no CLI (code 14 is codec-only; the game does not dispatch it). Mutation/
destructive commands require --unsafe.
"""

import ctypes
import ctypes.wintypes
import argparse
import struct
import sys
import time


# ===========================================================================
# Process discovery — is the SC2 game actually running?
# ===========================================================================

def sc2_pids() -> set:
    """Return the set of live SC2_x64.exe PIDs (empty on non-Windows / none found).

    Mapping existence does NOT imply SC2 is running — an external process can hold
    the named mappings open with the game stopped. `status` uses this to report the
    live-process fact separately from the mapping-pre-existence fact. Uses
    EnumProcesses + QueryFullProcessImageNameW.
    """
    if not sys.platform.startswith("win"):
        return set()
    psapi = ctypes.windll.psapi
    kernel32 = ctypes.windll.kernel32
    DWORD = ctypes.wintypes.DWORD
    arr = (DWORD * 1024)()
    got = DWORD(0)
    if not psapi.EnumProcesses(arr, ctypes.sizeof(arr), ctypes.byref(got)):
        return set()
    result = set()
    for i in range(got.value // ctypes.sizeof(DWORD)):
        pid = arr[i]
        if not pid:
            continue
        h = kernel32.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
        if not h:
            continue
        buf = ctypes.create_unicode_buffer(260)
        sz = DWORD(260)
        if kernel32.QueryFullProcessImageNameW(h, 0, buf, ctypes.byref(sz)):
            if buf.value.rsplit('\\', 1)[-1].lower() == 'sc2_x64.exe':
                result.add(pid)
        kernel32.CloseHandle(h)
    return result


# ===========================================================================
# Wire codec — raw little-endian stream (game-editor-ipc.md "Wire Format")
# ===========================================================================

class StreamWriter:
    """Append-only LE stream builder (the game's command encoder, mirrored)."""

    def __init__(self):
        self.buf = bytearray()

    def u32(self, v: int):
        self.buf += struct.pack('<I', v & 0xFFFFFFFF)

    def i32(self, v: int):
        self.buf += struct.pack('<i', v)

    def u8(self, v: int):
        self.buf += struct.pack('<B', v & 0xFF)

    def dwords(self, values):
        for v in values:
            self.buf += struct.pack('<i', int(v))

    def string_b(self, s):
        """Raw bytes + single NUL (no length prefix).

        All command string fields use this encoding; the decoder expects it, and a
        length-prefixed string would be misparsed. Caller must keep the string within
        the field's inline capacity.
        """
        if isinstance(s, str):
            s = s.encode('ascii', errors='replace')
        self.buf += s + b'\x00'

    def bytes(self) -> bytes:
        return bytes(self.buf)


class StreamReader:
    """LE stream reader (the game's command decoder, mirrored)."""

    def __init__(self, data: bytes):
        self.data = data
        self.pos = 0

    def _take(self, n: int) -> bytes:
        if self.pos + n > len(self.data):
            raise EOFError(f"stream underrun at {self.pos} (+{n} > {len(self.data)})")
        b = self.data[self.pos:self.pos + n]
        self.pos += n
        return b

    def u32(self) -> int:
        return struct.unpack('<I', self._take(4))[0]

    def i32(self) -> int:
        return struct.unpack('<i', self._take(4))[0]

    def u8(self) -> int:
        return self._take(1)[0]

    def dwords(self, n: int):
        return list(struct.unpack(f'<{n}i', self._take(4 * n)))

    def string_b(self) -> str:
        """NUL-terminated string read: bytes up to and including the NUL terminator."""
        end = self.data.find(b'\x00', self.pos)
        if end == -1:
            raise EOFError("unterminated NUL-terminated string")
        s = self.data[self.pos:end]
        self.pos = end + 1
        return s.decode('ascii', errors='replace')


# Fixed-point convention for camera params
FIXED = 4096.0

# Codes 11/13 carry an 88-byte ReverbSlotWire (FMOD reverb, game-editor-ipc.md
# "Code-11/13 reverb dwords"): 14 selected FMOD_REVERB_PROPERTIES fields + 1 padding
# dword + 8 reverb_weight floats. int fields are raw signed; float fields are IEEE-754.
REVERB_WIRE_FIELDS = [
    ('Room', 'i'), ('RoomHF', 'i'), ('RoomLF', 'i'),
    ('DecayTime', 'f'), ('DecayHFRatio', 'f'),
    ('Reflections', 'i'), ('ReflectionsDelay', 'f'),
    ('Reverb', 'i'), ('ReverbDelay', 'f'),
    ('HFReference', 'f'), ('LFReference', 'f'),
    ('_pad', 'i'), ('Diffusion', 'f'), ('Density', 'f'),
]


def _i32_as_float(v: int) -> float:
    """Reinterpret a raw wire i32's bits as IEEE-754 float (lossless)."""
    return struct.unpack('<f', struct.pack('<i', v))[0]


def decode_reverb_wire(dwords14, weights8) -> dict:
    """Map the 14 wire dwords + 8 weights to named FMOD reverb fields.

    ints stay ints; floats are bit-reinterpreted. Raw dwords are preserved by the
    caller for byte-exact round-trips; this is the human-readable view.
    """
    props = {}
    for (name, kind), raw in zip(REVERB_WIRE_FIELDS, dwords14):
        props[name] = raw if kind == 'i' else _i32_as_float(raw)
    props['reverb_weight'] = [_i32_as_float(w) for w in weights8]
    return props


def _f2i(x) -> int:
    """Reinterpret a float's bits as a raw wire i32 (inverse of _i32_as_float)."""
    return struct.unpack('<i', struct.pack('<f', float(x)))[0]


# FMOD PRESET_GENERIC defaults for the 14-field ReverbSlotWire (game-editor-ipc.md
# "Code-11/13 reverb dwords"). Used to seed reverb-apply/commit; overrides merge on top.
REVERB_PRESET_GENERIC = {
    'Room': -10000, 'RoomHF': -10000, 'RoomLF': 0,
    'DecayTime': 1.0, 'DecayHFRatio': 1.0,
    'Reflections': -2602, 'ReflectionsDelay': 0.007,
    'Reverb': 200, 'ReverbDelay': 0.011,
    'HFReference': 5000.0, 'LFReference': 250.0,
    '_pad': 0, 'Diffusion': 0.0, 'Density': 0.0,
}


def encode_reverb_wire(props: dict = None, weights=None):
    """Build (fields[14], bulk[8]) for a code-11/13 body from named FMOD props.

    int fields are raw signed; float fields are bit-packed IEEE-754. Missing fields
    fall back to PRESET_GENERIC; missing weights default to 1.0. Note the inbound
    code-11/13 wire carries NO preset name (the game defaults blank -> "(Custom)"/
    "(Default)") (see game-editor-ipc.md).
    """
    props = props or {}
    f14 = []
    for name, kind in REVERB_WIRE_FIELDS:
        v = props.get(name, REVERB_PRESET_GENERIC[name])
        f14.append(int(v) if kind == 'i' else _f2i(v))
    w8 = [_f2i(x) for x in (weights if weights is not None else [1.0] * 8)]
    return f14, w8


# Human-readable labels for game->editor OUTBOUND codes the tool sees on the Game
# mapping (game-editor-ipc.md "Outbound (game->editor)"). Codes 0/6/9 are
# body-less; 7 carries session paths. These are what `watch` surfaces.
OUTBOUND_LABELS = {
    0: 'heartbeat (frame-present / keepalive)',
    6: 'GAME READY / MAP LOADED',
    7: 'session paths (announce)',
    9: 'yield focus (editor invoked)',
}

# CLI --flag  ->  ReverbSlotWire field, for reverb-apply / reverb-commit. Values are
# native FMOD units (dB ints, seconds/ratios as floats); unset -> PRESET_GENERIC.
REVERB_CLI_ARGS = [
    ('room', 'Room'), ('room-hf', 'RoomHF'), ('room-lf', 'RoomLF'),
    ('decay-time', 'DecayTime'), ('decay-hf-ratio', 'DecayHFRatio'),
    ('reflections', 'Reflections'), ('reflections-delay', 'ReflectionsDelay'),
    ('reverb', 'Reverb'), ('reverb-delay', 'ReverbDelay'),
    ('hf-ref', 'HFReference'), ('lf-ref', 'LFReference'),
    ('diffusion', 'Diffusion'), ('density', 'Density'),
]


def _reverb_props_from_args(args) -> dict:
    """Collect the set reverb-* CLI args into a props dict (unset args are skipped)."""
    props = {}
    for cli, field in REVERB_CLI_ARGS:
        v = getattr(args, cli.replace('-', '_'), None)
        if v is not None:
            props[field] = v
    return props


def encode_command(code: int, **fields) -> bytes:
    """Build the view+8 stream for a command. Bring-up codes fully supported."""
    w = StreamWriter()
    w.u32(code)

    if code in (0, 6, 8, 9, 10, 12):
        pass  # body-less trigger / heartbeat
    elif code in (3, 4):
        w.u32(1 if fields.get('cursor_delta') else 0)
        w.u32(1 if fields.get('look_active') else 0)
        if code == 4:
            pos = fields.get('position', (0, 0))
            params = fields.get('params', [0] * 18)
            if len(params) != 18:
                raise ValueError("code 4 requires exactly 18 params")
            # position as x4096 fixed-point int pair, then 18 params (already ints)
            w.dwords([int(round(pos[0] * FIXED)), int(round(pos[1] * FIXED))])
            w.dwords(params)
    elif code == 2:
        w.u32(fields.get('field_278', 0))
        # enum block (u32 header + 256 x u32[3]) — default zero-filled
        block = fields.get('enum_block')
        if block is None:
            w.u32(0)
            w.dwords([0] * (256 * 3))
        else:
            w.buf += block
    elif code in (11, 13):
        # Reverb apply (11 = live FMOD channel) / commit (13 = cache) — 88-byte
        # ReverbSlotWire (14 dwords + 8 reverb_weight). Same wire shape as the
        # code-10/12 reply; sent inbound as a mutation. Pass raw dword bits.
        f14 = fields.get('fields', [0] * 14)
        b8 = fields.get('bulk', [0] * 8)
        if len(f14) != 14 or len(b8) != 8:
            raise ValueError("code 11/13 requires fields[14] + bulk[8]")
        w.dwords(f14)
        w.dwords(b8)
    elif code == 1:
        # Map load. Stream order per game-editor-ipc.md.
        # All strings NUL-terminated; numeric fields are RAW wire values (no fixed-point).
        w.string_b(fields.get('path', ''))
        w.u32(1 if fields.get('flag') else 0)
        w.u32(fields.get('u32_71', 0) & 0xFFFFFFFF)
        w.u32(fields.get('u32_72', 0) & 0xFFFFFFFF)
        w.u8(fields.get('u8_292', 0))                # +292
        w.u8(fields.get('u8_293', 0))                # +293
        w.string_b(fields.get('str_74', ''))
        w.string_b(fields.get('str_142', ''))
        w.string_b(fields.get('str_210', ''))
    elif code == 7:
        # UI-frame editor. u32 + str + count + N×str (all NUL-terminated).
        w.u32(fields.get('u32_1306', 0) & 0xFFFFFFFF)
        w.string_b(fields.get('str_1308', ''))
        strings = fields.get('strings', [])
        w.u32(len(strings))
        for s in strings:
            w.string_b(s)
    elif code == 14:
        # Codec-only (0xE): not dispatched by the game (like 6/9).
        # Encodable for round-trip completeness; sending it won't dispatch.
        w.string_b(fields.get('str_1402', ''))
        w.u32(fields.get('u32_1436', 0) & 0xFFFFFFFF)
        w.string_b(fields.get('str_1438', ''))
        w.string_b(fields.get('str_1472', ''))
        w.string_b(fields.get('str_1506', ''))
    elif code == 5:
        # Scene objects — 3-level nested input-struct + two arrays.
        _encode_code5(w, fields)
    else:
        raise NotImplementedError(f"encode for code {code} not implemented")
    return w.bytes()


def _encode_code5(w: "StreamWriter", fields: dict):
    """Encode the code-5 body (A input-struct, B 84B array, C 20B array).

    All numeric fields are RAW wire values (code-5 has no validated fixed-point
    convention — unlike code-4 camera). Nested Python dicts default to empty
    (all counts 0), which produces the minimal valid code-5 stream.
    """
    ins = fields.get('input_struct', {})
    w.u32(ins.get('id', 0) & 0xFFFFFFFF)
    w.string_b(ins.get('name', ''))
    items1 = ins.get('items1', [])
    w.u32(len(items1))
    for it in items1:                      # 128-B item
        w.u32(it.get('id', 0) & 0xFFFFFFFF)
        w.string_b(it.get('name', ''))
        w.u32(it.get('u32', 0) & 0xFFFFFFFF)
        subs = it.get('subs', [])
        w.u32(len(subs))
        for sub in subs:                   # 136-B sub-item
            w.u8(sub.get('u8_0', 0))
            w.u8(sub.get('u8_1', 0))
            w.u32(sub.get('u32_0', 0) & 0xFFFFFFFF)
            w.string_b(sub.get('name', ''))
            w.u32(sub.get('u32_1', 0) & 0xFFFFFFFF)
            w.u32(sub.get('u32_2', 0) & 0xFFFFFFFF)
            ss = sub.get('ss', [])
            w.u32(len(ss))
            for s in ss:                   # 88-B sub-sub-item
                w.u8(s.get('u8', 0))
                w.string_b(s.get('str1', ''))
                w.string_b(s.get('str2', ''))
    items2 = ins.get('items2', [])
    w.u32(len(items2))
    for it in items2:                      # 104-B item
        w.u8(it.get('u8', 0))
        w.u32(it.get('u32_0', 0) & 0xFFFFFFFF)
        w.string_b(it.get('name', ''))
        w.u32(it.get('u32_1', 0) & 0xFFFFFFFF)
    # B: 84-byte items — u32 + u32[2] + u32[18] = 21 raw dwords each
    arr_b = fields.get('arrayB', [])
    w.u32(len(arr_b))
    for it in arr_b:
        vals = it['vals']
        if len(vals) != 21:
            raise ValueError("code-5 B item = 21 dwords (u32 + u32[2] + u32[18])")
        w.dwords(vals)
    # C: 20-byte items — u32 + u32[2] + u32 + u32 = 5 raw dwords each
    arr_c = fields.get('arrayC', [])
    w.u32(len(arr_c))
    for it in arr_c:
        vals = it['vals']
        if len(vals) != 5:
            raise ValueError("code-5 C item = 5 dwords (u32 + u32[2] + u32 + u32)")
        w.dwords(vals)


def decode_reply(data: bytes) -> dict:
    """Decode a reply stream (codes 4, 11, 13 are the reply-carrying codes)."""
    r = StreamReader(data)
    code = r.u32()
    out: dict = {'command_code': code}

    if code == 4:
        out['cursor_delta'] = bool(r.u32())
        out['look_active'] = bool(r.u32())
        pos = r.dwords(2)
        params = r.dwords(18)
        out['position'] = (pos[0] / FIXED, pos[1] / FIXED)
        out['params_raw'] = params
        out['params'] = [p / FIXED for p in params]
    elif code in (11, 13):
        out['fields'] = r.dwords(14)
        out['bulk'] = r.dwords(8)
        out['reverb'] = decode_reverb_wire(out['fields'], out['bulk'])  # named FMOD view
    elif code == 7:
        # Game->editor OUTBOUND session-paths. Best-effort:
        # try the inbound code-7 shape (u32 op + str + count + N*str); hex-fallback on any
        # underrun since the outbound layout is not byte-validated.
        out['label'] = OUTBOUND_LABELS[7]
        try:
            out['u32_1306'] = r.u32()
            out['str_1308'] = r.string_b()
            out['strings'] = [r.string_b() for _ in range(r.u32())]
        except Exception:
            out['note'] = 'session-paths decode inexact; see raw'
            out['raw16'] = data[4:20].hex(' ')
    elif code in (0, 6, 9):
        out['label'] = OUTBOUND_LABELS[code]   # body-less outbound heartbeat/notify
    elif code in (8, 10, 12):
        out['note'] = 'body-less'
    else:
        out['note'] = f'decode for code {code} not implemented'
    out['stream_len'] = len(data)
    return out


def _decode_code5(r: "StreamReader") -> dict:
    """Decode the code-5 body (inverse of _encode_code5). RAW wire values."""
    ins = {'id': r.u32(), 'name': r.string_b()}
    n1 = r.u32()
    items1 = []
    for _ in range(n1):
        it = {'id': r.u32(), 'name': r.string_b(), 'u32': r.u32()}
        nsub = r.u32()
        subs = []
        for _ in range(nsub):
            sub = {'u8_0': r.u8(), 'u8_1': r.u8(), 'u32_0': r.u32(),
                   'name': r.string_b(), 'u32_1': r.u32(), 'u32_2': r.u32()}
            nss = r.u32()
            sub['ss'] = [{'u8': r.u8(), 'str1': r.string_b(), 'str2': r.string_b()}
                         for _ in range(nss)]
            subs.append(sub)
        it['subs'] = subs
        items1.append(it)
    ins['items1'] = items1
    n2 = r.u32()
    ins['items2'] = [{'u8': r.u8(), 'u32_0': r.u32(), 'name': r.string_b(),
                      'u32_1': r.u32()} for _ in range(n2)]
    nb = r.u32()
    arr_b = [{'vals': r.dwords(21)} for _ in range(nb)]
    nc = r.u32()
    arr_c = [{'vals': r.dwords(5)} for _ in range(nc)]
    return {'input_struct': ins, 'arrayB': arr_b, 'arrayC': arr_c}


def decode_command(data: bytes) -> dict:
    """Decode an *incoming* command stream (codes 1/5/7/11/13/14) — inverse of
    encode_command. Reply codes (4/11/13-as-reply) use decode_reply instead."""
    r = StreamReader(data)
    code = r.u32()
    out: dict = {'command_code': code}
    if code == 1:
        out.update(path=r.string_b(), flag=bool(r.u32()), u32_71=r.u32(),
                   u32_72=r.u32(), u8_292=r.u8(), u8_293=r.u8(),
                   str_74=r.string_b(), str_142=r.string_b(), str_210=r.string_b())
    elif code == 7:
        out['u32_1306'] = r.u32()
        out['str_1308'] = r.string_b()
        out['strings'] = [r.string_b() for _ in range(r.u32())]
    elif code == 14:
        out.update(str_1402=r.string_b(), u32_1436=r.u32(), str_1438=r.string_b(),
                   str_1472=r.string_b(), str_1506=r.string_b())
    elif code in (11, 13):
        out['fields'] = r.dwords(14)
        out['bulk'] = r.dwords(8)
        out['reverb'] = decode_reverb_wire(out['fields'], out['bulk'])
    elif code == 5:
        out.update(_decode_code5(r))
    else:
        out['note'] = f'decode_command: code {code} unsupported'
    out['stream_len'] = len(data)
    return out


# ===========================================================================
# Transport — two named 8 KB mappings + ownership handshake
# ===========================================================================

class SC2EditorIPC:
    # Mapping identity
    EDITOR_MAP = "StarCraft II Editor Shared Memory"   # tool WRITES here (game's inbox)
    GAME_MAP = "StarCraft II Game Shared Memory"       # tool READS here (game's outbox)
    MAP_SIZE = 0x2000  # 8 KB

    # 8 KB mapping header
    OFF_STATE = 0x00        # 3 = live command present
    OFF_TARGET_MODE = 0x04  # consumer mode: 0=free, 1=editor consumes, 2=game consumes
    OFF_STREAM = 0x08       # command stream begins here

    STATE_LIVE = 3
    TOOL_MODE = 1           # tool impersonates the mode-1 editor/switcher counterpart
    GAME_MODE = 2

    # Win32
    PAGE_READWRITE = 0x04
    SEC_COMMIT = 0x8000000
    FILE_MAP_WRITE = 0x02
    FILE_MAP_READ = 0x04
    INVALID_HANDLE = ctypes.c_void_p(-1).value
    ERROR_ALREADY_EXISTS = 183

    def __init__(self):
        self._k32 = ctypes.windll.kernel32
        # Declare full prototypes. Without argtypes, ctypes marshals every arg as
        # C int (32-bit), which overflows on 64-bit handles/addresses
        # (INVALID_HANDLE = 0xFFFFFFFFFFFFFFFF). See:
        # https://docs.python.org/3/library/ctypes.html#specifying-the-required-argument-types-function-prototypes
        w = ctypes.wintypes
        self._k32.CreateFileMappingA.restype = ctypes.c_void_p
        self._k32.CreateFileMappingA.argtypes = [
            ctypes.c_void_p, ctypes.c_void_p, w.DWORD,
            w.DWORD, w.DWORD, w.LPCSTR,
        ]
        self._k32.MapViewOfFile.restype = ctypes.c_void_p
        self._k32.MapViewOfFile.argtypes = [
            ctypes.c_void_p, w.DWORD, w.DWORD, w.DWORD, ctypes.c_size_t,
        ]
        self._k32.UnmapViewOfFile.argtypes = [ctypes.c_void_p]
        self._k32.UnmapViewOfFile.restype = w.BOOL
        self._k32.CloseHandle.argtypes = [ctypes.c_void_p]
        self._k32.CloseHandle.restype = w.BOOL
        # (handle, base, existed) per mapping name
        self._maps = {}

    # -- open / close -------------------------------------------------------

    def _open_one(self, name: str):
        k32 = self._k32
        hmap = k32.CreateFileMappingA(
            self.INVALID_HANDLE, None,
            self.PAGE_READWRITE | self.SEC_COMMIT,
            0, self.MAP_SIZE, name.encode('ascii'))
        if not hmap:
            raise RuntimeError(f"CreateFileMappingA({name!r}) failed: {k32.GetLastError()}")
        existed = (k32.GetLastError() == self.ERROR_ALREADY_EXISTS)
        base = k32.MapViewOfFile(hmap, self.FILE_MAP_WRITE | self.FILE_MAP_READ, 0, 0, 0)
        if not base:
            err = k32.GetLastError()
            k32.CloseHandle(hmap)
            raise RuntimeError(f"MapViewOfFile({name!r}) failed: {err}")
        self._maps[name] = (hmap, base, existed)
        return existed

    def open(self):
        e_editor = self._open_one(self.EDITOR_MAP)
        e_game = self._open_one(self.GAME_MAP)
        if not (e_editor and e_game):
            print("[WARN] one or both mappings did not pre-exist — SC2 may not be "
                  "running; commands will have no consumer.")
        return self

    def close(self):
        for hmap, base, _ in self._maps.values():
            if base:
                self._k32.UnmapViewOfFile(base)
            if hmap:
                self._k32.CloseHandle(hmap)
        self._maps.clear()

    def __enter__(self):
        return self.open()

    def __exit__(self, *_):
        self.close()

    # -- low-level accessors ------------------------------------------------

    def _base(self, name: str) -> int:
        return self._maps[name][1]

    def _r32(self, name: str, off: int) -> int:
        return struct.unpack_from('<I', ctypes.string_at(self._base(name) + off, 4))[0]

    def _w32(self, name: str, off: int, val: int):
        ctypes.memmove(self._base(name) + off, struct.pack('<I', val & 0xFFFFFFFF), 4)

    def _read(self, name: str, off: int, size: int) -> bytes:
        return ctypes.string_at(self._base(name) + off, size)

    def _write(self, name: str, off: int, data: bytes):
        ctypes.memmove(self._base(name) + off, data, len(data))

    # -- command send (write to Editor mapping) -----------------------------

    def send(self, stream: bytes, wait_consumed: float = 2.0) -> bool:
        """Hand a command stream to the game via the Editor mapping.

        Handshake (tool = mode 1, game = mode 2 consumer):
          1. claim  EditorView+4: 0 -> 1   (tool is the sole writer of this word)
          2. state  EditorView+0  = 3
          3. write  stream at EditorView+8
          4. handoff EditorView+4 = 2       (game consumes; it checks == its mode 2)
          5. best-effort poll EditorView+4 -> 0 (game resets after consuming)
        """
        if len(stream) > self.MAP_SIZE - self.OFF_STREAM:
            raise ValueError("stream exceeds mapping payload capacity")
        m = self.EDITOR_MAP

        # 1. claim (plain read/write: tool is sole writer of the claim word)
        deadline = time.monotonic() + 1.0
        while self._r32(m, self.OFF_TARGET_MODE) not in (0, self.TOOL_MODE):
            if time.monotonic() > deadline:
                print("[WARN] Editor mapping busy (target_mode != 0); forcing claim.")
                break
            time.sleep(0.01)
        self._w32(m, self.OFF_TARGET_MODE, self.TOOL_MODE)   # 1
        self._w32(m, self.OFF_STATE, self.STATE_LIVE)        # 2
        self._write(m, self.OFF_STREAM, stream)              # 3
        self._w32(m, self.OFF_TARGET_MODE, self.GAME_MODE)   # 4 handoff

        # 5. best-effort wait for the game to consume (reset to 0)
        if wait_consumed:
            d = time.monotonic() + wait_consumed
            while time.monotonic() < d:
                if self._r32(m, self.OFF_TARGET_MODE) == 0:
                    return True
                time.sleep(0.02)
            return False
        return True

    # -- reply read (poll Game mapping) -------------------------------------

    def poll_reply(self, timeout: float = 2.0):
        """Return a decoded reply from the Game mapping, or None on timeout.

        A reply is present when GameView+0==3 and GameView+4==1 (addressed to the
        editor/tool, mode 1). After decoding, release it (target_mode=0, state=0).
        """
        m = self.GAME_MAP
        d = time.monotonic() + timeout
        while time.monotonic() < d:
            if (self._r32(m, self.OFF_STATE) == self.STATE_LIVE
                    and self._r32(m, self.OFF_TARGET_MODE) == self.TOOL_MODE):
                payload = self._read(m, self.OFF_STREAM, self.MAP_SIZE - self.OFF_STREAM)
                reply = decode_reply(payload)
                self._w32(m, self.OFF_TARGET_MODE, 0)
                self._w32(m, self.OFF_STATE, 0)
                return reply
            time.sleep(0.02)
        return None

    def request(self, stream: bytes, timeout: float = 2.0):
        """Send a reply-producing command and return the decoded reply."""
        self.send(stream, wait_consumed=0.5)
        return self.poll_reply(timeout)

    # -- camera set (code 4 mutation) ---------------------------------------

    def camera_set(self, dx=0.0, dy=0.0, distance=None, pitch=None, yaw=None,
                   pitch5=None):
        """Read the live camera (code 3), apply deltas/overrides, echo code 4 (SET).

        Round-trips through the game's own reply so untouched params are preserved
        byte-exact. `position` is float-convention (encode scales ×4096); `params`
        is raw-int convention (params_raw fed back verbatim). Param identities:
        distance=params[2], static pitch=params[3], interactive pitch=params[5]
        (mouse-Y axis), yaw=params[6].

        Returns (consumed, before, after) with before/after = (pos, params_float),
        or (None, None, None) if no code-4 reply (no active game session).
        """
        reply = self.request(encode_command(3))
        if not reply or reply.get('command_code') != 4:
            return None, None, None
        pos = list(reply['position'])            # floats
        params = list(reply['params_raw'])       # raw ×4096 ints
        before = ((pos[0], pos[1]), [p / FIXED for p in params])
        pos[0] += dx
        pos[1] += dy

        def _set(idx, val):
            if val is not None:
                params[idx] = int(round(val * FIXED))
        _set(2, distance)
        _set(3, pitch)
        _set(5, pitch5)
        _set(6, yaw)

        stream = encode_command(4, cursor_delta=False,
                                look_active=reply['look_active'],
                                position=(pos[0], pos[1]), params=params)
        consumed = self.send(stream)
        after = ((pos[0], pos[1]), [p / FIXED for p in params])
        return consumed, before, after

    # -- status -------------------------------------------------------------

    def dump_status(self):
        print("=== SC2 Game<->Editor IPC — Mapping Status ===")
        # Live-process fact — reported SEPARATELY from mapping existence. A mapping can
        # pre-exist with SC2 stopped (an external process may hold it open), so mapping
        # presence alone does NOT imply the game is running. This is the field an
        # automated readiness check should key on.
        pids = sc2_pids()
        if pids:
            print(f"  SC2_x64.exe running: YES (pid {', '.join(str(p) for p in sorted(pids))})")
        else:
            print("  SC2_x64.exe running: NO (no live game process found)")
        for label, name in (("Editor (tool writes)", self.EDITOR_MAP),
                            ("Game   (tool reads) ", self.GAME_MAP)):
            _, _, existed = self._maps[name]
            st = self._r32(name, self.OFF_STATE)
            tm = self._r32(name, self.OFF_TARGET_MODE)
            head = self._read(name, self.OFF_STREAM, 16)
            tm_name = {0: "free", 1: "editor-consumes", 2: "game-consumes"}.get(tm, "?")
            st_name = "LIVE" if st == self.STATE_LIVE else "idle"
            print(f"  {label} [{name!r}]")
            # Report only what mapping pre-existence actually tells us — that the mapping
            # was already present when the tool opened it (created by SC2, the real editor,
            # OR any other holder). Do NOT infer "SC2 present" from this; see the process
            # line above for that fact.
            print(f"     pre-existing : {existed}  "
                  f"({'mapping already present' if existed else 'created by this tool (was absent)'})")
            print(f"     state  +0x00 : {st} ({st_name})")
            print(f"     target +0x04 : {tm} ({tm_name})")
            print(f"     stream[0:16] : {head.hex(' ')}")


# ===========================================================================
# Offline self-test — codec round-trip, no game required
# ===========================================================================

def selftest() -> int:
    print("=== codec self-test (offline) ===")
    ok = True

    def check(name, cond):
        nonlocal ok
        print(f"  [{'OK ' if cond else 'FAIL'}] {name}")
        ok = ok and cond

    # code 8 minimize — body-less, 4 bytes
    s8 = encode_command(8)
    check("code 8 = 4 bytes", len(s8) == 4)
    check("code 8 code field", struct.unpack('<I', s8)[0] == 8)

    # code 3 camera-read — 12 bytes
    s3 = encode_command(3, cursor_delta=True, look_active=False)
    check("code 3 = 12 bytes", len(s3) == 12)
    check("code 3 fields", struct.unpack('<3I', s3) == (3, 1, 0))

    # code 4 round-trip — 92 bytes
    params = list(range(18))
    s4 = encode_command(4, cursor_delta=False, look_active=True,
                        position=(1.5, -2.0), params=params)
    check("code 4 = 92 bytes", len(s4) == 92)
    r4 = decode_reply(s4)
    check("code 4 look_active", r4['look_active'] is True)
    check("code 4 position", abs(r4['position'][0] - 1.5) < 1e-6
          and abs(r4['position'][1] + 2.0) < 1e-6)
    check("code 4 params raw", r4['params_raw'] == params)

    # code 2 enumerate — 4 + 4 + 4 + 3072 bytes
    s2 = encode_command(2, field_278=7)
    check("code 2 = 3084 bytes", len(s2) == 3084)

    # code 11 reply round-trip
    w = StreamWriter()
    w.u32(11)
    w.dwords(list(range(14)))
    w.dwords(list(range(100, 108)))
    reply11 = decode_reply(w.bytes())
    check("code 11 = 92 bytes", len(w.bytes()) == 92)
    check("code 11 fields", reply11['fields'] == list(range(14)))
    check("code 11 bulk", reply11['bulk'] == list(range(100, 108)))

    # reverb wire decode — codes 11/13 are an FMOD ReverbSlotWire, not generic dwords.
    # Encode PRESET_GENERIC defaults (ints raw, floats bit-packed) and check the map.
    rv_fields = [-10000, -10000, 0, _f2i(1.0), _f2i(1.0), -2602, _f2i(0.007),
                 200, _f2i(0.011), _f2i(5000.0), _f2i(250.0), 0, _f2i(0.0), _f2i(0.0)]
    rv_weights = [_f2i(1.0)] * 8
    wv = StreamWriter(); wv.u32(11); wv.dwords(rv_fields); wv.dwords(rv_weights)
    rvd = decode_reply(wv.bytes())['reverb']
    check("reverb Room (int)", rvd['Room'] == -10000)
    check("reverb Reflections (int)", rvd['Reflections'] == -2602)
    check("reverb ReverbDelay (float)", abs(rvd['ReverbDelay'] - 0.011) < 1e-6)
    check("reverb HFReference (float)", abs(rvd['HFReference'] - 5000.0) < 1e-2)
    check("reverb LFReference (float)", abs(rvd['LFReference'] - 250.0) < 1e-4)
    check("reverb weights (float)", all(abs(w - 1.0) < 1e-6 for w in rvd['reverb_weight']))

    # --- round-trips (encode_command <-> decode_command) ---

    # code 1 map load
    s1 = encode_command(1, path="Maps/Test.SC2Map", flag=True, u32_71=5, u32_72=9,
                        u8_292=1, u8_293=2, str_74="a", str_142="bb", str_210="ccc")
    d1 = decode_command(s1)
    # 4(code)+17(path+NUL)+4+4+4+1+1+2+3+4 = 44 bytes
    check("code 1 = 44 bytes", len(s1) == 44)
    check("code 1 path", d1['path'] == "Maps/Test.SC2Map")
    check("code 1 flag/u32/u8", d1['flag'] is True and d1['u32_71'] == 5
          and d1['u32_72'] == 9 and d1['u8_292'] == 1 and d1['u8_293'] == 2)
    check("code 1 trailing strs", d1['str_74'] == "a" and d1['str_142'] == "bb"
          and d1['str_210'] == "ccc")

    # code 13 input bindings apply — 92 bytes, same shape as 11
    s13 = encode_command(13, fields=list(range(14)), bulk=list(range(20, 28)))
    d13 = decode_command(s13)
    check("code 13 = 92 bytes", len(s13) == 92)
    check("code 13 round-trip", d13['fields'] == list(range(14))
          and d13['bulk'] == list(range(20, 28)))

    # code 7 UI editor — u32 + str + count + N×str
    s7 = encode_command(7, u32_1306=3, str_1308="root", strings=["x", "yy", "zzz"])
    d7 = decode_command(s7)
    check("code 7 round-trip", d7['u32_1306'] == 3 and d7['str_1308'] == "root"
          and d7['strings'] == ["x", "yy", "zzz"])

    # code 14 string quad
    s14 = encode_command(14, str_1402="p", u32_1436=7, str_1438="q",
                         str_1472="r", str_1506="s")
    d14 = decode_command(s14)
    check("code 14 round-trip", d14['str_1402'] == "p" and d14['u32_1436'] == 7
          and d14['str_1438'] == "q" and d14['str_1472'] == "r"
          and d14['str_1506'] == "s")

    # code 5 minimal (all counts 0) — 4(code)+4(id)+1(name NUL)+4+4+4+4 = 25 bytes
    s5min = encode_command(5)
    check("code 5 minimal = 25 bytes", len(s5min) == 25)
    check("code 5 minimal round-trip", decode_command(s5min)['input_struct']['name'] == "")

    # code 5 populated — one deeply-nested item + one B + one C array entry
    ins = {'id': 1, 'name': "scene", 'items1': [
        {'id': 2, 'name': "obj", 'u32': 3, 'subs': [
            {'u8_0': 1, 'u8_1': 0, 'u32_0': 4, 'name': "s", 'u32_1': 5, 'u32_2': 6,
             'ss': [{'u8': 7, 'str1': "a", 'str2': "b"}]}]}],
        'items2': [{'u8': 8, 'u32_0': 9, 'name': "i2", 'u32_1': 10}]}
    s5 = encode_command(5, input_struct=ins,
                        arrayB=[{'vals': list(range(21))}],
                        arrayC=[{'vals': list(range(5))}])
    d5 = decode_command(s5)
    check("code 5 nested round-trip", d5['input_struct'] == ins)
    check("code 5 arrays round-trip",
          d5['arrayB'] == [{'vals': list(range(21))}]
          and d5['arrayC'] == [{'vals': list(range(5))}])

    # --- new commands: code-12 read, reverb-apply/commit, outbound decode ---

    # code 12 reverb-read-cached trigger — body-less, 4 bytes
    check("code 12 = 4 bytes", len(encode_command(12)) == 4)

    # reverb-apply from PRESET_GENERIC round-trips through encode_reverb_wire -> code 11
    f14, w8 = encode_reverb_wire()
    s11a = encode_command(11, fields=f14, bulk=w8)
    check("reverb-apply = 92 bytes", len(s11a) == 92)
    rv_apply = decode_command(s11a)['reverb']
    check("reverb-apply Room default", rv_apply['Room'] == -10000)
    check("reverb-apply Reverb default", rv_apply['Reverb'] == 200)
    check("reverb-apply ReverbDelay default", abs(rv_apply['ReverbDelay'] - 0.011) < 1e-6)
    check("reverb-apply weights default", all(abs(w - 1.0) < 1e-6 for w in rv_apply['reverb_weight']))
    # overrides merge on top of the preset (code 13 commit path)
    f14b, w8b = encode_reverb_wire({'Reverb': 1000, 'Density': 50.0}, weights=[0.5] * 8)
    rvb = decode_command(encode_command(13, fields=f14b, bulk=w8b))['reverb']
    check("reverb override Reverb", rvb['Reverb'] == 1000)
    check("reverb override Density", abs(rvb['Density'] - 50.0) < 1e-4)
    check("reverb override weights", all(abs(w - 0.5) < 1e-6 for w in rvb['reverb_weight']))

    # game->editor OUTBOUND decode: 0/6/9 labelled, 7 session-paths best-effort
    for oc in (0, 6, 9):
        check(f"outbound code {oc} label", decode_reply(encode_command(oc)).get('label')
              == OUTBOUND_LABELS[oc])
    d7 = decode_reply(encode_command(7, u32_1306=0, str_1308="Session/Path", strings=["a"]))
    check("outbound code 7 session-paths", d7.get('str_1308') == "Session/Path"
          and d7.get('strings') == ["a"])

    print("=== self-test", "PASSED" if ok else "FAILED", "===")
    return 0 if ok else 1


# ===========================================================================
# CLI
# ===========================================================================

def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(prog="sc2_editor_ipc.py",
                                description="SC2 Game<->Editor IPC driver (Windows; "
                                            "'selftest' / --selftest runs anywhere)")
    p.add_argument("--selftest", action="store_true", help="offline codec round-trip (no game)")
    sub = p.add_subparsers(dest="command", required=True)
    sub.add_parser("status", help="Dump both mapping headers")
    sub.add_parser("minimize", help="code 8 — minimize the SC2 window (menu-safe)")
    sub.add_parser("gfx-reset", help="code 0 — GFX device reset (menu-safe)")
    pe = sub.add_parser("enumerate", help="code 2 — enumerate game instances")
    pe.add_argument("--mask", type=int, default=7, help="type bitmap (default 7 = all)")
    sub.add_parser("reverb-read", aliases=["read-input"],
                   help="code 10 -> reply 11 (live FMOD reverb props)")
    sub.add_parser("reverb-read-cached",
                   help="code 12 -> reply 13 (committed FMOD reverb cache)")

    def _add_reverb_apply_args(pp):
        pp.add_argument("--unsafe", action="store_true",
                        help="required: acknowledge this changes the live game's reverb")
        pp.add_argument("--preset", choices=["generic"], default="generic",
                        help="base preset seeded before overrides (default: generic)")
        for cli, field in REVERB_CLI_ARGS:
            pp.add_argument(f"--{cli}", type=float, default=None,
                            dest=cli.replace('-', '_'),
                            help=f"{field} (FMOD units; default PRESET_GENERIC)")
        pp.add_argument("--weight", type=float, action="append", default=None,
                        help="per-mix reverb_weight (repeatable, up to 8; default 1.0)")

    _add_reverb_apply_args(sub.add_parser(
        "reverb-apply", help="code 11 - apply FMOD reverb props to the LIVE channel (MUTATION)"))
    _add_reverb_apply_args(sub.add_parser(
        "reverb-commit", help="code 13 - commit FMOD reverb props to the cache (MUTATION)"))

    psc = sub.add_parser("scene-objects",
                         help="code 5 - place scene objects (DESTRUCTIVE; triggers CinematicReload)")
    psc.add_argument("--unsafe", action="store_true",
                     help="required: acknowledge this mutates the world + reloads cinematics")
    psc.add_argument("--json", required=True, dest="json_path",
                     help="path to a JSON file with {input_struct, arrayB, arrayC} (see _encode_code5)")
    pc = sub.add_parser("camera-read", help="code 3 -> reply 4 (in-game only)")
    pc.add_argument("--cursor", action="store_true", help="request cursor-relative position")
    ps = sub.add_parser("camera-set",
                        help="code 4 — SET/move camera (MUTATION; in-game only)")
    ps.add_argument("--unsafe", action="store_true",
                    help="required: acknowledge this mutates the live game")
    ps.add_argument("--dx", type=float, default=0.0, help="pan camera target X (world units)")
    ps.add_argument("--dy", type=float, default=0.0, help="pan camera target Y (world units)")
    ps.add_argument("--distance", type=float, default=None, help="camera distance, params[2] (observed)")
    ps.add_argument("--pitch", type=float, default=None, help="STATIC pitch deg, params[3] (observed)")
    ps.add_argument("--pitch5", type=float, default=None, help="INTERACTIVE pitch deg, params[5] (observed, mouse-Y axis)")
    ps.add_argument("--yaw", type=float, default=None, help="yaw deg, params[6] (observed)")
    pm = sub.add_parser(
        "map-load",
        help="code 1 — load a map (DESTRUCTIVE; replaces current session)",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=(
            "PRECONDITION: the game must have been launched with '-reloadcheck'.\n"
            "A game started WITHOUT -reloadcheck consumes the code-1 command and\n"
            "ignores it -- no load, no reply, no log line. This tool still prints\n"
            "'sent, consumed = True' (the game did consume the slot), so at the tool\n"
            "level a missing -reloadcheck is INDISTINGUISHABLE from success. Confirm\n"
            "a real load by its side effect (loading screen / session teardown), not\n"
            "by 'consumed'. The SC2 Editor always spawns the game with -reloadcheck;\n"
            "bare 'SC2_x64.exe -run' and the Battle.net App do not.\n"
            "See game-editor-ipc.md (code-1 row + 'Code-1 requires -reloadcheck').\n"
            "The --path must be ABSOLUTE (relative paths give 'Unable to open map')."))
    pm.add_argument("--unsafe", action="store_true",
                    help="required: acknowledge this replaces the running game session "
                         "(NOTE: requires the game launched with -reloadcheck; see epilog)")
    pm.add_argument("--path", required=True,
                    help="ABSOLUTE map path e.g. 'C:\\...\\Foo.SC2Map' — "
                         "relative paths give 'Unable to open map' (observed)")
    # Friendly test-settings — map onto the fields the editor fills when it launches a
    # test map (fixed-seed flag, seed value, speed byte, difficulty byte). When set, these win over the raw --flag/--u32-71/--u8-292/--u8-293 below.
    pm.add_argument("--fixedseed", action="store_true", help="fixed RNG seed")
    pm.add_argument("--seed", type=int, default=None, help="RNG seed value")
    pm.add_argument("--speed", type=int, default=None, help="game-speed byte")
    pm.add_argument("--difficulty", type=int, default=None, help="difficulty byte")
    # str_74 = dependency descriptor path. In the CLI path this carries the -testconfig
    # .SC2TestConfig file; the real editor puts the qualified map path here. The game
    # opens it as XML and binds lobby attributes from <Attribute>/<Id>/<Player>/<Value>
    # elements.
    pm.add_argument("--testconfig", default="", dest="str_74",
                    help="path to .SC2TestConfig file — binds lobby attributes "
                         "(Debug Mode, Sandbox, Game Variant, etc.)")
    pm.add_argument("--str-74", default=None, dest="str_74_raw",
                    help="raw str_74 override (dependency descriptor path; "
                         "prefer --testconfig for .SC2TestConfig files)")
    pm.add_argument("--str-142", default="", dest="str_142",
                    help="testmod CVar component 1 (mod doc path)")
    pm.add_argument("--str-210", default="", dest="str_210",
                    help="testmod CVar component 2 (dep mod path; "
                         "concatenated with component 1 via ';' into testmod CVar)")
    # Raw low-level field access (hidden; overridden by the friendly names above).
    pm.add_argument("--flag", action="store_true", help=argparse.SUPPRESS)
    pm.add_argument("--u32-71", type=int, default=0, dest="u32_71", help=argparse.SUPPRESS)
    pm.add_argument("--u32-72", type=int, default=0, dest="u32_72", help=argparse.SUPPRESS)
    pm.add_argument("--u8-292", type=int, default=0, dest="u8_292", help=argparse.SUPPRESS)
    pm.add_argument("--u8-293", type=int, default=0, dest="u8_293", help=argparse.SUPPRESS)
    pu = sub.add_parser("ui-edit",
                        help="code 7 — UI-frame editor edit command (MUTATION)")
    pu.add_argument("--unsafe", action="store_true",
                    help="required: acknowledge this mutates the live game UI")
    pu.add_argument("--target", default="", dest="str_1308",
                    help="target frame descriptor path (empty = deselect). SC2Layout path: "
                         "FileDesc/Child, .. parent, +N/-N sibling")
    # The game's inbound code-7 handler implements ONLY op 0 (select-by-path); the op field
    # and the N-string array are decoded-but-dead. Hidden, kept for backward compat.
    pu.add_argument("--op", type=int, default=0, dest="u32_1306", help=argparse.SUPPRESS)
    pu.add_argument("--arg", action="append", default=[], dest="strings", help=argparse.SUPPRESS)
    pr = sub.add_parser("send-raw", help="send a body-less code (0/8/10/12)")
    pr.add_argument("code", type=int)
    pw = sub.add_parser("watch", help="dump inbound replies/heartbeats on the Game mapping")
    # --timeout is a synonym for --seconds so
    # `watch` is script-usable without an external `timeout`. Exits 0 when the window expires.
    pw.add_argument("--seconds", "--timeout", type=int, default=30, dest="seconds",
                    metavar="SECONDS",
                    help="watch window in seconds, then exit 0 (default: 30)")
    sub.add_parser("selftest", help="offline codec round-trip (no game)")
    return p


def main() -> int:
    # selftest is platform-independent (pure codec); handle it before the Win32 guard.
    if len(sys.argv) > 1 and sys.argv[1] in ("selftest", "--selftest"):
        return selftest()

    args = build_parser().parse_args()   # --help works on every platform

    if not sys.platform.startswith("win"):
        print("[ERR] This tool requires Windows (except 'selftest').")
        return 1

    with SC2EditorIPC() as ipc:
        if args.command == "status":
            ipc.dump_status()

        elif args.command == "minimize":
            print("sent, consumed =", ipc.send(encode_command(8)))

        elif args.command == "gfx-reset":
            print("sent, consumed =", ipc.send(encode_command(0)))

        elif args.command == "enumerate":
            print("sent, consumed =", ipc.send(encode_command(2, field_278=args.mask)))

        elif args.command in ("reverb-read", "read-input", "reverb-read-cached"):
            trigger = 12 if args.command == "reverb-read-cached" else 10
            src = "cached" if trigger == 12 else "live"
            reply = ipc.request(encode_command(trigger))
            if reply and 'reverb' in reply:
                print(f"reverb reply (code {reply['command_code']}, {src}):")
                rv = reply['reverb']
                for name, _ in REVERB_WIRE_FIELDS:
                    if name != '_pad':
                        print(f"  {name:<17}: {rv[name]}")
                print(f"  reverb_weight    : {rv['reverb_weight']}")
            else:
                print("reply:", reply if reply else "(no reply within timeout)")

        elif args.command in ("reverb-apply", "reverb-commit"):
            if not args.unsafe:
                print(f"[ERR] {args.command} changes the live game's reverb; pass --unsafe.")
                return 1
            code = 11 if args.command == "reverb-apply" else 13
            f14, w8 = encode_reverb_wire(_reverb_props_from_args(args), args.weight)
            stream = encode_command(code, fields=f14, bulk=w8)
            dest = "live FMOD channel" if code == 11 else "committed cache"
            print(f"{args.command}: {len(stream)}-byte code-{code} stream -> {dest}")
            print("sent, consumed =", ipc.send(stream))

        elif args.command == "scene-objects":
            if not args.unsafe:
                print("[ERR] scene-objects is DESTRUCTIVE (world edit + CinematicReload); "
                      "pass --unsafe to confirm.")
                return 1
            import json
            with open(args.json_path, 'r', encoding='utf-8') as fh:
                spec = json.load(fh)
            stream = encode_command(5, input_struct=spec.get('input_struct', {}),
                                    arrayB=spec.get('arrayB', []),
                                    arrayC=spec.get('arrayC', []))
            print(f"scene-objects: {len(stream)}-byte code-5 stream from {args.json_path!r}")
            print("sent, consumed =", ipc.send(stream))

        elif args.command == "camera-read":
            reply = ipc.request(encode_command(3, cursor_delta=args.cursor))
            if reply:
                print("camera reply (code {}):".format(reply['command_code']))
                print("  look_active :", reply.get('look_active'))
                print("  position    :", reply.get('position'))
                print("  params      :", reply.get('params'))
            else:
                print("(no reply — is a game session active? codes 3/4 need in-game)")

        elif args.command == "camera-set":
            if not args.unsafe:
                print("[ERR] camera-set mutates the live game; pass --unsafe to confirm.")
                return 1
            consumed, before, after = ipc.camera_set(
                dx=args.dx, dy=args.dy,
                distance=args.distance, pitch=args.pitch, yaw=args.yaw,
                pitch5=args.pitch5)
            if consumed is None or before is None or after is None:
                print("(no code-4 reply — is a game session active? codes 3/4 need in-game)")
                return 1
            bpos, bpar = before
            apos, apar = after
            print(f"camera-set (consumed={consumed}):")
            print(f"  position     : {bpos} -> {apos}")
            print(f"  distance     : {bpar[2]} -> {apar[2]}   (params[2])")
            print(f"  static pitch : {bpar[3]} -> {apar[3]}   (params[3])")
            print(f"  interactive5 : {bpar[5]} -> {apar[5]}   (params[5])")
            print(f"  yaw          : {bpar[6]} -> {apar[6]}   (params[6])")

        elif args.command == "map-load":
            if not args.unsafe:
                print("[ERR] map-load is DESTRUCTIVE (replaces the running session); "
                      "pass --unsafe to confirm.")
                return 1
            # Friendly test-settings override the raw fields when provided.
            flag = args.flag or args.fixedseed
            u32_71 = args.seed if args.seed is not None else args.u32_71
            u8_292 = args.speed if args.speed is not None else args.u8_292
            u8_293 = args.difficulty if args.difficulty is not None else args.u8_293
            # --str-74 raw override wins over --testconfig (for backward compat).
            str_74 = args.str_74_raw if args.str_74_raw is not None else args.str_74
            stream = encode_command(
                1, path=args.path, flag=flag,
                u32_71=u32_71, u32_72=args.u32_72,
                u8_292=u8_292, u8_293=u8_293,
                str_74=str_74, str_142=args.str_142, str_210=args.str_210)
            tc_info = f", testconfig={str_74!r}" if str_74 else ""
            print(f"map-load: {len(stream)}-byte code-1 stream, path={args.path!r}"
                  f" (fixedseed={flag}, seed={u32_71}, speed={u8_292}, "
                  f"difficulty={u8_293}{tc_info})")
            print("sent, consumed =", ipc.send(stream))

        elif args.command == "ui-edit":
            if not args.unsafe:
                print("[ERR] ui-edit mutates the live game UI; pass --unsafe to confirm.")
                return 1
            # Only op 0 (select-by-path) is implemented game-side; force it and drop the
            # dead string array. Empty --target deselects.
            stream = encode_command(7, u32_1306=0, str_1308=args.str_1308, strings=[])
            action = "deselect" if not args.str_1308 else f"select {args.str_1308!r}"
            print(f"ui-edit: {len(stream)}-byte code-7 stream, {action}")
            print("sent, consumed =", ipc.send(stream))

        elif args.command == "send-raw":
            if args.code not in (0, 6, 8, 9, 10, 12):
                print(f"[ERR] send-raw only supports body-less codes; {args.code} has a body.")
                return 1
            print("sent, consumed =", ipc.send(encode_command(args.code)))

        elif args.command == "watch":
            print(f"watching Game mapping for {args.seconds}s (Ctrl-C to stop)...")
            print("  (game->editor outbound: 0=heartbeat 6=MAP LOADED 9=yield-focus "
                  "7=session-paths; 4/11/13=replies)")
            deadline = time.monotonic() + args.seconds
            seen = 0
            while time.monotonic() < deadline:
                reply = ipc.poll_reply(timeout=1.0)
                if reply:
                    seen += 1
                    code = reply.get('command_code')
                    label = reply.get('label') or reply.get('note') or ''
                    print(f"  [{time.strftime('%H:%M:%S')}] code {code:<2} {label}")
                    if code in (4, 11, 13):   # data-carrying replies: dump detail
                        print(f"      {reply}")
            # End-of-window summary — makes silence distinguishable from "still connecting".
            if seen == 0:
                print(f"  (no replies received in {args.seconds}s -- the game emits outbound "
                      "codes only when the real editor is attached; see docs)")
            else:
                print(f"  ({seen} message(s) in {args.seconds}s; window elapsed)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
