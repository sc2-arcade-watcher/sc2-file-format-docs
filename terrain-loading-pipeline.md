# Terrain Loading Pipeline

The terrain subsystem loads 7 binary data files from the archive in a fixed order. All loading is orchestrated by the terrain data loader, which takes an archive reader, a CPU/GPU mode flag, and the terrain container (`CTerrain3`, <!-- generated: size:CTerrain3 -->4632<!-- /generated: size:CTerrain3 --> bytes). A descriptor sub-struct (`t3HeightMapDesc`, at `CTerrain3+296`; see [t3terrain-xml.md](t3terrain-xml.md)) holds grid parameters, texture sets, cliff/ramp arrays, and the heightmap name strings. Lifecycle is managed by a terrain data initializer and a clearing routine.

## Caller Chain

The scene terrain loader resolves the `t3Terrain` archive path, then the terrain archive loader initializes the terrain data and runs the 7-file reader below, followed by post-load processing. The height map vertex grid ("Height Sample Table") is built afterwards.

## Load Order

| Step | File | Magic | Reader | Struct Offset | Description |
|------|------|-------|--------|---------------|-------------|
| 1 | t3HeightMap | `0x50414D48` `"HMAP"` | the `t3HeightMap` reader | +296 | Per-cell height grid (3 × uint16 per cell) |
| 2 | t3VertCol | `0x4C435456` `"VTCL"` | the `t3VertCol` reader | +296 | Per-vertex color data (56 B per entry) |
| 3 | t3CellFlags | `0x5443464C` `"LFCT"` | the `t3CellFlags` reader | +4336 | Per-cell flag bytes |
| 4 | t3HardTile | `0x54445248` `"HRDT"` | the `t3HardTile` reader | +4504 | Cliff/hard-surface geometry tiles |
| 5 | t3FluffDoodad | `0x54464C44` `"DLFT"` | the `t3FluffDoodad` reader | +4544 | Decorative prop placement |
| 6 | t3TextureMasks | `0x4B53414D` `"MASK"` | the `t3TextureMasks` CPU-path reader / the `t3TextureMasks` GPU-path reader | +4408 | Terrain texture blend weights (8 layers) |
| 7 | t3Water | `0x52544157` `"WATR"` | the `t3Water` reader | +0 (full struct) | Water body definitions and wave entries |

```mermaid
flowchart TD
    XML["t3Terrain.xml"] --> HM["1. t3HeightMap"]
    HM --> VC["2. t3VertCol"]
    VC --> CF["3. t3CellFlags"]
    CF --> HT["4. t3HardTile"]
    HT --> FD["5. t3FluffDoodad"]
    FD --> TM["6. t3TextureMasks (CPU or GPU path)"]
    TM --> W["7. t3Water"]
    W --> POST["post-load processing"]
    POST --> VG["height map vertex grid"]
    XML -. parse fails .-> FAIL["load fails"]
    TM -. read fails .-> FAIL
    W -. read fails .-> FAIL
```

## CPU vs GPU Path

The second parameter controls how t3TextureMasks is loaded:

- **CPU path**: calls the `t3TextureMasks` CPU-path reader with downsampled dimensions `(8 × grid_width - 8, 8 × grid_height - 8)` — decodes into a CPU memory buffer (uint16 array). Used by the Editor for terrain manipulation.
- **GPU path**: calls the `t3TextureMasks` GPU-path reader — decodes blend data directly into GPU texture surfaces. Used during normal game rendering.

All other terrain files use the same reader regardless of mode.

## Version Ranges

Each file type has its own version scheme:

| File | Version Range | Notes |
|------|--------------|-------|
| t3HeightMap | 101 only | Fixed version, no range |
| t3VertCol | 103–104 | v104 adds enabled flag + blend_mode field |
| t3CellFlags | ≤ 102 | v ≤ 100 sparse flag list; v 101–102 bulk byte grid |
| t3HardTile | 102 only | Groups of tiles with 3D position + unit normal |
| t3FluffDoodad | 101–103 | v101 group+tile hierarchy; v102 flat; v103 adds flag byte |
| t3TextureMasks | ≤ 102 | v < 102 raw pixels; v ≥ 102 tiled nibbles |
| t3Water | 104–110 | 7 versions; 368 B body + 116 B wave records |

