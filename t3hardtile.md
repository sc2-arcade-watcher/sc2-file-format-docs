# t3HardTile File Format

Binary terrain hard-tile (cliff geometry) file stored inside SC2Map/SC2Mod archives. Contains groups of cliff/hard-surface tiles with 3D positions, unit normals, and per-tile flags. Loaded as step 4 of the terrain pipeline by the `t3HardTile` reader.

## On-Disk Format

### Header (24 bytes)

<!-- generated: struct:t3HardTileHeader -->
```c
struct t3HardTileHeader {               // 24 bytes (0x18)
    /* +0x00 */ uint32_t         magic;        // 'HRDT' (0x54445248)
    /* +0x04 */ uint32_t         version;      // must be 102
    /* +0x08 */ uint8_t          padding[16];  // read with the header, not used; written as zeros
};
```
<!-- /generated: struct:t3HardTileHeader -->

<!-- generated: bytes:t3HardTileHeader -->
<img src="img/bytes/t3HardTileHeader.svg" alt="Byte map of t3HardTileHeader">

<!-- /generated: bytes:t3HardTileHeader -->

### Validation

The reader uses a single 8-byte comparison that covers magic and version. Only version 102 is accepted — no version range.

### Two-Level Hierarchy

The data section is structured as **groups** containing **tile entries**:

```
Header (24 B)
├── uint32 group_count
├── Group 0
│   ├── uint32 tile_count
│   ├── TileEntry[tile_count]  (variable per-tile fields)
│   ├── uint8 flag_a, flag_b, flag_c
│   ├── string group_name (null-terminated, at most 79 characters)
│   └── int32 model_index
├── Group 1
│   └── ...
└── Group N
```

### Per-Tile On-Disk Fields

Each tile reads 16 fields sequentially from the stream (14 4-byte values = 56 bytes, then 2 flag bytes):

| Order | Type | Size | Field | Notes |
|-------|------|------|-------|-------|
| 1 | float | 4 | pos_x | 3D position X |
| 2 | float | 4 | pos_y | 3D position Y |
| 3 | float | 4 | pos_z | 3D position Z |
| 4 | float | 4 | normal_x | Surface normal X |
| 5 | float | 4 | normal_y | Surface normal Y |
| 6 | float | 4 | normal_z | Surface normal Z |
| 7-9 | float | 12 | field_18, field_1C, field_20 | a vector, purpose unknown |
| 10-12 | int32 | 12 | field_24, field_28, field_2C | geometry/material data (unverified) |
| 13 | float | 4 | scale | Must be ≥ 0.0 |
| 14 | int32 | 4 | field_34 | |
| 15 | uint8 | 1 | flag_a | |
| 16 | uint8 | 1 | flag_b | |

Total: 58 bytes per tile on disk.

### Normal Validation

Each tile's normal vector is validated:

```c
float mag = sqrtf(normal_x * normal_x + normal_y * normal_y + normal_z * normal_z);
if (mag < 0.99f || mag > 1.01f)
    // reading stops and every group already loaded is removed
```

This ensures the normal is a unit vector within 1% tolerance.

### Scale Validation

The scale field is checked:

```c
if (scale < 0.0f)
    // reading stops and every group already loaded is removed
```

### Per-Group Trailer Fields

After all tiles in a group, the reader reads:

| Order | Type | Field | Notes |
|-------|------|-------|-------|
| 1 | uint8 | flag_a | Group-level flag |
| 2 | uint8 | flag_b | Group-level flag |
| 3 | uint8 | flag_c | Group-level flag |
| 4 | string | name | Null-terminated, at most 79 characters |
| 5 | int32 | model_index | Number given to the created tile group; -1 = the client picks an unused one |

### Read Order

Every read in file order, as the header `include/sc2/format/t3_hard_tile.hpp` does it. Checked on real files: version 102.

