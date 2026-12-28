// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: terrain (80 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: terrain
struct DynArray {  // 24 bytes (0x18)
    uint32_t count;  // number of elements
    uint32_t _pad_4;
    uint32_t capacity;  // allocated element capacity
    uint32_t grow_factor;  // minimum growth step when the array is enlarged
    void * data;  // element buffer
};
static_assert(sizeof(DynArray) == 24, "DynArray");
static_assert(offsetof(DynArray, count) == 0x0, "DynArray.count");
static_assert(offsetof(DynArray, _pad_4) == 0x4, "DynArray._pad_4");
static_assert(offsetof(DynArray, capacity) == 0x8, "DynArray.capacity");
static_assert(offsetof(DynArray, grow_factor) == 0xC, "DynArray.grow_factor");
static_assert(offsetof(DynArray, data) == 0x10, "DynArray.data");

// domain: terrain
struct Grid2D {  // 40 bytes (0x28)
    uint32_t width;  // grid width in cells
    uint32_t height;  // grid height in cells
    char _reserved[16];
    void * data;  // heap buffer of width * height bytes, one per cell, row-major
    uint8_t owns_memory;  // nonzero = data is freed on resize
    char _pad_21[7];
};
static_assert(sizeof(Grid2D) == 40, "Grid2D");
static_assert(offsetof(Grid2D, width) == 0x0, "Grid2D.width");
static_assert(offsetof(Grid2D, height) == 0x4, "Grid2D.height");
static_assert(offsetof(Grid2D, _reserved) == 0x8, "Grid2D._reserved");
static_assert(offsetof(Grid2D, data) == 0x18, "Grid2D.data");
static_assert(offsetof(Grid2D, owns_memory) == 0x20, "Grid2D.owns_memory");
static_assert(offsetof(Grid2D, _pad_21) == 0x21, "Grid2D._pad_21");

// domain: terrain
struct CTerrain3 {  // 4632 bytes (0x1218)
    SSOString260 name;  // string of 260-character capacity, empty after construction
    PathMeta16 name_meta;
    int32_t xml_version;  // t3Terrain.xml version; 115 after construction, replaced by <terrain version> (0 if absent)
    uint8_t _pad_124[4];
    int32_t grid_width;
    int32_t grid_height;
    t3HeightMapCell * height_cells;  // height cell array; grid_width and grid_height give its size
    float quantize_bias;  // <vertData quantizeBias>; 0.0 after reset and when the attribute does not parse
    float quantize_scale;  // <vertData quantizeScale>; 0.0 after reset, 0.1 when the attribute is present but does not parse
    float standard_height;  // <vertData standardHeight>; 0.0 after reset, 8.0 when the attribute is present but does not parse
    float offset_x;  // world origin X; first value of <heightMap offset>
    float offset_y;  // world origin Y; second value of <heightMap offset>
    float offset_z;  // world height origin; third value of <heightMap offset>
    float cell_width;  // world size of a grid step in X (<heightMap scale>); default 1.0
    float cell_height;  // world size of a grid step in Y (<heightMap scale>); default 1.0
    float scale_z;  // height multiplier (<heightMap scale>); default 1.0
    float uv_tiling_0;  // first value of <heightMap uvtiling>; default 1.0
    float uv_tiling_1;  // second value of <heightMap uvtiling>; default 1.0
    float uv_tiling_2;  // third value of <heightMap uvtiling>; default 0.0
    float uv_tiling_3;  // fourth value of <heightMap uvtiling>; default 0.0
    uint8_t _pad_16C[4];
    SSOString8 heightmap_name;  // <vertData name>; default "t3HeightMap"
    SSOString80 tile_set;  // cliff tile set name (<heightMap tileSet>)
    SSOString80 texture_sets[8];  // texture set names, 8 slots selected by <textureSet i>
    SSOString40 textures[64];  // texture names, 64 slots selected by <texture i> (from version 114)
    int32_t block_grid_w;  // block grid width, (dim_x-1)/8
    int32_t block_grid_h;  // block grid height, (dim_y-1)/8
    void * block_grid_data;  // one uint32 tile set index per block; allocation zeroes only the first width*height bytes
    DynArray cliff_sets;  // array of 56-byte cliff set entries (<cliffSetList>)
    DynArray ramps;  // array of 240-byte ramp entries (<rampList>)
    DynArray cliff_doodads;  // array of 416-byte cliff doodad entries (<cliffDoodadList>)
    Grid2D cell_flags;  // flag byte per grid cell, filled from t3CellFlags
    SSOString8 cellflags_name;  // cell flags file name; default "t3CellFlags"
    int32_t halfres_w;  // cliff cell grid width, (dim_x-1)/2
    int32_t halfres_h;  // cliff cell grid height, (dim_y-1)/2
    void * halfres_data;  // cliff cells, 12 bytes each, zeroed on allocation
    SSOString8 texmask_name;  // texture mask name (<masks name>); default "t3TextureMasks"
    int32_t texmask_unk_1148;  // zeroed on initialisation; meaning not established
    uint32_t texmask_version;  // texture mask version; default 102
    uint32_t texmask_width;  // mask width; the buffer holds 4 * width * height bytes
    uint32_t texmask_height;  // mask height
    void * texmask_data;  // mask buffer
    void * tex_surface[2];  // two GPU texture surface objects, released through their own method
    int32_t vertcol_count;  // number of vertex colour entries
    uint8_t _pad_1174[4];
    int32_t vertcol_capacity;  // allocated entry capacity
    int32_t vertcol_grow_factor;  // minimum growth step of the entry array; default 8
    void * vertcol_data;  // vertex colour entries, 56 bytes each
    SSOString8 vertcol_name;  // vertex colour file name; default "t3VertCol"
    DynArray hardtile_groups;  // hard tile groups, 120 bytes each
    SSOString8 hardtile_name;
    DynArray fluffdoodad;  // fluff doodad entries, 12 bytes each (unverified)
    SSOString8 fluffdoodad_name;
    DynArray water_bodies;  // water bodies, 368 bytes each
    DynArray water_wave_entries;  // water wave entries, 112 bytes each
};
static_assert(sizeof(CTerrain3) == 4632, "CTerrain3");
static_assert(offsetof(CTerrain3, name) == 0x0, "CTerrain3.name");
static_assert(offsetof(CTerrain3, name_meta) == 0x110, "CTerrain3.name_meta");
static_assert(offsetof(CTerrain3, xml_version) == 0x120, "CTerrain3.xml_version");
static_assert(offsetof(CTerrain3, _pad_124) == 0x124, "CTerrain3._pad_124");
static_assert(offsetof(CTerrain3, grid_width) == 0x128, "CTerrain3.grid_width");
static_assert(offsetof(CTerrain3, grid_height) == 0x12C, "CTerrain3.grid_height");
static_assert(offsetof(CTerrain3, height_cells) == 0x130, "CTerrain3.height_cells");
static_assert(offsetof(CTerrain3, quantize_bias) == 0x138, "CTerrain3.quantize_bias");
static_assert(offsetof(CTerrain3, quantize_scale) == 0x13C, "CTerrain3.quantize_scale");
static_assert(offsetof(CTerrain3, standard_height) == 0x140, "CTerrain3.standard_height");
static_assert(offsetof(CTerrain3, offset_x) == 0x144, "CTerrain3.offset_x");
static_assert(offsetof(CTerrain3, offset_y) == 0x148, "CTerrain3.offset_y");
static_assert(offsetof(CTerrain3, offset_z) == 0x14C, "CTerrain3.offset_z");
static_assert(offsetof(CTerrain3, cell_width) == 0x150, "CTerrain3.cell_width");
static_assert(offsetof(CTerrain3, cell_height) == 0x154, "CTerrain3.cell_height");
static_assert(offsetof(CTerrain3, scale_z) == 0x158, "CTerrain3.scale_z");
static_assert(offsetof(CTerrain3, uv_tiling_0) == 0x15C, "CTerrain3.uv_tiling_0");
static_assert(offsetof(CTerrain3, uv_tiling_1) == 0x160, "CTerrain3.uv_tiling_1");
static_assert(offsetof(CTerrain3, uv_tiling_2) == 0x164, "CTerrain3.uv_tiling_2");
static_assert(offsetof(CTerrain3, uv_tiling_3) == 0x168, "CTerrain3.uv_tiling_3");
static_assert(offsetof(CTerrain3, _pad_16C) == 0x16C, "CTerrain3._pad_16C");
static_assert(offsetof(CTerrain3, heightmap_name) == 0x170, "CTerrain3.heightmap_name");
static_assert(offsetof(CTerrain3, tile_set) == 0x180, "CTerrain3.tile_set");
static_assert(offsetof(CTerrain3, texture_sets) == 0x1D8, "CTerrain3.texture_sets");
static_assert(offsetof(CTerrain3, textures) == 0x498, "CTerrain3.textures");
static_assert(offsetof(CTerrain3, block_grid_w) == 0x1098, "CTerrain3.block_grid_w");
static_assert(offsetof(CTerrain3, block_grid_h) == 0x109C, "CTerrain3.block_grid_h");
static_assert(offsetof(CTerrain3, block_grid_data) == 0x10A0, "CTerrain3.block_grid_data");
static_assert(offsetof(CTerrain3, cliff_sets) == 0x10A8, "CTerrain3.cliff_sets");
static_assert(offsetof(CTerrain3, ramps) == 0x10C0, "CTerrain3.ramps");
static_assert(offsetof(CTerrain3, cliff_doodads) == 0x10D8, "CTerrain3.cliff_doodads");
static_assert(offsetof(CTerrain3, cell_flags) == 0x10F0, "CTerrain3.cell_flags");
static_assert(offsetof(CTerrain3, cellflags_name) == 0x1118, "CTerrain3.cellflags_name");
static_assert(offsetof(CTerrain3, halfres_w) == 0x1128, "CTerrain3.halfres_w");
static_assert(offsetof(CTerrain3, halfres_h) == 0x112C, "CTerrain3.halfres_h");
static_assert(offsetof(CTerrain3, halfres_data) == 0x1130, "CTerrain3.halfres_data");
static_assert(offsetof(CTerrain3, texmask_name) == 0x1138, "CTerrain3.texmask_name");
static_assert(offsetof(CTerrain3, texmask_unk_1148) == 0x1148, "CTerrain3.texmask_unk_1148");
static_assert(offsetof(CTerrain3, texmask_version) == 0x114C, "CTerrain3.texmask_version");
static_assert(offsetof(CTerrain3, texmask_width) == 0x1150, "CTerrain3.texmask_width");
static_assert(offsetof(CTerrain3, texmask_height) == 0x1154, "CTerrain3.texmask_height");
static_assert(offsetof(CTerrain3, texmask_data) == 0x1158, "CTerrain3.texmask_data");
static_assert(offsetof(CTerrain3, tex_surface) == 0x1160, "CTerrain3.tex_surface");
static_assert(offsetof(CTerrain3, vertcol_count) == 0x1170, "CTerrain3.vertcol_count");
static_assert(offsetof(CTerrain3, _pad_1174) == 0x1174, "CTerrain3._pad_1174");
static_assert(offsetof(CTerrain3, vertcol_capacity) == 0x1178, "CTerrain3.vertcol_capacity");
static_assert(offsetof(CTerrain3, vertcol_grow_factor) == 0x117C, "CTerrain3.vertcol_grow_factor");
static_assert(offsetof(CTerrain3, vertcol_data) == 0x1180, "CTerrain3.vertcol_data");
static_assert(offsetof(CTerrain3, vertcol_name) == 0x1188, "CTerrain3.vertcol_name");
static_assert(offsetof(CTerrain3, hardtile_groups) == 0x1198, "CTerrain3.hardtile_groups");
static_assert(offsetof(CTerrain3, hardtile_name) == 0x11B0, "CTerrain3.hardtile_name");
static_assert(offsetof(CTerrain3, fluffdoodad) == 0x11C0, "CTerrain3.fluffdoodad");
static_assert(offsetof(CTerrain3, fluffdoodad_name) == 0x11D8, "CTerrain3.fluffdoodad_name");
static_assert(offsetof(CTerrain3, water_bodies) == 0x11E8, "CTerrain3.water_bodies");
static_assert(offsetof(CTerrain3, water_wave_entries) == 0x1200, "CTerrain3.water_wave_entries");

