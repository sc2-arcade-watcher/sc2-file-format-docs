# Launcher IPC — Battle.net App Shared Memory Protocol

## Overview

SC2 communicates with the Battle.net App (launcher) through a named 64 KB shared memory region. On startup the game maps this region, reads launch parameters from the payload, and performs a handshake with the launcher using an 8-state atomic state machine. A separate, smaller shared memory channel handles live editor↔game communication.

Reference implementation: `scripts/sc2_launcher_ipc.py`.

---

## Shared Memory Layout

The named region is `"StarCraft II IPC Mem"` (64 KB, `CreateFileMappingA` / `MapViewOfFile FILE_MAP_WRITE`).

Three named shared memory objects are registered at startup:

| PathRoot Field | Name String |
|----------------|-------------|
| `ipc_mem_name` | `"StarCraft II IPC Mem"` |
| `editor_shared_mem` | `"StarCraft II Editor Shared Memory"` |
| `game_shared_mem` | `"StarCraft II Game Shared Memory"` |

### Header (48 bytes)

```c
// LauncherIPC_SharedMemHeader — 48 bytes, covers shm+0x00 to shm+0x2F
struct LauncherIPC_SharedMemHeader {
    /* +0x00 */ unsigned int version_counter;    // InterlockedIncrement on connect
    /* +0x04 */ unsigned int instance_counter;   // InterlockedIncrement, tracks client instances
    /* +0x08 */ unsigned int ref_count_b;        // InterlockedDecrement on release
    /* +0x0C */ unsigned int owner_pid;          // GetCurrentProcessId via CAS
    /* +0x10 */ unsigned int ref_count_c;        // conditional increment (multi-instance)
    /* +0x14 */ unsigned int notification_flag;  // atomic exchange, polled by CheckNotification
    /* +0x18 */ char         _pad_18[8];
    /* +0x20 */ unsigned int state;              // LauncherIPC_State enum — IPC handshake
    /* +0x24 */ unsigned int ack_flag;           // set to 1 by game, cleared by launcher
    /* +0x28 */ unsigned int launcher_pid;       // PID of launched process (written by SpawnAndWait)
    /* +0x2C */ unsigned int data_version_field; // protocol/data version field
};
```

### Full 64 KB Region Map

```
+0x0000  LauncherIPC_SharedMemHeader (48 bytes)
+0x0030  uint8 payload[0x417C]          launch parameters (16,764 bytes)
+0x8000  uint32 exchange_state          bidirectional UID exchange lock (CAS arbitration)
+0x8004  uint8  exchange_data[64]       4 × OWORD bidirectional UID data
+0x8044  uint32 instance_guard          single-instance ownership guard (Atomic_exchange32)
```

---

## IPC State Machine

The state field at `shm+0x20` (header `state`) drives the handshake protocol:

```cpp
enum LauncherIPC_State : unsigned __int32 {
    LIPC_IDLE               = 0,  // shared memory is free
    LIPC_GAME_CLAIMED       = 1,  // game acquired lock via CAS(0→1)
    LIPC_DATA_SUBMITTED     = 2,  // game wrote data, spawned launcher process
    LIPC_LAUNCHER_ACK       = 3,  // launcher acknowledged and processed data
    LIPC_LAUNCHER_ACTIVE    = 4,  // launcher is active (seen on initial connect)
    LIPC_GAME_PROCESSING    = 5,  // game is processing launcher's response
    LIPC_LAUNCHER_RESPONDED = 6,  // launcher wrote response data back
    LIPC_GAME_READ_DONE     = 7,  // game read the response
};
```

### State Transitions

