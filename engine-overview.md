# Engine overview: subsystems and lifecycle

Observed on S2C 5.0.15.96921 (x86-64 client).

The client is organised into engine **domains** (subsystems). This page gives what each domain covers, how strongly the
domains depend on each other, and the order in which the client starts them, runs them each frame and shuts them down.
Everything here comes from static analysis of the client binary, cross-checked against instrumented runs of the client.

Machine-readable companions:

- [`include/sc2/lifecycle.hpp`](include/sc2/lifecycle.hpp) — the phase tables below as `constexpr` C++17 data, with the
  ordering guarantees as `static_assert`s.
- [`include/sc2/`](include/sc2/) — reference type layouts, one header per domain (`base.h` holds shared types, `sc2.h`
  includes everything). Every size and member offset is checked by `static_assert`.
- [`data/domain-graph-96921.json`](data/domain-graph-96921.json) — the dependency matrix and the label precision.

## Domains

| Domain | Covers |
|---|---|
| engine | modules, logging, allocators, signals and notification lists, threads, timers, the frame loop core |
| content | archives and the virtual file system, NGDP / CASC streaming, product paths, the dependency manager, documents |
| data | game-data catalogs, configuration variables and the engine variable tree |
| simulation | the game-state machine, units, effects, players, the fixed simulation step |
| galaxy | the Galaxy script VM, natives, triggers, map-script compilation |
| ui | glue and in-game UI, frames and layouts, the Scaleform runtime, the battle UI |
| graphics | the graphics device, shader cache, scenes and the render pipeline |
| terrain | the terrain object and the t3 map files |
| input | the input manager, key bindings and hotkeys, input dispatch |
| audio | the FMOD sound system and the game sound object |
| battlenet | the Battle.net session, its subsystems and services |
| editor_ipc | the editor shared memory, launcher IPC, the ClientAPI HTTP server, the SC2API listen queue |
| thirdparty | bundled libraries |

The C runtime and compiler support code, Windows types, and the client's protection code are not covered.

## How functions were assigned to domains

Each function gets a domain from evidence, strongest first: its own name scope, a source-file path it references, the
runtime-library signature, the function it belongs to (exception handlers and cleanup code that the compiler splits off),
the class of every virtual-method table it sits in, the named table that refers to it, its
neighbours in the binary (the linker keeps each object file contiguous, so a function between two agreeing neighbours
inherits their domain), and its callers. Functions without reliable evidence stay unassigned instead of guessed.

| Measure | Result |
|---|---|
| Functions | 229,476 |
| Assigned | 44.1 % (41.5 % from the strongest signals alone) |
| Single-function holdout (hide one known label, predict it) | neighbours 99.0 %, referring table 96.7 %, class table 95.7 %, callers 88.4 % |
| Block holdout (120 runs of 200 consecutive functions hidden, full multi-pass fill, ten samples pooled) | without callers 94.8 %, with callers 92.1 % |

The block holdout is the realistic test for unnamed regions of the binary. A wider neighbour window looked good one
function at a time but fell to about 72 % on blocks, so it is not used.

## Dependencies between domains

Direct calls from one domain into another (caller → callee), counted over assigned functions and without
compiler-made cleanup code; the heaviest edges:

```mermaid
flowchart LR
  battlenet -->|11026| engine
  ui -->|10549| engine
  galaxy -->|7312| engine
  content -->|2039| engine
  ui -->|1859| battlenet
  galaxy -->|1677| simulation
  simulation -->|1538| engine
  battlenet -->|1399| content
  thirdparty -->|1229| battlenet
  battlenet -->|1177| thirdparty
  simulation -->|928| battlenet
  data -->|883| engine
  ui -->|788| simulation
  graphics -->|771| engine
  galaxy -->|659| ui
  engine -->|647| battlenet
```

`engine` is the sink of every subsystem. `battlenet ↔ thirdparty` is the bundled Battle.net SDK. The full matrix is in
the JSON.

## Lifecycle

Steps in the order the client runs them. The same tables are in `lifecycle.hpp`.

**CRT static initializers**

| # | Domain | Step | Condition |
|---:|---|---|---|
| 1 | engine | engine modules and log destinations registered |  |
| 2 | data | configuration variables (about 450) and engine variable items (166) registered |  |
| 3 | content | dependency manager constructed |  |
| 4 | editor_ipc | editor shared memory and the ClientAPI address variable |  |
| 5 | galaxy | Galaxy native function table (2,874 natives) |  |
| 6 | battlenet | Battle.net protocol descriptors |  |
| 7 | terrain | terrain sync file names |  |

**Process bring-up**