## CTerrain3 Struct Layout

<!-- generated: struct:CTerrain3 -->
```c
struct CTerrain3 {                      // 4632 bytes (0x1218)
    /* +0x0000 */ SSOString260     name;                 // string of 260-character capacity, empty after construction
    /* +0x0110 */ PathMeta16       name_meta;
    /* +0x0120 */ int32_t          xml_version;          // t3Terrain.xml version; 115 after construction, replaced by <terrain version> (0 if absent)
    /* +0x0124 */ uint8_t          _pad_124[4];
    /* +0x0128 */ int32_t          grid_width;
    /* +0x012C */ int32_t          grid_height;
    /* +0x0130 */ t3HeightMapCell * height_cells;        // height cell array; grid_width and grid_height give its size
    /* +0x0138 */ float            quantize_bias;        // <vertData quantizeBias>; 0.0 after reset and when the attribute does not parse
    /* +0x013C */ float            quantize_scale;       // <vertData quantizeScale>; 0.0 after reset, 0.1 when the attribute is present but does not parse
    /* +0x0140 */ float            standard_height;      // <vertData standardHeight>; 0.0 after reset, 8.0 when the attribute is present but does not parse
    /* +0x0144 */ float            offset_x;             // world origin X; first value of <heightMap offset>
    /* +0x0148 */ float            offset_y;             // world origin Y; second value of <heightMap offset>
    /* +0x014C */ float            offset_z;             // world height origin; third value of <heightMap offset>
    /* +0x0150 */ float            cell_width;           // world size of a grid step in X (<heightMap scale>); default 1.0
    /* +0x0154 */ float            cell_height;          // world size of a grid step in Y (<heightMap scale>); default 1.0
    /* +0x0158 */ float            scale_z;              // height multiplier (<heightMap scale>); default 1.0
    /* +0x015C */ float            uv_tiling_0;          // first value of <heightMap uvtiling>; default 1.0
    /* +0x0160 */ float            uv_tiling_1;          // second value of <heightMap uvtiling>; default 1.0
    /* +0x0164 */ float            uv_tiling_2;          // third value of <heightMap uvtiling>; default 0.0
    /* +0x0168 */ float            uv_tiling_3;          // fourth value of <heightMap uvtiling>; default 0.0
    /* +0x016C */ uint8_t          _pad_16C[4];
    /* +0x0170 */ SSOString8       heightmap_name;       // <vertData name>; default "t3HeightMap"
    /* +0x0180 */ SSOString80      tile_set;             // cliff tile set name (<heightMap tileSet>)
    /* +0x01D8 */ SSOString80      texture_sets[8];      // texture set names, 8 slots selected by <textureSet i>
    /* +0x0498 */ SSOString40      textures[64];         // texture names, 64 slots selected by <texture i> (from version 114)
    /* +0x1098 */ int32_t          block_grid_w;         // block grid width, (dim_x-1)/8
    /* +0x109C */ int32_t          block_grid_h;         // block grid height, (dim_y-1)/8
    /* +0x10A0 */ void *           block_grid_data;      // one uint32 tile set index per block; allocation zeroes only the first width*height bytes
    /* +0x10A8 */ DynArray         cliff_sets;           // array of 56-byte cliff set entries (<cliffSetList>)
    /* +0x10C0 */ DynArray         ramps;                // array of 240-byte ramp entries (<rampList>)
    /* +0x10D8 */ DynArray         cliff_doodads;        // array of 416-byte cliff doodad entries (<cliffDoodadList>)
    /* +0x10F0 */ Grid2D           cell_flags;           // flag byte per grid cell, filled from t3CellFlags
    /* +0x1118 */ SSOString8       cellflags_name;       // cell flags file name; default "t3CellFlags"
    /* +0x1128 */ int32_t          halfres_w;            // cliff cell grid width, (dim_x-1)/2
    /* +0x112C */ int32_t          halfres_h;            // cliff cell grid height, (dim_y-1)/2
    /* +0x1130 */ void *           halfres_data;         // cliff cells, 12 bytes each, zeroed on allocation
    /* +0x1138 */ SSOString8       texmask_name;         // texture mask name (<masks name>); default "t3TextureMasks"
    /* +0x1148 */ int32_t          texmask_unk_1148;     // zeroed on initialisation; meaning not established
    /* +0x114C */ uint32_t         texmask_version;      // texture mask version; default 102
    /* +0x1150 */ uint32_t         texmask_width;        // mask width; the buffer holds 4 * width * height bytes
    /* +0x1154 */ uint32_t         texmask_height;       // mask height
    /* +0x1158 */ void *           texmask_data;         // mask buffer
    /* +0x1160 */ void *           tex_surface[2];       // two GPU texture surface objects, released through their own method
    /* +0x1170 */ int32_t          vertcol_count;        // number of vertex colour entries
    /* +0x1174 */ uint8_t          _pad_1174[4];
    /* +0x1178 */ int32_t          vertcol_capacity;     // allocated entry capacity
    /* +0x117C */ int32_t          vertcol_grow_factor;  // minimum growth step of the entry array; default 8
    /* +0x1180 */ void *           vertcol_data;         // vertex colour entries, 56 bytes each
    /* +0x1188 */ SSOString8       vertcol_name;         // vertex colour file name; default "t3VertCol"
    /* +0x1198 */ DynArray         hardtile_groups;      // hard tile groups, 120 bytes each
    /* +0x11B0 */ SSOString8       hardtile_name;
    /* +0x11C0 */ DynArray         fluffdoodad;          // fluff doodad entries, 12 bytes each (unverified)
    /* +0x11D8 */ SSOString8       fluffdoodad_name;
    /* +0x11E8 */ DynArray         water_bodies;         // water bodies, 368 bytes each
    /* +0x1200 */ DynArray         water_wave_entries;   // water wave entries, 112 bytes each
};
```
<!-- /generated: struct:CTerrain3 -->

