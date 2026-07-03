# t3SyncHeightMap File Format

Binary terrain sync heightmap file stored inside SC2Map archives. Contains a compact per-cell height grid used for **deterministic multiplayer simulation** — separate from the rendering heightmap. The sync heightmap provides fixed-precision height values that are identical across all clients, ensuring simulation determinism.

## On-Disk Format

Read by `t3SyncHeightMap__Read`. The file type name is registered at startup as `"t3SyncHeightMap"`.

### Header

```
uint32  field_00        // unknown header field
uint32  version         // format version (v ≤ 0x65: legacy dequant; v ≥ 0x66: raw + second grid)
uint32  field_08        // unknown
uint32  field_0C        // unknown
```

### Metadata (32 bytes)

```
int32[3] metadata_1     // 3 dwords (via StreamReader__ReadDwords)
int32[3] metadata_2     // 3 dwords
int32    metadata_3     // 1 dword — used as dequant offset (v50)
int32    metadata_4     // 1 dword — used as dequant scale (v49)
```

Followed by 4 more int32 fields (16 bytes).

### Cell Data

**Version ≤ 0x65 (legacy dequantization):**
- `grid_width × grid_height` × uint16 height values
- Dequantized: `result = (scale * value - offset) >> 4`

**Version ≥ 0x66 (raw + secondary grid):**
- `grid_width × grid_height` × uint16 height values (stored directly)
- `grid_width × grid_height` × int16 secondary values (second grid)

## In-Memory Layout

The sync heightmap is embedded in a large game state struct. Key fields:

- `int32 grid_origin_x` — centering offset for grids > 257
- `int32 grid_origin_y`
- `int32 grid_width` — effective width (max 513)
- `int32 grid_height` — effective height
- `uint16[257*257] height_grid` — primary sync heights (132,098 bytes)
- `uint8[257*257] secondary_grid` — version ≥ 0x66 only (66,049 bytes); used by `t3SyncCliffLevel` fallback derivation (see [t3synccliff.md](t3synccliff.md))

Maximum grid dimension is 257 cells. Maps larger than 257 are centered within the grid: `origin = dim/2 - 128`, `effective = origin + 257`.

### 4-Copy Buffering

After loading, the sync heightmap data (`0x20414` = 132,116 bytes per copy) is replicated into 4 buffer slots:

- **Copy 0** — current
- **Copy 1** — interpolated
- **Copy 2** — frame N-1
- **Copy 3** — backup

The 4 copies support SC2's fixed-point Q12 simulation pipeline, providing frame-consistent height data for deterministic unit movement.

## Related

- [t3synccliff.md](t3synccliff.md) — t3SyncCliffLevel companion sync format; derives from this file's `secondary_grid` when absent
- [painted-pathing-layer.md](painted-pathing-layer.md) — PaintedPathingLayer per-cell passability paint mask
- [painted-creep-layer.md](painted-creep-layer.md) — PaintedCreepLayer per-cell creep eligibility paint mask
- [t3heightmap.md](t3heightmap.md) — rendering heightmap format (separate from sync heightmap)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
