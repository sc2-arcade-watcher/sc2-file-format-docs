# Graphics Safety Check

> Runs as the fourth and last callback of the post-single-instance-init step.

## Overview

The graphics safety check is the fourth and final function invoked by the post-single-instance-init callback. Unlike the three preceding diagnostic loggers, this function can **actively modify state** — its calibration step would force the graphics quality CVar to 5 when individual settings do not match the preset level (as the code reads, this check does not reach that step; see below).

It takes the log output critical section and a column width (log alignment is `2 * col_width`).

## Quality Preset Calibration

The function is skipped entirely unless a process flag is set and the GFX device exists. The calibration below runs only while that same flag is clear, so as this code reads it is not reached from this check.

On first run, the function iterates through **13 graphics quality presets** stored in the graphics preset table. For each preset index 1–12 (index 0 is skipped), it checks whether the quality value stored in the preset matches the computed maximum quality for that hardware:

```c
if (preset->quality_value != ComputeMaxQualityForPreset(i, current_quality))
```

The per-preset maximum quality calculation walks down from the requested quality level, checking each preset entry's hardware requirements (CPU feature level, CPU MHz) against the system's actual specs. It returns the preset's setting value for the highest supported level (the level itself is not returned).

If any preset fails the check, the quality CVar is forced to **5** (the safe default):

```c
set graphics quality level = 5;   // forced safe default
```

After calibration completes, a flag is set to prevent re-running in the same session.

### Preset Table Layout

The preset table holds 13 entries. Each entry contains:
- A pointer to a quality config object
- A quality values array (5 entries, indexed by quality level 0–4)
- Five pairs (one per quality level) of minimum CPU feature level and minimum CPU MHz

## Graphics Quality Safety

```c
int GetGPUCapabilityTier();
// Returns GPU tier (0–4) based on:
// 1. Direct D3D capability query
// 2. Fallback: VendorID/DeviceID lookup
// Special-case mapping: tier -1 → 0, tier 7 → 2; others pass through.
// If tier > GPU tier clamp (4) AND system memory < 2500 MB, clamp to the configured upper limit.
```

The GPU capability tier (taken as 4 without a query when system memory is at least 2500 MB) is compared against the active graphics quality level. If the requested quality exceeds the GPU's capability tier:

- Log: `<Graphics.Quality>  unsafe`
- Otherwise: `<Graphics.Quality>  safe`

## Texture Quality Safety

```c
bool GetPresetTextureQuality(
    unsigned int preset_idx,   // quality preset index
    int         *out_quality   // output: texture quality value
);
// Reads quality from preset config.
// Returns true if quality < 5 (constrained), false if unconstrained.
```

If the function returns false (value >= 5), the texture quality is reported as `"unsafe"`. Otherwise, the maximum texture quality for the hardware is computed:

```c
int ComputeMaxTextureQuality();
// Combines VRAM-based limit with GPU-tier-based limit; returns the minimum.
// Used only for low resolution or system memory < 2500 MB; otherwise the VRAM limit alone applies.
```

### VRAM Thresholds

```c
int ComputeMaxTextureQualityFromVRAM();
// VRAM thresholds:
//   > ~768 MiB  → tier 3 (RAM >= 3 GiB) or 2
//   > ~384 MiB  → tier 2
//   > ~192 MiB  → tier 1
//   ≤ ~192 MiB  → tier 0
// Additional: if display height < 896px, cap at tier 2.
// Above 768 MiB the result is 3 with at least 3 GiB of system RAM, otherwise 2. 4 results only when the reported size is zero.
```

### GPU Tier Limits for Texture Quality

| GPU Tier | Max Texture Quality |
|----------|-------------------|
| 0 | 0 |
| 1 | 1 |
| 2 | 2 |
| 3–4 | 3 |
| 5+ | 0 |

If the preset's texture quality exceeds the maximum texture quality:
- Log: `<Graphics.Texture>  unsafe`
- Otherwise: `<Graphics.Texture>  safe`

## CVar Integration

The validated quality result is written to the graphics quality setting (the preset is named by the `graphicsQuality` CVar, see [cvariable-list.md](cvariable-list.md)). This setting controls the active graphics quality level used throughout the engine. A forced value of **5** represents the safe fallback preset when hardware capability checks fail.
