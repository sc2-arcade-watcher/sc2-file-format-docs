# t3SyncCliffLevel File Format

Binary per-cell **cliff level** grid stored inside SC2Map archives. Companion to
[t3SyncHeightMap](t3syncheightmap.md): both provide fixed-precision terrain data that is bit-identical
across all clients, guaranteeing **deterministic multiplayer simulation**. Where the sync heightmap
supplies per-cell heights (uint16), this file supplies per-cell cliff levels (4-bit, packed on disk as
uint16 and dequantized to uint8 in memory).

## On-Disk Format

Read by the `t3SyncCliffLevel` reader from the map archive member named `"t3SyncCliffLevel"`.
The grid dimensions are **not** stored in this file — they are taken from the terrain cell-grid bounds
(the terrain's cell grid bounds), so width/height must match the map's cell grid.

```
uint32  header[8]                       // 32-byte header, contents unused by the reader (skipped)
uint16  cells[grid_width * grid_height] // raw cliff values, row-major, one uint16 per cell
```

- `grid_width  = bounds.max_x - bounds.min_x`
- `grid_height = bounds.max_y - bounds.min_y`

The 8 header dwords are consumed and discarded; only the cell array carries data.

### Dequantization

Each on-disk uint16 is clamped up to the map's **base cliff level** (a floor), then quantized to 4 bits:

```c
uint8  map_cliff_level = map_context.base_cliff;
uint16 base_cliff      = map_cliff_level << 6;    // map floor, in raw uint16 scale
uint16 clamped         = max(raw_value, base_cliff);
uint8  cliff_level     = (uint16)(clamped + 8) >> 4;  // round-to-nearest, 4-bit result
```

The result is written only to **grid[0]** at `cliff_levels[row * 256 + col]` (fixed 256-cell row stride,
independent of the actual grid width).

## In-Memory Layout

The reader fills a `t3SyncCliffLevelState` container: three identical grid copies followed by an 8 KB
scratch region. Only `grid[0]` is populated from the file; `grid[1]` and `grid[2]` are zero-initialized
here and later filled by the `t3SyncCliffLevel` bitmask builder (the 3-copy simulation buffering).

```c
struct t3SyncCliffLevelGrid {          // 0x10010 = 65,552 bytes
    /* +0x00 */ int32   origin_x;        // centering offset for maps > 256 cells (else 0)
    /* +0x04 */ int32   origin_y;
    /* +0x08 */ int32   width;           // effective width  = origin_x + 256 when centered, else map width
    /* +0x0C */ int32   height;          // effective height = origin_y + 256 when centered, else map height
    /* +0x10 */ uint8   cliff_levels[65536];  // 256 x 256, row stride 256, 4-bit dequantized cliff levels
};

struct t3SyncCliffLevelState {         // 0x32030 = 204,848 bytes
    /* +0x00000 */ t3SyncCliffLevelGrid grid[3];      // grid[0] populated; grid[1]/grid[2] replicated copies
    /* +0x30030 */ uint8 extra_state[0x2000];           // 8,192-byte zeroed post-load scratch
};
```

The state is a single global instance (referenced by 80+ gameplay consumers). The terrain loader loads the
file into it; the simulation-load step later clears it to zero (all three grids, `extra_state` and the packed
cliff bitmask) to reset cliff state on map load.

### Centering for Oversized Maps

Maximum grid dimension is **256** cells. Maps larger than 256 are centered within the grid, and the
margin cells are zero-filled per row:

```c
if (dim > 256) {
    origin = dim / 2 - 128;        // center the 256-wide window
    effective = origin + 256;
}
// then each row's cells outside [origin, effective) are zeroed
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

## Related

- [t3syncheightmap.md](t3syncheightmap.md) — companion sync heightmap; supplies the `secondary_grid` used by the fallback path
- [t3heightmap.md](t3heightmap.md) — rendering heightmap format (separate from sync data)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
