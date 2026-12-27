# Render and Simulation Pipeline

Observed on S2C 5.0.15.96921.

The detailed scene/render pipeline within a client frame. The fixed gameplay step runs earlier in the net tick; see [Frame and clocks](frame-and-clocks.md). Presentation timing and scalar layouts are documented in [Rendering and presentation](rendering-and-presentation.md).

## Overview

The scene/render tick advances visual scenes and renders; it does not drive the fixed gameplay step. The per-frame update calls it, followed by a dead-actor flush, as:

```c
if (!headless && gameUIReady) {
    // The headless check always returns false in the S2C build
    RenderAndSimTick(frame_delta, sim_delta_ms, movieEncoderActive);
    FlushDeadActorsAfterSimTick();
}
```

## Pipeline Stages

The tick executes a 20-stage sequence each frame:

```
 1. If the window is minimized -> early exit (no tick)
 2. Graphics device render entry: acquire the GPU lock; exit if the GPU is not ready
      D3D9: reports "not ready" when the device is lost (window in background), so the
      present throttle is skipped; other waits can still pace the outer loop.
      Stub device: always ready.
 3. Headless check -> always false in the S2C build
 4. -listen advance gate:
      Pass if: !CVar_listen || advance-ready || drop-rejoin
            || (now - last present time, game clock) >= 50 ms (timeout fallback)
      With no SC2API request in flight the frame advance already waits ~50 ms per
      frame, so the gate passes on every iteration in practice.
 5. Scene transition (if one is pending):
      flush the loading transition -> swap to the previous scene
      set the pending scene -> mark the UI scene dirty (flags |= 0x2E)
 6. Scene tick update: drain the pending scene item list
 7. Begin/end render pairs
 8. UI render pump; on error it propagates the graphics error code
 9. Fog-of-war GPU smoothing compute pass
10. Frame context push (80-byte block copied into the per-frame render context)
11. UI tick-and-render, phase 0 -> SCENE ADVANCE only
      recursive simulation advance (scene, frame_delta_ms, sim_delta_ms)
12. UI tick-and-render, phase 1 -> RENDER STEP
      builds and submits the render list
13. Scene context pop + profiler hooks
14. UI tick-and-render, phase 2 -> POST-RENDER effects
15. Software cursor quad (only when the software cursor is on)
16. The same quad at a stored position (when one is stored)
17. Fade accumulation: clamp the UI scene root fade value to [0, 1]
18. if the movie encoder is active: add the frame (async capture)
19. (frame-rate telemetry tick out-of-range handling)
20. UI dirty flags / frame-end cleanup
    present + vsync/sleep throttle
    If the result is e_gfxErrorOutofVideoMemory: UI dirty flags are queued for the next-frame reset
```

## GFX Error Code Enum

`GFX_ErrorCode` values live in the `0x20060xxx` family.

All error codes are in the `0x20060000` family. The only exception is `e_gfxResetDone` (`0x20080005`), the sentinel returned by the device reset routine once it has counted the configured number of successful resets.

<!-- generated: enum:GFX_ErrorCode -->
```c
enum GFX_ErrorCode : uint32_t {
    e_gfxOk = 0x20060000,
    e_gfxErrorIdCreationFailed = 0x20060001,
    e_gfxErrorIdFileNotFound = 0x20060002,
    e_gfxErrorIdInvalidFormat = 0x20060003,
    e_gfxErrorShaderCompileFailed = 0x20060005,
    e_gfxErrorFailedToInitialize = 0x20060006,
    e_gfxErrorOutofVideoMemory = 0x20060007,
    e_gfxErrorOutofMemory = 0x20060008,
    e_gfxErrorUnsupported = 0x20060009,
    e_gfxErrorDeviceUnavailable = 0x2006000a,
    e_gfxErrorWeRequireAdditionalVShaders = 0x2006000c,
    e_gfxErrorNoHardwareAcceleration = 0x2006000d,
    e_gfxErrorFailedToInitDueToExclusiveAccess = 0x2006000e,
    e_gfxErrorFailedToInitializeD3D = 0x2006000f,
    e_gfxErrorBadDriver = 0x20060010,
    e_gfxErrorOutOfCacheSpace = 0x20060011,
    e_gfxErrorD3D11NotFound = 0x20060012,
    e_gfxErrorAPIError = 0x20060013,
    e_gfxErrorDeviceReferencedExternally = 0x20060016,
    e_gfxResetDone = 0x20080005,
};
```
<!-- /generated: enum:GFX_ErrorCode -->

| Code | Note |
|---|---|
| `e_gfxOk` | success |
| `e_gfxErrorFailedToInitialize` | `D3DERR_DRIVERINTERNALERROR` |
| `e_gfxErrorOutofVideoMemory` | `D3DERR_DEVICELOST` |
| `e_gfxErrorDeviceUnavailable` | `E_FAIL`; hard bail |
| `e_gfxResetDone` | device reset sentinel, treated as success |

`0x20060004`, `0x2006000B`, `0x20060014` and `0x20060015` are unused.

