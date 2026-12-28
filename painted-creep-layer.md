# PaintedCreepLayer File Format

Binary per-cell creep paint mask stored inside SC2Map archives. Editor-authored overlay that controls where Zerg creep can spread — marking cells as creep-eligible or creep-blocked regardless of the procedural terrain properties.

## File Identity

| Property | Value |
|----------|-------|
| File type name | `PaintedCreepLayer` |
| Reader | The painted-layer reader with `layer_index = 1` |
| Lookup table | Second 56-byte block in the shared paint lookup table (offset 56) |

## On-Disk Format

Shares the common painted layer format with [painted-pathing-layer.md](painted-pathing-layer.md). Same header, same 512×512×2 cell grid, same reader — only the lookup table index differs.

### Header (16 bytes)

<!-- generated: struct:PaintedLayerHeader -->
```c
struct PaintedLayerHeader {             // 16 bytes (0x10)
    /* +0x00 */ int32_t          bounds_min_x;
    /* +0x04 */ int32_t          bounds_min_y;
    /* +0x08 */ int32_t          bounds_max_x;
    /* +0x0C */ int32_t          bounds_max_y;
};
```
<!-- /generated: struct:PaintedLayerHeader -->

<!-- generated: bytes:PaintedLayerHeader -->
<img src="img/bytes/PaintedLayerHeader.svg" alt="Byte map of PaintedLayerHeader">

<!-- /generated: bytes:PaintedLayerHeader -->

The four values are read (and clamped to a 512 range) but then not used: paint is applied over the whole terrain grid.

### Cell Data (512 KB)

```
uint8[512 * 512 * 2]   paint_values
```

Fixed-size 512×512 grid. The grid is indexed in half cells (2 x 2 entries per terrain cell, enough for 256 x 256 cells). Each entry holds 2 bytes, used for the two mask bits of that quarter. Read byte-by-byte from the stream. Total: 524,288 bytes.

Addressing: `paint_values[2 * (half_x + half_y * 512) + half], half_x = 2 * cell_x + (0 or 1), half_y likewise` — stride 512 (2^9).

### Read Order

Every read in file order, as the header `include/sc2/format/painted_layer.hpp` does it.

<!-- generated: stream:painted_layer -->
**PaintedLayer**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `PaintedLayerHeader` |  | all |  |
| `paint_values` | `raw` | 524288 | all |  |
<!-- /generated: stream:painted_layer -->

## Paint Value → Layer Flag Mapping

Each paint byte is mapped to a creep layer flag via the second 7-entry block in the shared lookup table (layer index 1, byte offset 56 into the table):

<!-- generated: struct:PaintedLayerLookupEntry -->
```c
struct PaintedLayerLookupEntry {        // 8 bytes (0x8)
    /* +0x00 */ uint8_t          paint_value;  // paint byte to match
    /* +0x01 */ uint8_t          _pad[3];
    /* +0x04 */ int32_t          mask_layer;   // index of the terrain mask layer to set (0-15); -1 ends the table
};
```
<!-- /generated: struct:PaintedLayerLookupEntry -->

Paint value 1 sets mask layer 7 (file suffix Cpl) and value 2 sets mask layer 8 (suffix Cda); other values set nothing. What the two layers mean is not confirmed.

## Terrain Cell Layer Context

Loaded as painted layer index 1 (the client's path table holds `PaintedPathingLayer` at 0 and `PaintedCreepLayer` at 1) by the terrain layers reader, which reads 16 bitfield layers + 2 painted layers from the archive. The painted-layer reader is shared with PaintedPathingLayer — see [painted-pathing-layer.md](painted-pathing-layer.md) for the full algorithm documentation.

See also: [painted-pathing-layer.md](painted-pathing-layer.md), [terrain-loading-pipeline.md](terrain-loading-pipeline.md).