// domain: terrain
struct DynBuffer {  // 24 bytes (0x18)
    uint32_t count;  // current length in bytes
    char _pad_4[4];
    uint32_t capacity;  // allocated length in bytes
    int32_t flags;  // bit 31: which allocator to use; bits 0-30: minimum growth step in bytes
    void * data;  // heap byte buffer
};
static_assert(sizeof(DynBuffer) == 24, "DynBuffer");
static_assert(offsetof(DynBuffer, count) == 0x0, "DynBuffer.count");
static_assert(offsetof(DynBuffer, _pad_4) == 0x4, "DynBuffer._pad_4");
static_assert(offsetof(DynBuffer, capacity) == 0x8, "DynBuffer.capacity");
static_assert(offsetof(DynBuffer, flags) == 0xC, "DynBuffer.flags");
static_assert(offsetof(DynBuffer, data) == 0x10, "DynBuffer.data");

// domain: terrain
struct TerrainLayers {  // 136 bytes (0x88)
    int32_t width;  // in cells
    int32_t height;
    TerrainLayerMask * masks[16];
};
static_assert(sizeof(TerrainLayers) == 136, "TerrainLayers");
static_assert(offsetof(TerrainLayers, width) == 0x0, "TerrainLayers.width");
static_assert(offsetof(TerrainLayers, height) == 0x4, "TerrainLayers.height");
static_assert(offsetof(TerrainLayers, masks) == 0x8, "TerrainLayers.masks");

// domain: terrain
struct TerrainLayerMask {  // 32 bytes (0x20)
    DynBuffer bits;  // one bit per half of each cell quarter, 8 per cell
    uint32_t bit_count;  // first dword of the layer file
    uint32_t _pad_1C;
};
static_assert(sizeof(TerrainLayerMask) == 32, "TerrainLayerMask");
static_assert(offsetof(TerrainLayerMask, bits) == 0x0, "TerrainLayerMask.bits");
static_assert(offsetof(TerrainLayerMask, bit_count) == 0x18, "TerrainLayerMask.bit_count");
static_assert(offsetof(TerrainLayerMask, _pad_1C) == 0x1C, "TerrainLayerMask._pad_1C");

// domain: terrain
struct PaintedLayerLookupEntry {  // 8 bytes (0x8)
    uint8_t paint_value;  // paint byte to match
    uint8_t _pad_1[3];
    int32_t mask_layer;  // index of the terrain mask layer to set (0-15); -1 ends the table
};
static_assert(sizeof(PaintedLayerLookupEntry) == 8, "PaintedLayerLookupEntry");
static_assert(offsetof(PaintedLayerLookupEntry, paint_value) == 0x0, "PaintedLayerLookupEntry.paint_value");
static_assert(offsetof(PaintedLayerLookupEntry, _pad_1) == 0x1, "PaintedLayerLookupEntry._pad_1");
static_assert(offsetof(PaintedLayerLookupEntry, mask_layer) == 0x4, "PaintedLayerLookupEntry.mask_layer");

// domain: terrain
struct TerrainPatchCell {  // 112 bytes (0x70)
    uint32_t sub_object_count;  // number of objects in sub_objects
    char _pad_4[12];  // bounds or flags (unverified)
    void ** sub_objects;  // array of pointers to the cell's patch objects
    char _rendering_state[88];  // LOD, visibility, culling data (unverified)
};
static_assert(sizeof(TerrainPatchCell) == 112, "TerrainPatchCell");
static_assert(offsetof(TerrainPatchCell, sub_object_count) == 0x0, "TerrainPatchCell.sub_object_count");
static_assert(offsetof(TerrainPatchCell, _pad_4) == 0x4, "TerrainPatchCell._pad_4");
static_assert(offsetof(TerrainPatchCell, sub_objects) == 0x10, "TerrainPatchCell.sub_objects");
static_assert(offsetof(TerrainPatchCell, _rendering_state) == 0x18, "TerrainPatchCell._rendering_state");

// domain: terrain
struct TerrainVertex {  // 40 bytes (0x28)
    uint32_t state;  // not written by the grid allocator or initialiser (unverified)
    float world_x;  // world X: column * cell size X + origin X
    float world_y;  // world Y: row * cell size Y + origin Y
    float world_z;  // final height: base_height + height_adjust
    float base_height;  // (heightBase * quantizeScale - quantizeBias) * scale Z + origin Z
    float height_adjust;  // heightAdjustments * quantizeScale - quantizeBias
    float base_height_saved;  // base_height as loaded; restores it and serves as the height brush's starting value
    uint16_t terrain_mask;  // copied from the height map cell mask; used as the vertex's cliff level
    int32_t default_height;  // initialised to 0xFFFFFFFF; meaning not established
    int32_t alpha;  // initialised to 255
    uint16_t _pad_26;
};
static_assert(sizeof(TerrainVertex) == 40, "TerrainVertex");
static_assert(offsetof(TerrainVertex, state) == 0x0, "TerrainVertex.state");
static_assert(offsetof(TerrainVertex, world_x) == 0x4, "TerrainVertex.world_x");
static_assert(offsetof(TerrainVertex, world_y) == 0x8, "TerrainVertex.world_y");
static_assert(offsetof(TerrainVertex, world_z) == 0xC, "TerrainVertex.world_z");
static_assert(offsetof(TerrainVertex, base_height) == 0x10, "TerrainVertex.base_height");
static_assert(offsetof(TerrainVertex, height_adjust) == 0x14, "TerrainVertex.height_adjust");
static_assert(offsetof(TerrainVertex, base_height_saved) == 0x18, "TerrainVertex.base_height_saved");
static_assert(offsetof(TerrainVertex, terrain_mask) == 0x1C, "TerrainVertex.terrain_mask");
static_assert(offsetof(TerrainVertex, default_height) == 0x1E, "TerrainVertex.default_height");
static_assert(offsetof(TerrainVertex, alpha) == 0x22, "TerrainVertex.alpha");
static_assert(offsetof(TerrainVertex, _pad_26) == 0x26, "TerrainVertex._pad_26");

