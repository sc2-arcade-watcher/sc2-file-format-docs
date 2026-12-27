# Game-Editor IPC - Shared Memory Protocol

Observed on S2C 5.0.15.96921; the map-load precondition below was also observed on Global `.a` 97563.

Live communication between the SC2 Editor and the game, **separate from the [Launcher IPC](launcher-ipc.md) (Battle.net App) handshake**. The two processes exchange camera, scene-object, map-load, UI-frame, reverb and window commands through two named 8 KB mappings, one command at a time. Reference driver: [`scripts/sc2_editor_ipc.py`](scripts/sc2_editor_ipc.py).

## Shared Memory Regions

| Property | Value |
|----------|-------|
| Names | `"StarCraft II Game Shared Memory"` / `"StarCraft II Editor Shared Memory"` |
| Size | 8,192 bytes (`0x2000`) per mapping |
| API | `CreateFileMappingW` + `MapViewOfFile` |

The third named mapping, `"StarCraft II IPC Mem"`, belongs to the [Launcher IPC](launcher-ipc.md).

Each process reads one mapping and writes the other. Writing one mapping is a one-way mailbox:

| Process | Reads (inbox) | Writes (outbox) |
|---------|---------------|-----------------|
| SC2Editor.exe (mode 1) | `Game Shared Memory` | `Editor Shared Memory` |
| SC2 game (mode 2) | `Editor Shared Memory` | `Game Shared Memory` |

A tool that talks to the game plays the editor role: it writes commands into the Editor mapping and reads replies from the Game mapping.

## Mapping Header and Handshake

The first 8 bytes of each mapping are an ownership header; the command stream begins at `+8`:

```
view+0x0000  uint32  state         3 = live command present
view+0x0004  uint32  target_mode   consumer: 1 = editor, 2 = game, 0 = free
view+0x0008  uint32  command_code  <- stream begins; dispatch value
view+0x000C  <body per command_code>
view+0x1FFF  end of mapping (8,184 bytes of stream capacity)
```

Sending a command to the game (writer = editor role, in the Editor mapping):

1. Claim: `target_mode` 0 -> 1 (the writer is the sole writer of this word)
2. `state = 3`
3. Write the stream at `+8`
4. Hand off: `target_mode = 2` (the game consumes)
5. The game resets `target_mode` to 0 after it consumes the command

Reading a reply (reader = editor role, in the Game mapping): a reply is present when `state == 3` and `target_mode == 1`. Decode the stream, then release by writing `target_mode = 0` and `state = 0`.

The game dispatches at most one command per frame and not on its first frame. Commands are ignored while a modal error dialog is open: the next command then reads as not consumed until the dialog is dismissed.

### In-process objects

Layout of the 0x2000-byte mapped region (the header of the handshake above, then the stream):

<!-- generated: struct:GameEditorShm -->
```c
struct GameEditorShm {                  // 8192 bytes (0x2000)
    /* +0x0000 */ uint32_t         state;          // 3 = a live command is present
    /* +0x0004 */ uint32_t         target_mode;    // role of the consumer: 1 = editor, 2 = game, 0 = free
    /* +0x0008 */ uint8_t          payload[8184];  // command stream, 8,184 bytes
};
```
<!-- /generated: struct:GameEditorShm -->

Each process wraps a mapping in a small helper object (24 bytes) and keeps two of them, inbox and outbox, in its channel
object (inbox at `+0x08`, outbox at `+0x10`):

<!-- generated: struct:NamedSharedMem -->
```c
struct NamedSharedMem {                 // 24 bytes (0x18)
    /* +0x00 */ uint32_t         size;                 // mapped region size (0x2000)
    /* +0x04 */ char             _pad[4];
    /* +0x08 */ void *           mapped_view;          // base pointer of the mapped view
    /* +0x10 */ void *           file_mapping_handle;  // handle of the file mapping
};
```
<!-- /generated: struct:NamedSharedMem -->

Commands are staged in 128 slots. Each slot is 7,072 bytes (884 QWORDs): a
16-byte list-node header followed by the in-memory command object. The list links are tagged in their low 2 bits
(`00` plain link, bit 0 set = end of list, otherwise a redirect). The editor builds the identical structure.

