# t3CellFlags File Format

Binary terrain cell flags file stored inside SC2Map/SC2Mod archives. Contains a per-cell byte grid of terrain flags (passability, creep, etc.), loaded as step 3 of the terrain pipeline by the `t3CellFlags` reader.

## On-Disk Format

### Header (<!-- generated: size:t3CellFlagsHeader -->24<!-- /generated: size:t3CellFlagsHeader --> bytes)

<!-- generated: struct:t3CellFlagsHeader -->
```c
struct t3CellFlagsHeader {              // 24 bytes (0x18)
    /* +0x00 */ uint32_t         magic;     // 'LFCT' (0x5443464C)
    /* +0x04 */ uint32_t         version;   // at most 102; 100 and below use the sparse layout, 101 and 102 the flat byte grid
    /* +0x08 */ char             _pad[16];  // read with the header, not used
};
```
<!-- /generated: struct:t3CellFlagsHeader -->

<!-- generated: bytes:t3CellFlagsHeader -->
<img src="img/bytes/t3CellFlagsHeader.svg" alt="Byte map of t3CellFlagsHeader">

<!-- /generated: bytes:t3CellFlagsHeader -->

Shorter than the 32-byte headers of t3HeightMap and t3SyncCliffLevel. No grid dimensions in the header. Up to version 100 the grid takes its size from the caller (one less than the height map in each direction); versions 101 and 102 store width and height behind the header, and the client uses these without comparing them with the map.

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
   - If `col < new_width` and `row < new_height`, set `flag_grid[col + row * new_width] |= 0x02`

The `0x02` flag (bit 1) marks the cell in the new grid. The legacy format only stores bit 1; all other bits are zero.

#### Version 101–102 (Modern Bulk Format)

The modern format stores grid dimensions and a flat byte array:

| Offset | Type | Field | Description |
|--------|------|-------|-------------|
| 24 | uint32 | width | Grid width (cells) |
| 28 | uint32 | height | Grid height (cells) |
| 32 | uint8[width × height] | flags | 1 byte per cell, row-major |

Processing:
1. Call the 2D grid resize routine (`grid, width, height`) to allocate the byte grid
2. Bulk-read `width × height` bytes via the stream reader's field read routine

Total file size: `24 + 8 + width × height` bytes.

### Read order

<!-- generated: stream:t3_cell_flags -->
**T3CellFlags**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3CellFlagsHeader` |  | all |  |
| `old_width` | `u32` |  | up to 100 | width of the grid that the indices refer to |
| `index_count` | `u32` |  | up to 100 |  |
| `cell_indices` | `i32` | index_count | up to 100 | each sets flag 0x02 at column index % old_width, row index / old_width, if that cell is inside the terrain grid |
| `width` | `u32` |  | 101+ |  |
| `height` | `u32` |  | 101+ |  |
| `flags` | `raw` | width * height | 101+ | one byte per cell, row by row |
<!-- /generated: stream:t3_cell_flags -->

Checked on real files: versions 101 and 102; other versions follow the client's reader.

## In-Memory Layout

The cell flag grid is a flat byte array managed by a `Grid2D` struct:

<!-- generated: struct:Grid2D -->
```c
struct Grid2D {                         // 40 bytes (0x28)
    /* +0x00 */ uint32_t         width;        // grid width in cells
    /* +0x04 */ uint32_t         height;       // grid height in cells
    /* +0x08 */ char             _reserved[16];
    /* +0x18 */ void *           data;         // heap buffer of width * height bytes, one per cell, row-major
    /* +0x20 */ uint8_t          owns_memory;  // nonzero = data is freed on resize
    /* +0x21 */ char             _pad[7];
};
```
<!-- /generated: struct:Grid2D -->

Each cell is a single byte. Flag bits are combined with `|=` during loading and by other terrain subsystems.

## Grid Dimensions

The orchestrator passes `(gridWidth - 1, gridHeight - 1)` as the grid dimensions. The reader uses them up to version 100; from version 101 on the size stored in the file replaces them:

```c
t3CellFlags_read(                      // descriptive name
    terrain_data + 4336,              // Grid2D struct
    archive_reader,
    *(_DWORD *)(terrain_data + 296) - 1,  // heightmap.sizeX - 1
    *(_DWORD *)(terrain_data + 300) - 1   // heightmap.sizeY - 1
);
```

The cell flag grid is one cell smaller than the heightmap in each dimension — cells occupy the spaces between height vertices.

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked.

<!-- generated: functions:t3cellflags -->
| Prototype | Purpose |
|---|---|
| `bool t3CellFlags_Read(Grid2D * grid, const PathView * base_path, uint32_t grid_width, uint32_t grid_height)` | Reads the flag grid; the size parameters are used only for versions up to 100, later files carry their own size; always returns true. |
| `bool t3CellFlags_Write(const Grid2D * grid, const PathView * base_path)` | Editor: Writes version 102: header, width, height, one byte per cell. |
<!-- /generated: functions:t3cellflags -->

## Terrain Loading Context

Loaded as **step 3** of the terrain pipeline by the terrain data loader.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
