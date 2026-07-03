# Render and Simulation Pipeline

Cross-reference: [game-loop.md](game-loop.md) for the outer `Game__FrameUpdate` 37-phase pipeline that calls into this; [game-state-machine.md](game-state-machine.md) for the `GamePlayState` enum and advance gates.

## Overview

`Game__RenderAndSimTick` is the core per-frame function that orchestrates both simulation advancement and rendering. Called from `Game__FrameUpdate` as:

```c
if (!Game__IsHeadlessMode() && g_bCoreInitOk) {
    // Game__IsHeadlessMode() always returns false in S2C build
    Game__RenderAndSimTick(frame_delta, sim_ticks, g_MovieEncoderActive);
    Game__PostSimTick__FlushDeadActors();
}
```

## Pipeline Stages

`Game__RenderAndSimTick` executes a 20-stage sequence each frame:

```
 1. Platform__IsWindowIconified → early-exit if window is minimized (no tick)
 2. GFXDevice "::OnRender" — acquire GPU lock; exit if GPU not ready
 3. Game__IsHeadlessMode() → always false in S2C build
 4. Multiplayer advance gate:
      Pass if: !CVar_listen || GameState__IsAdvanceReady
            || GameState__IsDropRejoin
            || (GetTickCountMs - last_tick) >= 50ms (timeout fallback)
 5. Scene transition (if scene transition is pending):
      GFX__FlushLoadingTransition → swap to previous scene
      NetSession__SetPendingScene → UIScene__SetDirtyFlags |= 0x2E
 6. Scene__TickUpdate(g_pGameScene)         — drain pending scene item list
 7. Scene__BeginRender / EndRender begin/end pairs
 8. UIScene__RenderFrame(g_UIRenderState)   — UI render pump; on error propagates GFX_ErrorCode
 9. FOW__RenderSmoothingPass()              — fog-of-war GPU smoothing compute pass
10. Frame context push (5-slot OWORD / 80-byte block into per-frame render context)
11. UIScene__TickAndRender(phase=0)         — SIMULATION STEP only
      UIScene__AdvanceSimRecursive(scene, frame_delta_ms, sim_ticks)
12. UIScene__TickAndRender(phase=1)         — RENDER STEP
      builds and submits render list
13. UIScene__PopSceneContext + profiler hooks
14. UIScene__TickAndRender(phase=2)         — POST-RENDER effects
15. Scene__BeginRender / EndRender pairs (second round)
16. Scene__BeginRenderFromPendingState
17. Fade accumulation: clamp UI scene root fade value to [0, 1]
18. if g_MovieEncoderActive: MovieEncoder__AddFrame (async capture)
19. (telemetry tick out-of-range handling)
20. UIScene__SetDirtyFlags / frame-end cleanup
    Scene__PresentAndThrottleFrame → present + vsync/sleep
    If result == e_gfxErrorOutofVideoMemory: UIScene dirty flags queued for next-frame reset
```

## GFX Error Code Enum

`GFX_ErrorCode` — namespace `0x20060xxx`. Registered at startup by `GFX__RegisterErrorCodes`.

**Note:** All error codes are in the `0x20060000` family. The only exception is `e_gfxResetDone` (`0x20080005`), which is the sentinel returned by `GFX__TryResetDevice` when all reset attempts are exhausted.

```cpp
enum GFX_ErrorCode : unsigned int {
    e_gfxOk                                  = 0x20060000,  // success
    e_gfxErrorIdCreationFailed               = 0x20060001,
    e_gfxErrorIdFileNotFound                 = 0x20060002,
    e_gfxErrorIdInvalidFormat                = 0x20060003,
    // 0x20060004 reserved/unused
    e_gfxErrorShaderCompileFailed            = 0x20060005,
    e_gfxErrorFailedToInitialize             = 0x20060006,  // D3DERR_DRIVERINTERNALERROR
    e_gfxErrorOutofVideoMemory               = 0x20060007,  // D3DERR_DEVICELOST; triggers dirty-flags reset
    e_gfxErrorOutofMemory                    = 0x20060008,
    e_gfxErrorUnsupported                    = 0x20060009,
    e_gfxErrorDeviceUnavailable              = 0x2006000A,  // E_FAIL; hard bail (propagated immediately)
    // 0x2006000B unused
    e_gfxErrorWeRequireAdditionalVShaders    = 0x2006000C,
    e_gfxErrorNoHardwareAcceleration         = 0x2006000D,
    e_gfxErrorFailedToInitDueToExclusiveAccess = 0x2006000E,
    e_gfxErrorFailedToInitializeD3D          = 0x2006000F,
    e_gfxErrorBadDriver                      = 0x20060010,
    e_gfxErrorOutOfCacheSpace                = 0x20060011,
    e_gfxErrorD3D11NotFound                  = 0x20060012,
    e_gfxErrorAPIError                       = 0x20060013,
    // 0x20060014..0x20060015 unused
    e_gfxErrorDeviceReferencedExternally     = 0x20060016,

    // Separate sub-namespace — device reset completion sentinel:
    e_gfxResetDone                           = 0x20080005,  // all reset attempts exhausted; treated as success
};
```

Error severity tiers used by callers:
- `e_gfxErrorDeviceUnavailable` (`0x2006000A`): hard bail — propagated immediately up the call stack
- `e_gfxErrorOutofVideoMemory` (`0x20060007`) + `e_gfxErrorFailedToInitialize` (`0x20060006`): soft error — logged, then dirty flags queued for next-frame reset
- `e_gfxOk` (`0x20060000`): normal flow
- `e_gfxResetDone` (`0x20080005`): from `GFX__TryResetDevice` — all attempts exhausted, device reset cycle complete