| # | Domain | Step | Condition |
|---:|---|---|---|
| 1 | data | command-line and Variables.txt configuration sources |  |
| 2 | editor_ipc | ClientAPI HTTP server starts | every launch; -clientapi only changes the address |
| 3 | editor_ipc | launcher IPC connect | -listen allows running without a launcher |
| 4 | simulation | trigger event table and simulation state buffer allocated |  |
| 5 | content | product strings and root data path |  |
| 6 | content | streaming server connect; streaming mode chosen |  |
| 7 | content | streaming coordinator thread starts |  |
| 8 | content | locale |  |
| 9 | content | core archive opened |  |
| 10 | simulation | simulation root allocated |  |
| 11 | graphics | graphics device created (D3D9, D3D11 or stub) |  |
| 12 | engine | main window created |  |
| 13 | editor_ipc | launcher response awaited |  |
| 14 | input | window-event callback installed |  |
| 15 | graphics | shader cache paths |  |
| 16 | graphics | graphics device started (swapchain, quality) | D3D11 failure falls back to D3D9 |
| 17 | ui | UI render state |  |
| 18 | battlenet | Battle.net session and its subsystems | only with the launcher capability flag |
| 19 | input | key bindings |  |
| 20 | ui | UI providers and the Scaleform runtime |  |
| 21 | audio | FMOD audio system created and initialised |  |
| 22 | input | hotkey tables |  |
| 23 | content | archive refresh and the Core UI description index |  |
| 24 | graphics | shader cache loaded |  |
| 25 | ui | glue UI manager created | screens are built later by a load task |
| 26 | editor_ipc | SC2API frame-advance queue | only with -listen |
| 27 | engine | watchdog and frame callback |  |
| 28 | engine | first frame update |  |
| 29 | data | Core mod catalogs (expansion mods resolved) |  |
| 30 | ui | state transitions queue the glue screens |  |

**Per-map load**

| # | Domain | Step | Condition |
|---:|---|---|---|
| 1 | simulation | game-play loading request applied |  |
| 2 | simulation | net session committed |  |
| 3 | ui | in-game UI frame created (audio becomes ready) |  |
| 4 | terrain | render terrain loaded |  |
| 5 | simulation | per-game reset: pathing world allocated, sync height map read |  |
| 6 | simulation | sync cliff level read; pathing world built from the Objects file |  |
| 7 | audio | game sound object created |  |
| 8 | simulation | map triggers start |  |
| 9 | simulation | placed objects loaded |  |
| 10 | galaxy | map script compiled; library init and InitMap run |  |
| 11 | galaxy | map-initialization event posted |  |
| 12 | ui | battle UI built by its load task |  |
| 13 | data | map and mod catalogs loaded |  |

**Frame order**

| # | Domain | Step | Condition |
|---:|---|---|---|
| 1 | engine | frame begin |  |
| 2 | input | input statistics update |  |
| 3 | editor_ipc | SC2API frame advance |  |
| 4 | graphics | graphics device tick | only if a graphics device exists |
| 5 | editor_ipc | ClientAPI game queue |  |
| 6 | audio | audio engine tick | only if audio is ready (set with the in-game UI) |
| 7 | engine | notification lists |  |
| 8 | battlenet | Battle.net pump | only if a Battle.net session exists |
| 9 | simulation | net-session tick runs the fixed simulation step | only if a net session exists; one simulation step per 4096 units of its step accumulator (the game clock itself advances 256 fixed-point units per step); the stepping loop stops after 500 ms of wall-clock time |
| 10 | simulation | gameplay step, zero or more per frame inside the net tick: triggers, units, AI, triggers, destroy queue | only if in game, a step is due and ready work exists (not paused unless a single step is pending); within the 500 ms budget |
| 11 | simulation | game-state advance |  |
| 12 | ui | subsystem ticks (ClientAPI UI queue) |  |
| 13 | editor_ipc | launcher session tick | only if the battle UI exists |
| 14 | input | input dispatch: UI and simulation modes always, game mode conditionally | game mode runs only with no net session or outside the in-game net state |
| 15 | audio | sound pending operations |  |
| 16 | graphics | render and present | only if the in-game UI is ready; briefly skipped while textures are preloaded |
| 17 | data | configuration variable flush |  |
| 18 | editor_ipc | editor command dispatch |  |
| 19 | editor_ipc | launcher responses and notifications |  |

**Teardown**

| # | Domain | Step | Condition |
|---:|---|---|---|
| 1 | audio | audio slot table reset |  |
| 2 | engine | watchdog stopped |  |
| 3 | ui | UI root shutdown event |  |
| 4 | engine | task queue and worker threads |  |
| 5 | ui | glue session objects released (game sound object deleted) |  |
| 6 | data | dependency entries unloaded in reverse (catalogs) |  |
| 7 | editor_ipc | SC2API queue destroyed |  |
| 8 | battlenet | Battle.net client: battle UI, then the two-pass subsystem teardown | only if core init succeeded |
| 9 | input | input dispatch shutdown | only if core init succeeded |
| 10 | engine | telemetry | only if core init succeeded |
| 11 | graphics | graphics device shutdown | only if core init succeeded |
| 12 | engine | window destroyed |  |
| 13 | content | streaming thread stopped and joined; core archive and launcher session released |  |
| 14 | data | configuration registry flushed; ClientAPI server stopped |  |
| 15 | editor_ipc | editor shared memory released | at process exit |

**Notes.** The simulation advances inside the net-session tick, which runs before and independently of the render
call; rendering itself only starts once the in-game UI exists. (This build has no native headless mode.) Content streaming runs on its own thread. Not torn down at the end of a match or by
the normal shutdown: the simulation root (lives until exit), the Galaxy VM and trigger pool and the pathing world
(cleared when the **next** game starts), terrain (freed when the scene unloads), the battle UI (freed only at process
shutdown), and the module tree (only a console `shutdown` command stops it; a normal quit does not). The content
streaming thread is stopped and joined on quit.
