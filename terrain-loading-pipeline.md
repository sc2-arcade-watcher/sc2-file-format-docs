# Terrain Loading Pipeline

The terrain subsystem loads 7 binary data files from the archive in a fixed order. All loading is orchestrated by the terrain data loader, which takes an archive reader, a CPU/GPU mode flag, and the terrain container (`CTerrain3`, about 4632 bytes). A descriptor sub-struct (`t3HeightMapDesc`, at `CTerrain3+296`; see [t3terrain-xml.md](t3terrain-xml.md)) holds grid parameters, texture sets, cliff/ramp arrays, and the heightmap name strings. Lifecycle is managed by a terrain data initializer and a clearing routine.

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

```c
struct CTerrain3 {                              // ~4632 bytes (S2C build 96921)
    /* +0x000 */  uint8_t     unknown[288];     // pre-descriptor region (rendering state, transform)
    /* +0x120 */  int32_t     xml_version;      // t3Terrain.xml version (default 115)
    // --- t3HeightMapDesc sub-struct starts at +0x128 ---
    /* +0x128 */  int32_t     grid_width;
    /* +0x12C */  int32_t     grid_height;
    /* +0x130 */  float       x_offset;         // world-space origin
    /* +0x134 */  float       y_offset;
    /* +0x138 */  float       z_offset;
    /* +0x13C */  float       x_offset_2;
    /* +0x140 */  float       y_offset_2;
    /* +0x144 */  float       z_offset_2;
    /* +0x148 */  float       quantize_bias;    // from t3Terrain.xml heightMap attrs
    /* +0x14C */  float       quantize_scale;
    /* +0x150 */  float       cell_width;       // default 1.0f
    /* +0x154 */  float       cell_height;      // default 1.0f
    /* +0x158 */  float       uv_tiling_x;      // default 1.0f
    /* +0x15C */  float       uv_tiling_y;      // default 1.0f
    /* +0x160 */  float       standard_height;  // default 1.0f
    /* +0x168 */  int32_t     heightmap_flags;
    /* +0x170 */  SSOString   heightmap_name;   // "t3HeightMap"
    /* +0x180 */  SSOString80 tile_set;         // 88B
    /* +0x1D8 */  SSOString80 texture_sets[8];  // 8 x 88B = 704B
    /* +0x498 */  SSOString40 textures[64];     // 64 x 48B = 3072B
    /* +0x1098 */ int32_t     block_grid_w;     // (grid_width-1)>>3
    /* +0x109C */ int32_t     block_grid_h;     // (grid_height-1)>>3
    /* +0x10A0 */ void       *block_grid_data;  // 4B per cell, zeroed
    /* +0x10A8 */ DynArray    cliff_sets;       // 56B stride, 24B descriptor
    /* +0x10C0 */ DynArray    ramps;            // 240B stride; each entry starts with an 8-byte object header
    /* +0x10D8 */ DynArray    cliff_doodads;    // 416B stride; each entry starts with an 8-byte object header
    /* +0x10F0 */ Grid2D      cell_flags;       // width*height byte grid
    /* +0x1118 */ SSOString   cellflags_name;   // "t3CellFlags"
    /* +0x1128 */ int32_t     halfres_w;        // (grid_width-1)>>1
    /* +0x112C */ int32_t     halfres_h;        // (grid_height-1)>>1
    /* +0x1130 */ void       *halfres_data;     // 12B per cell, zeroed
    /* +0x1138 */ SSOString   texmask_name;     // "t3TextureMasks"
    /* +0x1148 */ int32_t     texmask_version;  // default 102
    /* +0x1160 */ void       *tex_surface[2];   // GPU texture surface objects
    /* +0x1170 */ int32_t     vertcol_count;
    /* +0x1178 */ int32_t     vertcol_capacity;
    /* +0x117C */ int32_t     vertcol_flags;    // default 8
    /* +0x1180 */ void       *vertcol_data;     // 56B per VertColEntry
    /* +0x1188 */ SSOString   vertcol_name;     // "t3VertCol"
    // --- end of t3HeightMapDesc ---
    /* +0x1198 */ DynArray    hardtile_groups;  // 120B stride (HardTileGroup)
    /* +0x11C0 */ DynArray    fluffdoodad;      // 12B stride (FluffDoodadEntry)
    /* +0x11E8 */ DynArray    water_bodies;     // 368B stride; each entry starts with an 8-byte object header
    /* +0x1200 */ DynArray    water_wave_entries; // 112B stride; each entry starts with an 8-byte object header
};
```

