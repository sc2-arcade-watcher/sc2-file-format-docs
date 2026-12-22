# Launcher IPC — Battle.net App Shared Memory Protocol

Observed on S2C 5.0.15.96921.

## Overview

SC2 communicates with the Battle.net App (launcher) through a named 64 KB shared memory region. On startup the game maps this region, reads launch parameters from the payload, and performs a handshake with the launcher using an 8-state atomic state machine. A separate, smaller shared memory channel handles live editor-to-game communication; it is described in [game-editor-ipc.md](game-editor-ipc.md) and is not part of the launcher handshake.

Reference implementation: [`scripts/sc2_launcher_ipc.py`](scripts/sc2_launcher_ipc.py).

---

## Shared Memory Layout

The named region is `"StarCraft II IPC Mem"` (64 KB, `CreateFileMappingA` / `MapViewOfFile FILE_MAP_WRITE`).

Three named shared memory objects are registered at startup:

| Role | Name |
|------|------|
| Launcher IPC (this document) | `"StarCraft II IPC Mem"` |
| Editor channel ([game-editor-ipc.md](game-editor-ipc.md)) | `"StarCraft II Editor Shared Memory"` |
| Editor channel ([game-editor-ipc.md](game-editor-ipc.md)) | `"StarCraft II Game Shared Memory"` |

### Header (48 bytes)

```c
// 48 bytes, covers shm+0x00 to shm+0x2F
struct LauncherIPC_SharedMemHeader {
    /* +0x00 */ unsigned int version_counter;    // incremented on connect
    /* +0x04 */ unsigned int instance_counter;   // incremented, tracks client instances
    /* +0x08 */ unsigned int ref_count_b;        // decremented on release
    /* +0x0C */ unsigned int owner_pid;          // current process ID, claimed via CAS
    /* +0x10 */ unsigned int ref_count_c;        // conditional increment (multi-instance)
    /* +0x14 */ unsigned int notification_flag;  // atomic exchange, polled by the game
    /* +0x18 */ char         _pad_18[8];
    /* +0x20 */ unsigned int state;              // LauncherIPC_State enum: IPC handshake
    /* +0x24 */ unsigned int ack_flag;           // set to 1 by game, cleared by launcher
    /* +0x28 */ unsigned int launcher_pid;       // PID of launched process
    /* +0x2C */ unsigned int data_version_field; // protocol/data version field
};
```

### Full 64 KB Region Map

```
+0x0000  header (48 bytes)
+0x0030  uint8 payload[0x417C]          launch parameters (16,764 bytes)
+0x8000  uint32 exchange_state          bidirectional exchange lock (CAS arbitration; 0 = free, 2 = data ready)
+0x8004  uint8  exchange_data[64]       64-byte bidirectional exchange blob (ASCII string, null-padded)
+0x8044  uint32 instance_guard          single-instance ownership guard (atomic exchange, only while no launcher PID is set)
```

---

## IPC State Machine

The state field at `shm+0x20` (header `state`) drives the handshake protocol:

```cpp
enum LauncherIPC_State : uint32_t {
    LIPC_IDLE               = 0,  // shared memory is free
    LIPC_GAME_CLAIMED       = 1,  // game acquired lock via CAS(0->1)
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
Game startup (connect):
    CAS shm+0x20: 0 -> 1    (claim)
    Read launch params from shm+0x30

Runtime dispatch (game -> launcher):
    CAS shm+0x20: 0 -> 1    (claim)
    Write window rect, config, flags (data_version_field = 6 before spawning)
    Set shm+0x20 = 2        (data submitted)
    CreateProcessW(browser)
    Poll until shm+0x20 == 3 (launcher ACK)
    Reset shm+0x20 = 0

Wait for response:
    Check shm+0x20 == 1     (data ready from launcher)
    OpenProcess(shm+0x28)   (launcher PID)
    Set shm+0x24 = 1, shm+0x20 = 5  (processing)
    Poll until shm+0x24 == 0
    Reset shm+0x20 = 0

Read response:
    CAS shm+0x20: 6 -> 1    (claim response)
    memmove(out, shm+0x30, 0x417C)
    Set shm+0x24 = 1, shm+0x20 = 7  (read done)
```

---

## LaunchMode Enum

```cpp
enum LaunchMode : uint32_t {
    LAUNCH_NORMAL       = 0,  // no specific mode: CVar-driven run
    LAUNCH_SINGLEPLAYER = 1,  // singleplayer game
    LAUNCH_JOIN         = 2,  // join multiplayer game (with join_subtype at payload+0xFD4)
    LAUNCH_HOST         = 3,  // host multiplayer game
    LAUNCH_REPLAY       = 4,  // replay viewer
};
```

