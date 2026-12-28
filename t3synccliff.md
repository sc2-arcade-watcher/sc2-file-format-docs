# t3SyncCliffLevel File Format

Binary per-cell **cliff level** grid stored inside SC2Map archives. Companion to
[t3SyncHeightMap](t3syncheightmap.md): both provide fixed-precision terrain data that is bit-identical
across all clients, guaranteeing **deterministic multiplayer simulation**. Where the sync heightmap
supplies per-cell heights (uint16), this file supplies per-cell cliff levels (a uint16 per cell on disk, reduced to a uint8 in quarter-level units in memory).

## On-Disk Format

Read by the `t3SyncCliffLevel` reader from the map archive member named `"t3SyncCliffLevel"`.
The grid dimensions are **not** stored in this file — they are taken from the terrain's cell-grid
bounds, so width/height must match the map's cell grid.

```
uint32  header[8]                       // 32-byte header, contents unused by the reader (skipped)
uint16  cells[grid_width * grid_height] // raw cliff values, row-major, one uint16 per cell
```

- `grid_width  = bounds.max_x - bounds.min_x`
- `grid_height = bounds.max_y - bounds.min_y`

The 8 header dwords are consumed and discarded; only the cell array carries data.

### Read order

`width` and `height` are the terrain grid size in cells; the file does not store them.

<!-- generated: stream:t3_sync_cliff_level -->
**T3SyncCliffLevel**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
|  | `bytes[32]` |  | all | read and ignored; header, not used |
| `cells` | `u16` | param.height * param.width | all | row by row; the client raises each value to at least (base level * 64), then keeps (value + 8) >> 4 as a byte in quarter cliff levels |
<!-- /generated: stream:t3_sync_cliff_level -->

No real file of this kind was available to check the reader.

### Dequantization

Each on-disk uint16 is clamped up to the map's **base cliff level** (a floor), then reduced to a byte in quarter-level units (64 file units per level):

```c
uint8  map_cliff_level = map_context.base_cliff;
uint16 base_cliff      = map_cliff_level << 6;    // map floor, in raw uint16 scale
uint16 clamped         = max(raw_value, base_cliff);
uint8  cliff_level     = (uint16)(clamped + 8) >> 4;  // round-to-nearest of value / 16; quarter levels, not limited to 4 bits
```

The result is written only to **grid[0]** at `cliff_levels[row * 256 + col]` (fixed 256-cell row stride,
independent of the actual grid width).

## In-Memory Layout

The reader fills a `t3SyncCliffLevelState` container: three identical grid copies followed by an 8 KB
region that is zeroed on load (purpose not identified). Only `grid[0]` is populated from the file; `grid[1]` and `grid[2]` are zero-initialized
here and later filled by the `t3SyncCliffLevel` bitmask builder (the 3-copy simulation buffering).

<!-- generated: struct:t3SyncCliffLevelGrid -->
```c
struct t3SyncCliffLevelGrid {           // 65552 bytes (0x10010)
    /* +0x00000 */ int32_t          origin_x;             // width / 2 - 128 when the map is wider than 256 cells, else 0
    /* +0x00004 */ int32_t          origin_y;             // height / 2 - 128 when the map is taller than 256 cells, else 0
    /* +0x00008 */ int32_t          width;                // origin_x + 256 when the map is wider than 256 cells, else the map width in cells
    /* +0x0000C */ int32_t          height;               // origin_y + 256 when the map is taller than 256 cells, else the map height in cells
    /* +0x00010 */ uint8_t          cliff_levels[65536];  // row stride 256; cliff level in quarter levels (a full byte): (value + 1) >> 2 gives the level, capped at 16
};
```
<!-- /generated: struct:t3SyncCliffLevelGrid -->

<!-- generated: struct:t3SyncCliffLevelState -->
```c
struct t3SyncCliffLevelState {          // 204848 bytes (0x32030)
    /* +0x00000 */ t3SyncCliffLevelGrid grid[3];        // grid[0] is loaded from the file or derived; grid[1] and grid[2] are copies of it
    /* +0x30030 */ uint8_t          extra_state[8192];  // zeroed when the grid is loaded; purpose not identified
};
```
<!-- /generated: struct:t3SyncCliffLevelState -->

The state is a single global instance (referenced by 80+ gameplay consumers, unverified). The simulation-load step first clears it to zero (all three grids, `extra_state` and the packed cliff bitmask); the terrain loader then loads the file into it.

### Centering for Oversized Maps

Maximum grid dimension is **256** cells. For maps larger than 256 the header records a centered window (origin, origin + 256); cell data is still indexed from 0.
Before loading, the first `effective - origin` cells of each of the first `effective - origin` rows are zeroed:

```c
if (dim > 256) {
    origin = dim / 2 - 128;        // center the 256-wide window
    effective = origin + 256;
}
// cells [0, effective - origin) of rows [0, effective - origin) are zeroed
```

### Fallback: Derive from the Sync HeightMap

When the `t3SyncCliffLevel` archive member is **absent** (stream open returns nonzero),
the `t3SyncCliffLevel` fallback derivation from the sync heightmap synthesizes the grid from the already-loaded
sync heightmap's `secondary_grid` (see [t3syncheightmap.md](t3syncheightmap.md)) instead of
leaving it blank.

For each destination cell it samples the four corner texels of the secondary grid, clamps each up to
`base_cliff`, and writes their **sum** into `grid[0]`:

```c
// per cell (x, y), sampling secondary_grid[257 x 257], coords clamped to its bounds:
tl = max(base_cliff, secondary[y  ][x  ]);
tr = max(base_cliff, secondary[y  ][x+1]);
bl = max(base_cliff, secondary[y+1][x  ]);
br = max(base_cliff, secondary[y+1][x+1]);
grid[0].cliff_levels[y * 256 + x] = tl + tr + bl + br;
```

Sampling coordinates are clamped to the secondary grid's own bounds.

### Post-Process: Replicate + Packed Bitmask

After the grid is populated (either path), the `t3SyncCliffLevel` bitmask builder performs two jobs:

1. **Packed 16-plane cliff bitmask.** Walks `grid[0]`, quantizes each cliff byte via `(c + 1) >> 2`
   clamped to 16, and sets a rotating bit-plane into a bitmask structure, then complements the planes
   (`~`). This yields a per-level bitmask enabling fast "is this cell at/above cliff level N" queries
   during simulation.
2. **3-copy buffering.** Two `memmove`s replicate `grid[0]` into `grid[1]` and `grid[2]`
   (`0x10010` = 65,552 bytes each — header + data), producing the three identical buffers the fixed-point
   simulation pipeline consumes.

## Functions

Client functions, build 5.0.15.96921.

<!-- generated: functions:t3synccliff -->
| Prototype | Purpose |
|---|---|
| `void t3SyncCliffLevel_Read(t3SyncCliffLevelState * state)` | Loads the cliff levels, or derives them when the file is absent, then replicates the grid. |
| `void t3SyncCliffLevel_DeriveFromSyncHeightMap(t3SyncCliffLevelState * state, uint8_t base_cliff)` | Sums the four corner samples of each cell, each raised to at least `base_cliff`. |
| `void t3SyncCliffLevel_ReplicateAndBuildBitmask(t3SyncCliffLevelState * state)` | Builds the per-level bit planes from grid 0 and copies grid 0 to grids 1 and 2. |
<!-- /generated: functions:t3synccliff -->

## Related

- [t3syncheightmap.md](t3syncheightmap.md) — companion sync heightmap; supplies the `secondary_grid` used by the fallback path
- [t3heightmap.md](t3heightmap.md) — rendering heightmap format (separate from sync data)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
