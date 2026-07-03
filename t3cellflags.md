# t3CellFlags File Format

Binary terrain cell flags file stored inside SC2Map/SC2Mod archives. Contains a per-cell byte grid of terrain flags (passability, creep, etc.), loaded as step 3 of the terrain pipeline by `t3CellFlags__Read`.

## On-Disk Format

### Header (24 bytes)

```c
struct t3CellFlags__Header {            // 24 bytes
    /* +0x00 */ uint32  magic;          // 'LFCT' (0x5443464C LE)
    /* +0x04 */ uint32  version;        // max 102 (0x66)
    /* +0x08 */ uint8   padding[16];    // zeros
};
```

Shorter than other terrain format headers (24 bytes vs 32 bytes). No grid dimensions in the header — dimensions come from the orchestrator function parameters (derived from the heightmap grid).

### Validation Rules

The reader enforces:

1. `magic == 0x5443464C` ("LFCT" in little-endian byte order)
2. `version <= 102`

### Data Section — Two Format Versions

#### Version ≤ 100 (Legacy Sparse Format)

The legacy format stores flagged cells as a sparse list of cell indices:

| Offset | Type | Field | Description |
|--------|------|-------|-------------|
| 24 | int32 | old_width | Original grid width (for index→coordinate conversion) |
| 28 | uint32 | flagged_count | Number of sparse flag entries |
| 32+ | int32[flagged_count] | cell_indices | Flat indices into the old grid |

Processing:
1. Allocate a new `(gridWidth-1) × (gridHeight-1)` byte grid using the orchestrator's dimensions
2. Zero-fill the entire grid
3. Read `old_width` and `flagged_count` from the stream
4. For each cell index `i`:
   - Compute `col = i % old_width`, `row = i / old_width`
   - Set `flag_grid[col + row * new_width] |= 0x02`

The `0x02` flag (bit 1) marks the cell in the new grid. The legacy format only stores bit 1; all other bits are zero.

#### Version 101–102 (Modern Bulk Format)

The modern format stores grid dimensions and a flat byte array:

| Offset | Type | Field | Description |
|--------|------|-------|-------------|
| 24 | uint32 | width | Grid width (cells) |
| 28 | uint32 | height | Grid height (cells) |
| 32 | uint8[width × height] | flags | 1 byte per cell, row-major |

Processing:
1. Call `Grid2D__Resize(grid, width, height)` to allocate the byte grid
2. Bulk-read `width × height` bytes via `StreamReader__Read`

Total file size: `24 + 8 + width × height` bytes.

## In-Memory Layout

The cell flag grid is a flat byte array at `CTerrain3 + 4336` (`0x10F0`), managed by a `Grid2D` struct:

```c
struct Grid2D {                         // 40 bytes
    /* +0x00 */ uint32  width;          // grid width (cells)
    /* +0x04 */ uint32  height;         // grid height (cells)
    /* +0x18 */ void   *data;           // heap-allocated uint8[width * height]
    /* +0x20 */ uint8   owns_memory;    // 1 = free data on resize/destroy
};
```

Each cell is a single byte. Flag bits are combined with `|=` during loading and by other terrain subsystems.

## Grid Dimensions

The orchestrator passes `(gridWidth - 1, gridHeight - 1)` as the grid dimensions:

```c
t3CellFlags__Read(
    terrain_data + 4336,              // Grid2D struct
    archive_reader,
    *(_DWORD *)(terrain_data + 296) - 1,  // heightmap.sizeX - 1
    *(_DWORD *)(terrain_data + 300) - 1   // heightmap.sizeY - 1
);
```

The cell flag grid is one cell smaller than the heightmap in each dimension — cells occupy the spaces between height vertices.

## Terrain Loading Context

Loaded as **step 3** of the terrain pipeline by `CTerrain3__LoadTerrainData`. The `Grid2D` struct lives at offset +4336 (`0x10F0`) within `CTerrain3`.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
