# PaintedCreepLayer File Format

Binary per-cell creep paint mask stored inside SC2Map archives. Editor-authored overlay that controls where Zerg creep can spread — marking cells as creep-eligible or creep-blocked regardless of the procedural terrain properties.

## File Identity

| Property | Value |
|----------|-------|
| File type name | `PaintedCreepLayer` |
| Reader | `TerrainLayers__ReadPaintedLayer` with `layer_index = 1` |
| Lookup table | Second 56-byte block in the shared paint lookup table (offset 56) |

## On-Disk Format

Shares the common painted layer format with [painted-pathing-layer.md](painted-pathing-layer.md). Same header, same 512×512×2 cell grid, same reader function — only the lookup table index differs.

### Header (16 bytes)

```c
struct PaintedLayer__Header {
    /* +0x00 */ int32  bounds_min_x;
    /* +0x04 */ int32  bounds_min_y;
    /* +0x08 */ int32  bounds_max_x;
    /* +0x0C */ int32  bounds_max_y;
};
```

Bounds define the painted region in cell coordinates. If range exceeds 512 in either axis, it is clamped to center ± 256.

### Cell Data (512 KB)

```
uint8[512 * 512 * 2]   paint_values
```

Fixed-size 512×512 grid. Each cell occupies **2 bytes**: a primary and secondary paint value. Read byte-by-byte from the stream. Total: 524,288 bytes.

Addressing: `paint_values[2 * (cell_x + cell_y * 512)]` — stride 512 (2^9).

## Paint Value → Layer Flag Mapping

Each paint byte is mapped to a creep layer flag via the second 7-entry block in the shared lookup table (layer index 1, byte offset 56 into the table):

```c
struct PaintedLayer__LookupEntry {      // 8 bytes
    /* +0x00 */ uint8   paint_value;    // paint byte to match
    /* +0x01 */ char    _pad[3];
    /* +0x04 */ int32   layer_flag;     // -1 = sentinel (end of table)
};
// Creep layer uses entries at offset 56..111 in the global table
```

The mapping determines which terrain cell bitfield flags are set for creep eligibility. The paint values represent Editor brush types (e.g., "allow creep", "block creep").

## Terrain Cell Layer Context

Loaded as painted layer index 1 by `TerrainLayers__ReadAll`, which reads 16 bitfield layers + 2 painted layers from the archive. The reader function `TerrainLayers__ReadPaintedLayer` is shared with PaintedPathingLayer — see [painted-pathing-layer.md](painted-pathing-layer.md) for the full algorithm documentation.

See also: [painted-pathing-layer.md](painted-pathing-layer.md), [terrain-loading-pipeline.md](terrain-loading-pipeline.md).