<!-- generated: struct:SlotNode -->
```c
struct SlotNode {                       // 7072 bytes (0x1BA0)
    /* +0x0000 */ uint64_t         prev;  // tagged list link; low 2 bits: 0 = plain pointer, bit 0 = end of list; the list a slot is on tells free from pending
    /* +0x0008 */ uint64_t         next;
    /* +0x0010 */ GameEditorCommand cmd;  // the queued command (7,056 bytes)
};
```
<!-- /generated: struct:SlotNode -->

The in-memory command object (7,056 bytes) is what the stream encoder walks; the wire carries only the fields each code
needs, in the order of the per-command table below. Struct dword index `N` is byte offset `N*4`; in the wire tables
the "cmd dword" column gives it. Fields are named by role where known and by offset otherwise.

<!-- generated: struct:GameEditorCommand -->
```c
struct GameEditorCommand {              // 7056 bytes (0x1B90)
    /* +0x0000 */ int32_t          command_code;         // command code; -1 = unset
    /* +0x0004 */ char             _pad_4[4];
    /* +0x0008 */ SSOString260     primary_path;         // map or mod path
    /* +0x0118 */ uint32_t         fixedseed;            // code 1: non-zero requests a fixed seed
    /* +0x011C */ uint32_t         seedvalue;            // code 1: seed used with fixedseed
    /* +0x0120 */ uint32_t         testtype;             // code 1: test type
    /* +0x0124 */ uint8_t          speed;                // code 1: game speed 0-4; larger values leave the default 2
    /* +0x0125 */ uint8_t          difficulty;           // code 1: difficulty
    /* +0x0126 */ char             _pad_126[2];
    /* +0x0128 */ SSOString260     secondary_path;       // code 1: test-config file path; the two following strings are the test-mod parts
    /* +0x0238 */ SSOString260     third_path;
    /* +0x0348 */ SSOString260     fourth_path;
    /* +0x0458 */ uint32_t         scene_mask;           // code 2: mask of the game-instance types to apply the block to
    /* +0x045C */ char             _pad_45C[4];
    /* +0x0460 */ char             scene_settings[744];  // code 2: scene settings block (includes 3 x 48 B and 4 x 96 B records)
    /* +0x0748 */ uint32_t         scene_entry_count;    // code 2: entry count
    /* +0x074C */ uint8_t          scene_entries[3072];  // code 2: 256 x {int32 id (-1 = unused); uint32; uint32}; meaning unknown (unverified)
    /* +0x134C */ char             _pad_134C[4];
    /* +0x1350 */ int32_t          cursor_delta;         // codes 3 / 4: non-zero makes the position relative to the cursor's world position
    /* +0x1354 */ uint32_t         look_active;          // codes 3 / 4: look / track mode flag
    /* +0x1358 */ int32_t          position[2];          // codes 3 / 4: position in fixed point, value x 4096
    /* +0x1360 */ int32_t          camera_params[18];    // codes 3 / 4: camera values in fixed point, value x 4096
    /* +0x13A8 */ uint8_t          input_struct[144];    // code 5: dword; 80-capacity string at +8; count at +96 with 128-byte items; count at +120 with 104-byte items (unverified)
    /* +0x1438 */ uint32_t         array_b_count;        // code 5: element count of array B (84-byte elements)
    /* +0x143C */ char             _pad_143C[12];
    /* +0x1448 */ void *           array_b_data;
    /* +0x1450 */ uint32_t         array_c_count;        // code 5: element count of array C (20-byte elements)
    /* +0x1454 */ char             _pad_1454[12];
    /* +0x1460 */ void *           array_c_data;
    /* +0x1468 */ uint32_t         code7_op;             // code 7: operation; only 0 does anything
    /* +0x146C */ char             _pad_146C[4];
    /* +0x1470 */ char             code7_path[264];      // code 7: path to select in the layout tree view (capacity 256)
    /* +0x1578 */ uint32_t         code7_count;          // code 7: number of 288-byte items
    /* +0x157C */ char             _pad_157C[12];
    /* +0x1588 */ void *           code7_items;          // code 7: array of 288-byte items
    /* +0x1590 */ ReverbSlotWire   reverb;               // codes 11 / 13: reverb body (88 bytes)
    /* +0x15E8 */ char             field_15E8[136];
    /* +0x1670 */ int32_t          field_1670;           // default -1; use unknown
    /* +0x1674 */ char             _pad_1674[4];
    /* +0x1678 */ char             field_1678[136];
    /* +0x1700 */ char             field_1700[136];
    /* +0x1788 */ char             large_buffer[1032];   // large text string (capacity 1024) (unverified)
};
```
<!-- /generated: struct:GameEditorCommand -->

