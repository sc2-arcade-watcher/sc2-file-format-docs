# Client telemetry

Observed on S2C 5.0.15.96921.

The client keeps a small in-process telemetry context: per-frame scalar metrics (network bytes, GPU frame time, thread
count, memory use, rare events such as a device reset), timed sections, and FPS windows that produce
"PerfNotifier" log lines. The Battle.net SDK pulls a game-state summary from the client through a request callback
with two routes, `poll` and `file`.

## Telemetry context

One block of 5,016 bytes, created during engine start-up (after the graphics device and the Battle.net session) and
released in the normal shutdown sequence.

<!-- generated: struct:TelemetryContext -->
```c
struct TelemetryContext {               // 5016 bytes (0x1398)
    /* +0x0000 */ uint8_t          enabled;                 // master switch; 0 disables every metric
    /* +0x0001 */ uint8_t          debug_mode;              // non-zero: report interval 60 s instead of 300 s
    /* +0x0002 */ uint8_t          _pad[6];
    /* +0x0008 */ TelemetryMetricSlot slots[45];            // one slot per metric id
    /* +0x1250 */ uint8_t          perf_icons[304];         // 19 notifier icon entries of 16 bytes: descriptor pointer and texture handle
    /* +0x1380 */ void *           ring_storage;            // one heap block holding the sample rings of all slots
    /* +0x1388 */ void *           icon_background_yellow;  // texture handle of the yellow notifier icon background
    /* +0x1390 */ void *           icon_background_red;     // texture handle of the red notifier icon background
};
```
<!-- /generated: struct:TelemetryContext -->

### Metric slot

Each metric id `n` owns the 104-byte slot at `context + 8 + 104 * n`. It holds the descriptor reference, the sample
ring (pointer, length, write index) and the report window state (average, peaks, severe count, last ticks, status).

<!-- generated: struct:TelemetryMetricSlot -->
```c
struct TelemetryMetricSlot {            // 104 bytes (0x68)
    /* +0x00 */ void *           descriptor;
    /* +0x08 */ uint8_t          enabled;          // per-metric switch
    /* +0x09 */ uint8_t          _pad_9[3];
    /* +0x0C */ uint32_t         status_class;
    /* +0x10 */ int32_t          value_kind;
    /* +0x14 */ uint32_t         _pad_14;
    /* +0x18 */ void *           ring;
    /* +0x20 */ uint32_t         ring_length;
    /* +0x24 */ uint32_t         write_index;
    /* +0x28 */ int64_t          accumulator;      // atomic sum of reported values or timed ticks; read and zeroed each frame for enabled slots
    /* +0x30 */ double           average;
    /* +0x38 */ uint32_t         last_tick;
    /* +0x3C */ uint32_t         _pad_3C;
    /* +0x40 */ double           peak;
    /* +0x48 */ uint32_t         severe_count;
    /* +0x4C */ uint32_t         _pad_4C;
    /* +0x50 */ double           peak2;
    /* +0x58 */ uint32_t         last_report_tick;
    /* +0x5C */ int32_t          ref_count;        // nesting count of a timed section
    /* +0x60 */ uint64_t         start_timestamp;  // high-resolution tick taken when the nesting count went from 0 to 1
};
```
<!-- /generated: struct:TelemetryMetricSlot -->

## Reporting operations

- **Report a value:** if the master switch and the slot's switch are on, the value is added atomically to the slot's
  accumulator.
- **Timed section:** *start* increments `ref_count` atomically and stores the current high-resolution tick when the
  count goes from 0 to 1; *stop* decrements it and, when the count returns to 0, adds the elapsed ticks to the
  accumulator. Nested start/stop pairs therefore measure the outermost span only.
- **Frame delta (once per frame):** for every active FPS slot a per-metric value (derived from the accumulator and the frame duration according to the metric's kind) is written into the slot's ring buffer,
  the rolling average is recomputed, and the frame is classified as *normal* (below the first threshold), *warning*
  (from the first threshold up to the second) or *severe* (at or above the second). The peak within the window and the count of severe frames are tracked; once
  the report interval has elapsed (300 s, or 60 s in debug mode) a report fires and the window resets.
- **FPS report:** a log line of the form
  `PerfNotifier: [<name>] [<tag>] Occurrences [<count>] <average>] Peak [<peak>]`, suppressed in headless /
  no-log runs.

## Metric ids

45 ids exist; the 18 below have identified producers. The others have no observed producer in this build.

| Id | Value | Producer |
|---:|---|---|
| 5 | bytes sent since the previous frame | frame update |
| 6 | bytes received since the previous frame | frame update |
| 7 | count | file preload / streaming request, actor model locality fallback |
| 9 | count | each graphics present while the editor link is active |
| 10 | count | graphics device reset |
| 11 | count | failed DirectX call (error HRESULT) |
| 15 | milliseconds | GPU frame time |
| 16 | count | asset lookup miss |
| 17 | count | asset unloaded while in use |
| 18 | count | LOD pass exhausted every budget bucket |
| 20 | count | graphics / shader mode switch |
| 22 | count | active particle system instances |
| 25 | count | active particles within LOD range |
| 28 | count | minimap ping inside the camera bounds |
| 29 | count | simulation steps (fixed-point step accumulator) |
| 35 | count | total thread count |
| 39 | count | input device lost during a match |
| 40 | percent | working set as a percentage of physical memory (0 when unavailable) |

## Memory statistics record

An 80-byte record filled from the process memory-statistics source when it is available:

| Offset | Type | Field |
|---:|---|---|
| 0 | bool | valid |
| 4 | int32 | minimum free memory in MB (`0x7FFFFFFF` when unavailable) |
| 8 | int32, qword | working-set fields |
| 32 | qword | private bytes |
| 40 | 2 × qword | commit fields |
| 56 | 2 × qword | peak commit |
| 72 | uint32 | current commit |

When no statistics source exists, `valid` is false, offsets 4 and 8 hold `0x7FFFFFFF` and the other fields are zero.

## Battle.net SDK request callback

Once per frame (and only without a product override) the client checks whether the Battle.net SDK registered a
pending request; if so it answers it through a router with two routes, then fires the SDK's completion callback and
clears the registration.

| Route | Query parameters | Response |
|---|---|---|
| `poll` | `ui`, `units`, `production`, `upgrades` (booleans, default true) | binary game-state summary: a global header, then the unit breakdown, production data and upgrade state when requested, then a per-player summary. Status 200, or 413 when the response could not be written. Answered only while connected to a game. |
| `file` | `path` | the raw bytes of that file resolved through the game's virtual file system; 200, or 404 when the file cannot be resolved or read |
| other | — | 404 |