---

## Payload Fields

The payload begins at `shm+0x30` and is 16,764 bytes (`0x417C`). It is zero-initialized with defaults and transferred with a single `memmove`.

```c
struct LauncherIPC_Payload {           // 0x417C bytes (16,764)
    /* +0x0000 */ uint32  command_type;          // default: 6
    /* +0x0004 */ int32   window_rect[5];        // window position/size, written by the game on dispatch
    /* +0x0018 */ uint32  launch_mode;           // LaunchMode enum: 0=normal, 1=SP, 2=join, 3=host, 4=replay; 3 / 4 also satisfy the connect check with the capability flag false
    /* +0x001C */ int32   capability_sentinel;   // always -1 when written by the game; -1 sets the game's capability flag
    /* +0x0020 */ uint32  window_handle;         // parent window handle
    /* +0x0024 */ int32   field_24;              // default: -1 (sentinel)
    /* +0x0028 */ uint32  flags;                 // see Dispatch flags below
    /* +0x002C */ char    map_path[260];         // null-terminated map/replay path
    /* +0x0130 */ uint32  mod_path_count;        // number of map/mod path entries in the dependency array
    /* +0x0134 */ char    mod_path[10][260];     // mod path entries 0-9 (stride 260; entries 10-19 at +0x1EF0)
    /* +0x0B5C */ int32   locale_id;             // packed locale integer
    /* +0x0B60 */ uint32  cap_present_guard;     // launcher-written count/flag: non-zero (and capability flag clear) makes the game build the capability vector; distinct from cap_count at +0x3778
    /* +0x0F64 */ char    string_F64[32];        // account-ID path component (applied only if the game-side string is empty)
    /* +0x0F84 */ char    string_F84[80];        // toon-handle path component (same rule)
    /* +0x0FD4 */ uint32  join_subtype;          // JOIN sub-mode: 1=standard, 2=custom, 3=lobby, 4=AI, 5=arcade
    /* +0x0FD8 */ char    string_FD8[260];       // network string 0: join/host address or token (valid when flags bit 1 set)
    /* +0x10DC */ char    string_10DC[256];      // network string 1
    /* +0x11DC */ char    string_11DC[256];      // network string 2
    /* +0x12DC */ char    string_12DC[2048];     // network string 3
    /* +0x1ADC */ char    string_1ADC[1024];     // network string 4 (1,024 bytes; the tail is null-padded overflow)
    /* +0x1EDC */ uint32  replay_mode;           // replay sub-type 0-8; valid when flags bit 3 set
    /* +0x1EE0 */ uint32  replay_param0;         // replay metadata field 0
    /* +0x1EE4 */ uint32  replay_param1;         // replay metadata field 1
    /* +0x1EE8 */ uint32  replay_param2;         // replay metadata field 2
    /* +0x1EEC */ uint32  replay_param3;         // replay metadata field 3
    /* +0x1EF0 */ char    mod_path_ext[10][260]; // mod entries 10-19 (entries 0-9 at +0x0134)
    /* +0x2918 */ uint8   gap_2918[0xC30];       // 3,120 bytes: not accessed by any known IPC path
    /* +0x3548 */ char    string_3548[512];      // reserved; only byte 0 is cleared at init, body unused
    /* +0x3748 */ uint8   run_req_root_key[16];  // RunRequestRootKey (see Run-Request Keys)
    /* +0x3758 */ uint8   run_req_build_key[16]; // RunRequestBuildKey
    /* +0x3768 */ uint8   run_req_cdn_key[16];   // RunRequestCdnKey
    /* +0x3778 */ uint32  cap_count;             // capability entry count (max 256)
    /* +0x377C */ uint16  cap_id[256];           // capability/product IDs (512 B, ends at +0x397C)
    /* +0x397C */ uint64  cap_hash[256];         // 8-byte content hashes, one per cap_id (2,048 B, ends at +0x417C)
};
```

### Dispatch flags (payload+0x28)

| Bit | Mask | Meaning |
|-----|------|---------|
| 1 | `0x002` | network strings present (join/host tokens) |
| 3 | `0x008` | replay metadata present (payload+0x1EDC) |
| 4/5/6 | `0x010`/`0x020`/`0x040` | launch type code (0/1/2) |
| 7 | `0x080` | outgoing dispatch: set from a caller-supplied bit when the browser-launch argument is zero |
| 8 | `0x100` | outgoing dispatch: set when the browser-launch argument is non-zero (the browser spawn passes 1) |
| 9 | `0x200` | outgoing dispatch: reflects the game's capability flag |