The UI-layout editor session targeted by code 7 is a 1,632-byte object (named fields only; most are pointers to child
frames of the editor panel):

<!-- generated: struct:CUIEditorLayer -->
```c
struct CUIEditorLayer {                 // 1632 bytes (0x660)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ char             clayer_base[548];
    /* +0x22C */ uint32_t         state_flags;   // bit 0 = session initialised on first command, bit 1 = editor panel activated; further bits gate the info tooltip
    /* +0x230 */ uint32_t         frame_sel_count;
    /* +0x234 */ char             _pad_234[12];
    /* +0x240 */ void *           frame_sel_array;
    /* +0x248 */ char             _pad_248[24];
    /* +0x260 */ int32_t          grid_spacing;
    /* +0x264 */ char             _pad_264[12];
    /* +0x270 */ uint32_t         marquee_count;
    /* +0x274 */ char             _pad_274[12];
    /* +0x280 */ void *           marquee_array;
    /* +0x288 */ char             _pad_288[80];
    /* +0x2D8 */ void *           hover_frame;   // frame that the info tooltip describes (unverified)
    /* +0x2E0 */ int32_t          hover_sel_idx;
    /* +0x2E4 */ char             _pad_2E4[12];
    /* +0x2F0 */ void *           info_tooltip;  // info tooltip object
    /* +0x2F8 */ char             _pad_2F8[32];
    /* +0x318 */ uint32_t         undo_count;
    /* +0x31C */ char             _pad_31C[12];
    /* +0x328 */ void *           undo_array;
    /* +0x330 */ int32_t          undo_index;
    /* +0x334 */ char             _pad_334[84];
    /* +0x388 */ void *           editor_panel;
    /* +0x390 */ void *           top_panel;
    /* +0x398 */ void *           title_label;
    /* +0x3A0 */ void *           collapse_top_button;
    /* +0x3A8 */ void *           explore_file_button;
    /* +0x3B0 */ void *           left_panel;
    /* +0x3B8 */ void *           toggle_grid_button;
    /* +0x3C0 */ void *           toggle_snap_to_grid_button;
    /* +0x3C8 */ void *           align_top_button;
    /* +0x3D0 */ void *           align_left_button;
    /* +0x3D8 */ void *           align_bottom_button;
    /* +0x3E0 */ void *           align_right_button;
    /* +0x3E8 */ void *           align_height_button;
    /* +0x3F0 */ void *           align_width_button;
    /* +0x3F8 */ void *           frame_add_button;
    /* +0x400 */ void *           frame_remove_button;
    /* +0x408 */ void *           frame_reset_button;
    /* +0x410 */ void *           frame_edit_button;
    /* +0x418 */ void *           save_selected_button;
    /* +0x420 */ char             _pad_420[88];
    /* +0x478 */ void *           right_panel;
    /* +0x480 */ void *           view_frame_button;
    /* +0x488 */ void *           edit_layout_button;
    /* +0x490 */ void *           frame_tree_view;
    /* +0x498 */ void *           desc_tree_view;
    /* +0x4A0 */ char             _pad_4A0[8];
    /* +0x4A8 */ void *           find_edit;
    /* +0x4B0 */ void *           find_label;
    /* +0x4B8 */ void *           frame_panel;
    /* +0x4C0 */ void *           name_label;
    /* +0x4C8 */ void *           name_edit;
    /* +0x4D0 */ void *           type_label;
    /* +0x4D8 */ void *           type_pulldown;
    /* +0x4E0 */ void *           template_label;
    /* +0x4E8 */ void *           template_edit;
    /* +0x4F0 */ void *           template_pick_button;
    /* +0x4F8 */ char             _pad_4F8[8];
    /* +0x500 */ void *           property_list_box;
    /* +0x508 */ char             _pad_508[8];
    /* +0x510 */ void *           apply_button;
    /* +0x518 */ void *           revert_button;
    /* +0x520 */ void *           collapse_right_button;
    /* +0x528 */ void *           lookup_panel;
    /* +0x530 */ char             _pad_530[232];
    /* +0x618 */ void *           frame_properties_panel;
    /* +0x620 */ char             _pad_620[64];
};
```
<!-- /generated: struct:CUIEditorLayer -->

The string types are the engine's small-string objects with a fixed inline capacity: the 260-character one is 272 bytes
(8-byte length header plus 264-byte inline buffer).