```
Game startup (LauncherIPC__Connect):
    CAS shm+0x20: 0 → 1    (claim)
    Read launch params from shm+0x30

Runtime dispatch (LauncherIPC__Dispatch → SpawnAndWait):
    CAS shm+0x20: 0 → 1    (claim)
    Write window rect, config, flags
    Set shm+0x20 = 2        (data submitted)
    CreateProcessW(browser)
    Poll until shm+0x20 == 3 (launcher ACK)
    Reset shm+0x20 = 0

Wait for response (LauncherIPC__WaitForResponse):
    Check shm+0x20 == 1     (data ready from launcher)
    OpenProcess(shm+0x28)   (launcher PID)
    Set shm+0x24 = 1, shm+0x20 = 5  (processing)
    Poll until shm+0x24 == 0
    Reset shm+0x20 = 0

Read response (LauncherIPC__ReadResponse):
    CAS shm+0x20: 6 → 1    (claim response)
    memmove(out, shm+0x30, 0x417C)
    Set shm+0x24 = 1, shm+0x20 = 7  (read done)
```

---

## LaunchMode Enum

```cpp
enum LaunchMode : unsigned __int32 {
    LAUNCH_NORMAL       = 0,  // no specific mode — CVar-driven run
    LAUNCH_SINGLEPLAYER = 1,  // singleplayer game
    LAUNCH_JOIN         = 2,  // join multiplayer game (with join_subtype at payload+0xFD4)
    LAUNCH_HOST         = 3,  // host multiplayer game
    LAUNCH_REPLAY       = 4,  // replay viewer
};
```

---

## Payload Fields

The payload begins at `shm+0x30` and is 16,764 bytes (`0x417C`). It is zero-initialized with defaults by `LauncherIPC__InitPayload` and transferred via `memmove`.

```c
struct LauncherIPC_Payload {           // 0x417C bytes (16,764)
    /* +0x0000 */ uint32  command_type;          // default: 6
    /* +0x0004 */ int32   window_rect[5];        // window position/size (written by Dispatch)
    /* +0x0018 */ uint32  launch_mode;           // LaunchMode enum: 0=normal, 1=SP, 2=join, 3=host, 4=replay
    /* +0x001C */ int32   capability_sentinel;   // protocol compatibility sentinel (always -1)
    /* +0x0020 */ uint32  window_handle;         // parent window handle
    /* +0x0024 */ int32   field_24;              // default: -1 (sentinel)
    /* +0x0028 */ uint32  flags;                 // dispatch flags bitmask
    /* +0x002C */ char    map_path[260];          // null-terminated map/replay path
    /* +0x0130 */ uint32  mod_path_count;        // number of mod/dependency path entries (0–20)
    /* +0x0134 */ char    mod_path[10][260];     // mod path entries 0–9 (stride 260)
    /* +0x0B5C */ int32   locale_id;             // packed locale integer
    /* +0x0F64 */ char    string_F64[32];        // null-terminated string field
    /* +0x0F84 */ char    string_F84[80];
    /* +0x0FD4 */ uint32  join_subtype;          // JOIN sub-mode: 1→std, 2→custom, 3→lobby, 4→AI, 5→arcade
    /* +0x0FD8 */ char    string_FD8[260];
    /* +0x10DC */ char    string_10DC[256];
    /* +0x11DC */ char    string_11DC[256];
    /* +0x12DC */ char    string_12DC[2048];
    /* +0x1ADC */ char    string_1ADC[764];
    /* +0x1DD8 */ uint8   gap_1DD8[0x118];      // 280 bytes — uncharacterized
    /* +0x1EF0 */ char    mod_path_ext[10][260]; // mod entries 10–19 (entries 0–9 at +0x0134)
    /* +0x2918 */ uint8   gap_2918[0xC30];       // 3,120 bytes — uncharacterized
    /* +0x3548 */ char    string_3548[528];
    /* +0x3758 */ uint8   tail_data[0xA24];      // 2,596 bytes, cleared at init
};
```

### IDB Types

| Type | Kind | Size | Description |
|------|------|------|-------------|
| `LauncherIPC_SharedMemHeader` | struct | 48 B | Shared memory header (version, PID, state, ack, launcher PID) |
| `LauncherIPC_Payload` | struct | 308 B | Payload header fields (command_type, launch_mode, parent_window, flags, map_path, mod_path_count) |
| `LauncherIPC_State` | enum | 4 B | 8-value state machine: IDLE(0)..GAME_READ_DONE(7) |
| `LaunchMode` | enum | 4 B | Launch mode: NORMAL(0), SINGLEPLAYER(1), JOIN(2), HOST(3), REPLAY(4) |