`SSOString80` and `SSOString40` are 88-byte and 48-byte small-string variants of the container described in [sso-string.md](sso-string.md). The block grid (`block_grid_w` at +4248, 1/8 resolution, 4 bytes per cell) and the half-resolution grid (`halfres_data` at +4400, 1/2 resolution, 12 bytes per cell) are zero-initialized allocations.

The wave entry record is 112 bytes: an 8-byte object header, an 88-byte `SSOString80` name and 16 bytes of data. The water body record is 368 bytes: an 8-byte object header, two `SSOString80` names, wave records (116-byte stride) and bulk float/flag fields. Other record strides: cliff set 56 B, ramp 240 B, cliff doodad 416 B, hard-tile group 120 B (tile entry 60 B), fluff doodad entry 12 B, vertex color entry 56 B. After loading, the hard-tile data (all groups and tiles) is folded into an XOR hash used as an integrity checksum; the source records no further algorithm detail. The terrain render node is 376 bytes and owns a 2x2 set of sub-nodes.

## TerrainVertex Layout

The 40-byte vertex grid is allocated by the height map vertex-grid allocator and filled by the vertex-grid initializer. The grid descriptor lives at `terrain+112`.

```c
struct TerrainVertex {                  // 40 bytes (0x28)
    /* +0x00 */ uint32  state;          // not initialized by allocator (implicitly 0)
    /* +0x04 */ float   world_x;        // world-space X position
    /* +0x08 */ float   world_y;        // world-space Y position
    /* +0x0C */ float   world_z;        // combined: base_height + height_adjust
    /* +0x10 */ float   base_height;    // heightBase * quantizeScale - quantizeBias
    /* +0x14 */ float   height_adjust;  // heightAdjustments * quantizeScale - quantizeBias
    /* +0x18 */ float   base_height_saved; // copy of base_height (undo reference)
    /* +0x1C */ uint16  terrain_mask;   // from t3HeightMapCell.mask; bit 0x9000 = cliff
    /* +0x1E */ int32   default_height; // engine default height constant
    /* +0x22 */ int32   alpha;          // default 255 (vertex opacity)
    /* +0x26 */ uint16  _pad_26;
};
// Grid descriptor at terrain+112: {int width, int height, ..., TerrainVertex *data at +24, byte owns at +32}
```

**Field semantics:**
- `world_z` = `base_height + height_adjust` — recalculated by the height-brush applier on each modification
- `terrain_mask` — bit `0x9000` tested by the validated height sampler for cliff detection; bit `0x1000` cleared during cell geometry rebuild
- `base_height_saved` — written with same value as `base_height` during initial load; provides undo baseline

## Error Handling

Each reader returns a success/failure byte. If any reader fails, the terrain data loader returns 0 immediately — partial terrain loads are not permitted. The t3TextureMasks reader is the only step where failure is checked inline (all earlier steps presumably assert internally).

## Writer (Editor Only)

The Editor binary contains the `t3Terrain` archive save routine, which writes all terrain files back to the archive. Individual writers:

| File | Writer |
|------|--------|
| t3TextureMasks | the `t3TextureMasks` writer |
| t3HardTile | the `t3HardTile` writer |
| t3FluffDoodad | the `t3FluffDoodad` writer |

Writers for HeightMap, VertCol, CellFlags, and Water are embedded within the `t3Terrain` archive save routine.

## Related Documentation

- [t3terrain-xml.md](t3terrain-xml.md) — XML metadata file parsed before binary files: grid dims, textures, cliffs, ramps, dequantization params
- [t3heightmap.md](t3heightmap.md) — full header + cell struct + dequantization formula
- [t3vertcol.md](t3vertcol.md) — header + 56 B entries with variable sub-data, v103/v104 differences
- [t3cellflags.md](t3cellflags.md) — 24 B header, legacy sparse vs modern bulk paths
- [t3hardtile.md](t3hardtile.md) — group→tile hierarchy, 3D position + unit normal validation
- [t3fluffdoodad.md](t3fluffdoodad.md) — v101 group legacy, v102/v103 flat 12 B entries
- [t3texturemasks.md](t3texturemasks.md) — full header + tiled nibble encoding + pixel layout
- [t3water.md](t3water.md) — 3-level struct hierarchy, 7-version matrix, UV scale evolution