## Wire Format

The ~7 KB in-memory command object does **not** cross the mapping as a flat struct. The stream is a **self-contained, pointer-free, raw little-endian** sequence written at `view+8`. There is no compression, bit-packing, framing, length prefix or version tag: the reader reads `command_code`, then exactly the fields that code expects.

### Primitives

| Wire type | On-wire bytes |
|-----------|---------------|
| u32 / bool / count | 4 bytes LE (bool normalized to 0/1) |
| u8 | 1 byte |
| dword array `[n]` | `n*4` bytes LE |
| string | see below |

Strings come in two encodings:

```
Path A (length-prefixed):
   len < 0x10000:  [uint16 len LE][len raw bytes]        (empty = 0x0000, no NUL)
   len >= 0x10000: [uint16 HIWORD(len)][uint8 0x00][uint16 LOWORD(len)][bytes]

Path B (NUL-terminated):
   [len raw bytes][0x00]                                 (no length prefix)
```

The decoder picks the encoding from the destination field, not from the stream, so the stream is not self-describing. **Every string field the game decodes is Path B**: send the bytes plus one `0x00` and stay within the field capacity (260 for the four path fields, 256 for the code-7 path, 128 for the code-14 string fields, 1,024 for the code-14 large buffer). A length-prefixed string would be misparsed. Replies (codes 4, 11 and 13) carry no strings.

### Per-command wire layouts

`command_code` (u32) always leads.

| Code | Dir | Body (in stream order) | Total |
|------|-----|------------------------|-------|
| 0, 8, 10, 12 | in | *(none: body-less trigger)* | 4 B |
| 6, 9 | out | *(none: game-to-editor heartbeat/notification)* | 4 B |
| 3 | in (reply 4) | `bool` cursor_delta (cmd dword 1236), `bool` look_active (1237) | 12 B |
| 4 | reply / in | `bool` cursor_delta (1236), `bool` look_active (1237), `u32[2]` position (1238), `u32[18]` camera params (1240) | 92 B |
| 11, 13 | reply / in | reverb body: 14 reverb dwords (cmd dwords 1380..1393) + 8 `reverb_weight` dwords (1394..1401) (see Reverb dwords) | 92 B |
| 2 | in | `u32` mask (278) + scene settings block + enum block (`u32` header + 256 x `u32[3]`) | at least 3797 B (unverified) |
| 1 | in | `str` map path (2), `bool` fixedseed (70), `u32` seedvalue (71), `u32` testtype (72), `u8` speed (byte +292), `u8` difficulty (byte +293), `str` dependency descriptor path (74), `str` testmod part 1 (142), `str` testmod part 2 (210) | variable |
| 7 | in | `u32` op (1306; 0 = select by path), `str` path (1308), `u32` count (1374), N x `str` (260-char elements) | variable |
| 5 | in | input struct (1258) + `u32` count (1294) N x (`u32` + `u32[2]` + `u32[18]`) + `u32` count (1300) M x (`u32` + `u32[2]` + `u32` + `u32`) | variable |
| 14 (0xE) | codec-only | `str` (1402), `u32` (1436), `str` (1438), `str` (1472), `str` (1506) | variable |

Code-1 field semantics:
- `testtype` is the `testtype` CVar value (int, default 0; the editor always sends 0).
- The dependency descriptor path points at an XML descriptor with `Attribute`/`Id`/`Player`/`Value` elements. The editor puts the qualified map path here; the `-testconfig` command-line path (a `.SC2TestConfig`) goes here when binding lobby attributes through IPC. Without it the lobby attributes stay unset after an IPC reload.
- The two testmod strings are concatenated with `;` into the `testmod` CVar. The fourth string is not the testconfig channel.
- The map path must be an **absolute** filesystem path: a relative `Mods\x.SC2Map` fails with "Unable to open map.".
- A game not launched with `-reloadcheck` reads the code-1 command and drops it: no load, no reply, no log line, and the tool still sees the slot consumed. See Map-launch CLI.

Notes:
- Codes 10 and 12 are body-less reverb-read triggers: code 10 replies with 11 (live slots), code 12 replies with 13 (committed cache). Codes 11 and 13 carry the reverb body and are valid both as replies and as incoming commands: inbound 11 applies properties to the live reverb channel, inbound 13 commits them to the cache.
- Code 4 doubles as the reply to code 3 and as an incoming camera-set command.
- Codes 3/4 bools: `cursor_delta` makes the position relative to the cursor world offset; `look_active` is the look/track flag.
- Code 14 can be encoded and decoded but is not accepted by the game's incoming switch (like 6 and 9); it is not tool input.
- The code-7 `N x str` array is decoded but unused by the game; an empty path deselects.