## Three-Phase Tick Model

`UIScene__TickAndRender` is called three times per frame with a phase argument:

| Phase | Purpose | Key Operations |
|-------|---------|---------------|
| 0 | Simulation only | `UIScene__AdvanceSimRecursive`, physics steps, pending tick list drain, deferred event flush |
| 1 | Render | Child frame traversal, render list finalize and submit |
| 2 | Post-render | Effect layers, render list submit |

All phases share the common path: frame context push/pop, GPU sync, 16-slot child frame loop, and HUD/overlay/modal frame traversal.

### Phase 0 — Simulation Step

The simulation phase performs, in order:

1. Get viewport dimensions
2. Compute sim-to-render scale factors
3. Physics step
4. Per-scene advance callback chain (if scene flags allow)
5. Flush deferred events
6. Drain pending tick list (per-entry tick callbacks)
7. Post-sim flush
8. `UIScene__AdvanceSimRecursive` — final recursive advance

### UIScene__AdvanceSimRecursive

Final sim advance in phase 0. Selects the frame delta based on the scene's flags, then calls the per-scene sim step via the scene's vtable. Lazily allocates/caches a render node for the scene, then recurses into child scenes via the intrusive child linked list.

```c
void __fastcall UIScene__AdvanceSimRecursive(
    __int64      scene,
    unsigned int frame_delta_ms,
    unsigned int sim_ticks
);
```

### UIScene__GetOrCreateRenderNode

Lazily allocates and caches the render graph node for a UI scene. If the scene's dirty bit is set, inherits parent node state (color, alpha, visibility flags) and pushes the per-scene transform/color via the scene vtable.

```c
__int64 __fastcall UIScene__GetOrCreateRenderNode(__int64 scene);
```

## Frame Context Stack

`g_pFrameContextStack` is a software stack of per-frame render contexts.

**Push mechanism** (at `Game__RenderAndSimTick` entry and at each `UIScene__TickAndRender` call):
1. 5-slot OWORD memcpy (80 bytes) from the active game scene into a local `UISceneFrameContext` block on stack
2. The scene's context pointer advances to the next slot
3. Local frame pointer pushed onto the frame context stack linked list

**Pop mechanism** (at function exit):
1. Scene's context pointer decremented back one slot
2. Frame context stack restored to the saved previous pointer

```c
struct UISceneFrameContext {    // 80 bytes (5x OWORD / 20 dwords)
    int dwords[20];
    // Notable fields (by dword index):
    //   [14] flags:
    //       bit 28 = scene pointer changed (GFX present scene mismatch)
    //       bit 29 = HUD display state changed
    //   [17] = viewport width (float cast to int)
    //   [ 4] = packed second pointer field (checked vs previous scene at frame end)
    //   [11] = pointer to previous-scene context
};
// Each stack node: [0] = ptr to 80B UISceneFrameContext, [1] = saved previous stack ptr
```

## FPS Throttle Logic

`Scene__PresentAndThrottleFrame` performs the D3D present and optional sleep to hit the configured frame rate target.

```c
GFX_ErrorCode __fastcall Scene__PresentAndThrottleFrame(__int64 *game_scene, char is_singleplayer);
// Returns e_gfxOk always. Frame-end flag cleared after present.
```

Throttle logic:
1. Compute frame time via monotonic microsecond timer; convert to seconds
2. Write into a 12-slot circular float ring buffer
3. FPS estimate derived from the ring buffer; written to the GFX frame-time stats slot
4. Frame spike detection: if delta > 100 ms and FPS >= 20, compute ms overshoot and accumulate in stats counters
5. Every 60 seconds: flush FPS stats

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

`GFX__TryResetDevice` performs an iterative D3D device reset with automatic MSAA quality step-down when the device is lost.

```c
GFX_ErrorCode __fastcall GFX__TryResetDevice(__int64 state_ptr);
```

Reset strategy (up to `g_GFXResetMaxAttempts` total attempts):
1. Attempt 1: `GFX__AttemptDeviceReset` at current quality
2. Attempt 2: `GFX__AttemptDeviceReset` again; set dirty flags for next-frame recovery
3. Cascading MSAA reductions (each reducing one level if current level > threshold):
   - MSAA8x → 2 samples, MSAA4x → 1, MSAA8x → 1, MSAA3x → 0, MSAA2x → 0, MSAA8x → 0, MSAA4x → 0
4. Final attempt after `GFX__FlushLoadingTransition`

Return values:
- `e_gfxResetDone` (`0x20080005`): attempt count exhausted — caller treats as reset-complete
- `e_gfxErrorDeviceUnavailable` (`0x2006000A`): device not present, hard bail
- `e_gfxErrorOutofVideoMemory` (`0x20060007`) or `e_gfxErrorFailedToInitialize` (`0x20060006`): D3D error, logged

## Fog-of-War GPU Smoothing

`FOW__RenderSmoothingPass` runs a GPU compute pass to smooth the fog-of-war texture each frame.

```c
void __fastcall FOW__RenderSmoothingPass(__int64 a1, __int64 a2, __int64 a3);
```

Pass prerequisites (all must be non-null):
- FOW texture array at the current ping-pong pass index
- FOW scene object
- GFX device

Execution:
1. Acquire GPU texture slot
2. Bind FOW texture; if not already registered, register it in the scene
3. Set scene texture slot index to 2
4. Write `1.0f` into the appropriate scene parameter slot
5. Bind source texture from the FOW texture array at the current pass index
6. Configure compute dispatch (16 threads, 11 constants)
7. Fire compute pass named `"FOW Smoothing"` through the scene render graph
