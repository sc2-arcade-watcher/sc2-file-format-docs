# Frame and clocks

Observed on S2C 5.0.15.96921.

What the StarCraft II client does in one frame, which clocks it keeps, and how real time becomes gameplay steps. Written for map makers and for authors of replay tools and automation. Method: static analysis of the client binary, cross-checked against instrumented runs of the client.

Terms: a **frame** is one pass of the client's main loop. A **gameplay step** (also "game loop") is one fixed update of the simulation. **Real** time is wall-clock time; **game** time is the time the simulation counts.

## 1. Frame wrapper and guards

Each top-level frame runs a small wrapper (frame begin, input statistics update), then the frame update, then a one-shot post-frame callback if one was registered. The frame update calls its steps in a fixed order. The table and the diagram list that order in condensed form: the selected phases grouped into lanes. Smaller per-frame calls are left out.

<!-- generated: frame-lanes -->
```mermaid
flowchart TD
  subgraph wrapper
    F1["1. frame begin"]
    F2["2. input statistics update"]
  end
  subgraph api
    F3["3. SC2API frame advance"]
    F5["5. ClientAPI game queue"]
    F8["8. Battle.net pump"]
    F13["13. launcher session tick"]
    F18["18. editor command dispatch"]
    F19["19. launcher responses and notifications"]
  end
  subgraph platform
    F6["6. audio engine tick"]
    F7["7. notification lists"]
    F15["15. sound pending operations"]
  end
  subgraph simulation
    F9["9. net-session tick runs the fixed simulation step"]
    F10["10. gameplay step, zero or more per frame inside the net tick: triggers, units, AI, triggers, destroy queue"]
  end
  subgraph state
    F11["11. game-state advance"]
    F12["12. subsystem ticks (ClientAPI UI queue)"]
  end
  subgraph input
    F14["14. input dispatch: UI and simulation modes always, game mode conditionally"]
  end
  subgraph render
    F4["4. graphics device tick"]
    F16["16. render and present"]
  end
  subgraph post
    F17["17. configuration variable flush"]
  end
  F1 --> F2
  F2 --> F3
  F3 --> F4
  F4 --> F5
  F5 --> F6
  F6 --> F7
  F7 --> F8
  F8 --> F9
  F9 --> F11
  F11 --> F12
  F12 --> F13
  F13 --> F14
  F14 --> F15
  F15 --> F16
  F16 --> F17
  F17 --> F18
  F18 --> F19
  F9 -.->|"zero or more per frame"| F10
  F10 -.-> F9
  G4(["if a graphics device exists"]) -.- F4
  G6(["if audio is ready (set with the in-game UI)"]) -.- F6
  G8(["if a Battle.net session exists"]) -.- F8
  G9(["if a net session exists"]) -.- F9
  G10(["if in game, a step is due and ready work exists (not paused unless a single step is pending); within the 500 ms budget"]) -.- F10
  G13(["if the battle UI exists"]) -.- F13
  G16(["if the in-game UI is ready"]) -.- F16
```
<!-- /generated: frame-lanes -->

<!-- generated: frame-table -->
| # | Lane | Domain | Step | Runs only if | Note |
|---:|---|---|---|---|---|
| 1 | wrapper | engine | frame begin |  |  |
| 2 | wrapper | input | input statistics update |  |  |
| 3 | api | editor_ipc | SC2API frame advance |  |  |
| 4 | render | graphics | graphics device tick | a graphics device exists |  |
| 5 | api | editor_ipc | ClientAPI game queue |  |  |
| 6 | platform | audio | audio engine tick | audio is ready (set with the in-game UI) |  |
| 7 | platform | engine | notification lists |  |  |
| 8 | api | battlenet | Battle.net pump | a Battle.net session exists |  |
| 9 | simulation | simulation | net-session tick runs the fixed simulation step | a net session exists | one simulation step per 4096 units of its step accumulator (the game clock itself advances 256 fixed-point units per step); the stepping loop stops after 500 ms of wall-clock time |
| 10 | simulation | simulation | gameplay step, zero or more per frame inside the net tick: triggers, units, AI, triggers, destroy queue | in game, a step is due and ready work exists (not paused unless a single step is pending); within the 500 ms budget |  |
| 11 | state | simulation | game-state advance |  |  |
| 12 | state | ui | subsystem ticks (ClientAPI UI queue) |  |  |
| 13 | api | editor_ipc | launcher session tick | the battle UI exists |  |
| 14 | input | input | input dispatch: UI and simulation modes always, game mode conditionally |  | game mode runs only with no net session or outside the in-game net state |
| 15 | platform | audio | sound pending operations |  |  |
| 16 | render | graphics | render and present | the in-game UI is ready | briefly skipped while textures are preloaded |
| 17 | post | data | configuration variable flush |  |  |
| 18 | api | editor_ipc | editor command dispatch |  |  |
| 19 | api | editor_ipc | launcher responses and notifications |  |  |
<!-- /generated: frame-table -->

