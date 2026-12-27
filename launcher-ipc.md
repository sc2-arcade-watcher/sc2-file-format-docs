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

<!-- generated: struct:LauncherIPC_SharedMemHeader -->
```c
struct LauncherIPC_SharedMemHeader {    // 48 bytes (0x30)
    /* +0x00 */ uint32_t         version_counter;     // incremented on every connect
    /* +0x04 */ uint32_t         instance_counter;    // attached clients: incremented on connect, decremented on release
    /* +0x08 */ uint32_t         ref_count_b;         // incremented on connect and decremented on release; some listen-mode instances skip both
    /* +0x0C */ uint32_t         owner_pid;           // process id of the owner, claimed with compare-and-swap from 0
    /* +0x10 */ uint32_t         ref_count_c;         // number of attached headless or console-mode instances
    /* +0x14 */ uint32_t         notification_flag;   // non-zero = notification pending; the game swaps it to 0 when it polls
    /* +0x18 */ char             _pad[8];
    /* +0x20 */ uint32_t         state;               // handshake state (LauncherIPC_State)
    /* +0x24 */ uint32_t         ack_flag;            // set to 1 by the game; it waits until the launcher clears it
    /* +0x28 */ uint32_t         launcher_pid;        // process id of the writer: the launcher's (the game waits on it), or the game's own when it spawns the launcher
    /* +0x2C */ uint32_t         data_version_field;  // protocol version; the game writes 6 before spawning the launcher
};
```
<!-- /generated: struct:LauncherIPC_SharedMemHeader -->

### Full 64 KB Region Map

```
+0x0000  header (48 bytes)
+0x0030  uint8 payload[0x417C]          launch parameters (16,764 bytes)
+0x8044  uint32 instance_guard          single-instance ownership guard (atomic exchange, only while no launcher PID is set)
```

---

## IPC State Machine

The state field at `shm+0x20` (header `state`) drives the handshake protocol:

<!-- generated: enum:LauncherIPC_State -->
```c
enum LauncherIPC_State : uint32_t {
    LIPC_IDLE = 0,
    LIPC_GAME_CLAIMED = 1,
    LIPC_DATA_SUBMITTED = 2,
    LIPC_LAUNCHER_ACK = 3,
    LIPC_LAUNCHER_ACTIVE = 4,
    LIPC_GAME_PROCESSING = 5,
    LIPC_LAUNCHER_RESPONDED = 6,
    LIPC_GAME_READ_DONE = 7,
};
```
<!-- /generated: enum:LauncherIPC_State -->

| State | Meaning |
|-------|---------|
| `LIPC_IDLE` | shared memory is free |
| `LIPC_GAME_CLAIMED` | game acquired lock via CAS(0->1) |
| `LIPC_DATA_SUBMITTED` | game wrote data, spawned launcher process |
| `LIPC_LAUNCHER_ACK` | launcher acknowledged and processed data |
| `LIPC_LAUNCHER_ACTIVE` | launcher is active (seen on initial connect) |
| `LIPC_GAME_PROCESSING` | game is processing launcher's response |
| `LIPC_LAUNCHER_RESPONDED` | launcher wrote response data back |
| `LIPC_GAME_READ_DONE` | game read the response |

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

<!-- generated: enum:LaunchMode -->
```c
enum LaunchMode : uint32_t {
    LAUNCH_NORMAL = 0,
    LAUNCH_SINGLEPLAYER = 1,
    LAUNCH_JOIN = 2,
    LAUNCH_HOST = 3,
    LAUNCH_REPLAY = 4,
};
```
<!-- /generated: enum:LaunchMode -->

| Mode | Meaning |
|------|---------|
| `LAUNCH_NORMAL` | no specific mode: CVar-driven run |
| `LAUNCH_SINGLEPLAYER` | singleplayer game |
| `LAUNCH_JOIN` | join multiplayer game (with `game_speed` at payload+0xFD4) |
| `LAUNCH_HOST` | host multiplayer game |
| `LAUNCH_REPLAY` | replay viewer |

---

## Payload Fields

The payload begins at `shm+0x30` and is 16,764 bytes (`0x417C`). It is zero-initialized with defaults and transferred with a single `memmove`.