Error severity tiers used by callers:
- `e_gfxErrorDeviceUnavailable` (`0x2006000A`): hard bail, propagated immediately up the call stack
- `e_gfxErrorOutofVideoMemory` (`0x20060007`) or `e_gfxErrorFailedToInitialize` (`0x20060006`) from the reset routine: recorded as the last error
- `e_gfxErrorOutofVideoMemory` from the present step: dirty flags are set, which queues a reset for the next frame
- `e_gfxOk` (`0x20060000`): normal flow
- `e_gfxResetDone` (`0x20080005`): from the device reset routine, the configured number of successful resets was reached

The graphics device factory selects the device class by API index: D3D9 (0), D3D11 (1) or Stub (5).

## Three-Phase Tick Model

The UI tick-and-render routine is called three times per frame with a phase argument:

| Phase | Purpose | Key Operations |
|-------|---------|---------------|
| 0 | Scene advance | recursive visual-scene advance, cursor hover and press state, frame animation tick list drain, deferred event flush |
| 1 | Render | Child frame traversal, render list finalize and submit |
| 2 | Post-render | Effect layers, render list submit |

All phases share the common path: frame context push/pop, GPU sync, 16-slot child frame loop, and HUD/overlay/modal frame traversal.

### Phase 0 - Scene Advance

The visual-scene phase performs, in order:

1. Get the cursor position
2. Scale it by the inverse UI scale factors
3. Update the hover, mouse-over and pressed frames
4. Per-scene advance callback chain (if scene flags allow)
5. Flush deferred events
6. Drain pending tick list (per-entry tick callbacks)
7. Post-sim flush
8. Recursive simulation advance (final step)

### Recursive Scene Advance

The final scene advance in phase 0 selects the frame delta based on the scene's flags and runs the per-scene advance callback. It lazily allocates and caches a render node for the scene (inheriting color, alpha and visibility state from the parent node when the scene's dirty bit is set), then recurses into child scenes through the intrusive child list.

## Frame Context Stack

The frame context stack is a software stack of per-frame render contexts.

**Push** (at tick entry and at each UI tick-and-render call):
1. An 80-byte block (5 x 16 bytes) is copied from the active game scene into a local frame context on the stack
2. The scene's context pointer advances to the next slot
3. The local frame pointer is pushed onto the frame context stack

**Pop** (at function exit):
1. The scene's context pointer steps back one slot
2. The frame context stack is restored to the saved previous pointer

The frame context is 80 bytes (20 dwords). Notable dwords: `[14]` flags (bit 28 = scene pointer changed, bit 29 = HUD display state changed), `[17]` viewport width (float cast to int), `[11]` pointer to the previous-scene context.

## FPS Throttle Logic

The present-and-throttle step performs the D3D present and an optional sleep to hit the configured frame rate target. It always returns `e_gfxOk`, and the frame-end flag is cleared after present.

Timing and FPS use a nanosecond timer converted to milliseconds; the performance-counter path truncates it to 32 bits first. The 12-slot ring spans 11 present intervals, giving `fps = 11000 / (newest_ms - oldest_ms)`. Non-positive spans leave the previous estimate unchanged. Adjacent intervals above 100 ms with FPS >= 20 count as hitches. The full formula, wrap behavior and examples have one owner: [Rendering and presentation](rendering-and-presentation.md#timestamp-ring-and-fps).

**Throttle sleep:**
```c
// Determine target FPS:
if (frame_cap_override_active || !is_singleplayer)
    target_fps = configured_frame_cap;
else
    target_fps = 30;    // singleplayer default when no frame cap override

target_ms = 1000 / target_fps;   // (min 1ms)

if (elapsed_since_last_present < target_ms) {
    if (vsync_mode)
        do { Sleep(0); } while (elapsed < target_ms);   // busy-spin
    else
        Sleep(target_ms - elapsed);                     // one-shot sleep
}
```

6. Call D3D Present / swap buffers
7. Update post-present tick count

## D3D Device Reset

The device reset routine performs an iterative D3D device reset with automatic MSAA quality step-down when the device is lost.

Reset strategy (up to a configured maximum number of attempts):
1. Attempt 1: reset at current quality
2. Attempt 2: reset again; set dirty flags for next-frame recovery
3. Cascading MSAA reductions (each reducing one level if current level > threshold):
   - graphics preset row to level: 8 to 2, 4 to 1, 8 to 1, 3 to 0, 2 to 0, 8 to 0, 4 to 0 (rows of the graphics preset table; that they are multisampling levels is not established)
4. Final attempt after flushing the loading transition

Return values:
- `e_gfxResetDone` (`0x20080005`): the configured number of successful resets was reached, caller treats as reset-complete
- `e_gfxErrorDeviceUnavailable` (`0x2006000A`): device not present, hard bail
- `e_gfxErrorOutofVideoMemory` (`0x20060007`) or `e_gfxErrorUnsupported` (`0x20060009`) keep the cascade going; any other error is returned at once

## Fog-of-War GPU Smoothing

A GPU compute pass smooths the fog-of-war texture each frame. Prerequisites (all must be non-null): the FOW texture array at the current ping-pong pass index, the FOW scene object, and the GFX device.

Execution:
1. Acquire GPU texture slot
2. Bind FOW texture; if not already registered, register it in the scene
3. Set scene texture slot index to 2
4. Write `0.875f` into the appropriate scene parameter slot
5. Bind source texture from the FOW texture array at the current pass index
6. Configure compute dispatch (16 threads, 11 constants)
7. Fire the compute pass named `"FOW Smoothing"` through the scene render graph