### Code-4 camera dwords

Fixed-point: `wire_int32 = (int32)(float_value * 4096.0f)` (C truncation); decode `float_value = wire_int32 / 4096.0`. All 20 dwords are **signed int32**.

| Wire idx | cmd dword | Meaning | Accepted range |
|----------|-----------|---------|----------------|
| 0 | 1238 | Position X (world) | signed |
| 1 | 1239 | Position Y (world) | signed |
| 2 | 1240 | target-height offset | 6.8 - 140.0 |
| 3 | 1241 | large scalar (unknown) | 0.0003 - 99999 |
| 4 | 1242 | **camera distance (world units)** | 0.0003 - 100000 |
| 5 | 1243 | **static pitch (deg)** | 0.0003 - 100000 |
| 6 | 1244 | zoom-speed / frame factor | 0.0003 - 1000.0 |
| 7 | 1245 | **interactive pitch (deg, mouse-Y)** | 0.0 - 360.0 |
| 8 | 1246 | **yaw (deg)** | 0.0 - 360.0 |
| 9 | 1247 | roll? (deg) | 0.0 - 360.0 |
| 10 | 1248 | pan-Z offset | unclamped |
| 11 | 1249 | blend factor | 0.0 - 1.0 |
| 12-14 | 1250-1252 | large scalars (sensitivity?) | 0.0003 - 100000 |
| 15-16 | 1253-1254 | unknown | unclamped |
| 17 | 1255 | FoV multiplier | 0.01 - 32.0 |
| 18 | 1256 | zoom-level index? | 1.0 - 27.0 |
| 19 | 1257 | camera mode enum (0-3) | 0.0 - 3.0 |

Wire index N (N >= 2) carries camera parameter N-2 (18 parameters, 0-17). Orientation parameters (yaw, pitch, distance) stick and are observable after a set; position is confounded because the follow camera re-derives it and reads back unchanged.

### Reverb dwords (codes 11 / 13)

Codes 11 and 13 carry an 88-byte body: a lossy projection of the internal 112-byte reverb slot. Seven fields are dropped (`Instance`, `Environment`, `EnvDiffusion`, `DecayLFRatio`, `ModulationTime`, `ModulationDepth`, `Flags`) and one padding dword is inserted (idx 11, never written). `int` fields are raw signed ints; `float` fields are IEEE-754 (`0x3F800000` = `1.0f`). Defaults below are the FMOD "off" preset values (unverified) seeded on read; both reads (10/12) re-seed these defaults and then overlay the live slot or cache, so at the menu they always return the defaults.

| Wire idx | cmd dword | Field | Type | Default |
|----------|-----------|-------|------|---------|
| 0 | 1380 | Room | int | -10000 |
| 1 | 1381 | RoomHF | int | -10000 |
| 2 | 1382 | RoomLF | int | 0 |
| 3 | 1383 | DecayTime | float | 1.0 |
| 4 | 1384 | DecayHFRatio | float | 1.0 |
| 5 | 1385 | Reflections | int | -2602 |
| 6 | 1386 | ReflectionsDelay | float | 0.007 |
| 7 | 1387 | Reverb | int | 200 |
| 8 | 1388 | ReverbDelay | float | 0.011 |
| 9 | 1389 | HFReference | float | 5000.0 |
| 10 | 1390 | LFReference | float | 250.0 |
| 11 | 1391 | *(padding)* | - | never written |
| 12 | 1392 | Diffusion | float | 0.0 |
| 13 | 1393 | Density | float | 0.0 |
| 14-21 | 1394-1401 | reverb_weight[0..7] | float | 1.0 each |

The internal and cache form is the full FMOD Ex reverb struct; the wire form above is the lossy projection of it.
Do not conflate them:

`ReverbSlot` (the FMOD struct plus eight weights) is both the internal form and the committed cache. The ranges in
`FMOD_REVERB_PROPERTIES` are the ones enforced when applying.

