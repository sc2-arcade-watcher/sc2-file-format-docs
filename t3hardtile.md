# t3HardTile File Format

Binary terrain hard-tile (cliff geometry) file stored inside SC2Map/SC2Mod archives. Contains groups of cliff/hard-surface tiles with 3D positions, unit normals, and per-tile flags. Loaded as step 4 of the terrain pipeline by `t3HardTile__Read`.

## On-Disk Format

### Header (24 bytes)

```c
struct t3HardTile__Header {             // 24 bytes
    /* +0x00 */ uint32  magic;          // 'HRDT' (0x54445248 LE)
    /* +0x04 */ uint32  version;        // must be exactly 102 (0x66)
    /* +0x08 */ uint8   padding[16];    // zeros
};
```

### Validation

The reader uses a combined 5-byte check that validates both magic and version in a single comparison. Only version 102 is accepted — no version range.

### Two-Level Hierarchy

The data section is structured as **groups** containing **tile entries**:

```
Header (24 B)
├── uint32 group_count
├── Group 0
│   ├── uint32 tile_count
│   ├── TileEntry[tile_count]  (variable per-tile fields)
│   ├── uint8 flag_a, flag_b, flag_c
│   ├── string group_name (length-prefixed)
│   └── int32 model_index
├── Group 1
│   └── ...
└── Group N
```

### Per-Tile On-Disk Fields

Each tile reads 14 fields sequentially from the stream (50 bytes of fixed data + 2 trailing bytes):

| Order | Type | Size | Field | Notes |
|-------|------|------|-------|-------|
| 1 | int32 | 4 | pos_x | 3D position X |
| 2 | int32 | 4 | pos_y | 3D position Y |
| 3 | int32 | 4 | pos_z | 3D position Z |
| 4 | float | 4 | normal_x | Surface normal X |
| 5 | float | 4 | normal_y | Surface normal Y |
| 6 | float | 4 | normal_z | Surface normal Z |
| 7–12 | int32[6] | 24 | field_18..field_2C | Geometry/material data |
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
    // reject tile (set error flag)
```

This ensures the normal is a unit vector within 1% tolerance.

### Scale Validation

The scale field is checked:

```c
if (scale < 0.0f)
    // reject tile
```

### Per-Group Trailer Fields

After all tiles in a group, the reader reads:

| Order | Type | Field | Notes |
|-------|------|-------|-------|
| 1 | uint8 | flag_a | Group-level flag |
| 2 | uint8 | flag_b | Group-level flag |
| 3 | uint8 | flag_c | Group-level flag |
| 4 | string | name | Length-prefixed via `StreamReader__ReadString` |
| 5 | int32 | model_index | Model reference (-1 = none) |

## In-Memory Structs

### t3HardTile__TileEntry (60 bytes)

```c
struct t3HardTile__TileEntry {          // 60 bytes
    /* +0x00 */ int32   pos_x;
    /* +0x04 */ int32   pos_y;
    /* +0x08 */ int32   pos_z;
    /* +0x0C */ float   normal_x;       // unit normal, validated [0.99, 1.01] magnitude
    /* +0x10 */ float   normal_y;
    /* +0x14 */ float   normal_z;
    /* +0x18 */ int32   field_18;       // geometry/material data (6 fields)
    /* +0x1C */ int32   field_1C;
    /* +0x20 */ int32   field_20;
    /* +0x24 */ int32   field_24;
    /* +0x28 */ int32   field_28;
    /* +0x2C */ int32   field_2C;
    /* +0x30 */ float   scale;          // must be >= 0.0
    /* +0x34 */ int32   field_34;
    /* +0x38 */ uint8   flag_a;
    /* +0x39 */ uint8   flag_b;
    /* +0x3A */ uint8   _pad_3A[2];
};
```

### t3HardTile__Group (120 bytes)

```c
struct t3HardTile__Group {              // 120 bytes
    /* +0x00 */ uint32  tile_count;     // number of tile entries in this group
    /* +0x04 */ uint8   _pad_04[4];
    /* +0x08 */ uint32  capacity;       // tile array allocated capacity
    /* +0x0C */ uint32  grow_factor;    // default 8
    /* +0x10 */ t3HardTile__TileEntry *tiles;  // heap array of tile entries
    /* +0x18 */ char    name[88];       // SSOString80 — group name (88 bytes)
    /* +0x70 */ uint8   flag_a;
    /* +0x71 */ uint8   flag_b;
    /* +0x72 */ uint8   flag_c;
    /* +0x73 */ uint8   _pad_73;
    /* +0x74 */ int32   model_index;    // -1 = none
};
```

## Read Pipeline

```c
char __fastcall t3HardTile__Read(
    DynArray *group_array,      // array descriptor at CTerrain3+4504
    __int64  *archive_reader    // VFS archive handle
);
```

Sequence:
1. Open VFS stream for "t3HardTile" file type
2. Free existing entries via `t3HardTile__FreeEntries`
3. Read 24-byte header, validate combined magic+version
4. Read `uint32 group_count`
5. For each group:
   - Read `uint32 tile_count`
   - For each tile: read 16 fields, validate normal magnitude and scale sign
   - Append tile via `t3HardTile__AppendTileEntry`
   - Read 3 flag bytes + group name string + model_index
   - Append group via `t3HardTile__AppendGroup`
6. On any validation failure: `t3HardTile__Reset` clears the array and resets the VFS path
7. Close stream; always returns 1

## Terrain Loading Context

Loaded as **step 4** of the terrain pipeline by `CTerrain3__LoadTerrainData`. The group array descriptor lives at offset +4504 (`0x1198`) within `CTerrain3`.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