// domain: terrain
struct TerrainZone {  // 264 bytes (0x108)
    int32_t tile_count;  // number of 60-byte tile entries, copied from the source hard tile group
    char _pad_4[12];
    void * tile_data;  // tile entry array copied from the source hard tile group; freed by the destructor
    char _pad_18[24];
    SSOString80 sso1;  // string freed by the destructor; content not established
    void * render_resource;  // handle created from the zone's tiles; released at terrain teardown if non-zero
    char _pad_90[8];
    SSOString80 group_name;  // copy of the source hard tile group's name
    int32_t dyn_count;  // number of 12-byte entries (unverified)
    int32_t _pad_F4;
    int32_t dyn_capacity;  // capacity of the 12-byte entry array
    uint32_t dyn_grow;  // low 31 bits: minimum number of elements added when the array grows (default 21); bit 31: the buffer is on the general heap
    void * dyn_data;  // array of 12-byte entries, freed by the destructor
};
static_assert(sizeof(TerrainZone) == 264, "TerrainZone");
static_assert(offsetof(TerrainZone, tile_count) == 0x0, "TerrainZone.tile_count");
static_assert(offsetof(TerrainZone, _pad_4) == 0x4, "TerrainZone._pad_4");
static_assert(offsetof(TerrainZone, tile_data) == 0x10, "TerrainZone.tile_data");
static_assert(offsetof(TerrainZone, _pad_18) == 0x18, "TerrainZone._pad_18");
static_assert(offsetof(TerrainZone, sso1) == 0x30, "TerrainZone.sso1");
static_assert(offsetof(TerrainZone, render_resource) == 0x88, "TerrainZone.render_resource");
static_assert(offsetof(TerrainZone, _pad_90) == 0x90, "TerrainZone._pad_90");
static_assert(offsetof(TerrainZone, group_name) == 0x98, "TerrainZone.group_name");
static_assert(offsetof(TerrainZone, dyn_count) == 0xF0, "TerrainZone.dyn_count");
static_assert(offsetof(TerrainZone, _pad_F4) == 0xF4, "TerrainZone._pad_F4");
static_assert(offsetof(TerrainZone, dyn_capacity) == 0xF8, "TerrainZone.dyn_capacity");
static_assert(offsetof(TerrainZone, dyn_grow) == 0xFC, "TerrainZone.dyn_grow");
static_assert(offsetof(TerrainZone, dyn_data) == 0x100, "TerrainZone.dyn_data");

// domain: terrain
struct t3CellFlagsHeader {  // 24 bytes (0x18)
    uint32_t magic;  // 'LFCT' (0x5443464C)
    uint32_t version;  // at most 102; 100 and below use the sparse layout, 101 and 102 the flat byte grid
    char _pad_8[16];  // read with the header, not used
};
static_assert(sizeof(t3CellFlagsHeader) == 24, "t3CellFlagsHeader");
static_assert(offsetof(t3CellFlagsHeader, magic) == 0x0, "t3CellFlagsHeader.magic");
static_assert(offsetof(t3CellFlagsHeader, version) == 0x4, "t3CellFlagsHeader.version");
static_assert(offsetof(t3CellFlagsHeader, _pad_8) == 0x8, "t3CellFlagsHeader._pad_8");

// domain: terrain
struct t3FluffDoodadEntry {  // 12 bytes (0xC)
    int32_t pos_x;  // cell X coordinate (unverified)
    int32_t pos_y;  // cell Y coordinate (unverified)
    int32_t flag;  // byte read from the file in version 103; 0 for versions 101 and 102
};
static_assert(sizeof(t3FluffDoodadEntry) == 12, "t3FluffDoodadEntry");
static_assert(offsetof(t3FluffDoodadEntry, pos_x) == 0x0, "t3FluffDoodadEntry.pos_x");
static_assert(offsetof(t3FluffDoodadEntry, pos_y) == 0x4, "t3FluffDoodadEntry.pos_y");
static_assert(offsetof(t3FluffDoodadEntry, flag) == 0x8, "t3FluffDoodadEntry.flag");

// domain: terrain
struct t3HardTileGroup {  // 120 bytes (0x78)
    uint32_t tile_count;  // number of tiles in this group
    char _pad_4[4];
    uint32_t capacity;  // allocated length of the tile array
    uint32_t grow_factor;  // minimum growth step of the tile array; default 8
    t3HardTileTileEntry * tiles;  // heap array of tiles
    char name[88];  // tile definition name, looked up when the group is created; null-terminated in the file, at most 79 characters
    uint8_t flag_a;
    uint8_t flag_b;
    uint8_t flag_c;
    char _pad_73;
    int32_t model_index;  // number given to the created tile group; -1 (default) = the client picks an unused one
};
static_assert(sizeof(t3HardTileGroup) == 120, "t3HardTileGroup");
static_assert(offsetof(t3HardTileGroup, tile_count) == 0x0, "t3HardTileGroup.tile_count");
static_assert(offsetof(t3HardTileGroup, _pad_4) == 0x4, "t3HardTileGroup._pad_4");
static_assert(offsetof(t3HardTileGroup, capacity) == 0x8, "t3HardTileGroup.capacity");
static_assert(offsetof(t3HardTileGroup, grow_factor) == 0xC, "t3HardTileGroup.grow_factor");
static_assert(offsetof(t3HardTileGroup, tiles) == 0x10, "t3HardTileGroup.tiles");
static_assert(offsetof(t3HardTileGroup, name) == 0x18, "t3HardTileGroup.name");
static_assert(offsetof(t3HardTileGroup, flag_a) == 0x70, "t3HardTileGroup.flag_a");
static_assert(offsetof(t3HardTileGroup, flag_b) == 0x71, "t3HardTileGroup.flag_b");
static_assert(offsetof(t3HardTileGroup, flag_c) == 0x72, "t3HardTileGroup.flag_c");
static_assert(offsetof(t3HardTileGroup, _pad_73) == 0x73, "t3HardTileGroup._pad_73");
static_assert(offsetof(t3HardTileGroup, model_index) == 0x74, "t3HardTileGroup.model_index");

// domain: terrain
struct t3HardTileTileEntry {  // 60 bytes (0x3C)
    float pos_x;
    float pos_y;
    float pos_z;
    float normal_x;  // unit normal; a length outside 0.99 to 1.01 discards all groups
    float normal_y;
    float normal_z;
    float field_18;  // first of three floats, purpose unknown
    float field_1C;
    float field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2C;
    float scale;  // a negative value discards all groups
    int32_t field_34;
    uint8_t flag_a;
    uint8_t flag_b;
    char _pad_3A[2];
};
static_assert(sizeof(t3HardTileTileEntry) == 60, "t3HardTileTileEntry");
static_assert(offsetof(t3HardTileTileEntry, pos_x) == 0x0, "t3HardTileTileEntry.pos_x");
static_assert(offsetof(t3HardTileTileEntry, pos_y) == 0x4, "t3HardTileTileEntry.pos_y");
static_assert(offsetof(t3HardTileTileEntry, pos_z) == 0x8, "t3HardTileTileEntry.pos_z");
static_assert(offsetof(t3HardTileTileEntry, normal_x) == 0xC, "t3HardTileTileEntry.normal_x");
static_assert(offsetof(t3HardTileTileEntry, normal_y) == 0x10, "t3HardTileTileEntry.normal_y");
static_assert(offsetof(t3HardTileTileEntry, normal_z) == 0x14, "t3HardTileTileEntry.normal_z");
static_assert(offsetof(t3HardTileTileEntry, field_18) == 0x18, "t3HardTileTileEntry.field_18");
static_assert(offsetof(t3HardTileTileEntry, field_1C) == 0x1C, "t3HardTileTileEntry.field_1C");
static_assert(offsetof(t3HardTileTileEntry, field_20) == 0x20, "t3HardTileTileEntry.field_20");
static_assert(offsetof(t3HardTileTileEntry, field_24) == 0x24, "t3HardTileTileEntry.field_24");
static_assert(offsetof(t3HardTileTileEntry, field_28) == 0x28, "t3HardTileTileEntry.field_28");
static_assert(offsetof(t3HardTileTileEntry, field_2C) == 0x2C, "t3HardTileTileEntry.field_2C");
static_assert(offsetof(t3HardTileTileEntry, scale) == 0x30, "t3HardTileTileEntry.scale");
static_assert(offsetof(t3HardTileTileEntry, field_34) == 0x34, "t3HardTileTileEntry.field_34");
static_assert(offsetof(t3HardTileTileEntry, flag_a) == 0x38, "t3HardTileTileEntry.flag_a");
static_assert(offsetof(t3HardTileTileEntry, flag_b) == 0x39, "t3HardTileTileEntry.flag_b");
static_assert(offsetof(t3HardTileTileEntry, _pad_3A) == 0x3A, "t3HardTileTileEntry._pad_3A");