Rules that follow from the table:

- **Guards.** Guards describe whether a listed call is entered; routines may also have internal no-op paths. A skipped call does not skip the remaining frame. The gameplay step is nested inside the net tick and may run zero or more times. Before the in-game UI is ready, this scene render path and the audio engine tick are not entered; this does not exclude separate loading-screen rendering.
- **The order is fixed.** The net tick and its nested gameplay steps precede input dispatch, which precedes the scene render path.
- **Loading screens.** While a loading screen is up, nested loading loops call the frame update directly. Those frames run without the wrapper (no frame begin, no input statistics update, no post-frame callback) and those frame-callback invocations do not test the quit flag. The loading-screen controller checks it when the task list returns.

### Supporting work within a frame

The notification pass first drains completed entries, destroys their payloads and frees their list nodes.
Pending entries receive a callback; the drain can stop when exit is requested. It then dispatches a reset event
(type -1) and a tick event (type 8, carrying the millisecond delta). This describes ordinary event semantics.

Resource work also gets a budgeted round-robin pass over five subsystem slots, using a persistent modulo-five
index and a 12 ms budget in the frame path. Preloading calls the same scheduler without that frame budget.
This is a scheduling budget, not a measured per-frame cost. The implementation-specific slot identities are not
all established; no device or input/audio ownership is inferred from their historical labels here.

## 2. Three clocks

The client keeps three time axes: real time, net-session time and game time. The real frame delta is the time since the previous frame. The net session keeps a wall clock that follows real time and a **step accumulator** that counts the simulation waiting to run. The game clock is advanced only by gameplay steps.

<!-- generated: clocks -->
```mermaid
flowchart LR
  R["real frame delta (ms, clamp 1000)"] -->|"x 4096 / 1000"| W["net wall clock (1/4096 s)"]
  W -->|"due time, interpolation"| S
  M["ready net message (covers ~one step of game time)"] -->|"in game"| A["step accumulator (1/4096 step)"]
  A -->|"every 4096 units: one gameplay step"| S["simulation step"]
  S -->|"+256"| G["game clock (1/4096 game s)"]
  G -->|"interpolated between steps"| D["simulation-delta ms (input, render)"]
  B["500 ms real-time budget"] -.->|"stops the loop; leftover carries"| A
```
<!-- /generated: clocks -->

<!-- generated: clocks-table -->
| Clock | Unit | Step | Limits | Updated by | Read by |
|---|---|---|---|---|---|
| real frame delta | real milliseconds |  | clamped to 1000 ms (a fixed 1000 in listen mode while the session is not ready) | frame update (tick-count difference) | net tick, input dispatch to UI and game, most per-frame ticks |
| net wall clock | 1/4096 second |  | input clamped to 4000 ms; the step due time may lag it by at most (speed factor x step length) / 4096 units: 256 at Normal (one step), 254 at Faster (step length 182) | net tick: += frame delta * 4096 / 1000 | the stepping loop, the interpolation between steps |
| step accumulator | 1/4096 gameplay step | 4096 per gameplay step | the stepping loop stops after 500 ms of real time; leftover units carry to the next frame | net tick: each ready net message adds the game time it covers (about one step at normal speed), while in game | the stepping loop |
| game clock | 1/4096 game second | 256 per gameplay step (16 steps per game second at every speed) | saturates at 2^31 - 1 | simulation step; interpolated between steps for display | simulation-delta milliseconds for input (simulation mode) and the render path |
<!-- /generated: clocks-table -->