<!-- generated: stream:t3_hard_tile -->
**T3HardTile**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3HardTileHeader` |  | all |  |
| `group_count` | `u32` |  | all |  |
| `groups` | `T3HardTileFileGroup` | group_count | all |  |

**T3HardTileFileTile**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `pos_x` | `f32` |  | all |  |
| `pos_y` | `f32` |  | all |  |
| `pos_z` | `f32` |  | all |  |
| `normal_x` | `f32` |  | all |  |
| `normal_y` | `f32` |  | all |  |
| `normal_z` | `f32` |  | all |  |
| `field_18` | `f32` |  | all |  |
| `field_1c` | `f32` |  | all |  |
| `field_20` | `f32` |  | all |  |
| `field_24` | `i32` |  | all |  |
| `field_28` | `i32` |  | all |  |
| `field_2c` | `i32` |  | all |  |
| `scale` | `f32` |  | all | at least 0.0 |
| `field_34` | `i32` |  | all |  |
| `flag_a` | `u8` |  | all |  |
| `flag_b` | `u8` |  | all |  |

**T3HardTileFileGroup**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `tile_count` | `u32` |  | all |  |
| `tiles` | `T3HardTileFileTile` | tile_count | all |  |
| `flag_a` | `u8` |  | all |  |
| `flag_b` | `u8` |  | all |  |
| `flag_c` | `u8` |  | all |  |
| `name` | `strz` |  | all | capped at `80` |
| `model_index` | `i32` |  | all |  |
<!-- /generated: stream:t3_hard_tile -->

## In-Memory Structs

### t3HardTileTileEntry (60 bytes)

<!-- generated: struct:t3HardTileTileEntry -->
```c
struct t3HardTileTileEntry {            // 60 bytes (0x3C)
    /* +0x00 */ float            pos_x;
    /* +0x04 */ float            pos_y;
    /* +0x08 */ float            pos_z;
    /* +0x0C */ float            normal_x;  // unit normal; a length outside 0.99 to 1.01 discards all groups
    /* +0x10 */ float            normal_y;
    /* +0x14 */ float            normal_z;
    /* +0x18 */ float            field_18;  // first of three floats, purpose unknown
    /* +0x1C */ float            field_1C;
    /* +0x20 */ float            field_20;
    /* +0x24 */ int32_t          field_24;
    /* +0x28 */ int32_t          field_28;
    /* +0x2C */ int32_t          field_2C;
    /* +0x30 */ float            scale;     // a negative value discards all groups
    /* +0x34 */ int32_t          field_34;
    /* +0x38 */ uint8_t          flag_a;
    /* +0x39 */ uint8_t          flag_b;
    /* +0x3A */ char             _pad[2];
};
```
<!-- /generated: struct:t3HardTileTileEntry -->

### t3HardTileGroup (120 bytes)

<!-- generated: struct:t3HardTileGroup -->
```c
struct t3HardTileGroup {                // 120 bytes (0x78)
    /* +0x00 */ uint32_t         tile_count;   // number of tiles in this group
    /* +0x04 */ char             _pad_4[4];
    /* +0x08 */ uint32_t         capacity;     // allocated length of the tile array
    /* +0x0C */ uint32_t         grow_factor;  // minimum growth step of the tile array; default 8
    /* +0x10 */ t3HardTileTileEntry * tiles;   // heap array of tiles
    /* +0x18 */ char             name[88];     // tile definition name, looked up when the group is created; null-terminated in the file, at most 79 characters
    /* +0x70 */ uint8_t          flag_a;
    /* +0x71 */ uint8_t          flag_b;
    /* +0x72 */ uint8_t          flag_c;
    /* +0x73 */ char             _pad_73;
    /* +0x74 */ int32_t          model_index;  // number given to the created tile group; -1 (default) = the client picks an unused one
};
```
<!-- /generated: struct:t3HardTileGroup -->

## Read Pipeline

The reader fills the terrain's tile-group array from the archive member.

Sequence:
1. Open the archive stream for "t3HardTile" file type
2. Free existing entries via the `t3HardTile` entry release routine
3. Read 24-byte header, validate combined magic+version
4. Read `uint32 group_count`
5. For each group:
   - Read `uint32 tile_count`
   - For each tile: read 16 fields, validate normal magnitude and scale sign
   - Append tile via the `t3HardTile` tile-entry append routine
   - Read 3 flag bytes + group name string + model_index
   - Append group via the `t3HardTile` group append routine
6. On any validation failure: the array is cleared and the stream path reset
7. Close stream; always returns 1

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. The array elements are `t3HardTileGroup`. The second parameter of the checksum function is an optional object with a lookup by name; what it stands for is unknown.

<!-- generated: functions:t3hardtile -->
| Prototype | Purpose |
|---|---|
| `bool t3HardTile_Read(DynArray * groups, const PathView * base_path)` | Reads the groups and tiles; a bad normal, a negative scale or a short file clears all groups and the file name; always returns true. |
| `uint32_t t3HardTile_ComputeChecksum(const t3HardTileGroup * group, void * unknown_2)` | XOR checksum of one group: float products and integer fields of each tile, the three flags, a hash of the group name. |
| `bool t3HardTile_Write(const DynArray * groups, const PathView * base_path)` | Editor: Writes version 102 groups and tiles. |
<!-- /generated: functions:t3hardtile -->

## Terrain Loading Context

Loaded as **step 4** of the terrain pipeline by the terrain data loader.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
