# SPDX-License-Identifier: MIT
"""
sc2_launcher_ipc.py — SC2 Launcher IPC shared memory utility

Implements the "StarCraft II IPC Mem" (64 KB) protocol used by the Battle.net
launcher to communicate launch parameters and session UID to SC2 at startup.

See launcher-ipc.md in this repository for the protocol specification.

The `status` command decodes the header, payload header fields, the dispatch flags
bitfield, the three run-request NGDP keys (root/build/cdn @ payload+0x3748/58/68),
the capability block (cap_count + parallel cap_id/cap_hash arrays @ payload+0x3778),
and the UID exchange area.

Usage:
    python sc2_launcher_ipc.py status
    python sc2_launcher_ipc.py inject [--uid UID] [--launch-mode N] [--map PATH] [--mod PATH]...
                                      [--no-wait | --hold SECONDS]
    python sc2_launcher_ipc.py write-uid --uid UID
    python sc2_launcher_ipc.py read-uid
    python sc2_launcher_ipc.py check-notify
    python sc2_launcher_ipc.py reset

`inject` performs the launcher-side handshake so that SC2_x64.exe can start WITHOUT
SC2Switcher_x64.exe: with no launcher handshake the game exits 47 with no diagnostics
(reproduced bare, with -run, and with the editor mappings pre-held). With `inject` the
caller controls --map / --mod / --launch-mode / --uid — none of which the switcher
exposes. By default `inject` holds the mapping open (interactive Enter) so it is not
destroyed on exit; use --no-wait or --hold N for automation (non-TTY stdin no longer
crashes — it holds until Ctrl-C/SIGTERM). Once the game has attached, `inject` exiting
does NOT tear the mapping down (the game holds its own handle).
"""

import ctypes
import ctypes.wintypes
import argparse
import struct
import sys
import time
import os