`SSOString80` and `SSOString40` are 88-byte and 48-byte small-string variants of the container described in [sso-string.md](sso-string.md). The block grid (`block_grid_w` at +4248, 1/8 resolution, 4 bytes per cell) and the half-resolution grid (`halfres_data` at +4400, 1/2 resolution, 12 bytes per cell) are allocations initialised on creation; of the block grid only the first width×height bytes are zeroed.

The wave entry record is 112 bytes: an 8-byte object header, an 88-byte `SSOString80` name and 16 bytes of data. The water body record is 368 bytes: an 8-byte object header, two `SSOString80` names, wave records (116-byte stride) and bulk float/flag fields. Other record strides: cliff set 56 B, ramp 240 B, cliff doodad 416 B, hard-tile group 120 B (tile entry 60 B), fluff doodad entry 12 B, vertex color entry 56 B. After loading, the hard-tile data (all groups and tiles) is folded into an XOR hash used as an integrity checksum; the source records no further algorithm detail. The terrain render node is 376 bytes and owns a 2x2 set of sub-nodes.

## TerrainVertex Layout

The 40-byte vertex grid is allocated by the height map vertex-grid allocator and filled by the vertex-grid initializer. The grid descriptor lives at `terrain+112`.

<!-- generated: struct:TerrainVertex -->
```c
struct TerrainVertex {                  // 40 bytes (0x28)
    /* +0x00 */ uint32_t         state;              // not written by the grid allocator or initialiser (unverified)
    /* +0x04 */ float            world_x;            // world X: column * cell size X + origin X
    /* +0x08 */ float            world_y;            // world Y: row * cell size Y + origin Y
    /* +0x0C */ float            world_z;            // final height: base_height + height_adjust
    /* +0x10 */ float            base_height;        // (heightBase * quantizeScale - quantizeBias) * scale Z + origin Z
    /* +0x14 */ float            height_adjust;      // heightAdjustments * quantizeScale - quantizeBias
    /* +0x18 */ float            base_height_saved;  // base_height as loaded; restores it and serves as the height brush's starting value
    /* +0x1C */ uint16_t         terrain_mask;       // copied from the height map cell mask; used as the vertex's cliff level
    /* +0x1E */ int32_t          default_height;     // initialised to 0xFFFFFFFF; meaning not established
    /* +0x22 */ int32_t          alpha;              // initialised to 255
    /* +0x26 */ uint16_t         _pad;
};
```
<!-- /generated: struct:TerrainVertex -->

