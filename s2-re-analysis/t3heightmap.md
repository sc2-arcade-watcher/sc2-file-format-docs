# t3HeightMap File Format

Binary terrain heightmap file stored inside SC2Map/SC2Mod archives. Contains per-cell height data and terrain mask values for the map's terrain grid.

## On-Disk Format

### Header (32 bytes)

```c
struct t3HeightMap__Header {        // 32 bytes
    /* +0x00 */ uint32  magic;      // 'HMAP' (0x50414D48 LE)
    /* +0x04 */ uint32  version;    // must be exactly 101 (0x65)
    /* +0x08 */ uint32  sizeX;      // terrain grid width (cells)
    /* +0x0C */ uint32  sizeY;      // terrain grid height (cells)
    /* +0x10 */ uint8   padding[16];
};
```

### Cell Data (6 bytes per cell)

Immediately follows the header. `sizeX * sizeY` cells in **row-major order** (Y outer loop, X inner loop).

```c
struct t3HeightMap__Cell {                // 6 bytes
    /* +0x00 */ uint16  heightBase;       // primary height (plateau/base elevation)
    /* +0x02 */ uint16  heightAdjustments;// fine height offset (dents/jitters)
    /* +0x04 */ uint16  mask;             // terrain layer mask
};
```

Total file size: `32 + 6 * sizeX * sizeY` bytes.

### Validation Rules

The reader at `t3HeightMap__Read` (`0x1411A1240`) enforces:

1. `magic == 0x50414D48` ("HMAP" in ASCII, little-endian)
2. `version == 101` (no range — exactly 101, both `<= 0x65` and `>= 0x65`)
3. `sizeX` and `sizeY` must match the pre-configured terrain dimensions from the map metadata

### Default Cell Values

When the cell buffer is allocated before reading, cells are initialized to:
- `heightBase = 0`
- `heightAdjustments = 0`
- `mask = 1`

## Dequantization (Height to World-Space)

Three float parameters from `t3Terrain.xml` control height dequantization:

| Parameter | t3HeightMap Offset | Default | Description |
|-----------|-------------------|---------|-------------|
| `quantizeBias` | +0x10 | 0.0 | Zero-point offset subtracted after scaling |
| `quantizeScale` | +0x14 | 0.1 | Multiplier converting uint16 raw values to float |
| `standardHeight` | +0x18 | 8.0 | Reference "flat" height for terrain level calculations |

### Formula

`CTerrain3HeightMap__InitVertexGrid` (`0x14118CA70`) dequantizes each cell independently:

```c
// Per-cell dequantization (actual engine code, not the community formula)
float base_z   = (float)cell.heightBase * quantizeScale - quantizeBias;
float adj      = (float)cell.heightAdjustments * quantizeScale - quantizeBias;

// World-space vertex height
float world_z  = base_z * cell_height_scale + origin_z + adj;
```

Where `cell_height_scale` and `origin_z` are terrain geometry parameters from the CTerrain3HeightMap object (not from the file).

### External Documentation Corrections

The community-documented format (e.g. from SC2 modding wikis) contains two errors verified against the binary:

1. **Field order is reversed.** The community doc lists `heightAdjustments` at offset +0 and `heightBase` at +2. The actual order is `heightBase` first (+0), `heightAdjustments` second (+2). Confirmed by the decompiled reader writing `cell->heightBase` for the first uint16 read and `cell->heightAdjustments` for the second.

2. **Dequantization formula is incorrect.** The community formula:
   ```
   level = (heightAdjustments + heightBase) * quantizeScale
           - quantizeBias - standardHeight - 1
   ```
   This sums the two uint16 values as integers then applies a single scale+bias. The actual engine dequantizes each field **separately** (`value * quantizeScale - quantizeBias`), then combines them with additional geometry transforms (`cell_height_scale`, `origin_z`). The `standardHeight` parameter is not used in the per-cell dequantization formula — it serves as a reference height for other terrain systems (cliff level calculations, etc.).

## In-Memory Struct

```c
struct t3HeightMap {                    // 28 bytes (minimum; extends further in terrain context)
    /* +0x00 */ uint32             sizeX;
    /* +0x04 */ uint32             sizeY;
    /* +0x08 */ t3HeightMap__Cell *cells;          // heap-allocated, (sizeX*sizeY+16)&~0xF entries
    /* +0x10 */ float              quantizeBias;   // from t3Terrain.xml
    /* +0x14 */ float              quantizeScale;   // from t3Terrain.xml
    /* +0x18 */ float              standardHeight;  // from t3Terrain.xml
};
```