class SC2LauncherIPC:
    # -----------------------------------------------------------------------
    # Shared memory identity
    # -----------------------------------------------------------------------
    SHM_NAME = "StarCraft II IPC Mem"
    SHM_SIZE = 0x10000  # 64 KB

    # -----------------------------------------------------------------------
    # SharedMemHeader field offsets (shm-relative)
    # -----------------------------------------------------------------------
    OFF_VERSION_COUNTER    = 0x00
    OFF_INSTANCE_COUNTER   = 0x04
    OFF_REF_COUNT_B        = 0x08
    OFF_OWNER_PID          = 0x0C
    OFF_REF_COUNT_C        = 0x10
    OFF_NOTIFICATION_FLAG  = 0x14
    # +0x18 field_18, +0x1C field_1C (overlay fields for payload)
    OFF_STATE              = 0x20
    OFF_ACK_FLAG           = 0x24
    OFF_LAUNCHER_PID       = 0x28
    OFF_DATA_VERSION_FIELD = 0x2C

    # -----------------------------------------------------------------------
    # Payload field offsets (shm-relative; payload starts at shm+0x30)
    # -----------------------------------------------------------------------
    OFF_PAYLOAD_BASE                 = 0x30
    OFF_PAYLOAD_COMMAND_TYPE         = 0x30   # payload+0x00
    OFF_PAYLOAD_LAUNCH_MODE          = 0x48   # payload+0x18  (LaunchMode enum)
    OFF_PAYLOAD_CAPABILITY_SENTINEL  = 0x4C   # payload+0x1C  (-1 sets CapabilityFlag)
    OFF_PAYLOAD_WINDOW_HANDLE        = 0x50   # payload+0x20
    OFF_PAYLOAD_FIELD_24             = 0x54   # payload+0x24  (default -1)
    OFF_PAYLOAD_FLAGS                = 0x58   # payload+0x28  (LauncherIPC_DispatchFlags)
    OFF_PAYLOAD_MAP_PATH             = 0x5C   # payload+0x2C  (char[260])
    OFF_PAYLOAD_MOD_PATH_COUNT       = 0x160  # payload+0x130
    OFF_PAYLOAD_MOD_PATHS            = 0x164  # payload+0x134 (char[260][10], entries 0-9)
    OFF_PAYLOAD_MOD_PATHS_EXT        = 0x1F20 # payload+0x1EF0 (char[260][10], entries 10-19)

    # Run-request NGDP keys + capability block (shm-relative = payload_off + 0x30)
    OFF_PAYLOAD_RUN_REQ_ROOT_KEY     = 0x3778 # payload+0x3748 (uint8[16]) RunRequestRootKey
    OFF_PAYLOAD_RUN_REQ_BUILD_KEY    = 0x3788 # payload+0x3758 (uint8[16]) RunRequestBuildKey
    OFF_PAYLOAD_RUN_REQ_CDN_KEY      = 0x3798 # payload+0x3768 (uint8[16]) RunRequestCdnKey
    OFF_PAYLOAD_CAP_COUNT            = 0x37A8 # payload+0x3778 (uint32) capability entry count
    OFF_PAYLOAD_CAP_ID_ARRAY         = 0x37AC # payload+0x377C (uint16 x cap_count) capability IDs
    OFF_PAYLOAD_CAP_HASH_ARRAY       = 0x39AC # payload+0x397C (uint64 x cap_count) content hashes

    # -----------------------------------------------------------------------
    # LauncherIPC_DispatchFlags bit values (payload+0x28)
    # -----------------------------------------------------------------------
    FLAG_NET_STRINGS = 0x002  # network session strings present (join/host tokens)
    FLAG_REPLAY_META = 0x008  # replay metadata present at payload+0x1EDC
    FLAG_BIT7        = 0x080  # set by the game on dispatch
    FLAG_BIT8        = 0x100  # set by the game on dispatch; also gates the capability flag
    FLAG_CAPABILITY  = 0x200  # capability flag

    # -----------------------------------------------------------------------
    # UID exchange area
    # -----------------------------------------------------------------------
    OFF_EXCHANGE_STATE     = 0x8000  # shm[682].state — CAS lock (0=free, 2=data ready)
    OFF_EXCHANGE_DATA      = 0x8004  # 64-byte UID blob
    OFF_EXCHANGE_GUARD     = 0x8044  # shm[684].instance_counter (single-instance guard)
    EXCHANGE_DATA_SIZE     = 64

    # -----------------------------------------------------------------------
    # State machine enum
    # -----------------------------------------------------------------------
    LIPC_IDLE               = 0
    LIPC_GAME_CLAIMED       = 1
    LIPC_DATA_SUBMITTED     = 2
    LIPC_LAUNCHER_ACK       = 3
    LIPC_LAUNCHER_ACTIVE    = 4
    LIPC_GAME_PROCESSING    = 5
    LIPC_LAUNCHER_RESPONDED = 6
    LIPC_GAME_READ_DONE     = 7

    STATE_NAMES = {
        0: "LIPC_IDLE",
        1: "LIPC_GAME_CLAIMED",
        2: "LIPC_DATA_SUBMITTED",
        3: "LIPC_LAUNCHER_ACK",
        4: "LIPC_LAUNCHER_ACTIVE",
        5: "LIPC_GAME_PROCESSING",
        6: "LIPC_LAUNCHER_RESPONDED",
        7: "LIPC_GAME_READ_DONE",
    }

    # -----------------------------------------------------------------------
    # LaunchMode enum
    # -----------------------------------------------------------------------
    LAUNCH_NORMAL       = 0
    LAUNCH_SINGLEPLAYER = 1
    LAUNCH_JOIN         = 2
    LAUNCH_HOST         = 3
    LAUNCH_REPLAY       = 4

    LAUNCH_MODE_NAMES = {
        0: "LAUNCH_NORMAL",
        1: "LAUNCH_SINGLEPLAYER",
        2: "LAUNCH_JOIN",
        3: "LAUNCH_HOST",
        4: "LAUNCH_REPLAY",
    }

    # -----------------------------------------------------------------------
    # Win32 constants
    # -----------------------------------------------------------------------
    PAGE_READWRITE       = 0x04
    SEC_COMMIT           = 0x8000000
    FILE_MAP_WRITE       = 0x02
    FILE_MAP_READ        = 0x04
    INVALID_HANDLE       = ctypes.c_void_p(-1).value
    ERROR_ALREADY_EXISTS = 183

    # -----------------------------------------------------------------------
    # Init / context manager
    # -----------------------------------------------------------------------

    def __init__(self):
        self._hmap: int = 0   # file mapping handle (integer)
        self._base: int = 0   # integer address of mapped view, 0 if not open
        self._k32 = ctypes.windll.kernel32

    @property
    def _addr(self) -> int:
        """Return mapped view base address; raise if not open."""
        if not self._base:
            raise RuntimeError("Shared memory not open — call open() first")
        return self._base

    def __enter__(self):
        if not self.open():
            raise RuntimeError("Failed to open SC2 IPC shared memory")
        return self

    def __exit__(self, *_):
        self.close()

    # -----------------------------------------------------------------------
    # open / close
    # -----------------------------------------------------------------------

    def open(self) -> bool:
        """Open (or create) the shared memory segment and map a view into it."""
        k32 = self._k32

        # Declare full prototypes. Without argtypes, ctypes marshals every
        # argument as C int (32-bit), which overflows on 64-bit handles/addresses
        # (INVALID_HANDLE = 0xFFFFFFFFFFFFFFFF). See:
        # https://docs.python.org/3/library/ctypes.html#specifying-the-required-argument-types-function-prototypes
        wintypes = ctypes.wintypes
        k32.CreateFileMappingA.restype = ctypes.c_void_p
        k32.CreateFileMappingA.argtypes = [
            ctypes.c_void_p,   # hFile
            ctypes.c_void_p,   # lpFileMappingAttributes
            wintypes.DWORD,    # flProtect
            wintypes.DWORD,    # dwMaximumSizeHigh
            wintypes.DWORD,    # dwMaximumSizeLow
            wintypes.LPCSTR,   # lpName
        ]
        k32.MapViewOfFile.restype = ctypes.c_void_p
        k32.MapViewOfFile.argtypes = [
            ctypes.c_void_p,   # hFileMappingObject
            wintypes.DWORD,    # dwDesiredAccess
            wintypes.DWORD,    # dwFileOffsetHigh
            wintypes.DWORD,    # dwFileOffsetLow
            ctypes.c_size_t,   # dwNumberOfBytesToMap
        ]
        k32.UnmapViewOfFile.argtypes = [ctypes.c_void_p]  # lpBaseAddress
        k32.UnmapViewOfFile.restype = wintypes.BOOL
        k32.CloseHandle.argtypes = [ctypes.c_void_p]      # hObject
        k32.CloseHandle.restype = wintypes.BOOL

        hmap: int = k32.CreateFileMappingA(
            self.INVALID_HANDLE,                   # hFile — backed by pagefile
            None,                                  # lpFileMappingAttributes
            self.PAGE_READWRITE | self.SEC_COMMIT, # flProtect
            0,                                     # dwMaximumSizeHigh
            self.SHM_SIZE,                         # dwMaximumSizeLow
            self.SHM_NAME.encode('ascii'),         # lpName
        )

        if not hmap:
            err = k32.GetLastError()
            print(f"[ERR] CreateFileMappingA failed: GetLastError={err}")
            return False

        existed = (k32.GetLastError() == self.ERROR_ALREADY_EXISTS)
        self._hmap = hmap

        base: int = k32.MapViewOfFile(
            hmap,
            self.FILE_MAP_WRITE | self.FILE_MAP_READ,  # dwDesiredAccess
            0,                                          # dwFileOffsetHigh
            0,                                          # dwFileOffsetLow
            0,                                          # dwNumberOfBytesToMap (all)
        )

        if not base:
            err = k32.GetLastError()
            print(f"[ERR] MapViewOfFile failed: GetLastError={err}")
            k32.CloseHandle(hmap)
            self._hmap = 0
            return False

        self._base = base

        if existed:
            print(f"[INFO] Opened existing '{self.SHM_NAME}'")
        else:
            print(f"[INFO] Created new '{self.SHM_NAME}'")

        return True

    def close(self):
        """Unmap the view and close the mapping handle."""
        if self._base:
            self._k32.UnmapViewOfFile(self._base)
            self._base = 0
        if self._hmap:
            self._k32.CloseHandle(self._hmap)
            self._hmap = 0

    # -----------------------------------------------------------------------
    # Low-level accessors
    # -----------------------------------------------------------------------

    def read_u32(self, offset: int) -> int:
        """Read 4 bytes at shm+offset as little-endian uint32."""
        return struct.unpack_from('<I', ctypes.string_at(self._addr + offset, 4))[0]

    def write_u32(self, offset: int, value: int):
        """Write 4 bytes at shm+offset as little-endian uint32."""
        ctypes.memmove(self._addr + offset, struct.pack('<I', value & 0xFFFFFFFF), 4)

    def read_i32(self, offset: int) -> int:
        """Read 4 bytes at shm+offset as little-endian signed int32."""
        return struct.unpack_from('<i', ctypes.string_at(self._addr + offset, 4))[0]

    def write_i32(self, offset: int, value: int):
        """Write 4 bytes at shm+offset as little-endian signed int32."""
        ctypes.memmove(self._addr + offset, struct.pack('<i', value), 4)

    def read_bytes(self, offset: int, size: int) -> bytes:
        """Read raw bytes from shm+offset."""
        return ctypes.string_at(self._addr + offset, size)

    def write_bytes(self, offset: int, data: bytes):
        """Write raw bytes to shm+offset."""
        ctypes.memmove(self._addr + offset, data, len(data))

    def read_str(self, offset: int, max_len: int) -> str:
        """Read null-terminated ASCII string, max max_len bytes."""
        raw: bytes = ctypes.string_at(self._addr + offset, max_len)
        null = raw.find(b'\x00')
        if null == 0:
            return ""
        if null == -1:
            return raw.decode('ascii', errors='replace')
        return raw[:null].decode('ascii', errors='replace')

    def write_str(self, offset: int, s: str, field_len: int):
        """Write ASCII string, null-padded to field_len bytes.
        Truncates to field_len-1 chars + null terminator if too long."""
        encoded = s.encode('ascii', errors='replace')[:field_len - 1]
        padded = encoded + b'\x00' * (field_len - len(encoded))
        self.write_bytes(offset, padded)

    # -----------------------------------------------------------------------
    # Properties
    # -----------------------------------------------------------------------

    @property
    def state(self) -> int:
        return self.read_u32(self.OFF_STATE)

    @property
    def ack_flag(self) -> int:
        return self.read_u32(self.OFF_ACK_FLAG)

    @property
    def launcher_pid(self) -> int:
        return self.read_u32(self.OFF_LAUNCHER_PID)

    @property
    def exchange_state(self) -> int:
        return self.read_u32(self.OFF_EXCHANGE_STATE)

    @property
    def notification_flag(self) -> int:
        return self.read_u32(self.OFF_NOTIFICATION_FLAG)

    # -----------------------------------------------------------------------
    # dump_status
    # -----------------------------------------------------------------------

    def dump_status(self):
        """Print a formatted table of all IPC header fields + exchange area."""
        print("=== SC2 Launcher IPC — Shared Memory Status ===")

        # Header fields
        vc  = self.read_u32(self.OFF_VERSION_COUNTER)
        ic  = self.read_u32(self.OFF_INSTANCE_COUNTER)
        rcb = self.read_u32(self.OFF_REF_COUNT_B)
        opid = self.read_u32(self.OFF_OWNER_PID)
        rcc = self.read_u32(self.OFF_REF_COUNT_C)
        nf  = self.read_u32(self.OFF_NOTIFICATION_FLAG)
        st  = self.read_u32(self.OFF_STATE)
        ack = self.read_u32(self.OFF_ACK_FLAG)
        lpid = self.read_u32(self.OFF_LAUNCHER_PID)
        dvf = self.read_u32(self.OFF_DATA_VERSION_FIELD)

        state_name = self.STATE_NAMES.get(st, "?")

        print(f"  version_counter    [+0x{self.OFF_VERSION_COUNTER:02X}] = 0x{vc:08X} ({vc})")
        print(f"  instance_counter   [+0x{self.OFF_INSTANCE_COUNTER:02X}] = 0x{ic:08X} ({ic})")
        print(f"  ref_count_b        [+0x{self.OFF_REF_COUNT_B:02X}] = 0x{rcb:08X} ({rcb})")
        print(f"  owner_pid          [+0x{self.OFF_OWNER_PID:02X}] = 0x{opid:08X} ({opid})")
        print(f"  ref_count_c        [+0x{self.OFF_REF_COUNT_C:02X}] = 0x{rcc:08X} ({rcc})")
        print(f"  notification_flag  [+0x{self.OFF_NOTIFICATION_FLAG:02X}] = 0x{nf:08X} ({nf})")
        print(f"  state              [+0x{self.OFF_STATE:02X}] = 0x{st:08X} ({st}) -> {state_name}")
        print(f"  ack_flag           [+0x{self.OFF_ACK_FLAG:02X}] = 0x{ack:08X} ({ack})")
        print(f"  launcher_pid       [+0x{self.OFF_LAUNCHER_PID:02X}] = 0x{lpid:08X} ({lpid})")
        print(f"  data_version_field [+0x{self.OFF_DATA_VERSION_FIELD:02X}] = 0x{dvf:08X} ({dvf})")

        # Payload fields
        print("--- Payload ---")

        lm  = self.read_u32(self.OFF_PAYLOAD_LAUNCH_MODE)
        cap = self.read_i32(self.OFF_PAYLOAD_CAPABILITY_SENTINEL)
        f24 = self.read_i32(self.OFF_PAYLOAD_FIELD_24)
        mpath = self.read_str(self.OFF_PAYLOAD_MAP_PATH, 260)
        mcount = self.read_u32(self.OFF_PAYLOAD_MOD_PATH_COUNT)

        lm_name = self.LAUNCH_MODE_NAMES.get(lm, "?")
        cap_note = "[capability enabled]" if cap == -1 else "[capability DISABLED]"

        print(f"  launch_mode        [+0x{self.OFF_PAYLOAD_LAUNCH_MODE:02X}] = 0x{lm:08X} ({lm}) -> {lm_name}")
        print(f"  capability_sentinel[+0x{self.OFF_PAYLOAD_CAPABILITY_SENTINEL:02X}] = 0x{cap & 0xFFFFFFFF:08X} ({cap}) {cap_note}")
        print(f"  field_24           [+0x{self.OFF_PAYLOAD_FIELD_24:02X}] = 0x{f24 & 0xFFFFFFFF:08X} ({f24})")
        print(f"  map_path           [+0x{self.OFF_PAYLOAD_MAP_PATH:02X}] = {mpath!r}")
        print(f"  mod_path_count     [+0x{self.OFF_PAYLOAD_MOD_PATH_COUNT:02X}] = 0x{mcount:08X} ({mcount})")

        # Flags field with bit decode
        flags = self.read_u32(self.OFF_PAYLOAD_FLAGS)
        flag_parts = []
        if flags & self.FLAG_NET_STRINGS: flag_parts.append("NET_STRINGS")
        if flags & self.FLAG_REPLAY_META: flag_parts.append("REPLAY_META")
        if flags & self.FLAG_BIT7:        flag_parts.append("BIT7")
        if flags & self.FLAG_BIT8:        flag_parts.append("BIT8")
        if flags & self.FLAG_CAPABILITY:  flag_parts.append("CAPABILITY")
        flags_str = " | ".join(flag_parts) if flag_parts else "(none)"
        print(f"  flags              [+0x{self.OFF_PAYLOAD_FLAGS:02X}] = 0x{flags:08X}  {flags_str}")

        # Run-request NGDP keys (16-byte hex each)
        rrk = self.read_bytes(self.OFF_PAYLOAD_RUN_REQ_ROOT_KEY, 16)
        rbk = self.read_bytes(self.OFF_PAYLOAD_RUN_REQ_BUILD_KEY, 16)
        rck = self.read_bytes(self.OFF_PAYLOAD_RUN_REQ_CDN_KEY, 16)
        print(f"  run_req_root_key   [+0x{self.OFF_PAYLOAD_RUN_REQ_ROOT_KEY:04X}] = {rrk.hex()}")
        print(f"  run_req_build_key  [+0x{self.OFF_PAYLOAD_RUN_REQ_BUILD_KEY:04X}] = {rbk.hex()}")
        print(f"  run_req_cdn_key    [+0x{self.OFF_PAYLOAD_RUN_REQ_CDN_KEY:04X}] = {rck.hex()}")

        # Capability block
        cap_n = self.read_u32(self.OFF_PAYLOAD_CAP_COUNT)
        print(f"  cap_count          [+0x{self.OFF_PAYLOAD_CAP_COUNT:04X}] = {cap_n}")
        if 0 < cap_n <= 256:
            for i in range(cap_n):
                cap_id = struct.unpack_from('<H', ctypes.string_at(
                    self._addr + self.OFF_PAYLOAD_CAP_ID_ARRAY + i * 2, 2))[0]
                cap_hash = struct.unpack_from('<Q', ctypes.string_at(
                    self._addr + self.OFF_PAYLOAD_CAP_HASH_ARRAY + i * 8, 8))[0]
                print(f"    cap[{i:3d}]  id=0x{cap_id:04X}  hash=0x{cap_hash:016X}")
        elif cap_n > 256:
            print(f"    (cap_count {cap_n} exceeds structural max 256 -- likely uninitialized; skipping)")

        # Exchange area
        print("--- Exchange Area ---")

        exst = self.read_u32(self.OFF_EXCHANGE_STATE)
        exdata = self.read_bytes(self.OFF_EXCHANGE_DATA, self.EXCHANGE_DATA_SIZE)
        exguard = self.read_u32(self.OFF_EXCHANGE_GUARD)

        exst_name = self.STATE_NAMES.get(exst, "?")

        # Render exchange data: printable ASCII, others as '.'
        if any(b != 0 for b in exdata):
            stripped = exdata.rstrip(b'\x00')
            rendered = ''.join(chr(b) if 0x20 <= b < 0x7F else '.' for b in stripped)
            exdata_str = f'"{rendered}"'
        else:
            exdata_str = "(empty)"

        print(f"  exchange_state     [+0x{self.OFF_EXCHANGE_STATE:04X}] = 0x{exst:08X} ({exst}) -> {exst_name}")
        print(f"  exchange_data      [+0x{self.OFF_EXCHANGE_DATA:04X}] = {exdata_str}")
        print(f"  exchange_guard     [+0x{self.OFF_EXCHANGE_GUARD:04X}] = 0x{exguard:08X} ({exguard})")

    # -----------------------------------------------------------------------
    # setup_as_launcher
    # -----------------------------------------------------------------------

    def setup_as_launcher(
        self,
        uid: str,
        launch_mode: int,
        map_path: str,
        mod_paths: list,
        capability: bool = True,
    ):
        """Write all launcher-side IPC fields and activate.

        Order is important: write everything except state first, then set
        state = LIPC_LAUNCHER_ACTIVE last so the game sees a consistent snapshot.
        """
        # 1. Header fields
        self.write_u32(self.OFF_LAUNCHER_PID, os.getpid())
        self.write_u32(self.OFF_DATA_VERSION_FIELD, 1)  # protocol v1 (NOT -1)

        # 2. Payload fields (shm+0x48 onwards)
        self.write_u32(self.OFF_PAYLOAD_LAUNCH_MODE, launch_mode)
        self.write_i32(self.OFF_PAYLOAD_CAPABILITY_SENTINEL, -1 if capability else 0)
        self.write_i32(self.OFF_PAYLOAD_FIELD_24, -1)  # required sentinel

        # 3. Optional map / mod paths
        if map_path:
            self.write_str(self.OFF_PAYLOAD_MAP_PATH, map_path, 260)
        if mod_paths:
            count = min(len(mod_paths), 20)
            self.write_u32(self.OFF_PAYLOAD_MOD_PATH_COUNT, count)
            for i, mp in enumerate(mod_paths[:10]):
                self.write_str(self.OFF_PAYLOAD_MOD_PATHS + i * 260, mp, 260)
            for i, mp in enumerate(mod_paths[10:20]):
                self.write_str(self.OFF_PAYLOAD_MOD_PATHS_EXT + i * 260, mp, 260)

        # 4. UID exchange (if uid provided)
        if uid:
            self.write_uid_exchange(uid.encode('ascii'))

        # 5. Activate LAST — this is the trigger the game polls for
        self.write_u32(self.OFF_STATE, self.LIPC_LAUNCHER_ACTIVE)
        print(f"[OK] IPC data written: state=LIPC_LAUNCHER_ACTIVE, launcher_pid={os.getpid()}")
        if uid:
            print(f"[OK] UID exchange: {uid!r} at shm+0x{self.OFF_EXCHANGE_DATA:04X}")

    # -----------------------------------------------------------------------
    # UID exchange helpers
    # -----------------------------------------------------------------------

    def write_uid_exchange(self, uid_bytes: bytes):
        """Write UID blob to exchange area and signal LIPC_DATA_SUBMITTED."""
        # Pad or truncate to exactly 64 bytes
        data = (uid_bytes + b'\x00' * 64)[:64]
        self.write_bytes(self.OFF_EXCHANGE_DATA, data)
        self.write_u32(self.OFF_EXCHANGE_STATE, self.LIPC_DATA_SUBMITTED)
        print(f"[OK] Exchange state set to LIPC_DATA_SUBMITTED (2) — game will read UID on next Connect")

    def read_uid_exchange(self) -> bytes:
        """Read UID blob from exchange area, report current exchange state."""
        state = self.exchange_state
        print(f"[INFO] exchange_state = {state} ({self.STATE_NAMES.get(state, '?')})")
        data = self.read_bytes(self.OFF_EXCHANGE_DATA, self.EXCHANGE_DATA_SIZE)
        return data

    # -----------------------------------------------------------------------
    # wait_for_ack
    # -----------------------------------------------------------------------

    def wait_for_ack(self, timeout_s: int = 60) -> bool:
        """Poll ack_flag every 100 ms until the game acknowledges or timeout."""
        deadline = time.monotonic() + timeout_s
        last_report = time.monotonic()

        while time.monotonic() < deadline:
            if self.ack_flag == 1:
                print(f"[OK] Game acknowledged (ack_flag=1) — clearing...")
                self.write_u32(self.OFF_ACK_FLAG, 0)
                self.write_u32(self.OFF_EXCHANGE_STATE, 0)  # cleanup
                return True

            now = time.monotonic()
            elapsed = int(now - (deadline - timeout_s))
            if now - last_report >= 5.0:
                state = self.state
                state_name = self.STATE_NAMES.get(state, "?")
                print(f"[...] waiting {elapsed}s/{timeout_s}s, state={state_name}")
                last_report = now

            time.sleep(0.1)

        print(f"[WARN] Timeout ({timeout_s}s) waiting for game ack.")
        return False

    # -----------------------------------------------------------------------
    # check_notification
    # -----------------------------------------------------------------------

    def check_notification(self) -> bool:
        """Check whether the notification flag is set for our PID."""
        cur_pid = self.read_u32(self.OFF_OWNER_PID)
        our_pid = os.getpid()
        state = self.state
        notif = self.notification_flag

        if (cur_pid == our_pid or cur_pid == 0) and state == self.LIPC_IDLE and notif != 0:
            self.write_u32(self.OFF_NOTIFICATION_FLAG, 0)
            return True
        return False

    # -----------------------------------------------------------------------
    # reset_state
    # -----------------------------------------------------------------------

    def reset_state(self):
        """Reset the IPC state machine to LIPC_IDLE."""
        self.write_u32(self.OFF_STATE, self.LIPC_IDLE)
        print("[OK] State reset to LIPC_IDLE (0)")


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------