The outgoing producer is the game-to-launcher dispatch that spawns the Battle.net browser. The game's own capability flag is a separate matter: the connect routine sets it from the `capability_sentinel` comparison at payload+0x1C (see Capability Flag Behavior), not from this word.

`scripts/sc2_launcher_ipc.py status` decodes these bits.

### Capability Block (payload+0x3778)

The capability block is a two-tier structure the launcher fills to hand the game a set of content-capability grants (product/expansion entitlements keyed by content hash).

**Two-tier gate** at game init:

1. `cap_present_guard` (payload+0x0B60) must be non-zero, the top-level "capabilities present" flag.
2. The capability flag (see Capability Flag Behavior) must be **false**, i.e. the launcher did not already populate capabilities directly through the IPC path. Only then does the game build the vector from the payload arrays.

**Layout** (three parallel arrays):

| Field | Offset | Type | Notes |
|-------|--------|------|-------|
| `cap_count` | +0x3778 | `uint32` | Entry count; also the loop bound |
| `cap_id[256]` | +0x377C | `uint16[]` | Capability/product IDs (word stride) |
| `cap_hash[256]` | +0x397C | `uint64[]` | 8-byte content hashes (qword stride), one per ID |

**Entry assembly**: the game combines the two parallel arrays into 16-byte records:

```c
struct CapabilityEntry {        // 16 bytes
    /* +0x00 */ uint64  content_hash;   // from cap_hash[i]
    /* +0x08 */ uint16  cap_id;         // from cap_id[i]
    /* +0x0A */ uint8   zero;           // written 0
    /* +0x0B */ uint8   pad[5];         // uninitialized
};
```

**Structural limit: 256 entries.** `cap_id[256]` (512 B) ends exactly where `cap_hash[256]` (2048 B) begins, and `cap_hash` ends at +0x417C, the payload end. There is no separate runtime clamp in the assembly loop; the 256-entry ceiling is purely a consequence of the array sizing. (The mod-path list is a different structure with its own limit of 32 entries when the game writes it.)

### Run-Request Keys

Three 16-byte NGDP keys occupy payload+0x3748..+0x3777 and carry different data depending on direction:

**Incoming (launcher to game)**: read after the handshake and kept as three process-wide values. They are only used to write a diagnostic version.xml, as sibling attributes, when the root key is non-zero.

| Payload field | version.xml attribute |
|---------------|-----------------------|
| `run_req_root_key` (+0x3748) | `RunRequestRootKey` |
| `run_req_build_key` (+0x3758) | `RunRequestBuildKey` |
| `run_req_cdn_key` (+0x3768) | `RunRequestCdnKey` |

**Outgoing (game to launcher)**: when the game spawns the Battle.net browser it writes the same payload offsets with live values instead:

| Payload field | Source |
|---------------|--------|
| +0x3748 | 16-byte session GUID stored from the original IPC handshake |
| +0x3758 | live build config key (not the CASC root key) |
| +0x3768 | live NGDP data/build key |

The live keys are 16-byte values read from the active NGDP session (requires session mode 3 or 4); they are all-zero when no NGDP session is active.

### Spawn Result Record

Helper that spawns the Battle.net browser process fills a 16-byte caller-side record with the outcome:

```c
struct LaunchCtx {              // 16 bytes
    /* +0x00 */ uint32  error_code;       // Win32 GetLastError() on failure, 0 on success
    /* +0x04 */ char    _pad[4];
    /* +0x08 */ HANDLE  process_handle;   // process handle returned by CreateProcessW
};
```

### Payload Offset-Mapping Notes (Beta vs. Modern)

The 2010 Beta protocol and the modern 5.0 protocol share the same shared memory name and base layout, but differ in:

- **Header size**: Beta treats all fields as flat offsets; modern separates a 48-byte typed header from the payload
- **Payload complexity**: Beta writes only content_type + map_path; modern payload is 16,764 bytes with window rect, mod paths, config flags, and bidirectional exchange
- **State machine**: Beta uses a simple 2-state protocol (launcher sets 4, polls ack); modern uses 8 states with CAS transitions
- **Launch mode values**: Beta and modern assign different semantics to values 3 and 4 (HOST was added, SAVEGAME removed)
- **Exchange area**: not present in Beta; modern builds use shm+0x8000 for a 64-byte bidirectional exchange blob

---