The in-memory struct lives at offset +296 (`0x128`) within the parent `CTerrain3` terrain data structure.

Buffer allocation rounds up: `count = (sizeX * sizeY + 16) & ~0xF`, then allocates `count * 6` bytes. This provides 16-element aligned padding beyond the actual cell count.

## Terrain Loading Pipeline

`CTerrain3__LoadTerrainData` (`0x14119F340`) orchestrates terrain file reading:

```c
// CTerrain3__LoadTerrainData @ 0x14119F340
void __fastcall CTerrain3__LoadTerrainData(
    __int64 archive_reader,
    char    load_cell_flags,    // if true, reads t3CellFlags with full dimensions
    __int64 terrain_data        // parent CTerrain3 struct
);
```

| Order | Function | VA | Terrain Offset | File Type |
|-------|----------|-----|---------------|-----------|
| 1 | `t3HeightMap__Read` | `0x1411A1240` | +296 | t3HeightMap (HMAP) |
| 2 | `t3VertCol__Read` | `0x1411A2B60` | +296 | t3VertCol (VTCL) |
| 3 | `sub_14119F720` | `0x14119F720` | +4336 | t3CellFlags (MCLF) |
| 4 | `sub_1411A04E0` | `0x1411A04E0` | +4504 | t3TextureMasks |
| 5 | `sub_14119FB90` | `0x14119FB90` | +4544 | (additional terrain layer) |
| 6 | `sub_1411A1660` / `sub_1411A1D90` | `0x1411A1660` | +4408 | t3CellFlags (BC4 nibble-encoded layer masks) |
| 7 | `sub_1411A31E0` | `0x1411A31E0` | (terrain) | t3Water |

After file reading, `CTerrain3HeightMap__Read` (`0x141195670`) dequantizes height data into the vertex grid and `CTerrain3HeightMap__WeldGeoms` (`0x1411998F0`) stitches adjacent geometry patches.

## XML Parameter Source

The `quantizeBias`, `quantizeScale`, and `standardHeight` parameters are parsed from the terrain's XML configuration by `sub_1412733C0` (`0x1412733C0`), the terrain XML deserializer. The XML element path is `terrain` > `heightMap`, with attribute names matching the parameter names exactly.

## Function Catalog

```c
// t3HeightMap__Read @ 0x1411A1240
__int64 __fastcall t3HeightMap__Read(
    t3HeightMap *self,          // pre-configured with sizeX, sizeY
    __int64      archive_reader // VFS file handle with seek/read vtable
);
// Reads 32-byte header, validates magic/version/dimensions,
// streams sizeX*sizeY cells (6 bytes each) into self->cells buffer.
// Returns 1 always (errors silently leave default cell values).
```

```c
// CTerrain3HeightMap__InitVertexGrid @ 0x14118CA70
char __fastcall CTerrain3HeightMap__InitVertexGrid(
    __int64      terrain_heightmap,  // CTerrain3HeightMap object
    unsigned int sizeX,
    unsigned int sizeY,
    float        quantizeScale,
    float        quantizeBias,
    __int64      cell_buffer,        // 0 = allocate fresh; else reuse
    float       *avg_height_out      // receives average terrain height
);
// Dequantizes each cell: base_z = heightBase * scale - bias,
// adj = heightAdjustments * scale - bias. Builds world-space vertex grid.
```

```c
// CTerrain3HeightMap__Read @ 0x141195670
// Top-level heightmap processor. Calls InitVertexGrid, WeldGeoms,
// then navigation mesh and collision sub-passes.
```

```c
// CTerrain3HeightMap__WeldGeoms @ 0x1411998F0
// Iterates terrain geometry patches (sizeX * sizeY), stitches
// adjacent patches horizontally and vertically to eliminate seams.
```

```c
// CTerrain3__LoadTerrainData @ 0x14119F340
// Terrain loading pipeline. Reads all terrain sub-files in order:
// t3HeightMap, t3VertCol, t3CellFlags, t3TextureMasks, water/cliff layers.
```

```c
// CTerrain3__TerrainData__Init @ 0x14119BC20
// Initializes terrain data struct. Sets up SSOStrings for file type names
// (t3CellFlags, t3TextureMasks, t3HeightMap, t3VertCol), default parameters.
```