<!-- generated: struct:FMOD_REVERB_PROPERTIES -->
```c
struct FMOD_REVERB_PROPERTIES {         // 80 bytes (0x50)
    /* +0x00 */ int32_t          Instance;          // [0,3] slot index
    /* +0x04 */ int32_t          Environment;       // [-1,25]; -1 = custom preset
    /* +0x08 */ float            EnvDiffusion;      // [0,1]
    /* +0x0C */ int32_t          Room;              // [-10000,0]; default -10000
    /* +0x10 */ int32_t          RoomHF;            // [-10000,0]
    /* +0x14 */ int32_t          RoomLF;            // [-10000,0]
    /* +0x18 */ float            DecayTime;         // [0.1,20]
    /* +0x1C */ float            DecayHFRatio;      // [0.1,2]
    /* +0x20 */ float            DecayLFRatio;      // [0.1,2]
    /* +0x24 */ int32_t          Reflections;       // [-10000,1000]; default -2602
    /* +0x28 */ float            ReflectionsDelay;  // [0,0.3]
    /* +0x2C */ int32_t          Reverb;            // [-10000,2000]; default 200
    /* +0x30 */ float            ReverbDelay;       // [0,0.1]; default 0.011
    /* +0x34 */ float            ModulationTime;    // [0.04,4]
    /* +0x38 */ float            ModulationDepth;   // [0,1]
    /* +0x3C */ float            HFReference;       // [1000,20000]; default 5000
    /* +0x40 */ float            LFReference;       // [20,1000]; default 250
    /* +0x44 */ float            Diffusion;         // [0,100]
    /* +0x48 */ float            Density;           // [0,100]
    /* +0x4C */ uint32_t         Flags;             // default 0x33F
};
```
<!-- /generated: struct:FMOD_REVERB_PROPERTIES -->

<!-- generated: struct:ReverbSlot -->
```c
struct ReverbSlot {                     // 112 bytes (0x70)
    /* +0x00 */ FMOD_REVERB_PROPERTIES props;
    /* +0x50 */ float            reverb_weight[8];  // eight weights, each clamped to [0,1], default 1.0
};
```
<!-- /generated: struct:ReverbSlot -->

The game keeps 4 live reverb slots (128-byte stride; in each slot the audio channel reference is at `+0x28`, the DSP
array at `+0x30` and the `ReverbSlot` properties at `+0x38`) and one committed cache copy of `ReverbSlot`. Codes 10 and 12
are triggers; the 88-byte body of codes 11 and 13 is the payload.

Applying or committing reverb is accepted but has no observable effect without an active reverb zone.

### Code-5 nested layout

Case-5 body order: **A** input struct, **B** 84-byte array, **C** 20-byte array. The input struct nests three levels. `str` is a Path B string.

```
A  input struct:
   u32 id ; str ; u32 count1
   |- x count1 item (128 B): u32 ; str ; u32 ; u32 count_sub
   |   '- x count_sub sub (136 B): u8 ; u8 ; u32 ; str ; u32 ; u32 ; u32 count_ss
   |       '- x count_ss ss (88 B): u8 ; str ; str
   u32 count2
   '- x count2 item (104 B): u8 ; u32 ; str ; u32
B  u32 count ; x count item (84 B): u32 slot_id ; u32[2] ; u32[18]
C  u32 count ; x count item (20 B): u32 slot_id ; u32[2] ; u32 ; u32
```

The two arrays are tables of fixed-size records (array B, element count at cmd dword 1294; array C, at cmd dword 1300):

<!-- generated: struct:PlacedObjCmd -->
```c
struct PlacedObjCmd {                   // 84 bytes (0x54)
    /* +0x00 */ uint32_t         slot_id;   // slot lookup for the placed doodad
    /* +0x04 */ uint8_t          data[80];  // u32[2] + u32[18]: placement data
};
```
<!-- /generated: struct:PlacedObjCmd -->

<!-- generated: struct:PointEntityCmd -->
```c
struct PointEntityCmd {                 // 20 bytes (0x14)
    /* +0x00 */ uint32_t         slot_id;  // slot lookup for the point entity (unverified)
    /* +0x04 */ int32_t          pos_x;    // position pair
    /* +0x08 */ int32_t          pos_y;
    /* +0x0C */ int32_t          field_c;
    /* +0x10 */ int32_t          field_10;
};
```
<!-- /generated: struct:PointEntityCmd -->

Code 5 places scene objects (array B: placed doodads; array C: point entities) and then posts a `CinematicReload <scene>` command using the scene name from the input struct. An empty name is a benign no-op; a fabricated or invalid scene name breaks the scene render (the game loop stays alive but the display stays blank until the game restarts). Only send code 5 with a scene name valid for the loaded map.

