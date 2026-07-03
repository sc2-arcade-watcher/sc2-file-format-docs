# PaintedPathingLayer File Format

Binary per-cell pathing paint mask stored inside SC2Map archives. Editor-authored overlay that sets terrain cell passability flags via manual paint strokes — overriding procedurally-generated walkability. For example, marking visually blocked terrain art as walkable, or blocking an open area.

## File Identity

| Property | Value |
|----------|-------|
| File type name | `PaintedPathingLayer` |
| Reader | `TerrainLayers__ReadPaintedLayer` with `layer_index = 0` |
| Lookup table | First 56-byte block in the shared paint lookup table |

## On-Disk Format

Shares the common painted layer format with [painted-creep-layer.md](painted-creep-layer.md).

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

Fixed-size 512×512 grid. Each cell occupies **2 bytes**: a primary and secondary paint value. Read byte-by-byte from the stream (not bulk-read). Total: 262,144 entries × 2 = 524,288 bytes.

Addressing: `paint_values[2 * (cell_x + cell_y * 512)]` — stride 512 (2^9).

## Paint Value → Layer Flag Mapping

Each paint byte is mapped to a terrain layer flag via a 7-entry lookup table. The pathing layer uses the first 56-byte block (layer index 0):

```c
struct PaintedLayer__LookupEntry {      // 8 bytes
    /* +0x00 */ uint8   paint_value;    // paint byte to match
    /* +0x01 */ char    _pad[3];
    /* +0x04 */ int32   layer_flag;     // -1 = sentinel (end of table)
};
// 7 entries per layer, indexed as: table[56 * layer_index + 8 * entry]
```

For each cell in the painted bounds, the reader:
1. Reads the primary or secondary paint byte (alternating via toggle flag)
2. Scans the 7-entry lookup table for the layer
3. If a matching `paint_value` is found, applies `layer_flag` to the terrain cell bitfield
4. If `layer_flag == -1`, stops scanning (sentinel)

### Cell Iteration Pattern

- Outer loops over cell rows and columns within bounds
- Inner loop cycles through 4 sub-cell positions (0..3)
- For each sub-cell, primary/secondary bytes alternate
- Sub-cell offset maps to 2×2 vertex positions within each terrain cell
- Bit index: `8 * (col + row * grid_width) + 2 * sub_cell + (is_secondary ? 1 : 0)`

## Terrain Cell Layer Context

Loaded as painted layer index 0 by `TerrainLayers__ReadAll`, which reads 16 bitfield layers + 2 painted layers from the archive.

**Stack usage note:** `TerrainLayers__ReadPaintedLayer` allocates a 524,288-byte buffer on the stack. Combined with other locals, total stack frame is ~524 KB — one of the largest in the binary.

See also: [painted-creep-layer.md](painted-creep-layer.md) (same format, different lookup table block), [terrain-loading-pipeline.md](terrain-loading-pipeline.md).