// domain: terrain
struct t3HeightMap {  // 28 bytes (0x1C)
    uint32_t sizeX;  // grid points in X: map width in cells + 1
    uint32_t sizeY;  // grid points in Y: map height in cells + 1
    t3HeightMapCell * cells;  // row-major; (sizeX * sizeY + 16) & ~15 entries allocated
    float quantizeBias;  // from t3Terrain.xml; 0.0 if the attribute is absent or does not parse
    float quantizeScale;  // from t3Terrain.xml; 0.0 if the attribute is absent, 0.1 if it does not parse
    float standardHeight;  // from t3Terrain.xml; 0.0 if the attribute is absent, 8.0 if it does not parse
};
static_assert(sizeof(t3HeightMap) == 28, "t3HeightMap");
static_assert(offsetof(t3HeightMap, sizeX) == 0x0, "t3HeightMap.sizeX");
static_assert(offsetof(t3HeightMap, sizeY) == 0x4, "t3HeightMap.sizeY");
static_assert(offsetof(t3HeightMap, cells) == 0x8, "t3HeightMap.cells");
static_assert(offsetof(t3HeightMap, quantizeBias) == 0x10, "t3HeightMap.quantizeBias");
static_assert(offsetof(t3HeightMap, quantizeScale) == 0x14, "t3HeightMap.quantizeScale");
static_assert(offsetof(t3HeightMap, standardHeight) == 0x18, "t3HeightMap.standardHeight");

// domain: terrain
struct t3HeightMapCell {  // 6 bytes (0x6)
    uint16_t heightBase;  // base height; height = value * quantizeScale - quantizeBias
    uint16_t heightAdjustments;  // height offset, scaled the same way and added to the base height
    uint16_t mask;  // terrain layer mask, copied unchanged to the vertex grid; 1 when no file is read
};
static_assert(sizeof(t3HeightMapCell) == 6, "t3HeightMapCell");
static_assert(offsetof(t3HeightMapCell, heightBase) == 0x0, "t3HeightMapCell.heightBase");
static_assert(offsetof(t3HeightMapCell, heightAdjustments) == 0x2, "t3HeightMapCell.heightAdjustments");
static_assert(offsetof(t3HeightMapCell, mask) == 0x4, "t3HeightMapCell.mask");

// domain: terrain
struct t3HeightMapHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 'HMAP' (0x50414D48)
    uint32_t version;  // must be 101
    uint32_t sizeX;  // grid points in X: map width in cells + 1; must equal the first value of <heightMap dim>
    uint32_t sizeY;  // grid points in Y: map height in cells + 1; must equal the second value of <heightMap dim>
    uint8_t padding[16];  // read with the header, not used
};
static_assert(sizeof(t3HeightMapHeader) == 32, "t3HeightMapHeader");
static_assert(offsetof(t3HeightMapHeader, magic) == 0x0, "t3HeightMapHeader.magic");
static_assert(offsetof(t3HeightMapHeader, version) == 0x4, "t3HeightMapHeader.version");
static_assert(offsetof(t3HeightMapHeader, sizeX) == 0x8, "t3HeightMapHeader.sizeX");
static_assert(offsetof(t3HeightMapHeader, sizeY) == 0xC, "t3HeightMapHeader.sizeY");
static_assert(offsetof(t3HeightMapHeader, padding) == 0x10, "t3HeightMapHeader.padding");

// domain: terrain
struct t3SyncCliffLevelGrid {  // 65552 bytes (0x10010)
    int32_t origin_x;  // width / 2 - 128 when the map is wider than 256 cells, else 0
    int32_t origin_y;  // height / 2 - 128 when the map is taller than 256 cells, else 0
    int32_t width;  // origin_x + 256 when the map is wider than 256 cells, else the map width in cells
    int32_t height;  // origin_y + 256 when the map is taller than 256 cells, else the map height in cells
    uint8_t cliff_levels[65536];  // row stride 256; cliff level in quarter levels (a full byte): (value + 1) >> 2 gives the level, capped at 16
};
static_assert(sizeof(t3SyncCliffLevelGrid) == 65552, "t3SyncCliffLevelGrid");
static_assert(offsetof(t3SyncCliffLevelGrid, origin_x) == 0x0, "t3SyncCliffLevelGrid.origin_x");
static_assert(offsetof(t3SyncCliffLevelGrid, origin_y) == 0x4, "t3SyncCliffLevelGrid.origin_y");
static_assert(offsetof(t3SyncCliffLevelGrid, width) == 0x8, "t3SyncCliffLevelGrid.width");
static_assert(offsetof(t3SyncCliffLevelGrid, height) == 0xC, "t3SyncCliffLevelGrid.height");
static_assert(offsetof(t3SyncCliffLevelGrid, cliff_levels) == 0x10, "t3SyncCliffLevelGrid.cliff_levels");

// domain: terrain
struct t3SyncCliffLevelState {  // 204848 bytes (0x32030)
    t3SyncCliffLevelGrid grid[3];  // grid[0] is loaded from the file or derived; grid[1] and grid[2] are copies of it
    uint8_t extra_state[8192];  // zeroed when the grid is loaded; purpose not identified
};
static_assert(sizeof(t3SyncCliffLevelState) == 204848, "t3SyncCliffLevelState");
static_assert(offsetof(t3SyncCliffLevelState, grid) == 0x0, "t3SyncCliffLevelState.grid");
static_assert(offsetof(t3SyncCliffLevelState, extra_state) == 0x30030, "t3SyncCliffLevelState.extra_state");

// domain: terrain
struct t3SyncHeightMapByteGrid {  // 66068 bytes (0x10214)
    int32_t origin_x;
    int32_t origin_y;
    int32_t width;
    int32_t height;
    uint8_t cells[66049];  // 257 x 257; 1 when no data is read
    uint8_t _pad_10211[3];
};
static_assert(sizeof(t3SyncHeightMapByteGrid) == 66068, "t3SyncHeightMapByteGrid");
static_assert(offsetof(t3SyncHeightMapByteGrid, origin_x) == 0x0, "t3SyncHeightMapByteGrid.origin_x");
static_assert(offsetof(t3SyncHeightMapByteGrid, origin_y) == 0x4, "t3SyncHeightMapByteGrid.origin_y");
static_assert(offsetof(t3SyncHeightMapByteGrid, width) == 0x8, "t3SyncHeightMapByteGrid.width");
static_assert(offsetof(t3SyncHeightMapByteGrid, height) == 0xC, "t3SyncHeightMapByteGrid.height");
static_assert(offsetof(t3SyncHeightMapByteGrid, cells) == 0x10, "t3SyncHeightMapByteGrid.cells");
static_assert(offsetof(t3SyncHeightMapByteGrid, _pad_10211) == 0x10211, "t3SyncHeightMapByteGrid._pad_10211");

// domain: terrain
struct t3SyncHeightMapGrid {  // 132116 bytes (0x20414)
    int32_t origin_x;
    int32_t origin_y;
    int32_t width;
    int32_t height;
    uint16_t heights[66049];  // 257 x 257
    uint8_t _pad_20412[2];
};
static_assert(sizeof(t3SyncHeightMapGrid) == 132116, "t3SyncHeightMapGrid");
static_assert(offsetof(t3SyncHeightMapGrid, origin_x) == 0x0, "t3SyncHeightMapGrid.origin_x");
static_assert(offsetof(t3SyncHeightMapGrid, origin_y) == 0x4, "t3SyncHeightMapGrid.origin_y");
static_assert(offsetof(t3SyncHeightMapGrid, width) == 0x8, "t3SyncHeightMapGrid.width");
static_assert(offsetof(t3SyncHeightMapGrid, height) == 0xC, "t3SyncHeightMapGrid.height");
static_assert(offsetof(t3SyncHeightMapGrid, heights) == 0x10, "t3SyncHeightMapGrid.heights");
static_assert(offsetof(t3SyncHeightMapGrid, _pad_20412) == 0x20412, "t3SyncHeightMapGrid._pad_20412");

// domain: terrain
struct t3SyncHeightMapState {  // 726656 bytes (0xB1680)
    t3SyncHeightMapGrid grids[5];  // grids[3] is loaded, then copied to 2, 0, 1 and 4
    t3SyncHeightMapByteGrid byte_grid;  // version 101 and later
    int32_t field_B1678;  // copied from the map context, meaning unknown
    int32_t field_B167C;  // one bit of a map context word, meaning unknown
};
static_assert(sizeof(t3SyncHeightMapState) == 726656, "t3SyncHeightMapState");
static_assert(offsetof(t3SyncHeightMapState, grids) == 0x0, "t3SyncHeightMapState.grids");
static_assert(offsetof(t3SyncHeightMapState, byte_grid) == 0xA1464, "t3SyncHeightMapState.byte_grid");
static_assert(offsetof(t3SyncHeightMapState, field_B1678) == 0xB1678, "t3SyncHeightMapState.field_B1678");
static_assert(offsetof(t3SyncHeightMapState, field_B167C) == 0xB167C, "t3SyncHeightMapState.field_B167C");

// domain: terrain
struct t3SyncTextureInfoCell {  // 8 bytes (0x8)
    uint32_t texture_index;  // texture slot within the set; only the low byte of the file value is kept; lookup accepts 0-7
    uint32_t texture_set;  // texture set index; read from version 101 on, else 0; lookup accepts 0-7
};
static_assert(sizeof(t3SyncTextureInfoCell) == 8, "t3SyncTextureInfoCell");
static_assert(offsetof(t3SyncTextureInfoCell, texture_index) == 0x0, "t3SyncTextureInfoCell.texture_index");
static_assert(offsetof(t3SyncTextureInfoCell, texture_set) == 0x4, "t3SyncTextureInfoCell.texture_set");