<!-- generated: struct:LauncherIPC_Payload -->
```c
struct LauncherIPC_Payload {            // 16764 bytes (0x417C)
    /* +0x0000 */ uint32_t         command_type;           // default 6
    /* +0x0004 */ int32_t          window_rect[5];         // window state, position and size, written by the game when it dispatches to the launcher
    /* +0x0018 */ uint32_t         launch_mode;            // 0 normal, 1 single player, 2 join, 3 host, 4 replay (3 and 4 pass the connect check by themselves); the game can also write 5
    /* +0x001C */ int32_t          capability_sentinel;    // -1 sets the game's capability flag; the game writes -1 when it dispatches
    /* +0x0020 */ uint32_t         window_handle;          // stored by the game at connect and written back when it dispatches (unverified)
    /* +0x0024 */ int32_t          difficulty;             // difficulty override used when joining; -1 (default) leaves it unchanged
    /* +0x0028 */ uint32_t         flags;                  // see Dispatch flags
    /* +0x002C */ char             map_path[260];          // null-terminated map or replay path
    /* +0x0130 */ uint32_t         mod_path_count;         // number of map / mod path entries
    /* +0x0134 */ char             mod_path[10][260];      // mod path entries 0-9 (stride 260; entries 10-19 are stored further on)
    /* +0x0B5C */ int32_t          locale_id;              // text locale of the game, written on dispatch
    /* +0x0B60 */ uint32_t         cap_present_guard;      // non-zero (with the capability flag clear) makes the game build the capability list; separate from cap_count
    /* +0x0B64 */ char             _pad_B64[1024];
    /* +0x0F64 */ char             string_F64[32];
    /* +0x0F84 */ char             string_F84[80];
    /* +0x0FD4 */ uint32_t         game_speed;             // game speed used when joining: 1-5 select speed 0-4; other values give the default speed 2
    /* +0x0FD8 */ char             string_FD8[260];
    /* +0x10DC */ char             string_10DC[256];       // text field 2 of 5, read when flags bit 1 is set
    /* +0x11DC */ char             string_11DC[256];       // text field 3 of 5
    /* +0x12DC */ char             string_12DC[2048];      // text field 4 of 5
    /* +0x1ADC */ char             string_1ADC[1024];      // text field 5 of 5 (1,024 bytes)
    /* +0x1EDC */ uint32_t         replay_mode;            // replay sub-type 0-8; valid when flags bit 3 is set
    /* +0x1EE0 */ uint32_t         replay_param0;          // replay metadata field 0
    /* +0x1EE4 */ uint32_t         replay_param1;          // replay metadata field 1
    /* +0x1EE8 */ uint32_t         replay_param2;          // replay metadata field 2
    /* +0x1EEC */ uint32_t         replay_param3;          // replay metadata field 3
    /* +0x1EF0 */ char             mod_path_ext[10][260];  // mod path entries 10-19
    /* +0x2918 */ uint8_t          _pad_2918[3120];        // 3,120 bytes with no known reader or writer (unverified)
    /* +0x3548 */ char             string_3548[512];       // reserved; byte 0 is cleared at initialisation (unverified)
    /* +0x3748 */ uint8_t          run_req_root_key[16];   // 16-byte value written to version.xml as RunRequestRootKey
    /* +0x3758 */ uint8_t          run_req_build_key[16];  // 16-byte value written to version.xml as RunRequestBuildKey
    /* +0x3768 */ uint8_t          run_req_cdn_key[16];    // 16-byte value written to version.xml as RunRequestCdnKey
    /* +0x3778 */ uint32_t         cap_count;              // capability entry count; the arrays hold 256 entries
    /* +0x377C */ uint16_t         cap_id[256];            // capability ids, one per entry
    /* +0x397C */ uint64_t         cap_hash[256];          // 8-byte value per capability id
};
```
<!-- /generated: struct:LauncherIPC_Payload -->

### Dispatch flags (payload+0x28)

| Bit | Mask | Meaning |
|-----|------|---------|
| 1 | `0x002` | network strings present |
| 3 | `0x008` | replay metadata present (payload+0x1EDC) |
| 4/5/6 | `0x010`/`0x020`/`0x040` | launch type code (0/1/2) |
| 7 | `0x080` | outgoing dispatch: set from a caller-supplied bit when the browser-launch argument is zero |
| 8 | `0x100` | outgoing dispatch: set when the browser-launch argument is non-zero (the browser spawn passes 1) |
| 9 | `0x200` | outgoing dispatch: reflects the game's capability flag |

The outgoing producer is the game-to-launcher dispatch that spawns the Battle.net browser. The game's own capability flag is a separate matter: the connect routine sets it from the `capability_sentinel` comparison at payload+0x1C (see Capability Flag Behavior), not from this word.

`scripts/sc2_launcher_ipc.py status` decodes these bits.

### Capability Block (payload+0x3778)

The capability block is a two-tier structure the launcher fills to hand the game a list of content capabilities (an id and an 8-byte value per entry).

**Two-tier gate** at game init:

1. `cap_present_guard` (payload+0x0B60) must be non-zero, the top-level "capabilities present" flag.
2. The capability flag (see Capability Flag Behavior) must be **false**, i.e. the launcher did not already populate capabilities directly through the IPC path. Only then does the game build the vector from the payload arrays.

