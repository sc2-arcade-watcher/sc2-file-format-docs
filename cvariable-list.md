# CVariable List

> Observed on S2C 5.0.15.96921. Type, default and scope values are those registered by the client at start-up;
> descriptions are inferred from use and may be incomplete.

Registered engine variables ("CVars"), grouped by function. A CVar can be set on the command line
(`-name value`) or in a `Variables.txt` file.

## Conventions

- **Type**: `bool`, `int`, `float`, `string`, or `enum` (enums accept named values, e.g. `GraphicsApi`
  takes `"d3d9"`, `"d3d11"`). An em dash in the Default column means no default is registered.
- **Scope**: `1` = local (stored per machine), `2` = account (stored with the account's variables).
  Tables without a Scope column follow the scope given for the category above (headings state it where mixed).

## Variables by Category

| Category | Count | Scope | Section |
|----------|-------|-------|---------|
| Window / Display | 14 | mostly local | [Window / Display](#window--display--detailed-analysis) |
| Graphics | 28 | local | [Graphics](#graphics--detailed-analysis) |
| Rendering / VFX | 56 | local | [Rendering / Visual Effects](#rendering--visual-effects--detailed-analysis) |
| Sound / Audio | 37 | 21 account | [Sound / Audio](#sound--audio--detailed-analysis) |
| Voice Chat | 16 | local | [Voice Chat](#voice-chat--detailed-analysis) |
| UI / Accessibility | 37 | 27 account | [UI / Accessibility](#ui--accessibility--detailed-analysis) |
| Mouse / Keyboard | 24 | mixed | [Mouse / Keyboard](#mouse--keyboard--detailed-analysis) |
| Replay / Recording | 34 | mostly local | [Replay / Recording](#replay--recording--detailed-analysis) |
| Network / Multiplayer | 31 | mixed | [Network / Multiplayer](#network--multiplayer--detailed-analysis) |
| Localization | 8 | local | [Localization](#localization--detailed-analysis) |
| Account / Profile | 31 | 20 account | [Account / Profile](#account--profile--detailed-analysis) |
| Game / Match | 32 | local | [Game / Match Settings](#game--match-settings--detailed-analysis) |
| SC2API / Feature Layer | 20 | local | [SC2API / Feature Layer](#sc2api--feature-layer--detailed-analysis) |
| Server / Headless | 10 | local | [Server / Headless Mode](#server--headless-mode--detailed-analysis) |
| Logging | 30 | local | [Logging](#logging--detailed-analysis) |
| Debug / Break | 42 | local | [Debug / Break Flags](#debug--break-flags--detailed-analysis) |

---

## Server / Headless Mode — Detailed Analysis

10 CVars controlling headless boot, threading, checksum validation, and cache pre-population.

### Headless Boot Optimization

| Name | Type | Default | Function |
|---|---|---|---|
| `headlessNoRender` | bool | false | Suppress all rendering in headless mode — no GFX device calls, no present. |
| `headlessNoActors` | bool | false | Skip actor system initialization — actors are visual-only, unnecessary for headless sim |
| `headlessReduceMemory` | bool | false | Reduce memory allocations for headless (smaller pools, skip visual asset buffers) |

The `headlessNo*` trio works together: a fully headless server enables all three to minimize
CPU/memory footprint. `headlessNoRender` alone is sufficient for "headless with actors" (the
actor system drives animation state for replay/observation, even without rendering).

### Threading Control

| Name | Type | Default | Function |
|---|---|---|---|
| `ForceST` | bool | false | Force single-threaded mode — disable all worker threads |
| `useThreads` | bool | false | Enable worker threads for parallel task dispatch |

`ForceST` and `useThreads` are opposite-polarity controls.

### Simulation & Cache

| Name | Type | Default | Function |
|---|---|---|---|
| `pregamerender` | bool | false | Enable rendering during pre-game load phase (loading screen visuals) |
| `DetailedChecksumming` | bool | false | Enable detailed per-frame simulation checksums (for desync debugging) |
| `PrePopulateCache` | bool | false | Pre-populate asset cache at startup instead of lazy-loading |
| `diskStreamingTest` | bool | false | Enable disk streaming test mode (benchmarks I/O throughput) |
| `instancedVariables` | bool | false | Enable per-instance CVariable isolation (for multi-instance servers) |

`instancedVariables` is architecturally significant: when true, each server instance gets its own
CVariable registry copy, preventing cross-instance state leakage in multi-instance deployments.

---

## Logging — Detailed Analysis

25 `Log*` bool CVars control individual log output channels, plus 5 `disable*` CVars for
subsystem-level suppression. The Log* CVars toggle the corresponding log output channel at runtime when changed.

### Log Channel CVars (default=false unless noted)

| Name | Default | Channel |
|---|---|---|
| `LogActorMovie` | false | Actor/movie events |
| `LogAndy` | false | Developer: Andy (Blizzard) |
| `LogBob` | false | Developer: Bob (Blizzard). Note: registered as `"LogBob "` with trailing space in some builds |
| `LogContentAlerts` | false | Content pipeline alerts |
| `LogContentNotes` | false | Content pipeline notes |
| `LogDave` | false | Developer: Dave (Blizzard) |
| `LogGalaxyVerboseAssertion` | **true** | Verbose Galaxy script assertion logging |
| `LogMove` | false | Unit movement / pathfinding |
| `LogPCG` | false | Procedural content generation |
| `LogScott` | false | Developer: Scott (Blizzard) |
| `LogSystemInfo` | **true** | System information (hardware, OS) at startup |
| `LogGFX` | false | Graphics/GFX device operations |
| `LogSHAD` | **true** | Shader compilation and loading |
| `LogIME` | **true** | Input Method Editor (CJK text input) |
| `LogUI` | **true** | UI framework events |
| `LogXML` | **true** | XML parsing (layout files, data files) |
| `LogUSER` | **true** | User-level events |
| `LogTextError` | **true** | Text rendering errors |
| `LogAnimLog` | **true** | Animation system log |
| `LogStateGroupLog` | **true** | State group transitions |
| `LogLanguageError` | **true** | Localization/language errors |
| `LogDebugTraceEBA` | **true** | Debug trace for EBA (Event-Based Architecture) |
| `LogLocalityFail` | **true** | Locality check failures (threading) |
| `LogCutscenes` | **true** | Cutscene playback events |
| `LogScri` | **true** | Script (Galaxy) runtime events |

**Default pattern:** developer-named channels (`LogAndy`, `LogBob`, `LogDave`, `LogScott`) and
gameplay channels (`LogMove`, `LogPCG`, `LogActorMovie`) default to **false** — they're
developer-specific debug channels. Infrastructure channels (`LogUI`, `LogXML`, `LogSHAD`,
`LogAnimLog`, etc.) default to **true** — they capture errors and warnings that any developer
needs to see.

### Subsystem Disable CVars

| Name | Default | Function |
|---|---|---|
| `disableAllLogging` | false | Master kill switch — suppress all LogOutput writes |
| `disableDeferredActor` | false | Disable deferred actor instantiation (force synchronous) |
| `disableStatTracking` | false | Disable runtime statistics collection |
| `disableAutoReloadStyles` | false | Disable hot-reload of UI style files |
| `disableAutoReloadUI` | false | Disable hot-reload of UI layout files |

The `disableAutoReload*` pair is notable: the engine watches UI layout
and style files for changes and hot-reloads them — these CVars suppress that filesystem
watcher, useful for profiling or when file system events cause spurious reloads.

---

## Debug / Break Flags — Detailed Analysis

31 CVars controlling assertion behavior, debug overlays, animation debugging, trigger debugging,
statistics, and effect visualization.

### Assertion & Break Control

| Name | Type | Default | Function |
|---|---|---|---|
| `breakOnError` | bool | false | Break into debugger on assertion errors (assertion failures). |
| `breakOnFatalError` | bool | false | Break on fatal errors (before crash dump) |
| `breakOnAIError` | bool | false | Break on AI script errors |
| `breakOnOrderSpam` | bool | false | Break when order queue spam is detected (order-queue spam guard) |
| `breakOnStart` | bool | false | Break at process startup — for attach-before-init debugging |

The `breakOn*` family gates `__debugbreak()` calls at different severity levels. They're
checked inside the assertion handler chain: `breakOnFatalError` fires before the crash dump
writer, `breakOnError` fires on non-fatal assertions, and `breakOnAIError` / `breakOnOrderSpam`
are domain-specific filters.

### Debug Visualization

| Name | Type | Default | Function |
|---|---|---|---|
| `debugMode` | int | 0 | Master debug visualization level (0=off, higher=more overlays); 20+ consumers across rendering/physics/game loop |
| `debugshowvision` | int | — | Show vision/fog-of-war debug overlay |
| `screenhittest` | bool | false | Show screen-space hit-test regions under cursor |
| `showShadowBox` | bool | false | Render shadow volume bounding boxes |
| `ActorDebugSiteOps` | bool | false | Log actor site operation debug output |
| `actorphysics` | bool | false | Show actor-level physics debug  |

### Animation Debug Cluster (6 CVars)

| Name | Default | Function |
|---|---|---|
| `debugAnimations` | false | Master toggle: show animation debug overlays |
| `debugAnimationControllers` | false | Show animation controller state |
| `debugAnimationControllerNames` | false | Show controller names on-screen |
| `debugAnimationNames` | false | Show animation clip names per unit |
| `debugAnimationFrameRects` | false | Show frame bounding rectangles |
| `debugAnimationLastEvent` | false | Show last animation event fired |

`debugAnimations` is the master; the others provide
progressive detail when enabled alongside it.

### State Group Debug (2 CVars)

| Name | Default | Function |
|---|---|---|
| `debugStateGroups` | false | Show state group transitions (Actor state machine) |
| `debugStateGroupFrameRects` | false | Show frame rects for state group transitions |

### Trigger & Script Debug

| Name | Type | Default | Function |
|---|---|---|---|
| `trigdebug` | bool | false | Enable Galaxy trigger debug mode (step-through) |
| `trigdebugsession` | bool | false | Enable trigger debug session recording |
| `printallresponse` | bool | false | Print all trigger response evaluations to log |
| `CrashTest` | bool | false | Deliberately crash the process (for crash-dump testing) |

### Performance Statistics

| Name | Type | Default | Function |
|---|---|---|---|
| `perfLoggingMode` | int | — | Performance logging verbosity mode |
| `statsVerbosity` | int | — | Statistics output verbosity level |
| `statsWorkFactor` | int | — | Work-factor scaling for statistics collection |
| `statsBlockSize100k` | int | 1 | Statistics block size in 100K units (default: 100K) |
| `restartloops` | int | 0 | Restart-loop counter (for automated stress testing) |

### Visualize* Effect Debug (11 CVars + 2 master controls)

The `Visualize*` CVars render game-logic effects as on-screen overlays.

| Name | Function |
|---|---|
| `VisualizePerGameLoop` | Visualize per-game-loop effect ticks |
| `VisualizePerFrame` | Visualize per-frame effect ticks |
| `VisualizeShowBearings` | Show unit facing/bearing vectors |
| `VisualizeUnitRadius` | Show unit collision radius circles |
| `VisualizeRevealers` | Show vision revealer areas |
| `VisualizeEffectsCreatePersistent` | Visualize persistent effect creation |
| `VisualizeEffectsDamage` | Visualize damage effect application |
| `VisualizeEffectsDestroyHealer` | Visualize healer destruction effects |
| `VisualizeEffectsDestroyPersistent` | Visualize persistent effect destruction |
| `VisualizeEffectsEnumArea` | Visualize area-of-effect enumeration |
| `VisualizeEffectsTeleport` | Visualize teleport effects |
| `visualizeeffectsall` | **Master toggle**: enable all effect visualizations |
| `visualizeeffectsduration` | Duration (seconds) each visualization persists on screen (float, default 1.0) |
| `FilePanelVersionDetails` | Show file version details in editor panel (bool, default false) |

---

## Window / Display — Detailed Analysis

14 CVars controlling window placement, display mode, resolution, vsync, and refresh rate. The
platform layer pushes OS window state into several of these, and the graphics validation pipeline
reads and rewrites them during mode changes.

### Display Mode & Resolution

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `displaymode` | int | 2 | 1 | Display mode: 0=fullscreen, 1=windowed, 2=fullscreen-windowed (borderless); mapping from static reading, not live-verified |
| `windowstate` | int | 1 | 1 | Window state: 0=fullscreen, 1=windowed |
| `windowheight` | int | 768 | 1 | Window height when in windowed mode |
| `windowwidth` | int | 1024 | 1 | Window width when in windowed mode |
| `windowx` | int | — | 1 | Window X position (no default — OS-determined) |
| `windowy` | int | — | 1 | Window Y position |
| `height` | int | 1200 | 1 | Display render height (fullscreen/borderless native resolution) |
| `width` | int | 1600 | 1 | Display render width |
| `bitdepth` | int | 32 | 1 | Display bit depth (32-bit = D3D11 standard R8G8B8A8) |

**Two resolution pairs.** `height`/`width` (1600×1200) is the render resolution used in
fullscreen and borderless modes. `windowheight`/`windowwidth` (1024×768) is the window size
when in windowed mode. The engine reads both pairs
and applies the correct one based on `displaymode`.

### Display Behavior

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `vsync` | bool | false | 1 | Vertical sync — locks present to monitor refresh |
| `refreshrate` | int | — | 1 | Target refresh rate in Hz |
| `allowwindowrestore` | bool | false | **2** | Allow window position/size restore on launch (account-scoped; **UI-bound** to `AllowWindowRestoreCheckBox`) |
| `alttabdisabled` | bool | false | **2** | Disable Alt+Tab window switching (account-scoped; **UI-bound** to `AltTabDisableCheckBox`) |

`allowwindowrestore` and `alttabdisabled` are the only two Window CVars with **scope 2**
(account scope) — they persist per-account rather than per-machine, meaning they're stored in
the account-level `Variables.txt` not the local one.

### Display change behavior

When the user changes resolution or display mode, the engine reads the CVars, pushes the values
into the renderer and schedules a device reset for the next frame. The new settings are first
validated against GPU capabilities (VRAM, refresh rate support) before being committed, the same
pattern as the graphics safety check ([graphics-safety-check.md](graphics-safety-check.md)).
`windowstate` is written back from the OS window placement (minimized is skipped, maximized and
normal are recorded). `allowwindowrestore` and `alttabdisabled` are bound to checkboxes in the
User Interface and Keyboard option panels.

---

## Graphics — Detailed Analysis

**VRAM override.** `forceVRAMDedicatedMB` / `forceVRAMSharedMB` (int, MB; 0 = off) replace the
adapter's reported dedicated / shared VRAM and log `VRAM Override Variables: Dedicated [%dMB] Shared [%dMB]`.
Under Remote Desktop the remote display adapter reports little VRAM, so SC2 reduces its graphics
settings and shows the "graphics settings were reduced because your system is low on video memory"
dialog; passing `-forceVRAMDedicatedMB 2048` on the command line avoided the dialog.

28 CVars controlling the GFX device, texture streaming, frame rate, VRAM budget, and
shader/adapter overrides.

### GFX Device & API

| Name | Type | Default | Function |
|---|---|---|---|
| `GraphicsApi` | enum | — | GFX API selection: `"d3d9"`, `"d3d11"`, etc.. — **no `"Stub"` string** reachable via CVar; Stub (index 5) must be forced at runtime |
| `gamma` | float | 1.0 | Display gamma power curve; the engine builds a 256-entry gamma ramp from it |
| `d3dcrashdump` | bool | false | Write a D3D crash dump on device-lost / present failure |
| `d3ddevicerebootonerror` | bool | false | Attempt automatic device reboot on D3D error (vs hard abort) |
| `noshaders` | bool | false | Disable all shader compilation — fall back to fixed-function (if supported) |
| `noVRAMuploads` | bool | false | Suppress texture/buffer uploads to GPU VRAM (debug: CPU-only rendering path) |
| `storeResourcesInClient` | bool | false | Keep GPU resource copies in client system RAM (enables CPU readback at cost of memory) |
| `stubDeviceDefaultMemorySize` | int | 0 | Default memory size for the Stub GFX device (0 = minimal) |
| `forceAdapter` | int | — | Force GPU adapter index (for multi-GPU systems — 0=primary, 1+=secondary) |
| `TestDriverOutOfDate` | bool | false | Simulate "driver out of date" condition for testing the upgrade dialog  |
| `retryResolution` | bool | false | Retry display mode at a lower resolution on failure  |
| `silentUnrecognizedPresentFailure` | bool | false | Suppress error dialogs for unrecognized D3D Present() failure codes |

### Quality Settings

| Name | Type | Default | Function |
|---|---|---|---|
| `graphicsQuality` | string | — | Quality preset name; validated at startup against a 13-preset table, see [graphics-safety-check.md](graphics-safety-check.md) |
| `texturesQuality` | string | — | Texture quality preset; validated alongside `graphicsQuality` |

### Texture Streaming Budget

| Name | Type | Default | Function |
|---|---|---|---|
| `texturePagefileSizeMB` | int | 256 | Texture pagefile disk cache size in MB |
| `texturePagefileVMLimitMB` | int | 2560 | Virtual memory limit for texture pagefile (2.5 GB cap) |
| `streamingTextureBufferSize` | int | 5242880 | Streaming read buffer size in bytes (5 MB) |
| `textureCompression` | bool | false | Enable GPU texture compression (BC/DXT) at load time |
| `TextureStreamMaxMips` | int | — | Max mipmap levels to stream |
| `TextureStreamMaxWidth` | int | — | Max texture width to stream |
| `texspace` | int | — | Texture address space budget |
| `texspace64` | int | — | 64-bit texture address space budget |
| `forceResourceCacheSizeMB` | int | — | Override the automatic resource cache size (in MB) |

The texture streaming pipeline uses a three-tier budget: `streamingTextureBufferSize` (5 MB)
controls the I/O read buffer, `texturePagefileSizeMB` (256 MB) is the disk cache, and
`texturePagefileVMLimitMB` (2560 MB = 2.5 GB) caps the virtual address space committed. The
`TextureStreamMax*` CVars cap the streamed mip count and texture dimensions.

### VRAM Override

| Name | Type | Default | Function |
|---|---|---|---|
| `forceVRAMDedicatedMB` | int | — | Override detected dedicated VRAM (MB) — for testing quality presets on different hardware |
| `forceVRAMSharedMB` | int | — | Override detected shared VRAM (MB) |

These feed the GPU capability tier, which uses VRAM plus vendor/device ID and drives quality preset
selection in the graphics safety check; see [graphics-safety-check.md](graphics-safety-check.md).

### Frame Rate

| Name | Type | Default | Function |
|---|---|---|---|
| `frameratecap` | int | — | In-game frame rate cap (no default = uncapped) |
| `frameratecapGlue` | int | 60 | Menu/loading screen frame rate cap (60 fps — saves power/heat in menus) |
| `softwarecursor` | bool | false | Force software cursor rendering (vs hardware cursor via `SetCursor`) |

The split between `frameratecap` (uncapped in-game) and `frameratecapGlue` (60 fps in menus) is
a power-saving design: menus don't need high frame rates, and capping them reduces GPU load,
thermals, and fan noise when the user is browsing lobbies or replays.

---

## Rendering / Visual Effects — Detailed Analysis

The 56 CVars in the [Rendering / Visual Effects](#rendering--visual-effects) catalog control
post-processing, model/shader loading, physics debug visualization, particle/ribbon rendering,
hit-testing, and stereoscopic 3D. All default to `false` / `0` / safe-neutral float values
(scope 1 = local scope, never persisted to account).

### Post-processing: Depth of Field & SSAO

| Name | Type | Default | Function |
|---|---|---|---|
| `bokeh` | bool | false | Toggles screen-space bokeh depth-of-field post-processing |
| `bokeh_debug` | int | 0 | DOF debug visualization level (0=off, higher=more overlays) |
| `bokeh_focallength` | float | 0.0222 | Camera focal length for DOF circle-of-confusion calculation |
| `ssaoradius` | float | 0.6 | SSAO sampling hemisphere radius |
| `ssaolimit` | float | 0.05 | SSAO minimum occlusion threshold |
| `detailSSAO` | bool | false | Enable high-detail (close-range) SSAO pass |
| `debugssao` | bool | false | Render SSAO buffer as fullscreen debug overlay |
| `occluPower` | float | 2.0 | Occlusion intensity exponent (higher = darker crevices) |
| `detailocclupower` | float | 16.0 | Detail SSAO occlusion intensity (much higher = fine-grain darkening) |
| `fullocclu` | float | 0.05 | Full-scale SSAO occlusion floor |
| `nocclu` | float | 0.6 | No-occlusion fallback radius (when SSAO is disabled or unavailable) |
| `detailssaofullocclu` | float | — | Detail-pass occlusion floor |
| `detailssaonoocclu` | float | 0.03 | Detail-pass no-occlusion fallback |
| `detailssaoradius` | float | 0.02 | Detail-pass sampling radius (much smaller than main `ssaoradius`) |

The SSAO subsystem runs two passes when `detailSSAO` is enabled: a main pass at `ssaoradius`
(0.6) with `occluPower` (2.0), and a detail pass at `detailssaoradius` (0.02) with
`detailocclupower` (16.0). The detail pass targets close-up crevice darkening — its much
smaller radius and much higher power produce fine-grain occlusion that the main pass misses.
The `*fullocclu` / `*noocclu` pairs set floor/ceiling per pass.

### M3 Model / Shader Pipeline

| Name | Type | Default | Function |
|---|---|---|---|
| `MTRender` | bool | false | Enable multithreaded rendering — submits render commands from worker threads |
| `preloadModelShaders` | bool | false | Preload all M3 model shaders during map load instead of on-demand compilation |
| `logshaderpreload` | bool | false | Log shader preload progress to the output channel |
| `preloadNoThrottle` | bool | false | Disable frame-time throttling during shader preload (faster load, longer stalls) |
| `preloadToGPU` | bool | false | Upload preloaded shaders directly to GPU VRAM (vs staging in system RAM) |
| `AnimSkipCount` | int | 8 | Animation frames to skip per render frame (LOD: higher = cheaper distant anims) |

**M3 monitor** — a model-loading health check system. When `m3monitor` is enabled, the engine
re-validates loaded M3 model/shader combinations and retries on failure:

| Name | Type | Default | Function |
|---|---|---|---|
| `m3monitor` | bool | false | Enable M3 model/shader validation monitoring |
| `m3monitorretries` | int | 4 | Max retry count on M3 validation failure |
| `m3monitorretrydelay` | float | 0.5 | Delay (seconds) between retries |

### Render Feature Toggles

| Name | Type | Default | Function |
|---|---|---|---|
| `wireframe` | bool | false | Wireframe rendering mode (edges only, no fill) |
| `batching` | bool | false | Draw-call batching — merges compatible render commands to reduce API overhead |
| `lensFlares` | bool | false | Render lens flare effects (→ M3 section `LFLR`, type `M3_LFLR_v3` 152 B) |
| `lensFlareProxies` | bool | false | Use proxy geometry for lens flare occlusion queries (cheaper than per-pixel) |
| `projectors` | bool | false | Projector rendering — projected textures/shadows (→ M3 `PROJ`, type `M3_PROJ_v5` 388 B) |
| `newSplatsDebug` | bool | false | Debug overlay for the splat-texture decal system |
| `localspec` | bool | false | Local specular lighting debug visualization |
| `globalambientenvironment` | bool | false | Global ambient environment box visualization |

### Stereoscopic 3D

| Name | Type | Default | Function |
|---|---|---|---|
| `stereoEnable` | bool | **true** | Enable stereoscopic 3D rendering (left/right eye viewports) |
| `stereoConv` | float | 50.0 | Stereo convergence distance (world units to zero-parallax plane) |
| `stereoSep` | float | 25.0 | Inter-ocular separation (world units) |

Note `stereoEnable` defaults to **true** — the feature is conditionally compiled/activated
elsewhere (likely gated by GPU stereo driver detection).

### Particle / Ribbon Systems

| Name | Type | Default | Function |
|---|---|---|---|
| `legacyParticles` | bool | false | Use legacy (CPU-side) particle path (→ M3 `PAR_`, type `M3_PAR_v24` 1496 B) |
| `legacyRibbons` | bool | false | Use legacy ribbon trail path (→ M3 `RIB_`, type `M3_RIB_v9` 760 B) |
| `legacySplineRibbons` | bool | false | Use legacy spline-ribbon interpolation (→ M3 `SRIB` sub-records of `RIB_`) |
| `accurateParticles` | bool | false | High-precision particle simulation (more expensive, fewer LOD shortcuts) |
| `amdUseParticleInstancing` | bool | false | AMD GPU-specific particle instancing path (avoids draw-call overhead on GCN) |

The `legacy*` CVars switch between the modern GPU-accelerated particle/ribbon pipeline and the
older CPU-side path. The modern path uses compute-shader dispatch; the legacy path iterates
records on the CPU using the `M3_PAR_v24` / `M3_RIB_v9` field layouts directly. When debugging
particle issues, enabling `legacyParticles` forces the CPU path where values are inspectable.

### Physics Debug Visualization

All physics CVars are debug overlays — they render collision geometry, contact points, and force
volumes as wireframe shapes over the game world. All default to `false`.

| Name | Type | Default | Function |
|---|---|---|---|
| `physics` | bool | false | Master toggle: render all physics debug geometry |
| `physicsMouse` | bool | false | Highlight physics body under mouse cursor |
| `physicsPerf` | bool | false | Physics performance stats overlay |
| `collidables` | bool | false | Render collidable body bounding shapes |
| `contacts` | bool | false | Render active contact points (collision normals + penetration) |
| `joints` | bool | false | Render joint constraints (→ M3 `PHYJ`, type `M3_PHYJ_v0` 180 B) |
| `explosions` | bool | false | Render explosion blast radii |
| `forcefields` | bool | false | Render force field volumes (→ M3 `FOR_`, type `M3_FOR_v2` 104 B) |
| `walkable` | bool | false | Render walkable terrain overlay (pathing mesh) |
| `waterBox` | bool | false | Render water volume boundaries |

### Hit-Test / Collision Volumes

| Name | Type | Default | Function |
|---|---|---|---|
| `hitTestTight` | bool | false | Render tight hit-test volumes (→ M3 `SSGS`, type `M3_SSGS_v1` 108 B — cuboid/sphere/cylinder) |
| `hitTestFuzzy` | bool | false | Render fuzzy (expanded) hit-test regions |
| `attachmentVolumes` | bool | false | Render attachment point volumes (→ M3 `ATVL`, type `M3_ATVL_v0` 116 B) |

### Render State Management

| Name | Type | Default | Function |
|---|---|---|---|
| `forceStateCaching` | bool | false | Force D3D render-state caching (skip redundant state changes) |
| `useCachedStates` | bool | false | Use the cached render-state path (vs always-set) |
| `noResets` | bool | false | Skip render-state resets between draw calls (dangerous — can cause artifacts) |
| `terrainResetDelay` | int | 300 | Frames to delay before resetting terrain render state (300 = ~5 sec at 60 fps) |

---

## Sound / Audio — Detailed Analysis

37 CVars. The sound subsystem is the **heaviest user of scope 2** (account scope) — 21 of 37
CVars persist per-account, reflecting that audio preferences are personal settings. Volume CVars
(`musicvolume`, `soundeffectsvolume`, `soundambiencevolume`, `sounduivolume`) receive their
default float values from engine-wide defaults at start-up.

### Channel Toggles (scope 2 — account-scoped)

| Name | Type | Default | Function |
|---|---|---|---|
| `sound` | bool | **true** | Master sound toggle |
| `soundeffects` | bool | **true** | Sound effects (combat, abilities) |
| `soundambience` | bool | **true** | Ambient environment sounds |
| `soundherds` | bool | false | Herd sounds (critter groups) |
| `soundresponses` | bool | false | Unit voice responses |
| `soundvoices` | bool | **true** | Unit voice lines |
| `soundui` | bool | **true** | UI interaction sounds |
| `soundglobal` | bool | false | Global sound effects (not positional) |
| `soundmovement` | int | 1 | Unit movement sound level (0=off, 1=normal) |
| `sounderrors` | bool | false | Play error notification sounds |
| `music` | bool | **true** | Music playback |
| `MusicContinuous` | bool | false | Continuous music mode (no silence between tracks) |
| `alternateclock` | bool | false | Use alternate timing clock for audio sync |

### Volume Controls (scope 2, float)

| Name | Default | Function |
|---|---|---|
| `mastervolume` | 1.0 | Master volume multiplier |
| `musicvolume` | engine default | Music volume — default from engine defaults |
| `soundeffectsvolume` | engine default | SFX volume — default from engine defaults |
| `soundambiencevolume` | engine default | Ambience volume — default from engine defaults |
| `sounduivolume` | engine default | UI sound volume — default from engine defaults |
| `soundvoicesvolume` | 1.0 | Voice volume |
| `recordVolume` | 1.0 | Recording output volume  |
| `AlertFadeSound` | 0.3 | Alert fade-out duration in seconds (**scope 2**) |

### Audio Engine Configuration (scope 1 — local)

| Name | Type | Default | Function |
|---|---|---|---|
| `soundheadphonemode` | bool | false | Enable headphone virtualization |
| `reverb` | bool | false | Enable environmental reverb |
| `soundchannels` | int | 128 | Max simultaneous sound channels |
| `speakermode` | enum | — | Speaker configuration (custom parse fn) |
| `soundoutput` | string | — | Output device name |
| `soundprovider` | string | — | Audio API provider |
| `altsoundtrack` | string | — | Alternative soundtrack path |
| `SoundQuality` | int | — | Sound quality preset |
| `SoundAutoDetectCPUCoreCount` | int | — | CPU core count for audio thread allocation |
| `DisableSound` | bool | false | Completely disable audio subsystem |
| `SoundFormat` | enum | — | Audio format (custom parse fn) |
| `SoundResampler` | enum | — | Resampling algorithm (custom parse fn) |
| `SoundSampleRate` | int | 44100 | Output sample rate (44.1 kHz standard) |
| `SoundBlockAlign` | int | 4096 | Audio buffer block alignment (4 KB) |
| `SoundDecodeBufferTime` | int | 800 | Decode buffer time in ms |
| `SoundStreamBufferSize` | int | 0 | Streaming buffer size (0 = auto) |

---

## Voice Chat — Detailed Analysis

16 CVars, all **scope 1** (local scope). Voice chat settings are device-specific (microphone,
output device) so they don't persist per-account.

| Name | Type | Default | Function |
|---|---|---|---|
| `voicechat` | bool | false | Master voice chat toggle |
| `voiceagc` | bool | false | Automatic gain control |
| `voicechatmode` | int | 1 | Voice activation mode (0=open mic, 1=push-to-talk) |
| `voicechatinput` | string | — | Input device name |
| `voicechatoutput` | string | — | Output device name |
| `voicechatinputgain` | float | 1.0 | Microphone input gain |
| `voicechatoutputgain` | float | 1.0 | Speaker output gain |
| `voicechatmicboost` | bool | false | Hardware microphone boost |
| `voicechatfademusic` | float | — | Music fade level during voice (0.0–1.0) |
| `voicechatfadesound` | float | 0.25 | Sound effect fade during voice (25% volume) |
| `voicechatptthotkey` | string | — | Push-to-talk hotkey binding |
| `voicechatpttsound` | bool | false | Play sound on PTT activation/deactivation |
| `voicechatprovider` | string | `"DirectSound"` | Audio API for voice (DirectSound, WASAPI, etc.) |
| `voicechatsensitivity` | float | 0.5 | Voice activation sensitivity threshold |
| `voicechatsoftwaremute` | bool | false | Software mute (vs hardware mute) |
| `voicechattoast` | bool | false | Show toast notification on voice events |

---

## UI / Accessibility — Detailed Analysis

37 CVars. The UI category has two distinct clusters 
- Gameplay UI options (`gametooltips`, `showalerts`, `buildgridhint`, `showcurrentordermodel`,
  `showunitpoints`, `showworkerstatus`, `simplecommandcard`, `selectallconjoined`,
  `selectuncontrolable`, `controlgroupmode`, `camerafollow`, `displayunitstatus`,
  `displayflyerhelper`) are account-scoped and may influence game state handling.
- The remainder are pure UI preferences.

### Color / Accessibility (scope 2 — account-scoped)

| Name | Type | Default | Function |
|---|---|---|---|
| `colorblind` | bool | false | Enable colorblind mode (adjusts all team colors) |
| `teamcoloredlifestatus` | bool | false | Color life bars by team color  |
| `unitcolorstyle` | int | — | Unit color rendering style |
| `AdditionalTeamColor` | bool | false | Show additional team color indicators |

**Color override block** — 10 CVars (all int, scope 2) for per-relationship color
customization. The `*colorblind*` variants are used when `colorblind` is enabled:

| Name |
|---|
| `overridecolorally` |
| `overridecolorblindally` |
| `overridecolorblindhostile` |
| `overridecolorblindneutral` |
| `overridecolorblindself` |
| `overridecolorblindselfminimap` |
| `overridecolorhostile` |
| `overridecolorneutral` |
| `overridecolorself` |
| `overridecolorselfminimap` |

### Gameplay UI 

| Name | Type | Default | Function |
|---|---|---|---|
| `gametooltips` | bool | **true** | Show game tooltips on hover |
| `showalerts` | bool | false | Show alert notifications |
| `buildgridhint` | bool | false | Show build grid placement hints |
| `showcurrentordermodel` | bool | false | Show ghost model of current order target |
| `showunitpoints` | bool | false | Show unit hit points numerically |
| `showworkerstatus` | bool | false | Show worker idle/mining status |
| `simplecommandcard` | bool | false | Simplified command card layout |
| `displayunitstatus` | enum | — | Unit status display mode (custom parse fn) |
| `displayflyerhelper` | enum | — | Flyer helper display mode (custom parse fn) |

### General UI (scope 2 unless noted)

| Name | Type | Default | Function |
|---|---|---|---|
| `subtitles` | bool | false | Show subtitles for voice lines |
| `profanityfilter` | bool | false | Enable profanity filter in chat |
| `Teen` | bool | false | Teen content filter |
| `tipnotificationshidden` | bool | false | Hide tip notifications |
| `tickedunitstatus` | bool | false | Ticked unit status bars  |
| `chattimestamps` | bool | false | Show timestamps in chat |
| `displayreplaytime` | bool | **true** | Show elapsed time in replays |
| `gluetheme` | int | 26 | UI theme index (26 = current Void theme) |
| `devchinamoderation` | bool | false | CN/Netease content moderation  |
| `browserDialog` | bool | false | Show browser dialog (scope 1) |
| `browserWhitelist` | bool | false | Enable URL whitelist for embedded browser (scope 1) |
| `browserDebugAnchorRect` | bool | false | Debug anchor rects in embedded browser  |
| `CanDisableTreeViewRedraw` | bool | false | Allow disabling TreeView redraw (editor, scope 1) |

---

## Mouse / Keyboard — Detailed Analysis

24 CVars. Scroll/sensitivity CVars are scope 1 (device-specific); gameplay bindings
(`quickcastmode`, `hotkeyprofile`, `camerafollow`) are scope 2 (account-scoped).

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `mousesensitivity` | float | 0.5 | 1 | Mouse pointer sensitivity multiplier |
| `mousescrollenabled` | bool | false | 2 | Enable mouse-edge scrolling |
| `mousescrollspeed` | int | — | 1 | Mouse scroll speed |
| `mousewheelzoomenabled` | bool | false | 2 | Enable mouse wheel zoom |
| `mouseoverridesensitivityenabled` | bool | **true** | 2 | Override OS mouse sensitivity |
| `reducemouselagenabled` | bool | false | 1 | Reduce mouse input lag (raw input mode) |
| `dragscrollinverted` | bool | false | 2 | Invert drag-scroll direction |
| `dragscrollspeed` | int | 20 | 1 | Drag-scroll speed |
| `keyboardscrollspeed` | int | 20 | 1 | Keyboard scroll speed |
| `enablefunctionkeys` | bool | **true** | 2 | Enable F1–F12 function keys |
| `winkeydisabled` | bool | false | 2 | Disable Windows key |
| `systemutilitykeysdisabled` | bool | false | 2 | Disable system utility keys (Alt+Tab, etc.) |
| `swapctrlcmd` | bool | false | 2 | Swap Ctrl/Cmd keys (macOS legacy) |
| `quickcastmode` | int | — | 2 | Quick-cast mode (0=off, 1=on, 2=with indicator) |
| `hotkeyprofile` | string | `"0_Default"` | 2 | Active hotkey profile name |
| `IgnoreHotkeyConflicts` | bool | false | 2 | Suppress hotkey conflict warnings |
| `KeyGridLocaleId` | string | `"04090409"` | 1 | Keyboard grid locale (LCID pair: primary+sub) |
| `cursorscale` | float | 1.0 | 1 | Cursor size multiplier |
| `cursorconfinemode` | int | — | 1 | Cursor confinement mode |
| `selectallconjoined` | bool | false | 2 | Select all conjoined units  |
| `selectuncontrolable` | bool | false | 2 | Allow selecting uncontrollable units  |
| `controlgroupmode` | int | — | 2 | Control group behavior mode  |
| `camerafollow` | bool | false | 2 | Camera follows selected unit  |
| `camerasmartpan` | bool | false | 2 | Smart camera panning |

---

## Replay / Recording — Detailed Analysis

34 CVars. Most recording CVars are developer-tool settings.
`recordColorSpace` defaults to 420 (YUV 4:2:0), confirming the recording encoder outputs
chroma-subsampled video.

### Recording Configuration (scope 1)

| Name | Type | Default | Function |
|---|---|---|---|
| `recAudio` | bool | false | Record audio track |
| `recAudioQuality` | float | 0.8 | Audio recording quality (0.0–1.0) |
| `recVideoQuality` | int | 32 | Video quality setting (QP-like value) |
| `recSharpness` | int | — | Sharpness filter strength |
| `recHeight` | int | 768 | Recording height |
| `recWidth` | int | 1024 | Recording width |
| `recFramerate` | int | 30 | Recording framerate |
| `recKeyFreq` | int | 32 | Keyframe interval (every 32 frames) |
| `recNoiseSensitivity` | int | 1 | Noise sensitivity filter |
| `recResolution` | int | — | Recording resolution preset |
| `recordDirectory` | string | — | Recording output directory  |
| `recordAudioSyncThreshold` | int | 500 | Audio sync threshold (ms) |
| `recordColorSpace` | int | 420 | Color space: 420 = YUV 4:2:0 |
| `recordDepthRangeInput` | float | — | Depth input range for recording |
| `recordDepthRangeOutput` | float | 1.0 | Depth output range |
| `recordLockSpeed` | bool | false | Lock game speed during recording |
| `recordSlowGame` | bool | false | Slow game speed for high-quality capture |
| `recordTriggers` | bool | false | Record trigger events |
| `recordUseCompression` | int | 1 | Compression level (1=default) |
| `recordPlayFacialAudio` | bool | false | Play facial animation audio during recording |

### Replay System

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `observerinterface` | string | — | 2 | Observer UI layout name |
| `replayinterface` | string | — | 2 | Replay UI layout name |
| `observedReplayPlayer` | int | — | 1 | Player index being observed  |
| `flipversusmode` | bool | false | 2 | Flip player sides in replay |
| `savereplayonsuccess` | bool | false | 1 | Auto-save replay on successful game end  |
| `savereplayonfatal` | bool | false | 1 | Auto-save replay on fatal error  |
| `replaySavePath` | string | — | 1 | Replay file save path |
| `lastReplayFilePath` | string | — | 1 | Last loaded replay file path |
| `lastReplaySaveMode` | int | — | 1 | Last replay save mode |
| `RejoinSaveInterval` | int | — | 1 | Rejoin checkpoint save interval |
| `RejoinSaveSilence` | bool | false | 1 | Suppress rejoin save notifications |
| `ScreenshotFormat` | string | `"jpg"` | 1 | Screenshot output format |
| `ResourceEventAddBreak` | string | — | 1 | Resource event breakpoint filter |

---

## Network / Multiplayer — Detailed Analysis

31 CVars. Social/chat CVars are **scope 2** (account-scoped); infrastructure CVars
(ports, timeouts) are scope 1. Several are already documented in dedicated subsystem docs.

### Core Connectivity

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `ipv6` | bool | false | 1 | Enable IPv6 networking |
| `listen` | string | — | 1 | SC2API listen address |
| `port` | string | — | 1 | Network port |
| `sharedPath` | string | — | 1 | Shared file system path |
| `link` | string | — | 1 | Battle.net link/join string |
| `offline` | bool | false | 1 | Offline mode |
| `verboseMP` | bool | false | 1 | Verbose multiplayer logging  |

### Timing / Sync

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `droptimeout` | int | 4000 | 1 | Player drop timeout (4 seconds) |
| `extralatency` | int | — | 1 | Extra simulated latency in ms  |
| `ClientTurnBuffer` | string | — | 1 | Client turn buffer configuration  |
| `synctrace` | bool | false | 1 | Enable simulation sync trace for desync debugging  |
| `maptomapclienttimeout` | int | 60 | 1 | Map-to-map client timeout (60 sec) |
| `maptomapservertimeout` | int | 30 | 1 | Map-to-map server timeout (30 sec) |

### Social / Chat (scope 2 — account-scoped)

| Name | Default | Function |
|---|---|---|
| `ingamechannel` | false | Join in-game chat channel |
| `ingamecustomchannel` | false | Join custom in-game channel |
| `jointransientchannels` | false | Auto-join transient channels |
| `staytransientchannels` | false | Stay in transient channels after game |
| `autojoinchannel` | false | Auto-join default chat channel |
| `privacyfriendchat` | false | Privacy: hide from friend chat |
| `privacyfriendinvite` | false | Privacy: block friend invites |
| `privacygamestatus` | false | "Set status to Busy when playing a game" (Automatic Busy) |
| `localplayerfinder` | **true** | Enable local-network player finder |

### Monitoring / API

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `showfps` | int | — | 1 | FPS display mode  |
| `clientapi` | string | `"127.0.0.1:6119"` | 1 | ClientAPI HTTP server bind address (see [clientapi-http-server.md](clientapi-http-server.md)) |
| `ShowPlayingGames` | bool | false | 1 | Show currently playing games in social list |
| `enableAdBroadcast` | bool | false | 1 | Enable local ad broadcast  |
| `enableAdServer` | bool | false | 1 | Enable local ad server |
| `remoteAdServerAddress` | string | — | 1 | Remote ad server address |
| `useLocalDepotOnLocalEnv` | bool | false | 1 | Use local depot on local environment |
| `regionAgentWrite` | bool | false | 1 | Enable region agent write path |
| `ReportDLDuringSPLoading` | bool | false | 1 | Report download status during SP loading |

---

## Localization — Detailed Analysis

8 CVars — the smallest category. Path CVars point to localization data files;
`LogLanguageError` is a log channel toggle like the other `Log*` CVars.

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `declensionPath` | string | `"LocalizedData/Declension.txt"` | 1 | Word declension rules |
| `errorStringPath` | string | — | 1 | Error string data path  |
| `genderPath` | string | `"LocalizedData/Gender.txt"` | 1 | Grammatical gender data |
| `pluralityPath` | string | `"LocalizedData/Plurality.txt"` | 1 | Plurality rules |
| `localeidassets` | string | — | 1 | Asset locale ID |
| `localeiddata` | string | — | 1 | Data locale ID |
| `localeidinstall` | string | — | 1 | Install locale ID |
| `LogLanguageError` | bool | **true** | 1 | Log language/localization errors |

---

## Account / Profile — Detailed Analysis

31 CVars tracking user state, campaign progress, and session preferences. Heavy use of
account scope (20 of the 31 are account-scoped).

### Campaign / Progression (scope 2)

| Name | Type | Default | Function |
|---|---|---|---|
| `LastCampaignId` | int | 0 | Last played campaign identifier |
| `LastChallengeId` | string | — | Last played challenge |
| `completedCampaignMask` | int | — | Bitmask of completed campaigns |
| `HasPlayedNovaPurchase` | bool | false | Nova Covert Ops purchase flag (scope 1) |
| `epilogueUnlockSeen` | bool | false | Epilogue unlock notification seen |
| `MoviesSeen` | int | — | Bitmask of watched cinematics (scope 1) |
| `MusicHeard` | int | — | Bitmask of heard music tracks (scope 1) |

### Session State

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `remembertoon` | bool | false | 2 | Remember last-used toon/character |
| `RememberAccountName` | bool | false | 1 | Remember account name on login screen |
| `LastAccountName` | string | — | 1 | Cached account name |
| `accountCountry` | string | — | 1 | Account country code |
| `lastDeviceId` | int | — | 1 | Last hardware device identifier |
| `LastPlayerName` | string | — | 1 | Last player display name |
| `LastMultiMap` | string | — | 1 | Last multiplayer map  |
| `LastMultiSpeed` | float | 2.0 | 1 | Last multiplayer speed (2.0 = "Faster") |
| `OptionRevision` | int | — | 1 | Local options revision counter |
| `OptionRevisionAccount` | int | — | 2 | Account options revision counter |

### News / Events (mixed scope)

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `HighestNewsEntryId` | bool | — | 1 | Highest seen news entry (bool type = flag, not counter) |
| `WhatsNewId` | string | — | 1 | "What's New" panel content ID |
| `warChestLastSeenXP` | bool | — | 2 | War Chest XP tracking |
| `warChestLastSeenRound` | int | — | 2 | War Chest round tracking |
| `warChestLastSeenSeason` | string | — | 2 | War Chest season tracking |
| `MeleeHelpIntroCount` | int | — | 2 | Melee help intro shown count |
| `hideTournamentPortalEnteredDialog` | bool | false | 1 | Hide tournament portal dialog |
| `savetournamentvetoes` | bool | false | 2 | Save tournament map vetoes |

### Infrastructure

| Name | Type | Default | Scope | Function |
|---|---|---|---|---|
| `ptr` | bool | false | 1 | PTR (Public Test Realm) mode |
| `multithread` | bool | false | 1 | Enable multithreading |
| `PickGameSiteForLobbies` | bool | false | 2 | Site selection for lobby creation |
| `PreferredGameSite` | string | — | 2 | Preferred game server site |
| `CopyOfflineMaps` | bool | false | 1 | Copy maps for offline access |
| `enableNgdpVersioning` | bool | false | 1 | Enable NGDP content versioning |

---

## Game / Match Settings — Detailed Analysis

32 CVars controlling match setup, simulation, VFS, and profiling. All **scope 1** (local) —
match settings come from the lobby, not from saved preferences. ### Match Configuration

| Name | Type | Default | Function |
|---|---|---|---|
| `difficulty` | int | — | AI difficulty level  |
| `aiRace` | string | — | AI race selection |
| `userRace` | string | — | Player race selection |
| `speed` | int | — | Game speed  |
| `fixedseed` | bool | false | Use fixed random seed (deterministic replay) |
| `seedvalue` | int | — | Random seed value when `fixedseed` is true |

### Lobby AI Configuration

| Name | Type | Function |
|---|---|---|
| `lobbyAI` | string | AI player configuration string |
| `lobbyAIDiff` | string | AI difficulty override for lobby |
| `lobbyAIRace` | string | AI race override for lobby |
| `lobbyAITeam` | string | AI team assignment for lobby |

### Mod / VFS Loading

| Name | Type | Function |
|---|---|---|
| `testmod` | string | Test mod path |
| `extramods` | string | Additional mod paths (`;`-separated) |
| `meleeMod` | string | Melee mod override |
| `run` | string | Game run command string |
| `uid` | string | Game instance UID |
| `reloadcheck` | bool | Reload check; must be set for the map-load command of the editor IPC to take effect (see [game-editor-ipc.md](game-editor-ipc.md)) |
| `testconfig` | string | Test configuration path |
| `testtype` | int | Test type identifier |
| `FlexCacheMap` | string | Flex cache map path |
| `buildcaches` | bool | Build asset caches |
| `architecturePreference` | int | CPU architecture preference |

### Memory / Cache Budgets

| Name | Type | Default | Function |
|---|---|---|---|
| `pagedPoolLeeway` | int | 0 | Paged pool leeway (MB) |
| `pagedPoolLimit` | int | 0 | Paged pool hard limit (MB) |
| `pagedPoolLimitEnforced` | bool | false | Enforce paged pool limit |
| `AssetPurgeGameCount` | int | 100 | Purge unused assets every N games |
| `CachePath` | string | — | Cache directory path  |
| `forceResourceCacheSizeMB` | int | — | Override resource cache size |
| `fullDumpFile` | bool | false | Write full crash dump (vs minidump) |
| `useLocalDepotOnLocalEnv` | bool | false | Use local depot on local environment |

### Profiling

| Name | Type | Function |
|---|---|---|
| `profileFile` | string | Profile output file path |
| `profileStart` | int | Profile start game-loop frame  |
| `profileEnd` | int | Profile end game-loop frame  |

---

## SC2API / Feature Layer — Detailed Analysis

20 CVars controlling the SC2 protobuf API observation interface used by ML agents (PySC2,
AlphaStar). All are local scope.

Default render dimensions are 800×600 (main map) and 200×200 (minimap), with a camera
size of 24.0 world units — these match the documented PySC2/s2client-proto defaults.

### Observation Layers

| Name | Type | Default | Function |
|---|---|---|---|
| `gameStateFeatureLayer` | bool | false | Enable feature layer observation (spatial features for ML) |
| `gameStateRaw` | bool | false | Enable raw observation (unit lists, map state) |
| `gameStateRender` | bool | false | Enable rendered RGB observation |
| `gameStateScore` | bool | false | Enable score tracking in observations |
| `gameStateCheatingLayers` | bool | false | Include full-map data (no fog of war) |
| `gameStateCropPlayableArea` | bool | false | Crop observation to playable area |
| `gameStateRawAffectsSelection` | bool | false | Raw observation affects unit selection state |
| `gameStateRawCropPlayableArea` | bool | false | Crop raw observation to playable area |

### Render Options

| Name | Type | Default | Function |
|---|---|---|---|
| `gameStateShowCloaked` | bool | false | Show cloaked units in observations |
| `gameStateShowPlaceholders` | bool | false | Show placeholder units |
| `gameStateShowShadows` | bool | false | Include shadow rendering in observations |

### Resolution Configuration

| Name | Type | Default | Function |
|---|---|---|---|
| `gameStateRenderMapX` | int | 800 | Rendered observation width |
| `gameStateRenderMapY` | int | 600 | Rendered observation height |
| `gameStateRenderMinimapX` | int | 200 | Minimap observation width |
| `gameStateRenderMinimapY` | int | 200 | Minimap observation height |
| `featurelayercamerasize` | float | 24.0 | Camera viewport size in world units |
| `featurelayermapx` | int | — | Feature layer map X resolution |
| `featurelayermapy` | int | — | Feature layer map Y resolution |
| `featurelayerminimapx` | int | — | Feature layer minimap X resolution |
| `featurelayerminimapy` | int | — | Feature layer minimap Y resolution |