// domain: terrain
struct t3SyncTextureInfoState {  // 527376 bytes (0x80C10)
    int32_t origin_x;  // width / 2 - 128 when the file width exceeds 256, else 0
    int32_t origin_y;  // height / 2 - 128 when the file height exceeds 256, else 0
    int32_t width;  // origin_x + 256 when the file width exceeds 256, else the file width
    int32_t height;  // origin_y + 256 when the file height exceeds 256, else the file height
    t3SyncTextureInfoCell cells[65536];  // 256 x 256, row stride 256; zeroed before the file cells are read
    SSOString40 texture_names[64];  // 8 texture sets of 8 names; index = texture_set * 8 + texture_index
};
static_assert(sizeof(t3SyncTextureInfoState) == 527376, "t3SyncTextureInfoState");
static_assert(offsetof(t3SyncTextureInfoState, origin_x) == 0x0, "t3SyncTextureInfoState.origin_x");
static_assert(offsetof(t3SyncTextureInfoState, origin_y) == 0x4, "t3SyncTextureInfoState.origin_y");
static_assert(offsetof(t3SyncTextureInfoState, width) == 0x8, "t3SyncTextureInfoState.width");
static_assert(offsetof(t3SyncTextureInfoState, height) == 0xC, "t3SyncTextureInfoState.height");
static_assert(offsetof(t3SyncTextureInfoState, cells) == 0x10, "t3SyncTextureInfoState.cells");
static_assert(offsetof(t3SyncTextureInfoState, texture_names) == 0x80010, "t3SyncTextureInfoState.texture_names");

// domain: terrain
struct BlockTextureSetsEntry {  // 4 bytes (0x4)
    uint32_t tileSet_index;  // value of <blockTextureSet tileSet> for one 8x8 block
};
static_assert(sizeof(BlockTextureSetsEntry) == 4, "BlockTextureSetsEntry");
static_assert(offsetof(BlockTextureSetsEntry, tileSet_index) == 0x0, "BlockTextureSetsEntry.tileSet_index");

// domain: terrain
struct t3CliffCell {  // 12 bytes (0xC)
    uint32_t index;  // cell index (<cc i>)
    uint32_t f;  // flags (<cc f>), 1 if unparsed; bit 2 is cleared for version 112 and older
    uint16_t cid;  // cliff ID (<cc cid>), default 0
    uint16_t cvar;  // cliff variant (<cc cvar>), default 0
};
static_assert(sizeof(t3CliffCell) == 12, "t3CliffCell");
static_assert(offsetof(t3CliffCell, index) == 0x0, "t3CliffCell.index");
static_assert(offsetof(t3CliffCell, f) == 0x4, "t3CliffCell.f");
static_assert(offsetof(t3CliffCell, cid) == 0x8, "t3CliffCell.cid");
static_assert(offsetof(t3CliffCell, cvar) == 0xA, "t3CliffCell.cvar");

// domain: terrain
struct t3CliffDoodad {  // 416 bytes (0x1A0)
    uint8_t object_header[8];  // object header: runtime object header; not serialised
    float pos[3];  // world position (<cliffDoodad pos>)
    float pos_copy[3];
    SSOString40 name;  // doodad asset name
    int32_t rot;  // rotation in quarter turns, 0..3 (<cliffDoodad rot>)
    uint8_t _pad_54;
    uint8_t _pad_55[3];
    SSOString260 name_260;  // string of 260-character capacity; use not established
    int32_t _pad_168;  // zeroed on construction; meaning not established
    int32_t _pad_16C;  // set to -1 on construction; meaning not established
    int32_t _pad_170;
    int32_t _pad_174;
    Grid2D cell_flags;  // flag grid that is rotated together with rot
};
static_assert(sizeof(t3CliffDoodad) == 416, "t3CliffDoodad");
static_assert(offsetof(t3CliffDoodad, object_header) == 0x0, "t3CliffDoodad.object_header");
static_assert(offsetof(t3CliffDoodad, pos) == 0x8, "t3CliffDoodad.pos");
static_assert(offsetof(t3CliffDoodad, pos_copy) == 0x14, "t3CliffDoodad.pos_copy");
static_assert(offsetof(t3CliffDoodad, name) == 0x20, "t3CliffDoodad.name");
static_assert(offsetof(t3CliffDoodad, rot) == 0x50, "t3CliffDoodad.rot");
static_assert(offsetof(t3CliffDoodad, _pad_54) == 0x54, "t3CliffDoodad._pad_54");
static_assert(offsetof(t3CliffDoodad, _pad_55) == 0x55, "t3CliffDoodad._pad_55");
static_assert(offsetof(t3CliffDoodad, name_260) == 0x58, "t3CliffDoodad.name_260");
static_assert(offsetof(t3CliffDoodad, _pad_168) == 0x168, "t3CliffDoodad._pad_168");
static_assert(offsetof(t3CliffDoodad, _pad_16C) == 0x16C, "t3CliffDoodad._pad_16C");
static_assert(offsetof(t3CliffDoodad, _pad_170) == 0x170, "t3CliffDoodad._pad_170");
static_assert(offsetof(t3CliffDoodad, _pad_174) == 0x174, "t3CliffDoodad._pad_174");
static_assert(offsetof(t3CliffDoodad, cell_flags) == 0x178, "t3CliffDoodad.cell_flags");

// domain: terrain
struct t3CliffSet {  // 56 bytes (0x38)
    SSOString8 name;  // cliff set asset name
    uint8_t _pad_10[32];  // contents not established (unverified)
    uint32_t index;  // value of <cliffSet i>, the entry's own index
    uint8_t _pad_34[4];
};
static_assert(sizeof(t3CliffSet) == 56, "t3CliffSet");
static_assert(offsetof(t3CliffSet, name) == 0x0, "t3CliffSet.name");
static_assert(offsetof(t3CliffSet, _pad_10) == 0x10, "t3CliffSet._pad_10");
static_assert(offsetof(t3CliffSet, index) == 0x30, "t3CliffSet.index");
static_assert(offsetof(t3CliffSet, _pad_34) == 0x34, "t3CliffSet._pad_34");

