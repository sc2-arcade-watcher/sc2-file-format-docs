# Terrain Loading Pipeline

The terrain subsystem loads 7 binary data files from the archive in a fixed order. All loading is orchestrated by the terrain data loader, which takes an archive reader, a CPU/GPU mode flag, and the terrain container. A descriptor (`t3HeightMapDesc`, see [t3terrain-xml.md](t3terrain-xml.md)) holds grid parameters, texture sets, cliff/ramp arrays, and the heightmap name strings. Lifecycle is managed by a terrain data initializer and a clearing routine.

## Caller Chain

The scene terrain loader resolves the `t3Terrain` archive path, then the terrain archive loader initializes the terrain data and runs the 7-file reader below, followed by post-load processing. The height map vertex grid ("Height Sample Table") is built afterwards.

## Load Order

| Step | File | Magic | Reader | Description |
|------|------|-------|--------|-------------|
| 1 | t3HeightMap | `0x50414D48` `"HMAP"` | the `t3HeightMap` reader | Per-cell height grid (3 × uint16 per cell) |
| 2 | t3VertCol | `0x4C435456` `"VTCL"` | the `t3VertCol` reader | Per-vertex color data (56 B per entry) |
| 3 | t3CellFlags | `0x5443464C` `"LFCT"` | the `t3CellFlags` reader | Per-cell flag bytes |
| 4 | t3HardTile | `0x54445248` `"HRDT"` | the `t3HardTile` reader | Cliff/hard-surface geometry tiles |
| 5 | t3FluffDoodad | `0x54464C44` `"DLFT"` | the `t3FluffDoodad` reader | Decorative prop placement |
| 6 | t3TextureMasks | `0x4B53414D` `"MASK"` | the `t3TextureMasks` CPU-path reader / the `t3TextureMasks` GPU-path reader | Terrain texture blend weights (8 layers) |
| 7 | t3Water | `0x52544157` `"WATR"` | the `t3Water` reader | Water body definitions and wave entries |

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