## Command-Line and CVar Interaction

Three settings interact with the launcher IPC.

- **`listen` CVar** (string, group 10): a server-mode flag. When its value is non-empty (for example set with `-listen <port>`), SC2 runs as a dedicated server: the single-instance check is bypassed (a second instance without `listen` aborts), the launcher connect is forced to report success so a missing launcher does not crash it, and the client does not register as a launcher client. Many frame, network and state code paths branch on it.
- **`uid` CVar** (string, group 78): the 64-byte exchange area at shm+0x8000 carries it between launcher and game in either direction. The game copies its `uid` value (max 64 chars) into the exchange buffer; if the launcher already wrote (state == 2), the game reads the blob instead and sets the CVar.
- **`dataVersion` command-line argument**: a content hash identifying the build. When non-empty it is looked up and passed to startup as the build version identifier; in listen mode without an active launcher, the capability flag depends on whether it is empty.

In listen mode without an active launcher, the capability flag is set only if `dataVersion` is empty. The connect call returns true if the capability flag is set, if the launch mode is HOST or REPLAY (3 or 4), or in listen mode.

### Capability Flag Behavior

When `payload.capability_sentinel` (`shm+0x4C`) equals `-1`, the game sets its capability flag. This enables strict NGDP build-number matching and is also set when a debugger is attached. The game always writes `-1` into this field when it dispatches, so the flag is true whenever the launcher filled the IPC payload. Set it to `-1` for full protocol compatibility.

---

## Launcher-Side Protocol

Two third-party launcher implementations target **SC2 Beta Base14133-14356 (2010)** and document the launcher side of the handshake. Their raw offsets map directly to the modern layout: since the header is 48 bytes (0x30), raw `fileMap[N]` with `N < 0x30` is a header field at offset N, and `N >= 0x30` is payload field N - 0x30.

| Raw Offset | Struct | Field | Beta launcher value | Semantics |
|------------|--------|-------|---------------------|-----------|
| `0x00-0x08` | header | `version_counter`, `instance_counter`, `ref_count_b` | (not set) | Atomic counters managed by game |
| `0x0C` | header | `owner_pid` | (not set) | Game writes its PID via CAS |
| `0x20` | header | `state` | `= 4` | `LIPC_LAUNCHER_ACTIVE`: launcher claims the region |
| `0x24` | header | `ack_flag` | polled for `== 1` | Game sets to 1 when launched |
| `0x28` | header | `launcher_pid` | own PID | Launcher's PID for `OpenProcess(SYNCHRONIZE)` |
| `0x2C` | header | `data_version_field` | `= 1` | Protocol/data version sentinel |
| `0x48` | payload+0x18 | `launch_mode` | `1`=game, `2`=launch, `3`=replay, `4`=savegame | Beta values; modern values below |
| `0x4C` | payload+0x1C | `capability_sentinel` | `= 0xFFFFFFFF` | -1 = no parent window in Beta; modern meaning above |
| `0x54` | payload+0x24 | `field_24` | `= 0xFFFFFFFF` | -1 sentinel (same as modern default) |
| `0x5C` | payload+0x2C | `map_path` | map name | Map/replay file path string |

**Beta to modern value divergence** for `launch_mode`:

| Value | Beta (2010) | Modern (5.0) |
|-------|-------------|--------------|
| 0 | (unused) | `LAUNCH_NORMAL` |
| 1 | "Play a game" | `LAUNCH_SINGLEPLAYER` |
| 2 | "Launch a game" | `LAUNCH_JOIN` |
| 3 | "Watch a replay" | `LAUNCH_HOST` |
| 4 | "Load a saved game" | `LAUNCH_REPLAY` |

### Implementation Protocol (Launcher Side)

Step-by-step for implementing a SC2-compatible launcher. Write all header fields **before** setting `state = LIPC_LAUNCHER_ACTIVE`: the game reads on startup and the `state` field is the trigger.