**Field semantics:**
- `world_z` = `base_height + height_adjust` — recalculated by the height-brush applier on each modification
- `terrain_mask` — read as the vertex's cliff level. Bits `0x9000` and `0x1000` belong to the separate half-resolution mask grid (`terrain+120`), not to this field
- `base_height_saved` — written with same value as `base_height` during initial load; provides undo baseline

## Functions

Client functions, build 5.0.15.96921. The readers of the single files are listed on the page of each format.

<!-- generated: functions:terrain-loading-pipeline -->
| Prototype | Purpose |
|---|---|
| `bool CTerrain3_LoadTerrainData(PathView * base_path, bool cpu_masks, CTerrain3 * terrain)` | Parses t3Terrain.xml, then calls the seven binary readers in order; false when the XML, the texture masks or the water file fails. |
| `CTerrain3 * CTerrain3_Init(CTerrain3 * self)` | Constructor of the load-time container: default file names, XML version 115, growth steps of the arrays. |
| `bool CTerrain3_Validate(const CTerrain3 * terrain)` | Limits applied to loaded terrain: XML version at most 115, (dim - 1) divisible by 4 on both axes, height map name not empty, masks reserved word below 1 (signed), masks version at most 102 and size at most 2048 x 2048, every cliff set named and with an index below the count. |
<!-- /generated: functions:terrain-loading-pipeline -->

## Error Handling

If parsing `t3Terrain.xml` fails, no binary file is read. Among the binary readers only the t3TextureMasks and t3Water results are checked; the other readers' return values are ignored. A t3TextureMasks failure ends the load before t3Water.

After loading, `CTerrain3_Validate` applies these limits to the whole terrain:

- XML version at most 115;
- (`dim` - 1) divisible by 4 on both axes;
- the height map file name is not empty;
- texture masks: version at most 102, size at most 2048 x 2048, reserved word below 1 (signed);
- every cliff set has a name, and its index is below the number of cliff sets.

## Writer (Editor Only)

The Editor binary contains the `t3Terrain` archive save routine, which writes all terrain files back to the archive. Individual writers:

| File | Writer |
|------|--------|
| t3TextureMasks | the `t3TextureMasks` writer |
| t3HardTile | the `t3HardTile` writer |
| t3FluffDoodad | the `t3FluffDoodad` writer |

HeightMap, VertCol and CellFlags also have their own writers, called by the save routine; no Water writer has been identified.

## Related Documentation

- [t3terrain-xml.md](t3terrain-xml.md) — XML metadata file parsed before binary files: grid dims, textures, cliffs, ramps, dequantization params
- [t3heightmap.md](t3heightmap.md) — full header + cell struct + dequantization formula
- [t3vertcol.md](t3vertcol.md) — header + 56 B entries with variable sub-data, v103/v104 differences
- [t3cellflags.md](t3cellflags.md) — 24 B header, legacy sparse vs modern bulk paths
- [t3hardtile.md](t3hardtile.md) — group→tile hierarchy, 3D position + unit normal validation
- [t3fluffdoodad.md](t3fluffdoodad.md) — v101 group legacy, v102/v103 flat 12 B entries
- [t3texturemasks.md](t3texturemasks.md) — full header + tiled nibble encoding + pixel layout
- [t3water.md](t3water.md) — 3-level struct hierarchy, 7-version matrix, UV scale evolution