// domain: terrain
struct t3HeightMapDesc {  // 4208 bytes (0x1070)
    uint32_t dim_x;  // grid width; set from the first value of <heightMap dim>
    uint32_t dim_y;  // grid height; set from the second value of <heightMap dim>
    t3HeightMapCell * cells;  // height cells (6 bytes each), allocated when t3HeightMap is read
    float quantizeBias;  // <vertData quantizeBias>; 0.0 after reset and when the attribute does not parse
    float quantizeScale;  // <vertData quantizeScale>; 0.0 after reset, 0.1 when the attribute is present but does not parse
    float standardHeight;  // <vertData standardHeight>; 0.0 after reset, 8.0 when the attribute is present but does not parse
    float offset_x;  // world origin X; first value of <heightMap offset>
    float offset_y;  // world origin Y; second value of <heightMap offset>
    float offset_z;  // world height origin; third value of <heightMap offset>
    float scale_x;  // world size of a grid step in X (<heightMap scale>); default 1.0
    float scale_y;  // world size of a grid step in Y (<heightMap scale>); default 1.0
    float scale_z;  // height multiplier (<heightMap scale>); default 1.0
    float uvtiling_0;  // first value of <heightMap uvtiling>; default 1.0
    float uvtiling_1;  // second value of <heightMap uvtiling>; default 1.0
    float uvtiling_2;  // third value of <heightMap uvtiling>; default 0.0
    float uvtiling_3;  // fourth value of <heightMap uvtiling>; default 0.0
    uint8_t _pad_44[4];
    SSOString8 vertData_name;  // <vertData name>; default "t3HeightMap"
    SSOString80 tileSet_name;  // cliff tile set name (<heightMap tileSet>)
    SSOString80 textureSet_slot[8];  // texture set names, 8 slots selected by <textureSet i>
    SSOString40 texture_slot[64];  // texture names, 64 slots selected by <texture i> (from version 114)
    uint32_t blockTexSet_w;  // block grid width, (dim_x-1)/8
    uint32_t blockTexSet_h;  // block grid height, (dim_y-1)/8
    uint32_t * blockTexSet_data;  // one uint32 tile set index per block; allocation zeroes only the first width*height bytes
    DynArray cliffSets;  // array of 56-byte cliff set entries (<cliffSetList>)
    DynArray ramps;  // array of 240-byte ramp entries (<rampList>)
    DynArray cliffDoodads;  // array of 416-byte cliff doodad entries (<cliffDoodadList>)
    Grid2D cell_flags;
    SSOString8 cellflags_name;
    uint32_t cliffCell_w;  // cliff cell grid width, (dim_x-1)/2
    uint32_t cliffCell_h;  // cliff cell grid height, (dim_y-1)/2
    t3CliffCell * cliffCell_data;  // cliff cells, 12 bytes each, zeroed on allocation
    SSOString8 masks_name;  // texture mask name (<masks name>); default "t3TextureMasks"
    uint32_t texmask_unk_10;
    uint32_t texmask_version;
    uint32_t texmask_width;
    uint32_t texmask_height;
    void * texmask_buffer;
    void * tex_surface[2];
    DynArray vertcol;
    SSOString8 vertcol_name;
};
static_assert(sizeof(t3HeightMapDesc) == 4208, "t3HeightMapDesc");
static_assert(offsetof(t3HeightMapDesc, dim_x) == 0x0, "t3HeightMapDesc.dim_x");
static_assert(offsetof(t3HeightMapDesc, dim_y) == 0x4, "t3HeightMapDesc.dim_y");
static_assert(offsetof(t3HeightMapDesc, cells) == 0x8, "t3HeightMapDesc.cells");
static_assert(offsetof(t3HeightMapDesc, quantizeBias) == 0x10, "t3HeightMapDesc.quantizeBias");
static_assert(offsetof(t3HeightMapDesc, quantizeScale) == 0x14, "t3HeightMapDesc.quantizeScale");
static_assert(offsetof(t3HeightMapDesc, standardHeight) == 0x18, "t3HeightMapDesc.standardHeight");
static_assert(offsetof(t3HeightMapDesc, offset_x) == 0x1C, "t3HeightMapDesc.offset_x");
static_assert(offsetof(t3HeightMapDesc, offset_y) == 0x20, "t3HeightMapDesc.offset_y");
static_assert(offsetof(t3HeightMapDesc, offset_z) == 0x24, "t3HeightMapDesc.offset_z");
static_assert(offsetof(t3HeightMapDesc, scale_x) == 0x28, "t3HeightMapDesc.scale_x");
static_assert(offsetof(t3HeightMapDesc, scale_y) == 0x2C, "t3HeightMapDesc.scale_y");
static_assert(offsetof(t3HeightMapDesc, scale_z) == 0x30, "t3HeightMapDesc.scale_z");
static_assert(offsetof(t3HeightMapDesc, uvtiling_0) == 0x34, "t3HeightMapDesc.uvtiling_0");
static_assert(offsetof(t3HeightMapDesc, uvtiling_1) == 0x38, "t3HeightMapDesc.uvtiling_1");
static_assert(offsetof(t3HeightMapDesc, uvtiling_2) == 0x3C, "t3HeightMapDesc.uvtiling_2");
static_assert(offsetof(t3HeightMapDesc, uvtiling_3) == 0x40, "t3HeightMapDesc.uvtiling_3");
static_assert(offsetof(t3HeightMapDesc, _pad_44) == 0x44, "t3HeightMapDesc._pad_44");
static_assert(offsetof(t3HeightMapDesc, vertData_name) == 0x48, "t3HeightMapDesc.vertData_name");
static_assert(offsetof(t3HeightMapDesc, tileSet_name) == 0x58, "t3HeightMapDesc.tileSet_name");
static_assert(offsetof(t3HeightMapDesc, textureSet_slot) == 0xB0, "t3HeightMapDesc.textureSet_slot");
static_assert(offsetof(t3HeightMapDesc, texture_slot) == 0x370, "t3HeightMapDesc.texture_slot");
static_assert(offsetof(t3HeightMapDesc, blockTexSet_w) == 0xF70, "t3HeightMapDesc.blockTexSet_w");
static_assert(offsetof(t3HeightMapDesc, blockTexSet_h) == 0xF74, "t3HeightMapDesc.blockTexSet_h");
static_assert(offsetof(t3HeightMapDesc, blockTexSet_data) == 0xF78, "t3HeightMapDesc.blockTexSet_data");
static_assert(offsetof(t3HeightMapDesc, cliffSets) == 0xF80, "t3HeightMapDesc.cliffSets");
static_assert(offsetof(t3HeightMapDesc, ramps) == 0xF98, "t3HeightMapDesc.ramps");
static_assert(offsetof(t3HeightMapDesc, cliffDoodads) == 0xFB0, "t3HeightMapDesc.cliffDoodads");
static_assert(offsetof(t3HeightMapDesc, cell_flags) == 0xFC8, "t3HeightMapDesc.cell_flags");
static_assert(offsetof(t3HeightMapDesc, cellflags_name) == 0xFF0, "t3HeightMapDesc.cellflags_name");
static_assert(offsetof(t3HeightMapDesc, cliffCell_w) == 0x1000, "t3HeightMapDesc.cliffCell_w");
static_assert(offsetof(t3HeightMapDesc, cliffCell_h) == 0x1004, "t3HeightMapDesc.cliffCell_h");
static_assert(offsetof(t3HeightMapDesc, cliffCell_data) == 0x1008, "t3HeightMapDesc.cliffCell_data");
static_assert(offsetof(t3HeightMapDesc, masks_name) == 0x1010, "t3HeightMapDesc.masks_name");
static_assert(offsetof(t3HeightMapDesc, texmask_unk_10) == 0x1020, "t3HeightMapDesc.texmask_unk_10");
static_assert(offsetof(t3HeightMapDesc, texmask_version) == 0x1024, "t3HeightMapDesc.texmask_version");
static_assert(offsetof(t3HeightMapDesc, texmask_width) == 0x1028, "t3HeightMapDesc.texmask_width");
static_assert(offsetof(t3HeightMapDesc, texmask_height) == 0x102C, "t3HeightMapDesc.texmask_height");
static_assert(offsetof(t3HeightMapDesc, texmask_buffer) == 0x1030, "t3HeightMapDesc.texmask_buffer");
static_assert(offsetof(t3HeightMapDesc, tex_surface) == 0x1038, "t3HeightMapDesc.tex_surface");
static_assert(offsetof(t3HeightMapDesc, vertcol) == 0x1048, "t3HeightMapDesc.vertcol");
static_assert(offsetof(t3HeightMapDesc, vertcol_name) == 0x1060, "t3HeightMapDesc.vertcol_name");

// domain: terrain
struct t3Ramp {  // 240 bytes (0xF0)
    uint8_t object_header[8];  // object header: runtime object header; not serialised
    uint8_t valid;  // validity flag, set to 1 on construction; a ramp with 0 is not stored. Not an XML attribute
    uint8_t _pad_9[3];
    int32_t dir;  // ramp direction (<ramp dir>), must be below 8
    int32_t hi;  // high height index (<ramp hi>), must be below 16
    int32_t lo;  // low height index (<ramp lo>), must be below 16
    t3TerrainTileSet leftLo_ts;  // tile set rectangle from <ramp leftLo>
    t3TerrainTileSet rightLo_ts;  // tile set rectangle from <ramp rightLo>
    t3TerrainTileSet leftHi_ts;  // tile set rectangle from <ramp leftHi>
    t3TerrainTileSet rightHi_ts;  // tile set rectangle from <ramp rightHi>
    t3TerrainTileSet base_ts;  // tile set rectangle from <ramp base>
    t3TerrainTileSet mid_ts;  // tile set rectangle from <ramp mid>
    uint32_t cid;  // cliff ID (<ramp cid>)
    uint32_t leftLoVar;  // variant number from <ramp leftLoVar>
    uint32_t rightLoVar;  // variant number from <ramp rightLoVar>
    uint32_t leftHiVar;  // variant number from <ramp leftHiVar>
    uint32_t rightHiVar;  // variant number from <ramp rightHiVar>
    uint8_t _pad_EC[4];
};
static_assert(sizeof(t3Ramp) == 240, "t3Ramp");
static_assert(offsetof(t3Ramp, object_header) == 0x0, "t3Ramp.object_header");
static_assert(offsetof(t3Ramp, valid) == 0x8, "t3Ramp.valid");
static_assert(offsetof(t3Ramp, _pad_9) == 0x9, "t3Ramp._pad_9");
static_assert(offsetof(t3Ramp, dir) == 0xC, "t3Ramp.dir");
static_assert(offsetof(t3Ramp, hi) == 0x10, "t3Ramp.hi");
static_assert(offsetof(t3Ramp, lo) == 0x14, "t3Ramp.lo");
static_assert(offsetof(t3Ramp, leftLo_ts) == 0x18, "t3Ramp.leftLo_ts");
static_assert(offsetof(t3Ramp, rightLo_ts) == 0x38, "t3Ramp.rightLo_ts");
static_assert(offsetof(t3Ramp, leftHi_ts) == 0x58, "t3Ramp.leftHi_ts");
static_assert(offsetof(t3Ramp, rightHi_ts) == 0x78, "t3Ramp.rightHi_ts");
static_assert(offsetof(t3Ramp, base_ts) == 0x98, "t3Ramp.base_ts");
static_assert(offsetof(t3Ramp, mid_ts) == 0xB8, "t3Ramp.mid_ts");
static_assert(offsetof(t3Ramp, cid) == 0xD8, "t3Ramp.cid");
static_assert(offsetof(t3Ramp, leftLoVar) == 0xDC, "t3Ramp.leftLoVar");
static_assert(offsetof(t3Ramp, rightLoVar) == 0xE0, "t3Ramp.rightLoVar");
static_assert(offsetof(t3Ramp, leftHiVar) == 0xE4, "t3Ramp.leftHiVar");
static_assert(offsetof(t3Ramp, rightHiVar) == 0xE8, "t3Ramp.rightHiVar");
static_assert(offsetof(t3Ramp, _pad_EC) == 0xEC, "t3Ramp._pad_EC");