```
1. CreateFileMappingA("StarCraft II IPC Mem", PAGE_READWRITE | SEC_COMMIT, 0, 0x10000)
   -> If ERROR_ALREADY_EXISTS (183), SC2 is already running: open existing mapping
2. MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0x10000) -> shm base pointer

3. Write header + payload fields (any order, before step 5):
   shm+0x28  = GetCurrentProcessId()    // header.launcher_pid
   shm+0x2C  = 1                        // header.data_version_field (protocol v1)
   shm+0x48  = 0                        // payload.launch_mode = LAUNCH_NORMAL
   shm+0x4C  = 0xFFFFFFFF (-1)          // payload.capability_sentinel -> capability flag
   shm+0x54  = 0xFFFFFFFF (-1)          // payload.field_24 default sentinel
   (optional) shm+0x5C..0x15F = map_path (null-terminated, 260 bytes max)
   (optional) shm+0x160 = mod_path_count (0-20)
   (optional) shm+0x164.. = mod_path entries (260 bytes each, up to 10 at +0x134)

4. (Optional) Write the exchange blob:
   shm+0x8004..0x8043 = 64-byte blob (ASCII string, null-padded)
   shm+0x8000 = 2 (LIPC_DATA_SUBMITTED) // signal game to read it

5. shm+0x20 = 4 (LIPC_LAUNCHER_ACTIVE) // LAST write: triggers the game's connect path

6. Start SC2

7. Poll shm+0x24 (ack_flag) until == 1 (100 ms intervals)
   -> game has set ack_flag=1 and state=LIPC_GAME_PROCESSING (5)

8. shm+0x24 = 0                        // clear ack: releases game (it polls until 0)

9. CloseHandle(hMap) and exit
   -> or hold open to deliver notifications
```

Launched without a launcher handshake, the game exits with code 47 and no diagnostics (observed on a Global `.a` build). The pagefile-backed section dies when the last handle closes, so a launcher stand-in has to keep the mapping open until the game has attached its own handle; after that, releasing early does not tear the mapping down. `scripts/sc2_launcher_ipc.py` implements this handshake (see its `--help`), with the caller controlling the map, mods, launch mode and exchange blob.

### Notification Polling (optional, while holding the mapping open)

The game polls the notification flag on each tick. To send a notification:
```
shm+0x14 (notification_flag) = 1  (non-zero triggers the notification)
```
The game atomically swaps it to 0 on read. Owner verification: `shm+0x0C (owner_pid)` must equal the game's PID.

---

## Agent REST Channel (locale query / push)

A **second** launcher channel, separate from the shared memory: JSON over HTTP/1.1 to the Battle.net Agent on `127.0.0.1`. It carries the locale query the game waits on during startup. The shared memory only gates it: the game creates the session only when the capability flag is set (the handshake wrote the capability sentinel, or a debugger is attached). The session runs its own worker thread and, if the first connect attempt fails, starts the Agent executable itself and retries for up to 30 s with backoff.

**Transport.** Requests are `"<VERB> <path> HTTP/1.1"` with `Content-Type: application/com.blizzard.agent.v1+json` and a `Content-Length` when a body is present; any 2xx is accepted. The port is an int read from `Agent.dat` next to the Agent executable (default **1119**). The Agent executable is searched in `<exe dir>DEBUG/`, the uid-suffix-stripped variant of the exe dir, `<DataPath>Battle.net/Agent/` and `Apps/Battle.net/Agent/`. All timeouts are 60 s (the locale caller itself waits 5 s).

| Request | Body (`NBlizzardAgent` type) | Reply |
|---|---|---|
| `GET /agent` | none | type 7 `SCheckStatusResponse` {state, version, pid, error?} |
| `GET /game/<uid>` | type 53 `SLocalesReadRequest` {} | type 54 `SLocalesReadResponse` |
| `POST /game/<uid>` | type 64 `SLocalesWriteSelectedLocaleRequest` {selected_locale, selected_asset_locale} | type 67 {error?} |

Bodies and replies are encoded with the BSN JSON codec over the `NBlizzardAgent` protocol namespace; a reply with `error` set decodes as type 2 `SErrorResponse` and the call fails.

```c
struct LauncherLocaleResult {   // 552 B; SLocalesReadResponse decoded
  /* +0x000 */ uint8_t  hasListA;               // display_locales present (optional array<fourcc>)
  /* +0x001 */ uint8_t  countA[8];
  /* +0x009 */ uint8_t  itemsA[263];             // display_locales FourCCs
  /* +0x110 */ uint64_t installCount;            // installed_locales
  /* +0x118 */ uint32_t installLocales[64];      // FourCC ('enUS' ...); [0] -> CVar localeidinstall
  /* +0x218 */ int32_t  textLocale;              // selected_locale
  /* +0x21C */ int32_t  assetLocale;             // selected_asset_locale
  /* +0x220 */ uint8_t  hasError;                // error present: the read fails
  /* +0x221 */ uint8_t  _pad221[3];
  /* +0x224 */ int32_t  error;
};
```

The uid in the path is the same value the `uid` CVar carries (see above). The JSON key spelling emitted by the encoder is not documented here.
