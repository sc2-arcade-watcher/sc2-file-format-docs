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
| 3 | in (reply 4) | `bool` cursor_delta, `bool` look_active | 12 B |
| 4 | reply / in | `bool` cursor_delta, `bool` look_active, `u32[2]` position, `u32[18]` camera params | 92 B |
| 11, 13 | reply / in | reverb body: 14 reverb dwords + 8 `reverb_weight` dwords (see Reverb dwords) | 92 B |
| 2 | in | `u32` mask + enum block (`u32` header + 256 x `u32[3]`) | ~3084 B |
| 1 | in | `str` map path, `bool` fixedseed, `u32` seedvalue, `u32` testtype, `u8` difficulty, `u8` speed, `str` dependency descriptor path, `str` testmod part 1, `str` testmod part 2 | variable |
| 7 | in | `u32` op (0 = select by path), `str` path, `u32` count, N x `str` (260-char elements) | variable |
| 5 | in | input struct + `u32` count N x (`u32` + `u32[2]` + `u32[18]`) + `u32` count M x (`u32` + `u32[2]` + `u32` + `u32`) | variable |
| 14 (0xE) | codec-only | `str`, `u32`, `str`, `str`, `str` | variable |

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

| Wire idx | Meaning | Accepted range |
|----------|---------|----------------|
| 0 | Position X (world) | signed |
| 1 | Position Y (world) | signed |
| 2 | target-height offset | 6.8 - 140.0 |
| 3 | large scalar (unknown) | 0.0003 - 99999 |
| 4 | **camera distance (world units)** | 0.0003 - 100000 |
| 5 | **static pitch (deg)** | 0.0003 - 100000 |
| 6 | zoom-speed / frame factor | 0.0003 - 1000.0 |
| 7 | **interactive pitch (deg, mouse-Y)** | 0.0 - 360.0 |
| 8 | **yaw (deg)** | 0.0 - 360.0 |
| 9 | roll? (deg) | 0.0 - 360.0 |
| 10 | pan-Z offset | unclamped |
| 11 | blend factor | 0.0 - 1.0 |
| 12-14 | large scalars (sensitivity?) | 0.0003 - 100000 |
| 15-16 | unknown | unclamped |
| 17 | FoV multiplier | 0.01 - 32.0 |
| 18 | zoom-level index? | 1.0 - 27.0 |
| 19 | camera mode enum (0-3) | 0.0 - 3.0 |

Wire index N (N >= 2) carries camera parameter N-2 (18 parameters, 0-17). Orientation parameters (yaw, pitch, distance) stick and are observable after a set; position is confounded because the follow camera re-derives it and reads back unchanged.

### Reverb dwords (codes 11 / 13)

Codes 11 and 13 carry an 88-byte body: a lossy projection of the internal 112-byte reverb slot. Seven fields are dropped (`Instance`, `Environment`, `EnvDiffusion`, `DecayLFRatio`, `ModulationTime`, `ModulationDepth`, `Flags`) and one padding dword is inserted (idx 11, never written). `int` fields are raw signed ints; `float` fields are IEEE-754 (`0x3F800000` = `1.0f`). Defaults below are the FMOD generic preset seeded on read; both reads (10/12) re-seed these defaults and then overlay the live slot or cache, so at the menu they always return the defaults.

| Wire idx | Field | Type | Default |
|----------|-------|------|---------|
| 0 | Room | int | -10000 |
| 1 | RoomHF | int | -10000 |
| 2 | RoomLF | int | 0 |
| 3 | DecayTime | float | 1.0 |
| 4 | DecayHFRatio | float | 1.0 |
| 5 | Reflections | int | -2602 |
| 6 | ReflectionsDelay | float | 0.007 |
| 7 | Reverb | int | 200 |
| 8 | ReverbDelay | float | 0.011 |
| 9 | HFReference | float | 5000.0 |
| 10 | LFReference | float | 250.0 |
| 11 | *(padding)* | - | never written |
| 12 | Diffusion | float | 0.0 |
| 13 | Density | float | 0.0 |
| 14-21 | reverb_weight[0..7] | float | 1.0 each |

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

Code 5 places scene objects (array B: placed doodads; array C: point entities) and then posts a `CinematicReload <scene>` command using the scene name from the input struct. An empty name is a benign no-op; a fabricated or invalid scene name breaks the scene render (the game loop stays alive but the display stays blank until the game restarts). Only send code 5 with a scene name valid for the loaded map.

## Command Table

The game accepts 12 incoming codes: `0, 1, 2, 3, 4, 5, 7, 8, 10, 11, 12, 13`. Codes 6 and 9 are absent from the incoming switch.

| Code | Command | Effect |
|------|---------|--------|
| 0 | Graphics reset | If the window is unfocused, resets the graphics device |
| 1 | Map load | Loads or reloads the map named in the stream, resolves the test-mod dependencies, and shows and focuses the game window. **Requires `-reloadcheck`.** |
| 2 | Enumerate instances | Iterates the game instances and returns an enumeration block, filtered by type flags 1, 2 and 5 |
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