// domain: terrain
struct t3TerrainXmlHandler {  // 16 bytes (0x10)
    uint8_t object_header[8];  // object header
    CTerrain3 * terrain;
};
static_assert(sizeof(t3TerrainXmlHandler) == 16, "t3TerrainXmlHandler");
static_assert(offsetof(t3TerrainXmlHandler, object_header) == 0x0, "t3TerrainXmlHandler.object_header");
static_assert(offsetof(t3TerrainXmlHandler, terrain) == 0x8, "t3TerrainXmlHandler.terrain");

// domain: terrain
struct t3TextureMasksDescriptor {  // 56 bytes (0x38)
    SSOString8 name;  // string holding the file type name "t3TextureMasks"
    uint32_t reserved;  // copy of the header reserved word; always 0 because other values are rejected
    uint32_t version;  // copy of the header version; 102 before a file is loaded
    uint32_t width;  // header width; halved by a half-resolution load
    uint32_t height;  // header height; halved by a half-resolution load
    uint8_t * pixels;  // CPU copy of the masks: two planes of 16-bit texels, 4 * width * height bytes
    void * texture0;  // GPU texture for layers 0-3
    void * texture1;  // GPU texture for layers 4-7
};
static_assert(sizeof(t3TextureMasksDescriptor) == 56, "t3TextureMasksDescriptor");
static_assert(offsetof(t3TextureMasksDescriptor, name) == 0x0, "t3TextureMasksDescriptor.name");
static_assert(offsetof(t3TextureMasksDescriptor, reserved) == 0x10, "t3TextureMasksDescriptor.reserved");
static_assert(offsetof(t3TextureMasksDescriptor, version) == 0x14, "t3TextureMasksDescriptor.version");
static_assert(offsetof(t3TextureMasksDescriptor, width) == 0x18, "t3TextureMasksDescriptor.width");
static_assert(offsetof(t3TextureMasksDescriptor, height) == 0x1C, "t3TextureMasksDescriptor.height");
static_assert(offsetof(t3TextureMasksDescriptor, pixels) == 0x20, "t3TextureMasksDescriptor.pixels");
static_assert(offsetof(t3TextureMasksDescriptor, texture0) == 0x28, "t3TextureMasksDescriptor.texture0");
static_assert(offsetof(t3TextureMasksDescriptor, texture1) == 0x30, "t3TextureMasksDescriptor.texture1");

// domain: terrain
struct t3VertColArray {  // 24 bytes (0x18)
    uint32_t count;
    char _pad_4[4];
    uint32_t capacity;
    uint32_t grow_factor;
    t3VertColEntry * entries;  // heap array, 56 bytes per entry
};
static_assert(sizeof(t3VertColArray) == 24, "t3VertColArray");
static_assert(offsetof(t3VertColArray, count) == 0x0, "t3VertColArray.count");
static_assert(offsetof(t3VertColArray, _pad_4) == 0x4, "t3VertColArray._pad_4");
static_assert(offsetof(t3VertColArray, capacity) == 0x8, "t3VertColArray.capacity");
static_assert(offsetof(t3VertColArray, grow_factor) == 0xC, "t3VertColArray.grow_factor");
static_assert(offsetof(t3VertColArray, entries) == 0x10, "t3VertColArray.entries");

// domain: terrain
struct t3VertColEntry {  // 56 bytes (0x38)
    uint8_t enabled;  // true when the 7th stored value is not zero (version 104); false in version 103
    char _pad_1[3];
    int32_t texture_index;  // 1st stored value: must equal a number that the terrain patch reports; 0 for patches of the height grid
    int32_t layer_index;  // 2nd stored value: one bit for the kind of terrain patch; 1 = patch of the height grid, 2, 4 and 8 also occur
    int32_t color_data[4];  // 4 floats, kept here as raw 32-bit values: left, bottom, right, top of the patch in world units
    int32_t blend_mode;  // 8th stored value in version 104; 0 in version 103
    DynBuffer sub_data;  // one byte per vertex of the patch; in the file a 4-byte size, then that many bytes
};
static_assert(sizeof(t3VertColEntry) == 56, "t3VertColEntry");
static_assert(offsetof(t3VertColEntry, enabled) == 0x0, "t3VertColEntry.enabled");
static_assert(offsetof(t3VertColEntry, _pad_1) == 0x1, "t3VertColEntry._pad_1");
static_assert(offsetof(t3VertColEntry, texture_index) == 0x4, "t3VertColEntry.texture_index");
static_assert(offsetof(t3VertColEntry, layer_index) == 0x8, "t3VertColEntry.layer_index");
static_assert(offsetof(t3VertColEntry, color_data) == 0xC, "t3VertColEntry.color_data");
static_assert(offsetof(t3VertColEntry, blend_mode) == 0x1C, "t3VertColEntry.blend_mode");
static_assert(offsetof(t3VertColEntry, sub_data) == 0x20, "t3VertColEntry.sub_data");

// domain: terrain
struct t3VertColHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 'VTCL' (0x4C435456)
    uint32_t version;  // 103 or 104
    uint32_t entry_count;  // number of entries that follow
    char _pad_C[20];  // read with the header, not used; written as zeros
};
static_assert(sizeof(t3VertColHeader) == 32, "t3VertColHeader");
static_assert(offsetof(t3VertColHeader, magic) == 0x0, "t3VertColHeader.magic");
static_assert(offsetof(t3VertColHeader, version) == 0x4, "t3VertColHeader.version");
static_assert(offsetof(t3VertColHeader, entry_count) == 0x8, "t3VertColHeader.entry_count");
static_assert(offsetof(t3VertColHeader, _pad_C) == 0xC, "t3VertColHeader._pad_C");

// domain: terrain
struct t3WaterHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 'WATR' (0x52544157)
    uint32_t version;  // 104 to 110
    uint32_t wave_entry_count;  // number of 56-byte entries stored after the water bodies
    uint32_t body_count;  // number of water bodies
    char _pad_10[16];  // read with the header, not used
};
static_assert(sizeof(t3WaterHeader) == 32, "t3WaterHeader");
static_assert(offsetof(t3WaterHeader, magic) == 0x0, "t3WaterHeader.magic");
static_assert(offsetof(t3WaterHeader, version) == 0x4, "t3WaterHeader.version");
static_assert(offsetof(t3WaterHeader, wave_entry_count) == 0x8, "t3WaterHeader.wave_entry_count");
static_assert(offsetof(t3WaterHeader, body_count) == 0xC, "t3WaterHeader.body_count");
static_assert(offsetof(t3WaterHeader, _pad_10) == 0x10, "t3WaterHeader._pad_10");

// domain: terrain
struct t3WaterWaveRecord {  // 116 bytes (0x74)
    char name[32];  // water state name, 32 bytes, null-terminated
    float height;  // water state height
    float color[4];  // water state color, 4 floats
    float color_falloff;
    float caustics_falloff;  // caustics falloff; stored from version 108, 0 for older files
    float specularity;
    float specular_scaler;
    float uv_rate[4];  // UV rate, 4 floats
    float uv_rotate;  // UV rotation
    float mesh_roughness;  // mesh roughness; 1.0 below version 106; versions 106-109 store one value for mesh and texture roughness
    float texture_roughness;  // texture roughness; 1.0 below version 106; its own stored value from version 110
    float reflection_distortion;
    float refraction_distortion;
    float shadow_distortion;
    float min_reflection;  // minimum reflection
    float reflectivity_power;
};
static_assert(sizeof(t3WaterWaveRecord) == 116, "t3WaterWaveRecord");
static_assert(offsetof(t3WaterWaveRecord, name) == 0x0, "t3WaterWaveRecord.name");
static_assert(offsetof(t3WaterWaveRecord, height) == 0x20, "t3WaterWaveRecord.height");
static_assert(offsetof(t3WaterWaveRecord, color) == 0x24, "t3WaterWaveRecord.color");
static_assert(offsetof(t3WaterWaveRecord, color_falloff) == 0x34, "t3WaterWaveRecord.color_falloff");
static_assert(offsetof(t3WaterWaveRecord, caustics_falloff) == 0x38, "t3WaterWaveRecord.caustics_falloff");
static_assert(offsetof(t3WaterWaveRecord, specularity) == 0x3C, "t3WaterWaveRecord.specularity");
static_assert(offsetof(t3WaterWaveRecord, specular_scaler) == 0x40, "t3WaterWaveRecord.specular_scaler");
static_assert(offsetof(t3WaterWaveRecord, uv_rate) == 0x44, "t3WaterWaveRecord.uv_rate");
static_assert(offsetof(t3WaterWaveRecord, uv_rotate) == 0x54, "t3WaterWaveRecord.uv_rotate");
static_assert(offsetof(t3WaterWaveRecord, mesh_roughness) == 0x58, "t3WaterWaveRecord.mesh_roughness");
static_assert(offsetof(t3WaterWaveRecord, texture_roughness) == 0x5C, "t3WaterWaveRecord.texture_roughness");
static_assert(offsetof(t3WaterWaveRecord, reflection_distortion) == 0x60, "t3WaterWaveRecord.reflection_distortion");
static_assert(offsetof(t3WaterWaveRecord, refraction_distortion) == 0x64, "t3WaterWaveRecord.refraction_distortion");
static_assert(offsetof(t3WaterWaveRecord, shadow_distortion) == 0x68, "t3WaterWaveRecord.shadow_distortion");
static_assert(offsetof(t3WaterWaveRecord, min_reflection) == 0x6C, "t3WaterWaveRecord.min_reflection");
static_assert(offsetof(t3WaterWaveRecord, reflectivity_power) == 0x70, "t3WaterWaveRecord.reflectivity_power");