def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="sc2_launcher_ipc.py",
        description="SC2 Launcher IPC shared memory utility",
    )
    sub = parser.add_subparsers(dest="command", required=True)

    # status
    sub.add_parser("status", help="Dump all IPC shared memory fields")

    # inject
    p_inject = sub.add_parser(
        "inject",
        help="Write launcher IPC data and wait for game handshake",
    )
    p_inject.add_argument("--uid", default="", help="Session UID string written to exchange area")
    p_inject.add_argument(
        "--launch-mode",
        type=int,
        default=0,
        metavar="N",
        help="LaunchMode enum value (0=NORMAL, 1=SINGLEPLAYER, 2=JOIN, 3=HOST, 4=REPLAY)",
    )
    p_inject.add_argument("--map", dest="map_path", default="", metavar="PATH", help="Map path")
    p_inject.add_argument(
        "--mod",
        dest="mod_paths",
        action="append",
        default=[],
        metavar="PATH",
        help="Mod path (may be specified up to 20 times)",
    )
    p_inject.add_argument(
        "--timeout",
        type=int,
        default=60,
        metavar="SECONDS",
        help="Seconds to wait for game ack (default: 60)",
    )
    p_inject.add_argument(
        "--no-exchange",
        action="store_true",
        help="Skip writing UID to exchange area even if --uid is given",
    )
    p_inject.add_argument(
        "--no-wait",
        action="store_true",
        help="Return immediately after the ack (or ack-timeout) instead of holding "
             "the mapping open for a keypress. Safe once the game has attached: it "
             "opens its own handle, so releasing ours does not tear the mapping down.",
    )
    p_inject.add_argument(
        "--hold",
        type=int,
        default=None,
        metavar="SECONDS",
        help="Hold the mapping open for SECONDS after the ack, then release (no TTY "
             "needed). Overrides --no-wait. Omit both for the interactive prompt.",
    )

    # write-uid
    p_wuid = sub.add_parser("write-uid", help="Write UID blob to exchange area")
    p_wuid.add_argument("--uid", required=True, help="UID string to write")

    # read-uid
    sub.add_parser("read-uid", help="Read UID blob from exchange area")

    # check-notify
    sub.add_parser("check-notify", help="Check and clear notification flag")

    # reset
    sub.add_parser("reset", help="Reset IPC state to LIPC_IDLE")

    return parser