**Layout** (three parallel arrays):

| Field | Offset | Type | Notes |
|-------|--------|------|-------|
| `cap_count` | +0x3778 | `uint32` | Entry count; also the loop bound |
| `cap_id[256]` | +0x377C | `uint16[]` | Capability IDs (word stride) |
| `cap_hash[256]` | +0x397C | `uint64[]` | 8-byte values (qword stride), one per ID |

**Entry assembly**: the game combines the two parallel arrays into 16-byte records:

<!-- generated: struct:CapabilityEntry -->
```c
struct CapabilityEntry {                // 16 bytes (0x10)
    /* +0x00 */ uint64_t         content_hash;  // copied from cap_hash[i]
    /* +0x08 */ uint16_t         cap_id;        // copied from cap_id[i]
    /* +0x0A */ uint8_t          zero;          // written as 0
    /* +0x0B */ uint8_t          _pad[5];       // not initialised (unverified)
};
```
<!-- /generated: struct:CapabilityEntry -->

**Size.** Both arrays hold 256 entries: `cap_id[256]` (512 B) ends where `cap_hash[256]` (2048 B) begins, and `cap_hash` ends at +0x417C, the payload end. (The mod-path list is a separate structure; the game writes at most 32 entries into it.)

### Run-Request Keys

Three 16-byte NGDP keys occupy payload+0x3748..+0x3777 and carry different data depending on direction:

**Incoming (launcher to game)**: read after the handshake and kept as three process-wide values. They are only used to write a diagnostic version.xml, as sibling attributes, when the root key is non-zero.

| Payload field | version.xml attribute |
|---------------|-----------------------|
| `run_req_root_key` (+0x3748) | `RunRequestRootKey` |
| `run_req_build_key` (+0x3758) | `RunRequestBuildKey` |
| `run_req_cdn_key` (+0x3768) | `RunRequestCdnKey` |

**Outgoing (game to launcher)**: when the game spawns the Battle.net browser it writes live values into these payload offsets:

| Payload field | Source |
|---------------|--------|
| +0x3758 | live build config key (not the CASC root key) |
| +0x3768 | live NGDP data/build key |

The live keys are 16-byte values; they are all-zero when no NGDP data is active.

### Spawn Result Record

Helper that spawns the Battle.net browser process fills a 16-byte caller-side record with the outcome:

<!-- generated: struct:LaunchCtx -->
```c
struct LaunchCtx {                      // 16 bytes (0x10)
    /* +0x00 */ uint32_t         error_code;      // Win32 last error on failure, 0 on success
    /* +0x04 */ char             _pad[4];
    /* +0x08 */ void *           process_handle;  // handle of the created process
};
```
<!-- /generated: struct:LaunchCtx -->

### Payload Offset-Mapping Notes (Beta vs. Modern)

The 2010 Beta protocol and the modern 5.0 protocol share the same shared memory name and base layout, but differ in:

- **Header size**: Beta treats all fields as flat offsets; modern separates a 48-byte typed header from the payload
- **Payload complexity**: Beta writes only content_type + map_path; modern payload is 16,764 bytes with window rect, mod paths and config flags
- **State machine**: Beta uses a simple 2-state protocol (launcher sets 4, polls ack); modern uses 8 states with CAS transitions
- **Launch mode values**: Beta and modern assign different semantics to values 3 and 4 (HOST was added, SAVEGAME removed)

---

## Command-Line and CVar Interaction

Two settings interact with the launcher IPC.

- **`listen` CVar** (string, group 10): a server-mode flag. When its value is non-empty (for example set with `-listen <port>`), SC2 runs as a dedicated server: the single-instance check is bypassed (a second instance without `listen` aborts), the launcher connect is forced to report success so a missing launcher does not crash it, and the client does not register as a launcher client. Many frame, network and state code paths branch on it.
- **`dataVersion` command-line argument**: a content hash identifying the build. When non-empty it is looked up and passed to startup as the build version identifier; in listen mode without an active launcher, the capability flag depends on whether it is empty.

In listen mode without an active launcher, the capability flag is set only if `dataVersion` is empty. The connect call returns true if the capability flag is set, if the launch mode is HOST or REPLAY (3 or 4), or in listen mode.

### Capability Flag Behavior

When `payload.capability_sentinel` (`shm+0x4C`) equals `-1`, the game sets its capability flag. This enables strict NGDP build-number matching. The game always writes `-1` into this field when it dispatches, so the flag is true whenever the launcher filled the IPC payload. Set it to `-1` for full protocol compatibility.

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
| `0x54` | payload+0x24 | `difficulty` | `= 0xFFFFFFFF` | -1 sentinel (same as modern default) |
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

