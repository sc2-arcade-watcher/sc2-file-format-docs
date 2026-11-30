# Loading, match end and shutdown

Observed on S2C 5.0.15.96921.

When the StarCraft II client resets or frees its major objects: at match end, when the next game starts, and
when the process quits. Written for map makers and tool authors. Method: static analysis of the client binary,
cross-checked against instrumented runs of the client.

## 1. Match end, next game, process quit

These are three different moments, and most cleanup does not happen at the first one.

| Moment | What happens |
|---|---|
| Match end | A game-state change (in-game to post-game) and a UI transition event. The traced match-end path does not release the simulation root, VM/trigger pool or pathing world. The simulation root, the Galaxy VM, the trigger pool and the pathing world of the finished game stay allocated. |
| Next game start | The per-game reset runs during map load. It shuts down the trigger pool and Galaxy VM state of the previous game, frees the previous pathing world and allocates a new one. The pathing world is then rebuilt from the map's Objects file. |
| Process quit | The frame loop ends and a fixed teardown sequence runs (section 5). It releases UI, the game sound object, catalogs, the graphics device and the window. It does not free the simulation root and does not shut down the module tree. |

While a match runs, the simulation advances in fixed steps driven by the game's network tick. Game time moves
once per step, at the top of the step, before the first trigger phase; unit passes and a second trigger phase
follow, and the step ends with the cleanup of retired trigger threads, destroyed triggers and dead actors.
No additional cleanup at match end was found.

The traced map-commit path nests these operations (the list does not establish how many times a task can be retried): (1) game-play loading request applied; (2) net session
committed; (3) in-game UI frame created, audio becomes ready; (4) render terrain loaded; (5) per-game reset:
pathing world allocated, sync height map read; (6) sync cliff level read, pathing world built from the Objects
file; (7) game sound object created; (8) map triggers start; (9) placed objects loaded; (10) map script compiled,
library init and InitMap run; (11) map-initialization event posted. Battle UI creation and map/mod catalog loading are separate load tasks or dependency-manager operations; this list does not place them after script initialization.

## 2. What is freed when

The table distinguishes traced release points from lifetimes that remain unestablished. Absence of a release on a traced path is not proof that no other path can release the object.

| Object | Traced release/reset | Lifetime qualification |
|---|---|---|
| Simulation root | No release found at match end or in normal shutdown | Remains allocated until process exit; the OS reclaims remaining storage |
| Galaxy VM and trigger pool | Reset when the next game starts | No release found at match end or in the main shutdown routine |
| Pathing world | Freed on next-game reset, rebuilt from the Objects file | No release found at match end or in the main shutdown routine |
| Terrain | Scene unload | Scene-unload timing relative to match end is not established |
| Battle UI | Process shutdown, only if core initialization succeeded | No release found at match end |
| In-game UI | Not established | Creation is traced; its release is not |
| Game sound object | Process shutdown, during glue-object release | Earlier release between games is not established here |
| Game-data catalogs | Dependency entries unloaded in reverse during shutdown | Release between games is not established here |
| Content streaming thread | Stopped and joined after window destruction | Distinct from the main shutdown routine |
| Module tree | Explicit scheduler shutdown command | Not shut down on the traced normal quit path |
| Configuration registry | Flushed after content-layer release | Outlives the window and streaming thread |

Notes on the table:

- The in-game UI frame and the game sound object are created per map load. The release of the
  in-game UI frame was not traced. The game sound object is deleted at quit at the latest; an earlier release
  between games was not traced. The release of map and mod catalogs between games is also unestablished here.
- The module tree has a shutdown routine, but it is reachable only through an explicit `shutdown` command of the
  scheduler module. Nothing on the quit path issues that command.

## 3. Game states

The client keeps one game-play state value. The numeric values are the engine's; the names are descriptive labels
chosen during analysis.

| Value | Descriptive concept |
|---:|---|
| 0 | Initial quiescent state |
| 1 | Disconnected / idle |
| 3, 4 | Lobby |
| 5 | In game, cold-start path |
| 6 | In game, warm-start path |
| 7 | In game, intermediate state |
| 8 | Post-game |
| 9 | Special state, entry path untraced |
| 10 | Save |
| 11 | Load |
| 12 | Network operation |

Values not listed (2) were not identified.

```mermaid
stateDiagram-v2
    [*] --> INIT: process start (launch mode)
    INIT --> LOBBY: connection established
    LOBBY --> IN_GAME: game start (5 cold, 6 warm)
    IN_GAME --> POST_GAME: match end
    IN_GAME --> DISCONNECTED: disconnect detected
    IN_GAME --> SAVE: save request (from 5)
    POST_GAME --> SAVE: save request
    SAVE --> IN_GAME: save done, game start re-entered
    LOAD --> IN_GAME: load done, game start re-entered
    note right of LOBBY: states 3 and 4
    note right of IN_GAME: states 5, 6 and 7
    note right of LOAD: entered when a "load" command is queued
```

`LOBBY` and `IN_GAME` group states 3-4 and 5-7. The entry paths of states 7, 9 and 12 were not traced.

The traced per-frame post-game transition requires listen mode, a net session and state 5, 6 or 7. A second, forced path also has listen-queue and in-game-state guards.
Both set the state to `POST_GAME` and fire the UI transition event; neither frees simulation objects.