## Command Table

The game accepts 12 incoming codes: `0, 1, 2, 3, 4, 5, 7, 8, 10, 11, 12, 13`. Codes 6 and 9 are absent from the incoming switch.

| Code | Command | Effect |
|------|---------|--------|
| 0 | Graphics reset | If the window is unfocused, resets the graphics device |
| 1 | Map load | Loads or reloads the map named in the stream, resolves the test-mod dependencies, and shows and focuses the game window. **Requires `-reloadcheck`.** |
| 2 | Push scene settings | For every game instance whose type matches the mask (bit 0 → type 1, bit 1 → type 2, bit 2 → type 5) copies the 744-byte scene-settings block into it. The 256 scene entries are part of the wire stream but are not read by the client |
| 3 | Camera read | Reads the 18 camera parameters (x 4096 fixed-point) and replies with code 4 |
| 4 | Camera set | Sets camera position and orientation from the 18 parameters |
| 5 | Scene-object placement | Places doodads and point entities, then reloads the cinematic scene |
| 7 | UI-frame editor | Selects the target UI frame and descriptor by path in the UI-layout editor panel (op 0 only; any other op is a no-op). Path grammar is the SC2Layout descriptor path: `FileDesc/Child/SubChild`, `..` parent traversal, `+N`/`-N` sibling offsets, predicate selectors, cross-file `FileDescName/Child` |
| 8 | Window minimize | Minimizes the game window, handing focus to the editor |
| 10 | Reverb read (live) | Reads the live reverb slots; replies with code 11 |
| 11 | Reverb apply (live) | Applies reverb properties to the live reverb channel |
| 12 | Reverb read (cached) | Reads the committed reverb cache; replies with code 13 |
| 13 | Reverb commit (cache) | Commits reverb properties to the cache |

### Outbound codes (game to editor)

The game also writes commands into the Game mapping for the editor:

| Code | When | Meaning |
|------|------|---------|
| 0 | Every render frame, only while the game does not own the slot | Present / keepalive heartbeat |
| 6 | On demand, once the session is loaded and the editor's single-instance event exists | Game ready / map loaded |
| 7 | At session init | Announces session path strings (outbound twin of the inbound select-by-path) |
| 9 | When the user invokes the editor | Yield focus: the game minimizes itself |

