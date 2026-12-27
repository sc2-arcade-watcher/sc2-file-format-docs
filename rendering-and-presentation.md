# Rendering and presentation

How the StarCraft II client decides whether to draw a frame, how it presents and throttles, how its FPS figure is
computed, and how timing changes while a movie is captured. For map makers, tool authors and people capturing video.

Observed on S2C 5.0.15.96921. Method: static analysis of the client binary, cross-checked against instrumented runs of
the client.

## 1. Render gates

The render path is one step of the per-frame update, late in the frame. It runs only while the in-game UI is ready;
that readiness is cleared briefly while textures are preloaded, so this render path is skipped during that window.

Once entered, the render path returns early, before the final scene present and throttle, when:

- the window is minimized;
- the graphics device reports that it cannot render (for example a lost Direct3D 9 device while the window is in the
  background);
- the UI render pump reports the device as unavailable.

Present and its throttle sit at the very end of the path, so every early return also skips the throttle wait: with a
stalled device the present counter freezes and this throttle no longer paces the loop. Other work or waits can still delay the next frame.

**The gameplay step does not depend on rendering.** The deterministic simulation step runs earlier in the frame, in
the network tick, whether or not a frame is drawn. Inside the render path the scene is processed in three phases, and
phase 0 is the *scene advance* (cursor hover and press state, frame animations, per-frame advance), not the gameplay step:

| Phase | Purpose |
|---|---|
| 0 | Scene advance: UI and visual time, driven by the frame delta and the game-clock delta in milliseconds |
| 1 | Render: traverse the frames, build and submit the render list |
| 2 | Post-render effect layers |

```mermaid
flowchart TD
    S[Network tick: zero or more gameplay steps<br/>earlier in the frame] --> A
    A{In-game UI ready?<br/>cleared during texture preload} -- no --> X[No render this frame]
    A -- yes --> B{Window minimized?}
    B -- yes --> R[Return early<br/>no present, no throttle]
    B -- no --> C{Device can render?}
    C -- no --> R
    C -- yes --> D[UI render pump]
    D -- device unavailable --> R
    D -- ok --> E[Fog-of-war smoothing pass]
    E --> F[Phase 0: scene advance]
    F --> G[Phase 1: render]
    G --> H[Phase 2: post-render]
    H --> I[Cursor, fade, movie frame capture]
    I --> J[Present and throttle]
```

## 2. Render sync and interpolation

Gameplay advances in fixed steps (16 per game second); frames are drawn at whatever rate the display path allows. Two
mechanisms bridge the gap:

- **Clock interpolation.** The game clock used for display is interpolated between gameplay steps, so the scene
  advance receives a smooth millisecond delta, not one jump per step.
- **Render sync.** A per-frame pass keeps a table of render slots, one per tracked entity. Each frame it drops
  entities that went away, compacts the list, and for each remaining slot reads the entity's current position
  relative to the listener (the camera), stores it, updates the slot's velocity and applies a time interpolation.
  When the listener moves, the position delta drives a visibility (frustum) refresh across all slots.

The practical consequence: what is drawn between two gameplay steps is a presentation-side estimate. These visual updates are distinct from the fixed gameplay step; this description does not establish every scene callback's possible effects.

## 3. Present and throttle

The present step has no early-out of its own: when reached it increments a counter, records a timestamp, waits out
the throttle, presents, and reports success.

These fields belong to the game scene object; only the ones the present step uses are named.

<!-- generated: struct:ScenePresentFields -->
```c
struct ScenePresentFields {             // 3028 bytes (0xBD4)
    /* +0x000 */ uint8_t          _pad_0[2947];
    /* +0xB83 */ uint8_t          spin_wait;        // non-zero: use frame_limit even in single-player, and wait by yielding in a Sleep(0) loop
    /* +0xB84 */ uint32_t         frame_limit;      // target fps, unless single-player with spin_wait clear (then 30). 0 = no throttle
    /* +0xB88 */ uint32_t         present_count;    // incremented once per present; ring index is present_count mod 12
    /* +0xB8C */ uint32_t         last_present_ms;  // tick count (ms) stored after the present call returns; the next throttle wait is measured from it
    /* +0xB90 */ float            ts_ring[12];      // timestamps in ms of the last 12 presents, taken before the throttle wait
    /* +0xBC0 */ uint8_t          _pad_BC0[16];
    /* +0xBD0 */ float            fps;              // 11000 / (newest - oldest timestamp); unchanged while the oldest slot is 0 or the span is not positive
};
```
<!-- /generated: struct:ScenePresentFields -->

### Timestamp ring and FPS

Each present writes the current time in milliseconds into a 12-slot ring. The FPS figure covers the 11 intervals
between the newest and the oldest slot:

```
fps = 11 * 1000 / (ts_newest - ts_oldest)        // span in ms
```

