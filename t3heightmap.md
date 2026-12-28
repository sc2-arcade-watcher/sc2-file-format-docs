# t3HeightMap File Format

Binary terrain heightmap file stored inside SC2Map/SC2Mod archives. Contains per-cell height data and terrain mask values for the map's terrain grid.

## On-Disk Format

### Header (<!-- generated: size:t3HeightMapHeader -->32<!-- /generated: size:t3HeightMapHeader --> bytes)

<!-- generated: struct:t3HeightMapHeader -->
```c
struct t3HeightMapHeader {              // 32 bytes (0x20)
    /* +0x00 */ uint32_t         magic;        // 'HMAP' (0x50414D48)
    /* +0x04 */ uint32_t         version;      // must be 101
    /* +0x08 */ uint32_t         sizeX;        // grid points in X: map width in cells + 1; must equal the first value of <heightMap dim>
    /* +0x0C */ uint32_t         sizeY;        // grid points in Y: map height in cells + 1; must equal the second value of <heightMap dim>
    /* +0x10 */ uint8_t          padding[16];  // read with the header, not used
};
```
<!-- /generated: struct:t3HeightMapHeader -->

<!-- generated: bytes:t3HeightMapHeader -->
<img src="img/bytes/t3HeightMapHeader.svg" alt="Byte map of t3HeightMapHeader">

<!-- /generated: bytes:t3HeightMapHeader -->

### Cell Data (<!-- generated: size:t3HeightMapCell -->6<!-- /generated: size:t3HeightMapCell --> bytes per cell)

Immediately follows the header. `sizeX * sizeY` cells in **row-major order** (Y outer loop, X inner loop).

<!-- generated: struct:t3HeightMapCell -->
```c
struct t3HeightMapCell {                // 6 bytes (0x6)
    /* +0x00 */ uint16_t         heightBase;         // base height; height = value * quantizeScale - quantizeBias
    /* +0x02 */ uint16_t         heightAdjustments;  // height offset, scaled the same way and added to the base height
    /* +0x04 */ uint16_t         mask;               // terrain layer mask, copied unchanged to the vertex grid; 1 when no file is read
};
```
<!-- /generated: struct:t3HeightMapCell -->

<!-- generated: bytes:t3HeightMapCell -->
<img src="img/bytes/t3HeightMapCell.svg" alt="Byte map of t3HeightMapCell">

<!-- /generated: bytes:t3HeightMapCell -->

Total file size: `32 + 6 * sizeX * sizeY` bytes.

### Read order

<!-- generated: stream:t3_height_map -->
**T3HeightMap**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3HeightMapHeader` |  | all |  |
| `cells` | `T3HeightMapCell` | header.size_y * header.size_x | all | row by row: index = y * size_x + x |
<!-- /generated: stream:t3_height_map -->

Checked on real files: version 101; the client's reader accepts no other version.

### Validation Rules

The `t3HeightMap` reader enforces:

1. `magic == 0x50414D48` ("HMAP" in ASCII, little-endian)
2. `version == 101` (no range — exactly 101, both `<= 0x65` and `>= 0x65`)
3. `sizeX` and `sizeY` must equal the two values of `<heightMap dim>` in `t3Terrain.xml`. They count grid points, so each is one more than the map size in cells that `MapInfo` stores: a 256 × 256 map has a 257 × 257 height map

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
| `quantizeScale` | +0x14 | 0.0 if absent, 0.1 if unreadable | Multiplier converting uint16 raw values to float |
| `standardHeight` | +0x18 | 0.0 if absent, 8.0 if unreadable | Reference "flat" height for terrain level calculations |

### Formula

The height map vertex-grid initializer dequantizes each cell independently:

```c
// Per-cell dequantization
float base_z   = (float)cell.heightBase * quantizeScale - quantizeBias;
float adj      = (float)cell.heightAdjustments * quantizeScale - quantizeBias;

