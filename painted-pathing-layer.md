# PaintedPathingLayer File Format

Binary per-cell pathing paint mask stored inside SC2Map archives. Editor-authored overlay that sets terrain cell passability flags via manual paint strokes — overriding procedurally-generated walkability. For example, marking visually blocked terrain art as walkable, or blocking an open area.

## File Identity

| Property | Value |
|----------|-------|
| File type name | `PaintedPathingLayer` |
| Reader | The painted-layer reader with `layer_index = 0` |
| Lookup table | First 56-byte block in the shared paint lookup table |

## On-Disk Format

Shares the common painted layer format with [painted-creep-layer.md](painted-creep-layer.md).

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

Fixed-size 512×512 grid. The grid is indexed in half cells (2 x 2 entries per terrain cell, enough for 256 x 256 cells). Each entry holds 2 bytes, used for the two mask bits of that quarter. Read byte-by-byte from the stream (not bulk-read). Total: 262,144 entries × 2 = 524,288 bytes.

Addressing: `paint_values[2 * (half_x + half_y * 512) + half], half_x = 2 * cell_x + (0 or 1), half_y likewise` — stride 512 (2^9).

### Read Order

Every read in file order, as the header `include/sc2/format/painted_layer.hpp` does it. Checked on real files.

<!-- generated: stream:painted_layer -->
**PaintedLayer**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `PaintedLayerHeader` |  | all |  |
| `paint_values` | `raw` | 524288 | all |  |
<!-- /generated: stream:painted_layer -->

## Paint Value → Layer Flag Mapping

Each paint byte selects a mask layer (value -> layer: 0x00->0, 0x01->1, 0x81->2, 0x82->3, 0x03->4, 0x04->5, 0x05->6; 0x00 does set layer 0). Setting layer 0, 1, 4, 5 or 6 first clears the others of this set. The mapping is a 7-entry lookup table. The pathing layer uses the first 56-byte block (layer index 0):

<!-- generated: struct:PaintedLayerLookupEntry -->
```c
struct PaintedLayerLookupEntry {        // 8 bytes (0x8)
    /* +0x00 */ uint8_t          paint_value;  // paint byte to match
    /* +0x01 */ uint8_t          _pad[3];
    /* +0x04 */ int32_t          mask_layer;   // index of the terrain mask layer to set (0-15); -1 ends the table
};
```
<!-- /generated: struct:PaintedLayerLookupEntry -->

For each quarter of each terrain cell (the whole grid), the reader:
1. Reads the primary or secondary paint byte (alternating via toggle flag)
2. Scans the 7-entry lookup table for the layer
3. If a matching `paint_value` is found, sets the cell's bit in mask layer `mask_layer`
4. If `mask_layer == -1`, stops scanning (sentinel)

### What the paint values do

Confirmed in client code (96921, 2027-01-02); the names are those of the Editor's pathing brushes.

| Paint byte | Mask layer | Editor brush | Effect in the client |
|---|---|---|---|
| 0x00 | 0 | No Pathing | path type 0 |
| 0x01 | 1 | Ground | path type 1 |
| 0x81 | 2 | No Building | structures cannot be placed; the path type stays |
| 0x82 | 3 | No Burrowing | sets a flag in the footprint grid; the path type stays. What reads the flag is not traced |
| 0x03 | 4 | Cliff Blocking | path type 3 |
| 0x04 | 5 | Shallow Water | path type 4 |
| 0x05 | 6 | Deep Water | path type 5 |

The masks are read once, while the client builds the pathing mesh at map load. A path type from paint replaces, for that quarter cell, the one computed from the cliffs. For building and burrowing, one painted quarter
marks the whole cell.

### Cell Iteration Pattern

- Outer loops over all cell rows and columns of the terrain
- Inner loop cycles through 4 sub-cell positions (0..3)
- For each sub-cell, primary/secondary bytes alternate
- Sub-cell 0..3 reads half-cell (0,1), (1,1), (0,0), (1,0) of the cell, as (x,y) offsets
- Bit index: `8 * (col + row * grid_width) + 2 * sub_cell + (is_secondary ? 1 : 0)`

## Terrain Cell Layer Context

Loaded as painted layer index 0 by the terrain layers reader, which reads 16 bitfield layers + 2 painted layers from the archive.

**Stack usage note:** The painted-layer reader allocates a 524,288-byte buffer on the stack. Combined with other locals, total stack frame is ~524 KB.

See also: [painted-creep-layer.md](painted-creep-layer.md) (same format, different lookup table block), [terrain-loading-pipeline.md](terrain-loading-pipeline.md).

## Functions

Client functions, build 5.0.15.96921. `TerrainLayers` may be longer than shown: the last known member ends at the given size.

<!-- generated: functions:painted-pathing-layer -->
| Prototype | Purpose |
|---|---|
| `int32_t TerrainLayers_ReadAll(TerrainLayers * layers, PathView * base_path, ReaderSlot * reader_slot)` | Frees and reloads the sixteen bit layers, then applies the two painted layers; returns 0 or the last non-zero file status. |
| `int32_t TerrainLayers_ReadPaintedLayer(TerrainLayers * layers, int32_t paint_layer, const PathView * path, ReaderSlot * reader_slot)` | Reads one painted layer and sets the mapped mask bits; `paint_layer` 0 = pathing, 1 = creep; a missing file gives 0. |
| `bool TerrainLayers_SetBit(TerrainLayers * layers, uint32_t mask_layer, int32_t bit_index, bool value)` | Sets or clears one bit of a layer; setting layer 0, 1, 4, 5 or 6 first clears the bit in the others of that set. True if the bit changed. |
<!-- /generated: functions:painted-pathing-layer -->

<!-- generated: struct:TerrainLayers -->
```c
struct TerrainLayers {                  // 136 bytes (0x88)
    /* +0x00 */ int32_t          width;  // in cells
    /* +0x04 */ int32_t          height;
    /* +0x08 */ TerrainLayerMask * masks[16];
};
```
<!-- /generated: struct:TerrainLayers -->

<!-- generated: struct:TerrainLayerMask -->
```c
struct TerrainLayerMask {               // 32 bytes (0x20)
    /* +0x00 */ DynBuffer        bits;       // one bit per half of each cell quarter, 8 per cell
    /* +0x18 */ uint32_t         bit_count;  // first dword of the layer file
    /* +0x1C */ uint32_t         _pad;
};
```
<!-- /generated: struct:TerrainLayerMask -->