Worked example: 12 presents spaced 16.667 ms apart span 11 x 16.667 = 183.33 ms, so fps = 11000 / 183.33 = 60.0.
At a steady 30 fps the span is 366.67 ms and fps = 30.0. The value is the reciprocal of the mean duration of 11 present intervals, so a
single long frame lowers it for the next 11 presents. The same value is published to the graphics statistics slot.

### 32-bit timer wrap

The timestamp source is a nanosecond timer converted to milliseconds. With a performance counter the nanosecond value is truncated to 32 bits first; the fallback (millisecond tick count x 1,000,000) is not truncated. The following wrap applies to the performance-counter path. 2^32 ns is about 4.29 s, so
the stored timestamps wrap roughly every 4.3 seconds. When the wrap makes the span zero or negative the update is
skipped and the previous FPS value stays.

### Throttle

| Condition | Target |
|---|---|
| Single-player and `spin_wait` clear | 30 fps |
| Otherwise | `frame_limit` fps; 0 = no throttle |

The wait is `1000 / target` ms (integer, at least 1 ms) measured from the last present:

- **Sleep mode** (`spin_wait` clear): one sleep for the remaining time.
- **Spin mode** (`spin_wait` set): repeated zero-length sleeps (yield) until the time has passed.

Then the device presents. The result of the present call is discarded; the step always reports success.

### Hitches

A measured interval above 100 ms while the FPS figure is at least 20 counts as a hitch, and the overshoot in
milliseconds is accumulated. The statistics are flushed in a 60-second report window.

## 4. Slow-operation window

A separate ring is easy to mistake for a frame counter. It holds 60 one-second buckets and counts **timed operations
that took 5 ms or more** (resource finalization, loaders). Shorter operations are ignored.

<!-- generated: struct:SlowOpBucket -->
```c
struct SlowOpBucket {                   // 8 bytes (0x8)
    /* +0x00 */ uint32_t         count;   // operations of 5 ms or more recorded in this one-second bucket
    /* +0x04 */ uint32_t         ms_sum;  // summed duration of those operations, in ms
};
```
<!-- /generated: struct:SlowOpBucket -->

The ring has 60 buckets, 480 bytes in total.

Once more than 1000 ms have passed, the frame update advances the bucket index modulo 60, subtracts the expiring
bucket from two running totals (count and summed ms) and clears it. This is a nominal 60-bucket window advanced by frame updates. After a stall the window catches up one bucket per elapsed second, considering at most 60,000 ms.

## 5. Movie capture timing

While the movie encoder is active with video enabled (and, when a game session exists, only while it is connected),
the game detaches from wall time: the real frame delta is **replaced** by a computed one. Consumers of that delta receive a computed video interval rather than elapsed wall time. This does not bypass
message readiness, pause or explicit listen-step budgets, and does not guarantee a gameplay step for every drawn frame.

For contiguous frame index `N` (assuming the first captured frame is 0) and positive integer capture rate `F` fps,
in unsigned integer arithmetic without intermediate overflow:

```
delta_ms(N) = (1000*N + F + 999) / F  -  (1000*N + F - 1) / F
            = ceil(1000*(N+1) / F) - ceil(1000*N / F)
```

| N | 30 fps delta | cumulative | 25 fps delta | cumulative | 60 fps delta | cumulative |
|---|---|---|---|---|---|---|
| 0 | 34 | 34 | 40 | 40 | 17 | 17 |
| 1 | 33 | 67 | 40 | 80 | 17 | 34 |
| 2 | 33 | 100 | 40 | 120 | 16 | 50 |
| 3 | 34 | 134 | 40 | 160 | 17 | 67 |
| 4 | 33 | 167 | 40 | 200 | 17 | 84 |
| 5 | 33 | 200 | 40 | 240 | 16 | 100 |

**Zero drift.** The deltas telescope: after `N` frames the total is `ceil(1000*N / F)` ms, strictly less than 1 ms
ahead of the ideal `1000*N / F`, and exact whenever `1000*N` is divisible by `F` (every 3 frames at 30 fps, every
frame at 25 fps, every 3 frames at 60 fps). `F` frames always add up to exactly 1000 ms. Rounding error is
redistributed, not accumulated.

The frame itself is handed to the encoder inside the render path, after the three scene phases and before present.

## Scope and limits

- One build only: S2C 5.0.15.96921. Offsets and constants may differ in other builds and branches.
- Struct layouts are in-memory layouts of that build, given for understanding; they are not a file format.
- The render-sync section is conceptual: the slot layout and the exact interpolation formula are not specified here.
- Hitch detection compares the two most recent timestamps: an interval above 100 ms with FPS >= 20 qualifies.
- The movie formula's frame index is assumed to start at 0 for the first captured frame; the table is indexed by `N`.
- Not covered: device reset, loading-screen rendering, the SC2API frame-advance gate, and where the frame-limit value
  comes from in the settings.
- No runtime duration measurements are published here: the available run did not establish its configured game speed.

See also [Frame and clocks](frame-and-clocks.md) and the detailed [Render pipeline](render-sim-pipeline.md).