### Payload Offset-Mapping Notes (Beta vs. Modern)

The 2010 Beta protocol and the modern 5.0 protocol share the same shared memory name and base layout, but differ in:

- **Header size**: Beta treats all fields as flat offsets; modern separates a 48-byte typed header from the payload
- **Payload complexity**: Beta writes only content_type + map_path; modern payload is 16,764 bytes with window rect, mod paths, config flags, and bidirectional UID exchange
- **State machine**: Beta uses a simple 2-state protocol; modern uses 8 states with CAS transitions
- **Launch mode values**: Beta and modern assign different semantics to values 3 and 4 (HOST was added, SAVEGAME removed)

---

## Game↔Editor Shared Memory

A separate shared memory subsystem for live editor↔game communication. Not part of the launcher IPC handshake.

### Overview

| Property | Value |
|----------|-------|
| Names | `"StarCraft II Game Shared Memory"` / `"StarCraft II Editor Shared Memory"` |
| Size | 8,192 bytes (`0x2000`) per mapping |
| API | `CreateFileMappingW` + `MapViewOfFile` (via `NamedSharedMem__MapCreate`) |

### Shared Memory Structures

`NamedSharedMem` object (24 bytes):

```c
struct NamedSharedMem {              // 24 bytes
    /* +0x00 */ uint32  size;                   // mapped region size (e.g. 0x2000)
    /* +0x04 */ char    _pad[4];
    /* +0x08 */ void   *mapped_view;             // MapViewOfFile base pointer
    /* +0x10 */ HANDLE  file_mapping_handle;     // CreateFileMappingW handle
};
```

Layout of the 0x2000-byte mapped region:

```c
struct GameEditorShm {
    /* +0x00 */ uint32  state;       // 3 = owned/active (written by Init, checked by CheckOwnership)
    /* +0x04 */ uint32  owner_pid;   // CAS arbitration: 0 = free, non-zero = owning PID
    /* +0x08 */ uint8   payload[0x1FF8];   // 8,184 bytes command payload
};
```

### Mode Selection

The init function takes a mode parameter:
- **Mode 1** (game): primary = `"StarCraft II Game Shared Memory"`, secondary = `"StarCraft II Editor Shared Memory"`
- **Mode 2** (editor): primary = `"StarCraft II Editor Shared Memory"`, secondary = `"StarCraft II Game Shared Memory"`

The SC2 game binary initializes with mode=2 — the Battle.net App/SC2Switcher is the "game" side of this channel.

### Architecture

The subsystem allocates 128 slots organized as 16 groups × 8 linked-list chains. Each slot is 7,072 bytes (884 QWORDs): a **16-byte list-node header** followed by a **7,056-byte `GameEditorCommand` object** at `slot_base + 16`. Pointer bits[1:0] encode slot state: `00` = free, `01` = list-tail sentinel, `10` = in-use, `11` = in-use+sentinel. An `InterlockedCompareExchange` on `shm+4` provides ownership arbitration between processes.

```c
struct SlotNode {                  // 7,072 bytes total (884 QWORDs)
    /* +0x00 */ uintptr_t prev;   // bits[1:0]: state tag (00=free, 01=sentinel, 10=in-use)
    /* +0x08 */ uintptr_t next;
    /* +0x10 */ GameEditorCommand cmd;   // 7,056 bytes
};
```

### Command Dispatch

`GameCommand__Dispatcher` reads commands from the shared memory and dispatches on `command_code`. Commands are not dispatched on frame 0.