3. Write header + payload fields (any order, before step 4):
   shm+0x28  = GetCurrentProcessId()    // header.launcher_pid
   shm+0x2C  = 1                        // header.data_version_field (protocol v1)
   shm+0x48  = 0                        // payload.launch_mode = LAUNCH_NORMAL
   shm+0x4C  = 0xFFFFFFFF (-1)          // payload.capability_sentinel -> capability flag
   shm+0x54  = 0xFFFFFFFF (-1)          // payload.difficulty: -1 = no override
   (optional) shm+0x5C..0x15F = map_path (null-terminated, 260 bytes max)
   (optional) shm+0x160 = mod_path_count (0-20)
   (optional) shm+0x164.. = mod_path entries (260 bytes each, up to 10 at +0x134)

4. shm+0x20 = 4 (LIPC_LAUNCHER_ACTIVE) // LAST write: triggers the game's connect path

5. Start SC2

6. Poll shm+0x24 (ack_flag) until == 1 (100 ms intervals)
   -> game has set ack_flag=1 and state=LIPC_GAME_PROCESSING (5)

7. shm+0x24 = 0                        // clear ack: releases game (it polls until 0)

8. CloseHandle(hMap) and exit
   -> or hold open to deliver notifications
```

Launched without a launcher handshake, the game exits with code 47 and no diagnostics (observed on a Global `.a` build). The pagefile-backed section dies when the last handle closes, so a launcher stand-in has to keep the mapping open until the game has attached its own handle; after that, releasing early does not tear the mapping down. `scripts/sc2_launcher_ipc.py` implements this handshake (see its `--help`), with the caller controlling the map, mods and launch mode.

### Notification Polling (optional, while holding the mapping open)

The game polls the notification flag on each tick. To send a notification:
```
shm+0x14 (notification_flag) = 1  (non-zero triggers the notification)
```
The game atomically swaps it to 0 on read. Owner verification: `shm+0x0C (owner_pid)` must equal the game's PID.

---

## Agent REST Channel (locale query / push)

A **second** launcher channel, separate from the shared memory: JSON over HTTP/1.1 to the Battle.net Agent on `127.0.0.1`. It carries the locale query the game waits on during startup. The shared memory only gates it: the game creates the session only when the capability flag is set (the handshake wrote the capability sentinel). The session runs its own worker thread and, if the first connect attempt fails, starts the Agent executable itself and retries for up to 30 s with backoff.

**Transport.** Requests are `"<VERB> <path> HTTP/1.1"` with `Content-Type: application/com.blizzard.agent.v1+json` and a `Content-Length` when a body is present; any 2xx is accepted. The port is an int read from `Agent.dat` next to the Agent executable (default **1119**). The Agent executable is searched in `<exe dir>DEBUG/`, a suffix-stripped variant of the exe dir, `<DataPath>Battle.net/Agent/` and `Apps/Battle.net/Agent/`. All timeouts are 60 s (the locale caller itself waits 5 s).

| Request | Body (`NBlizzardAgent` type) | Reply |
|---|---|---|
| `GET /agent` | none | type 7 `SCheckStatusResponse` {state, version, pid, error?} |
| `GET /game/<game>` | type 53 `SLocalesReadRequest` {} | type 54 `SLocalesReadResponse` |
| `POST /game/<game>` | type 64 `SLocalesWriteSelectedLocaleRequest` {selected_locale, selected_asset_locale} | type 67 {error?} |

Bodies and replies are encoded with the BSN JSON codec over the `NBlizzardAgent` protocol namespace; a reply with `error` set decodes as type 2 `SErrorResponse` and the call fails.

The decoded `SLocalesReadResponse`:

<!-- generated: struct:LauncherLocaleResult -->
```c
struct LauncherLocaleResult {           // 552 bytes (0x228)
    /* +0x000 */ uint8_t          hasListA;            // display_locales present (optional array<fourcc>) (unverified)
    /* +0x001 */ uint8_t          countA[8];
    /* +0x009 */ uint8_t          itemsA[263];         // display_locales FourCCs (unverified)
    /* +0x110 */ uint64_t         installCount;        // installed_locales count; when non-zero the first entry sets the install-locale CVar
    /* +0x118 */ uint32_t         installLocales[64];  // locale FourCCs; [0] goes to CVar localeidinstall
    /* +0x218 */ int32_t          textLocale;          // selected text locale
    /* +0x21C */ int32_t          assetLocale;         // selected asset locale
    /* +0x220 */ uint8_t          hasError;            // error present: the read fails
    /* +0x221 */ uint8_t          _pad[3];
    /* +0x224 */ int32_t          error;
};
```
<!-- /generated: struct:LauncherLocaleResult -->

The JSON key spelling emitted by the encoder is not documented here.