#pragma pack(pop)

/** Turns the height cells into the world-space vertex grid and reports the average base height; NULL cells mean a flat default grid. */
bool CTerrain3HeightMap_InitVertexGrid(CTerrain3HeightMap * self, uint32_t width, uint32_t height, float quantize_scale, float quantize_bias, const t3HeightMapCell * cells, float * out_average_height);

/** Constructor of the load-time container: default file names, XML version 115, growth steps of the arrays. */
CTerrain3 * CTerrain3_Init(CTerrain3 * self);

/** Parses t3Terrain.xml, then calls the seven binary readers in order; false when the XML, the texture masks or the water file fails. */
bool CTerrain3_LoadTerrainData(PathView * base_path, bool cpu_masks, CTerrain3 * terrain);

/** Limits applied to loaded terrain: XML version at most 115, (dim - 1) divisible by 4 on both axes, height map name not empty, masks reserved word below 1 (signed), masks version at most 102 and size at most 2048 x 2048, every cliff set named and with an index below the count. */
bool CTerrain3_Validate(const CTerrain3 * terrain);

/** Frees and reloads the sixteen bit layers, then applies the two painted layers; returns 0 or the last non-zero file status. */
int32_t TerrainLayers_ReadAll(TerrainLayers * layers, PathView * base_path, ReaderSlot * reader_slot);

/** Reads one painted layer and sets the mapped mask bits; `paint_layer` 0 = pathing, 1 = creep; a missing file gives 0. */
int32_t TerrainLayers_ReadPaintedLayer(TerrainLayers * layers, int32_t paint_layer, const PathView * path, ReaderSlot * reader_slot);

/** Sets or clears one bit of a layer; setting layer 0, 1, 4, 5 or 6 first clears the bit in the others of that set. True if the bit changed. */
bool TerrainLayers_SetBit(TerrainLayers * layers, uint32_t mask_layer, int32_t bit_index, bool value);

/** Reads the flag grid; the size parameters are used only for versions up to 100, later files carry their own size; always returns true. */
bool t3CellFlags_Read(Grid2D * grid, const PathView * base_path, uint32_t grid_width, uint32_t grid_height);

/** Editor: Writes version 102: header, width, height, one byte per cell. */
bool t3CellFlags_Write(const Grid2D * grid, const PathView * base_path);

/** Stores the `pos` attribute in both position members. */
void t3CliffDoodad_SetPosition(t3CliffDoodad * self, const float * pos, void * unknown_3);

/** Reduces `rot` to 0..3 (negative values wrap) and turns the cell flag grid by the difference to the old rotation. */
void t3CliffDoodad_SetRotation(t3CliffDoodad * self, int32_t rot);

/** Reads versions 101, 102 and 103 into 12-byte entries; always returns true. */
bool t3FluffDoodad_Read(DynArray * entries, const PathView * base_path);

/** Editor: Writes version 103: count, then x, y and one flag byte per entry. */
bool t3FluffDoodad_Write(const DynArray * entries, const PathView * base_path);

/** XOR checksum of one group: float products and integer fields of each tile, the three flags, a hash of the group name. */
uint32_t t3HardTile_ComputeChecksum(const t3HardTileGroup * group, void * unknown_2);

/** Reads the groups and tiles; a bad normal, a negative scale or a short file clears all groups and the file name; always returns true. */
bool t3HardTile_Read(DynArray * groups, const PathView * base_path);

/** Editor: Writes version 102 groups and tiles. */
bool t3HardTile_Write(const DynArray * groups, const PathView * base_path);

/** Allocates one uint32 per 8 x 8 block; only the first width * height bytes are zeroed. */
void t3HeightMapDesc_AllocBlockTextureSets(t3HeightMapDesc * self);

/** Allocates and zeroes the cliff cells, 12 bytes per 2 x 2 grid cells. */
void t3HeightMapDesc_AllocCliffCells(t3HeightMapDesc * self);

/** World rectangle of the terrain as min x, min y, max x, max y: offset, and offset + (dim - 1) * scale. */
float * t3HeightMapDesc_GetWorldBounds(const t3HeightMapDesc * self, float * out_bounds);

/** Constructor of the descriptor; source of the defaults (scale 1, uvtiling 1 1 0 0, member file names, masks version 102). */
t3HeightMapDesc * t3HeightMapDesc_Init(t3HeightMapDesc * self);

/** Frees and resets the descriptor; runs when the `<heightMap>` element is entered. */
void t3HeightMapDesc_Reset(t3HeightMapDesc * self);

/** Allocates default cells, then fills them from the file if the header matches; always returns true. */
bool t3HeightMap_Read(t3HeightMap * self, const PathView * base_path);

/** Editor: Writes the version 101 header and the 6-byte cells. */
bool t3HeightMap_Write(const t3HeightMapDesc * desc, const PathView * base_path);

/** A ramp is stored only if its flag is set, dir < 8, hi < 16 and lo < 16 (signed compares). */
bool t3Ramp_IsValid(const t3Ramp * self);

/** After the attributes are read, negates the r axis of leftLo, leftHi, mid and base where it points away from the side given by `dir`. */
void t3Ramp_OrientAxes(t3Ramp * self);

/** Sums the four corner samples of each cell, each raised to at least `base_cliff`. */
void t3SyncCliffLevel_DeriveFromSyncHeightMap(t3SyncCliffLevelState * state, uint8_t base_cliff);

/** Loads the cliff levels, or derives them when the file is absent, then replicates the grid. */
void t3SyncCliffLevel_Read(t3SyncCliffLevelState * state);

/** Builds the per-level bit planes from grid 0 and copies grid 0 to grids 1 and 2. */
void t3SyncCliffLevel_ReplicateAndBuildBitmask(t3SyncCliffLevelState * state);

/** Loads the sync heights and the byte grid, then copies the height grid to the four other slots. */
void t3SyncHeightMap_Read(t3SyncHeightMapState * state);

/** True when the grid has a non-empty extent, that is when a file was loaded. */
bool t3SyncTextureInfo_IsGridValid(const t3SyncTextureInfoState * state);

/** Texture name of the cell at a Q12 fixed-point position; the output is not written outside the grid or for an index above 7. */
void t3SyncTextureInfo_LookupTextureAtPos(const t3SyncTextureInfoState * state, const int32_t * pos_q12, uint64_t * out_texture);

/** Loads the texture names and the cell grid; leaves the state untouched if the file is missing or the magic differs. */
void t3SyncTextureInfo_Read(t3SyncTextureInfoState * state);

/** Editor: Writes t3Terrain.xml and, between its elements, the binary files; no water file is written. */
bool t3Terrain_SaveToArchive(CTerrain3 * terrain, PathView * base_path);

/** Start-element handler of t3Terrain.xml: compares the element name and stores its attributes in the terrain container. */
void t3Terrain_XmlRead(t3TerrainXmlHandler * self, const char * element, void * attributes, void * reader);

/** Sets the file name and version 102, clears sizes, buffer and textures. */
t3TextureMasksDescriptor * t3TextureMasksDescriptor_Init(t3TextureMasksDescriptor * self);

/** Decodes the masks into the 16-bit pixel buffer and resamples it to the target size; a target of 0 keeps the file size. */
bool t3TextureMasks_ReadCPU(t3TextureMasksDescriptor * self, const PathView * base_path, uint32_t target_width, uint32_t target_height);

/** Decodes the masks straight into two GPU textures, optionally at half size. */
bool t3TextureMasks_ReadGPU(t3TextureMasksDescriptor * self, const PathView * base_path, bool half_res);

/** Nearest-neighbour resampling of both 16-bit planes to a new size. */
void t3TextureMasks_Resample(t3TextureMasksDescriptor * self, uint32_t width, uint32_t height);

/** Editor: Writes version 102 tiles from the 16-bit pixel buffer. */
bool t3TextureMasks_Write(const t3TextureMasksDescriptor * self, const PathView * base_path);

/** Reads the entries of version 103 and 104 into the descriptor's array; always returns true. */
bool t3VertCol_Read(t3HeightMapDesc * desc, const PathView * base_path);

/** Editor: Writes version 104 entries. */
bool t3VertCol_Write(const t3HeightMapDesc * desc, const PathView * base_path);

/** Reads the water bodies, their wave records and the wave entries; false for a missing file, a bad header or more than 1000 wave records in a body. */
bool t3Water_Read(CTerrain3 * terrain, const PathView * base_path);

/** Fills a wave record with the client's default state (color, falloffs, roughness, distortions). */
t3WaterWaveRecord * t3WaterWaveRecord_InitDefault(t3WaterWaveRecord * self, const char * name, float height);

}  // namespace sc2
