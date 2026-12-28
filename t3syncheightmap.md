# t3SyncHeightMap File Format

Binary terrain sync heightmap file stored inside SC2Map archives. Contains a compact per-cell height grid used for **deterministic multiplayer simulation** — separate from the rendering heightmap. The sync heightmap provides fixed-precision height values that are identical across all clients, ensuring simulation determinism.

## On-Disk Format

Read by the `t3SyncHeightMap` reader. The file type name is registered at startup as `"t3SyncHeightMap"`.

### Header

```
uint32  field_00        // unknown header field
uint32  version         // format version (v ≤ 101: dequantized; v ≥ 101: a second value per cell; 101 does both)
uint32  field_08        // unknown
uint32  field_0C        // unknown
```

### Metadata (32 bytes)

```
int32[3] metadata_1     // 3 dwords
int32[3] metadata_2     // 3 dwords
int32    metadata_3     // 1 dword — used as dequant offset
int32    metadata_4     // 1 dword — used as dequant scale
```

Followed by 4 more int32 fields (16 bytes).

### Cell Data

`grid_width × grid_height` records, row-major (width and height are the map cell dimensions + 1; at most 257 each after centering):

- uint16 height. Version ≤ 101: stored as `(scale * value - offset) >> 4`; version ≥ 102: stored as is.
- int16 second value, version ≥ 101 only, directly after each height (interleaved). Only its low byte is kept.

### Read order

`columns` and `rows` are the terrain grid size in cells plus 1 (at most 257 each); the file does not store them.

<!-- generated: stream:t3_sync_height_map -->
**T3SyncHeightMap**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `unknown_00` | `u32` |  | all | not used (unverified meaning) |
| `version` | `u32` |  | all |  |
| `unknown_08` | `u32` |  | all | not used (unverified meaning) |
| `unknown_0c` | `u32` |  | all | not used (unverified meaning) |
| `metadata_1` | `i32` | 3 | all | not used (unverified meaning) |
| `metadata_2` | `i32` | 3 | all | not used (unverified meaning) |
| `height_offset` | `i32` |  | all | used up to version 101 |
| `height_scale` | `i32` |  | all | used up to version 101 |
| `metadata_3` | `i32` | 4 | all | not used (unverified meaning) |
| `samples` | `T3SyncHeightMapSample` | param.rows * param.columns | all | row by row: index = row * columns + column |

**T3SyncHeightMapSample**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `height` | `u16` |  | all | up to version 101 the client keeps (height * scale - offset) >> 4; later versions are kept as read |
| `second` | `i16` |  | 101+ | only the low byte is kept |
<!-- /generated: stream:t3_sync_height_map -->

No real file of this kind was available to check the reader.

## In-Memory Layout

The sync heightmap is embedded in a large game state struct. Key fields:

- `int32 grid_origin_x` — centering offset for grids > 257
- `int32 grid_origin_y`
- `int32 grid_width` — effective width (origin + 257 when centered)
- `int32 grid_height` — effective height
- `uint16[257*257] height_grid` — primary sync heights (132,098 bytes)
- `uint8[257*257] secondary_grid` — version 101 and later (66,049 bytes); used by `t3SyncCliffLevel` fallback derivation (see [t3synccliff.md](t3synccliff.md))

Maximum grid dimension is 257 cells. Maps larger than 257 are centered within the grid: `origin = dim/2 - 128`, `effective = origin + 257`, where `dim` is the cell dimension + 1. Only the header records this window; data is indexed from 0.

### 4-Copy Buffering

After loading, the sync heightmap data (`0x20414` = 132,116 bytes per copy) is replicated into 4 buffer slots.

The roles of the four copies have not been identified. They are believed to serve SC2's fixed-point (Q12) simulation,
giving frame-consistent height data for deterministic unit movement (unverified).

## Functions

Client functions, build 5.0.15.96921. `t3SyncHeightMapState` may be longer than shown: the last known member ends at the given size.

<!-- generated: functions:t3syncheightmap -->
| Prototype | Purpose |
|---|---|
| `void t3SyncHeightMap_Read(t3SyncHeightMapState * state)` | Loads the sync heights and the byte grid, then copies the height grid to the four other slots. |
<!-- /generated: functions:t3syncheightmap -->

<!-- generated: struct:t3SyncHeightMapGrid -->
```c
struct t3SyncHeightMapGrid {            // 132116 bytes (0x20414)
    /* +0x00000 */ int32_t          origin_x;
    /* +0x00004 */ int32_t          origin_y;
    /* +0x00008 */ int32_t          width;
    /* +0x0000C */ int32_t          height;
    /* +0x00010 */ uint16_t         heights[66049];  // 257 x 257
    /* +0x20412 */ uint8_t          _pad[2];
};
```
<!-- /generated: struct:t3SyncHeightMapGrid -->

<!-- generated: struct:t3SyncHeightMapByteGrid -->
```c
struct t3SyncHeightMapByteGrid {        // 66068 bytes (0x10214)
    /* +0x00000 */ int32_t          origin_x;
    /* +0x00004 */ int32_t          origin_y;
    /* +0x00008 */ int32_t          width;
    /* +0x0000C */ int32_t          height;
    /* +0x00010 */ uint8_t          cells[66049];  // 257 x 257; 1 when no data is read
    /* +0x10211 */ uint8_t          _pad[3];
};
```
<!-- /generated: struct:t3SyncHeightMapByteGrid -->

<!-- generated: struct:t3SyncHeightMapState -->
```c
struct t3SyncHeightMapState {           // 726656 bytes (0xB1680)
    /* +0x00000 */ t3SyncHeightMapGrid grids[5];       // grids[3] is loaded, then copied to 2, 0, 1 and 4
    /* +0xA1464 */ t3SyncHeightMapByteGrid byte_grid;  // version 101 and later
    /* +0xB1678 */ int32_t          field_B1678;       // copied from the map context, meaning unknown
    /* +0xB167C */ int32_t          field_B167C;       // one bit of a map context word, meaning unknown
};
```
<!-- /generated: struct:t3SyncHeightMapState -->

## Related

- [t3synccliff.md](t3synccliff.md) — t3SyncCliffLevel companion sync format; derives from this file's `secondary_grid` when absent
- [painted-pathing-layer.md](painted-pathing-layer.md) — PaintedPathingLayer per-cell passability paint mask
- [painted-creep-layer.md](painted-creep-layer.md) — PaintedCreepLayer per-cell creep eligibility paint mask
- [t3heightmap.md](t3heightmap.md) — rendering heightmap format (separate from sync heightmap)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