// World-space vertex height
float world_z  = base_z * cell_height_scale + origin_z + adj;
```

Where `cell_height_scale` and `origin_z` are terrain geometry parameters from the terrain height map object (not from the file).

### Format Corrections

The community-documented format contains two errors verified against the binary:

1. **Field order is reversed.** The community doc lists `heightAdjustments` at offset +0 and `heightBase` at +2. The actual order is `heightBase` first (+0), `heightAdjustments` second (+2). Confirmed by the reader writing `cell->heightBase` for the first uint16 read and `cell->heightAdjustments` for the second.

2. **Dequantization formula is incorrect.** The community formula:
   ```
   level = (heightAdjustments + heightBase) * quantizeScale
           - quantizeBias - standardHeight - 1
   ```
   This sums the two uint16 values as integers then applies a single scale+bias. The actual engine dequantizes each field **separately** (`value * quantizeScale - quantizeBias`), then combines them with additional geometry transforms (`cell_height_scale`, `origin_z`). The `standardHeight` parameter is not used in the per-cell dequantization formula — it serves as a reference height for other terrain systems (cliff level calculations, etc.).

## In-Memory Struct

<!-- generated: struct:t3HeightMap -->
```c
struct t3HeightMap {                    // 28 bytes (0x1C)
    /* +0x00 */ uint32_t         sizeX;           // grid points in X: map width in cells + 1
    /* +0x04 */ uint32_t         sizeY;           // grid points in Y: map height in cells + 1
    /* +0x08 */ t3HeightMapCell * cells;          // row-major; (sizeX * sizeY + 16) & ~15 entries allocated
    /* +0x10 */ float            quantizeBias;    // from t3Terrain.xml; 0.0 if the attribute is absent or does not parse
    /* +0x14 */ float            quantizeScale;   // from t3Terrain.xml; 0.0 if the attribute is absent, 0.1 if it does not parse
    /* +0x18 */ float            standardHeight;  // from t3Terrain.xml; 0.0 if the attribute is absent, 8.0 if it does not parse
};
```
<!-- /generated: struct:t3HeightMap -->



Buffer allocation rounds up: `count = (sizeX * sizeY + 16) & ~0xF`, then allocates `count * 6` bytes. This provides 16-element aligned padding beyond the actual cell count.

## Terrain Loading Pipeline

For the complete terrain loading sequence, see [terrain-loading-pipeline.md](terrain-loading-pipeline.md).

After file reading, the height map reader dequantizes height data into the vertex grid and a welding pass stitches adjacent geometry patches.

## XML Parameter Source

The `quantizeBias`, `quantizeScale`, and `standardHeight` parameters are parsed from the terrain's XML configuration by the terrain XML deserializer. The XML element path is `terrain` > `heightMap` > `vertData`, with attribute names matching the parameter names exactly. See [t3terrain-xml.md](t3terrain-xml.md) for the full XML schema.

## Reader and Writer Behaviour

- **Reader** (`t3HeightMap`): Reads 32-byte header, validates magic/version/dimensions, streams sizeX*sizeY cells (6 bytes each) into self->cells buffer. Returns 1 always (errors silently leave default cell values).

The vertex-grid initializer takes `sizeX`, `sizeY`, `quantizeScale`, `quantizeBias` and an optional reusable cell buffer, applies the dequantization formula above to every cell, builds the world-space vertex grid and reports the average base height (the adjustments are not included). The welding pass iterates the terrain geometry patches and stitches adjacent patches horizontally and vertically to eliminate seams.

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. `self` of `t3HeightMap_Read` is the start of `t3HeightMapDesc`, whose string at `+0x48` holds the file name. `CTerrain3HeightMap` is the terrain object of the running game, a different class from `CTerrain3`; its layout is not described here.

<!-- generated: functions:t3heightmap -->
| Prototype | Purpose |
|---|---|
| `bool t3HeightMap_Read(t3HeightMap * self, const PathView * base_path)` | Allocates default cells, then fills them from the file if the header matches; always returns true. |
| `bool CTerrain3HeightMap_InitVertexGrid(CTerrain3HeightMap * self, uint32_t width, uint32_t height, float quantize_scale, float quantize_bias, const t3HeightMapCell * cells, float * out_average_height)` | Turns the height cells into the world-space vertex grid and reports the average base height; NULL cells mean a flat default grid. |
| `bool t3HeightMap_Write(const t3HeightMapDesc * desc, const PathView * base_path)` | Editor: Writes the version 101 header and the 6-byte cells. |
<!-- /generated: functions:t3heightmap -->