## 4. Loading

The main loop runs one top-level frame at a time and tests the quit flag between frames. That is the only place
the flag ends the loop.

Loading screens do not return to the main loop. A loading screen runs a list of loading tasks and passes it a
progress callback. When more than 16 ms has elapsed, the callback invokes the frame-update routine directly, without the
top-level frame wrapper and without testing the quit flag. Resource and shader preloading pumps frames the same
way.

The task list stops only on its own abort flag or when a task returns a non-zero result. It never looks at the
quit flag. Consequences:

- A quit request raised during loading does not interrupt the load.
- The frame callback continues running until the task list finishes or aborts; simulation and triggers still depend on their normal readiness and state gates.
- When the list returns, the loading screen tests the quit flag and aborts the game start. The main loop then
  ends on its next test and the teardown of section 5 runs.

The quit flag is cleared once, during initialisation after the first primed frame. Nothing clears it later, so a
quit request is not cancelled by a later clear on the traced normal paths.

## 5. Quit and shutdown order

### How a quit request is raised

The traced quit-button and window-close paths post an internal quit event. Handling that event sets the quit flag.

| Source | Behaviour |
|---|---|
| Quit button (traced on the login screen) | Posts the quit event directly. |
| Window close (title-bar close, system-menu Close) | Becomes a close event. It is ignored while a network game is active and ready, unless a front-end flag allows it; otherwise it posts the quit event. |

Operating-system session-end and window-destroy messages get default handling only. They do not start this path.

### The shutdown sequence

After the frame loop ends, the client runs its main shutdown routine (no early-out, no fast-exit flag), then
releases the window, the content layer and the configuration registry.

<!-- generated: teardown-table -->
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
<!-- /generated: teardown-table -->

<!-- generated: exit-sequence -->
```mermaid
sequenceDiagram
  participant MainLoop as main loop
  participant Shutdown as shutdown
  MainLoop->>MainLoop: quit flag set (window close)
  MainLoop->>Shutdown: frame loop ends
  Shutdown->>Shutdown: audio slot table reset
  Shutdown->>Shutdown: watchdog stopped
  Shutdown->>Shutdown: UI root shutdown event
  Shutdown->>Shutdown: task queue and worker threads
  Shutdown->>Shutdown: glue session objects released (game sound object deleted)
  Shutdown->>Shutdown: dependency entries unloaded in reverse (catalogs)
  Shutdown->>Shutdown: SC2API queue destroyed
  Shutdown->>Shutdown: Battle.net client: battle UI, then the two-pass subsystem teardown (only if core init succeeded)
  Shutdown->>Shutdown: input dispatch shutdown (only if core init succeeded)
  Shutdown->>Shutdown: telemetry (only if core init succeeded)
  Shutdown->>Shutdown: graphics device shutdown (only if core init succeeded)
  Shutdown->>Shutdown: window destroyed
  Shutdown->>Shutdown: streaming thread stopped and joined, core archive and launcher session released
  Shutdown->>Shutdown: configuration registry flushed, ClientAPI server stopped
  Shutdown->>Shutdown: editor shared memory released (at process exit)
```
<!-- /generated: exit-sequence -->

After step 14 the client restores a display-driver registry setting, finalises its region configuration and
restores the screensaver setting, then returns from the main thread routine.

### The failure path

When initialisation fails, the frame loop is skipped and the same teardown runs. Steps marked "only if core init
succeeded" are then skipped when core initialisation was the part that failed. A launcher-only start creates no
graphics device and no window and runs no game initialisation; it waits on the launcher, then goes straight to
the release of the content layer and the configuration registry.

## 6. Practical notes for map makers

- **Trigger and Galaxy VM state is cleared when the next game starts, not at match end.** The clear is part of
  the per-game reset (load step 5), which runs before the new map's triggers start (step 8) and before its script
  is compiled and `InitMap` runs (load step 10). A new game therefore starts from a clean trigger pool.
- **The pathing world is rebuilt for every game** from the map's Objects file (load steps 5 and 6). This establishes replacement of that world object, not the lifetime of every related cache.
- **Match end is a state change, not a teardown.** Memory retained right after a match is not by itself proof of a leak in a map: the simulation root stays for the life of the process, and VM, trigger and pathing memory is held until
  the next game starts.
- **A quit during a loading screen is delayed.** Nested frame updates continue subject to normal simulation gates until the loading task list returns; the loading controller then checks the quit flag.
- **Closing the window can be ignored** while a network game is active. This is the client's rule, not a map fault.
- **For tool authors:** module shutdown code does not run on a normal quit, and the configuration registry is
  flushed late (step 14), after the window is destroyed and the streaming thread is joined.

## Scope and limits

- One build only: S2C 5.0.15.96921. Other builds were not compared for this page.
- "Not freed" means no release was found on the paths described here (match end, the main shutdown routine and
  the steps after it). The operating system reclaims whatever is still mapped at process exit.
- Not established: the release of the in-game UI frame; whether the game sound object and the map and mod
  catalogs are released between games; whether simulation steps continue in the post-game state; when a scene
  unload happens relative to match end; the entry paths of states 7, 9 and 12.
- The teardown table lists the traced order of major steps, not every object released.

See also [Frame and clocks](frame-and-clocks.md) for the fixed-step and nested-frame context.