| Code | Command | Description |
|------|---------|-------------|
| 0 | GFX Reset | Calls GFX device vtable slot 12 (reset/present) |
| 1 | Map Load | Resolves mod deps via `CDependencyManager__SetTestMod`, loads map from path in payload |
| 2 | Enumerate | Iterates a collection, filters by type flags (1, 2, 5) |
| 3 | Camera Read | Serializes 18 camera parameters (position × 4096.0 fixed-point); writes reply back as code 4 |
| 4 | Camera Set | Sets camera position/rotation with Feistel-obfuscated coordinates |
| 5 | Terrain Op | Terrain/scene modification |
| 7 | Entity Lookup | Finds entity by encrypted pointer pair |
| 8 | Window Focus | Activates game window (`SetForegroundWindow`) |
| 10 | Query A | Reads game state → serializes reply as code 11 |
| 11 | Response A | Consumes data from editor (paired with 10) |
| 12 | Query B | Reads game state → serializes reply as code 13 |
| 13 | Response B | Consumes data from editor (paired with 12) |

Codes 6 and 9 are absent from the dispatch table.

### GameEditorCommand Object (~7,056 bytes)

```c
// Note: SSOString260 in this IDB is 272 bytes (8-byte length header + 264-byte inline buffer)
struct GameEditorCommand {                         // 7,056 bytes
    /* +0x0000 */ int32    command_code;            // -1 = unset; dispatch switch value (0..13)
    /* +0x0008 */ SSOString260  primary_path;       // map/mod path (272 bytes: 0x0008..0x0117)
    /* +0x0118 */ uint32  flags_118[3];             // flag bytes at +0x118..0x123
    /* +0x0124 */ uint8   flags_124[2];             // byte flags
    /* +0x0126 */ uint8   _pad_126[2];
    /* +0x0128 */ SSOString260  secondary_path;
    /* +0x0238 */ SSOString260  third_path;
    /* +0x0348 */ SSOString260  fourth_path;
    /* +0x0458 */ uint32  field_458;                // scalar
    /* +0x0460 */ void   *sub_object;               // vtable-bearing object (ref-counted via vfn+16)
    /* +0x0468 */ uint32  field_468;
    /* +0x046C */ uint64  field_46C;
    /* +0x0474 */ uint32  field_474;
    /* +0x0478 */ uint32  field_478;
    /* +0x047C */ uint8   field_47C[4];
    /* +0x0480 */ uint8   oword_block[304];         // 19 × OWORD (camera/transform data?)
    /* +0x05B0 */ uint32  dyn_array_count_1;        // dynamic array: 12-byte elements
    /* +0x05C8 */ void   *dyn_array_data_1;
    /* +0x05C8 */ uint8   fixed_block_5C8[384];     // 3 × 128-byte blocks
    /* +0x0748 */ uint32  field_748;                // terrain type or similar
    /* +0x074C */ uint8   memmove_block[0xC00];     // 3,072 bytes raw data (heightmap?)
    /* +0x1350 */ uint8   oword_block2[96];         // 6 × OWORD
    /* +0x13A8 */ sub_obj display_state;            // viewport/display sub-object
    /* +0x1498 */ uint32  dyn_array_count_3;        // dynamic array: 84-byte elements
    /* +0x14A8 */ uint32  dyn_array_count_4;        // dynamic array: 20-byte elements
    /* +0x14B8 */ uint32  field_14B8;
    /* +0x14C0 */ SSOString256  url_or_config;      // 256-char string
    /* +0x15C8 */ uint32  dyn_array_count_5;        // dynamic array: 288-byte elements
    /* +0x1590 */ int32   camera_bounds[2];         // default: -10000, -10000
    /* +0x1598 */ uint32  field_1598;
    /* +0x159C */ float   camera_defaults[17];      // 1.0f defaults (zoom/scale/alpha)
    /* +0x15E8 */ SSOString128  field_15E8;
    /* +0x1670 */ int32   field_1670;               // default: -1
    /* +0x1678 */ SSOString128  field_1678;
    /* +0x1700 */ SSOString128  field_1700;
    /* +0x1788 */ SSOString1024 large_buffer;       // command-line args or large text
};
```