def main():
    # Parse first so --help works on any platform; the commands need Windows shared memory.
    parser = build_parser()
    args = parser.parse_args()
    if sys.platform != "win32":
        print("[ERR] This script requires Windows.")
        sys.exit(1)

    try:
        if args.command == "status":
            with SC2LauncherIPC() as ipc:
                ipc.dump_status()

        elif args.command == "inject":
            uid = "" if args.no_exchange else args.uid
            with SC2LauncherIPC() as ipc:
                ipc.setup_as_launcher(
                    uid=uid,
                    launch_mode=args.launch_mode,
                    map_path=args.map_path,
                    mod_paths=args.mod_paths,
                )
                print(">>> Start SC2 now (or it should already be starting) <<<")
                print(f"Watching for game handshake ({args.timeout}s timeout)...")
                acked = ipc.wait_for_ack(args.timeout)
                status = "Handshake complete." if acked else "No ack."
                # Hold policy (the mapping is destroyed when our last handle closes,
                # so we must keep it open until the game has attached its own handle):
                #   --hold N    : hold N seconds, then release (non-interactive)
                #   --no-wait   : release now (safe once the game has attached — it
                #                 keeps its own handle, so the mapping survives)
                #   default     : interactive prompt; EOF (non-TTY) => hold until Ctrl-C
                if args.hold is not None:
                    print(f"{status} Holding shm open for {args.hold}s, then releasing...")
                    time.sleep(args.hold)
                    print("Hold elapsed — releasing shm.")
                elif args.no_wait:
                    print(f"{status} --no-wait: releasing shm now "
                          "(game keeps its own handle if it has attached).")
                else:
                    try:
                        input(f"{status} shm still held — press Enter to release.")
                    except EOFError:
                        # No interactive stdin (piped/headless): don't crash. Keep the
                        # mapping alive until the caller signals (Ctrl-C / SIGTERM).
                        print(f"{status} No TTY on stdin — holding shm open until "
                              "interrupted (Ctrl-C / SIGTERM). Use --no-wait or "
                              "--hold N for a bounded, non-interactive release.")
                        try:
                            while True:
                                time.sleep(3600)
                        except KeyboardInterrupt:
                            print("\n[INFO] Interrupted — releasing shm.")

        elif args.command == "write-uid":
            with SC2LauncherIPC() as ipc:
                ipc.write_uid_exchange(args.uid.encode('ascii'))

        elif args.command == "read-uid":
            with SC2LauncherIPC() as ipc:
                data = ipc.read_uid_exchange()
            printable = data.rstrip(b'\x00')
            try:
                s = printable.decode('ascii')
                print(f"UID (ASCII): {s!r}")
            except UnicodeDecodeError:
                print(f"UID (hex):   {data.hex()}")
            print(f"Raw (64B):   {data.hex(' ')}")

        elif args.command == "check-notify":
            with SC2LauncherIPC() as ipc:
                result = ipc.check_notification()
            if result:
                print("[OK] Notification flag was set — cleared.")
                sys.exit(0)
            else:
                print("[INFO] No notification pending.")
                sys.exit(1)

        elif args.command == "reset":
            with SC2LauncherIPC() as ipc:
                ipc.reset_state()

    except KeyboardInterrupt:
        print("\n[INFO] Interrupted.")
        sys.exit(0)


if __name__ == "__main__":
    main()