Codes 6 and 9 exist only outbound; code 7 is bidirectional. A tool-driven map load does not produce code 6 (the game requires the editor's single-instance event to be present), so confirm a load by its side effect (loading screen or error dialog).

## Request timing within a frame

Observed on S2C 5.0.15.96921. The editor command dispatcher reads at most one command per frame update,
subject to its first-frame guard. It runs after the net tick, subsystem ticks, input dispatch, rendering and
configuration-variable flush, and before launcher response processing (including run commands).

This establishes dispatch order, not a command-delivery deadline, buffered-queue capacity, response snapshot time,
or the frame in which a command's effects finish. In particular, at-most-one command per frame does not guarantee
that a burst is buffered or delivered in that many frames. Effects depend on the individual command handler.

See [Frame and clocks](frame-and-clocks.md#5-when-requests-take-effect) for the complete servicing projection.

## Map-launch CLI

The editor starts a test document in one of two ways, depending on whether a game process is already running (probed with a named event derived from the game executable path): if it is running, the editor sends **code 1** over IPC; otherwise it **spawns the game** with a command line:

```
-run "<Maps\|Mods\|abs path>"  [-displaymode 0|1|2]  [-trigdebug]  [-breakOnError]
  [-breakOnStart]  [-preload 0|1]  -NoUserCheats -reloadcheck  [-fixedseed]  [-seedvalue N]
  [-difficulty N]  [-speed N]  [-source "..."]  [-testmod "..."]  [-testconfig "..."]
  [-meleeMod <locale>]
```

Each switch is a registered CVar of the same name (`run`, `displaymode`, `difficulty`, `speed`, `seedvalue`, `fixedseed`, `reloadcheck`, `breakOnError`, `breakOnStart`, `trigdebug`, `testmod`, `testconfig`, `meleeMod`), so the two processes share a CVar namespace. `-preload` and `-NoUserCheats` are not among the confirmed CVar registrations.

- **`-run <path>`**: the `run` CVar carries the map/replay/save path. When it changes, the game picks the launch mode from the extension (`.SC2Map` = 1, `.SC2Replay` = 2, `.SC2Save` = 3) and starts the session; the path also feeds the seed, speed and race settings from the sibling CVars. IPC code 1 reaches the same session start.
- **`-reloadcheck`**: arms the game-side code-1 handler. It is unconditional in the editor's own spawn command line, which is why editor-driven IPC reloads work. A game launched any other way (bare `SC2_x64.exe -run ...`, a launcher stand-in, the Battle.net App) **silently ignores code 1** unless you add `-reloadcheck` yourself; the tool reports the slot as consumed either way. With `-reloadcheck` added, code 1 performs an in-place map swap in the same process.
- **`--testconfig <path>`** (the tool flag; the game switch is `-testconfig`): a `.SC2TestConfig` file that binds lobby attributes (Debug Mode, Sandbox, Game Variant, Team Side, per-player attribute 50). Over IPC the path travels in the code-1 dependency descriptor field; without it the attributes are unset after an IPC reload.

For the tool, `map-load` accepts friendly flags (`--fixedseed`, `--seed`, `--speed`, `--difficulty`) that map onto the code-1 fields `fixedseed`, `seedvalue`, `speed` and `difficulty`; `--path` alone is a valid minimal load. See [`scripts/sc2_editor_ipc.py`](scripts/sc2_editor_ipc.py).

### CVar object and session state

Each switch above is a CVar registered at startup. A CVar is a hash-registered object with a 0x48-byte base header; the
typed value fields follow it (in derived string objects: `+0x48` change callback, `+0x50` parse text, `+0x58` value to text,
`+0x60` default value, `+0x70` current value):

<!-- generated: struct:SSOString16 -->
```c
struct SSOString16 {                    // 16 bytes (0x10)
    /* +0x00 */ uint32_t         size_x4;
    /* +0x04 */ uint32_t         cap_flags;
    /* +0x08 */ uint64_t         inline_or_heap;
};
```
<!-- /generated: struct:SSOString16 -->

<!-- generated: struct:CVariable -->
```c
struct CVariable {                      // 72 bytes (0x48)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ SSOString16      name;              // CVar name; short string of capacity 8, longer names go to the heap
    /* +0x18 */ uint32_t         name_hash;         // registry bucket key
    /* +0x1C */ uint32_t         _pad_1C;
    /* +0x20 */ void *           hash_next;         // next link of the registry hash bucket; bit 0 marks the end of the chain
    /* +0x28 */ uint16_t         flags;             // flag word passed to the constructor, not a value type; 0x10 is set once registered
    /* +0x2A */ uint16_t         observerTypeId;
    /* +0x2C */ uint32_t         _pad_2C;
    /* +0x30 */ void *           pChangeCallback;
    /* +0x38 */ uint32_t         regFlags;          // variable sources whose level is above this value are skipped (seen values 1 and 2)
    /* +0x3C */ uint32_t         _pad_3C;
    /* +0x40 */ void *           observerListHead;  // head of the change-observer list (unverified)
};
```
<!-- /generated: struct:CVariable -->

When the `run` CVar changes, the game matches the path extension (`.SC2Map` = launch mode 1, `.SC2Replay` = 2,
`.SC2Save` = 3) and writes the launch settings into its session state object, reading the sibling CVars `fixedseed`,
`seedvalue`, `speed` and `race`; the session start then loads the map (the same start IPC code 1 reaches):

| Session state offset | Field | Source |
|---------------------|-------|--------|
| `+98176` | launch mode (1 map / 2 replay / 3 save) | matched extension |
| `+98184` / `+98760` / `+99056` | path (map / replay / save) | `run` CVar value |
| `+135256` | flags dword (b0 set, b2 headless, b3 user race set, b4 fixedseed, b8 replay, b0x11 ...) | assorted |
| `+135264` | seed value | `seedvalue` CVar (if `fixedseed`) |
| `+135268` | game speed (default 2); difficulty is the byte at `+135634` | `speed` / `difficulty` CVars |
| `+135304` | test-config path (`SSOString260`) | `testconfig` CVar (see the test-config channel note) |
| `+135576` | path metadata of that string: byte length, then three cached separator positions (-1 when unset) | derived |
| `+135632` | AI race (P / T / Z -> 2 / 0 / 1; Terran 0, Zerg 1, Protoss 2) | `aiRace` CVar |
| `+135635` | user race (same mapping; not a game speed) | `userRace` CVar |