How they connect:

- The step accumulator is **not** fed by the frame delta. It is fed by net messages: each ready message adds the game time it covers, `message span * 4096 / step length` accumulator units. The message span is fixed at game start from the transport's per-tick interval. At Normal speed one message is about one gameplay step; at higher speeds it is more.
- The wall clock decides when the next step is due, and how far the display is between two steps.
- Each gameplay step advances the game clock by the same amount at every speed. Game speed changes only how much real time one step takes (section 3).
- Between steps the client shows an interpolated game clock: `game clock + fraction * 256` (in Q12 game-second units), with the fraction from 0 to 1. After each step the fraction returns to 0.
- **Simulation-delta milliseconds** are the difference of that interpolated game clock between two frames, converted to whole milliseconds; the sub-millisecond remainder is carried to the next frame. The value is 0 while no simulation is running. This delta is sampled before the current frame's net tick; it is not a measurement of the steps that tick is about to run.

### Worked examples

Derived only from the constants: `step length = 2^20 / speed factor` (integer division, in 1/4096 real second) and 16 gameplay steps per game second, so one step is always 62.5 ms of game time.

- Normal, speed factor 4096: step length 256 units = 62.5 real ms.
- Faster, speed factor 5734: step length 182 units = about 44.4 real ms.

For an ideal steady-state rate, `d` real milliseconds correspond to `d * 4096 / (1000 * step_length_q12)` gameplay steps. Actual gameplay-clock increments are whole steps. The table gives rate equivalents, not per-frame step predictions.

| Real interval | Speed | Ideal step equivalent | Ideal game-time equivalent |
|---:|---|---:|---:|
| 16 ms | Normal | 0.26 | 16 ms |
| 50 ms | Normal | 0.80 | 50 ms |
| 700 ms | Normal | 11.2 | 700 ms |
| 16 ms | Faster | 0.36 | about 22.5 ms |
| 50 ms | Faster | 1.13 | about 70 ms |
| 700 ms | Faster | 15.8 | about 985 ms |

Read these as rates for a game whose net messages keep up, not as a promise for a single frame. The number of steps a given frame really runs is limited by what the step accumulator holds (the messages that are ready) and by the stepping budget of section 3. For the 700 ms frame in particular, the limit on how far the due time may lag the wall clock (clocks table) can lower the count; this page does not state by how much.

The simulation-delta milliseconds follow the game-time column on average: 16 real milliseconds at Faster correspond to about 22.5 game milliseconds at the ideal steady-state rate. A particular input/render delta need not equal that value.

## 3. Fixed stepping

**Step content.** A gameplay step is indivisible. In order: the game clock advances; triggers run (waits are polled, then queued events); timers; all units (logic and behaviors, then missile launch controllers and movers, then state and actor synchronization); AI; triggers a second time; then the end-of-step cleanup of finished trigger threads, destroyed triggers and dead actors. The main gameplay clock changes once, at the top. Other clocks have separate update points: the AI clock, for example, advances later in the step.

**Speeds.** The speed setting selects a speed factor; the step length on the real-time axis follows from it.

| Speed | Speed factor | Factor / 4096 | Step length (1/4096 s) | Real time per step | Steps per real second |
|---|---:|---:|---:|---:|---:|
| Slower | 2457 | 0.60 | 426 | 104.0 ms | 9.6 |
| Slow | 3276 | 0.80 | 320 | 78.1 ms | 12.8 |
| Normal | 4096 | 1.00 | 256 | 62.5 ms | 16.0 |
| Fast | 4915 | 1.20 | 213 | 52.0 ms | 19.2 |
| Faster | 5734 | 1.40 | 182 | 44.4 ms | 22.5 |

One game second equals 16 gameplay-clock increments at every speed: ideally 1 real second at Normal, about 0.71 real seconds at Faster. This is a clock conversion, not a promise about when a waiting trigger resumes.

**500 ms budget.** The stepping loop reads the real-time clock once before it starts and tests whether 500 ms of real time have passed at loop checks. A gameplay call already in progress is not preempted and can overrun that budget. This budget is the time spent stepping inside one frame; it is not the length of the frame. Accumulator units and queued net messages that were not processed carry over to the next frame. The only time that is discarded is wall-clock lag beyond the limit in the clocks table.

**Pause and single step.** A pause is requested per player. While the game is paused, the loop still consumes one step's worth of accumulator units per iteration, but it does not run the gameplay step, so the game clock stands still. The exception is a pending step request: it lets exactly one gameplay step run and is consumed by it.

**Replay.** A session counts as replaying during replay playback, and also after a finished game has been converted into a replay session. A replaying session uses a second speed table that reaches 11.2 times normal speed. The step itself is the same; 16 steps are still one game second.

**Listen mode.** A client started with `-listen` (the SC2API mode) uses a different stepping path. It has an explicit step budget and runs one gameplay step per unit of that budget. It uses neither the step accumulator nor the wall clock, so this explicit-budget path does not use elapsed real time to select its step count. Two more listen-mode facts:

- While the session is not ready, the real frame delta is a fixed 1000 ms.
- When the listen client is not connected and advance work is not ready, the frame advance waits for work for up to 50 ms. The wait paces the loop; its duration alone does not determine an exact frame rate.

## 4. Input dispatch modes

Row 14 dispatches input three times per frame, in this order:

| Order | Mode | Time it receives | Runs |
|---:|---|---|---|
| 1 | UI | real frame delta (real ms) | every frame |
| 2 | simulation | simulation-delta milliseconds (game ms) | every frame |
| 3 | game | real frame delta (real ms) | only with no net session, or with a net session that is not in the in-game state |

Consequences:

- UI-mode dispatch receives the real-frame delta independently of game speed and pause. The movie-capture override can replace this delta; receiving it does not guarantee a particular UI refresh rate.
- Simulation-mode input follows game time. It receives 0 ms while the game clock stands still, and more than the real delta at speeds above Normal.
- During a match (in-game net state) the game mode is skipped; only the UI and simulation modes run.
- Input dispatch comes after the frame's gameplay steps. Input delivered by this late dispatch cannot affect the already-completed net-tick steps of that frame. This does not describe the earlier wrapper or API phases.

## 5. When requests take effect

For automation authors: where each external channel is serviced in the frame (row numbers from the frame table).

| Channel | Row | Position |
|---|---:|---|
| SC2API frame advance | 3 | early API servicing phase (smaller calls precede it) |
| ClientAPI game queue | 5 | before the net-session tick |
| ClientAPI UI queue | 12 | after the gameplay steps, before input dispatch and render |
| Configuration variable flush | 17 | after render |
| Editor command dispatch | 18 | after render and after the variable flush |
| Launcher responses and notifications | 19 | last |

What the order makes certain:

- **Rows 3 and 5 run before the frame's gameplay steps.** Work there is serviced before row 9 of the same frame and before that frame's render.
- **Row 12 runs after the gameplay steps.** Work serviced there follows the steps already run by the net tick. Completion and any later gameplay effect depend on the handler. It still precedes that frame's render.
- **Rows 18 and 19 run after the steps, after input dispatch and after render.** Their dispatch follows the already-completed net tick and render path. A handler may mutate state immediately or queue work; call order alone does not establish when that work completes or becomes visible.
- **Configuration variables.** The registry flush call occurs after render and before editor/launcher dispatch. Its internal force/dirty conditions determine whether sources are flushed; this position alone does not guarantee when every variable takes effect.

What the order does not settle: whether a request is fully handled inside the frame that services it. A handler may only queue work. "Before the step" above means "serviced before the step", not "its effect is complete before the step".

## Scope and limits

- One build: S2C 5.0.15.96921. Other builds were not compared for this page.
- The frame table is condensed. Per-frame calls that are not listed were left out, not found absent.
- The worked examples are computed from the constants. Step counts per frame were not measured in a live game, and the effect of the wall-clock lag limit on a long frame was not measured.
- The replay speed table is known only by its upper end (11.2 times); its entries are not listed here.
- Not established: which request fills the listen-mode step budget, and how many requests each queue drains per frame.
- Graphics pacing (vertical sync, frame caps) and the contents of the render step are outside this page.

See also [Rendering and presentation](rendering-and-presentation.md) and [Loading and shutdown](loading-and-shutdown.md).
