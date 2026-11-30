// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: terrain (22 definitions).
#pragma once
#include "base.h"
#include "engine.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: terrain
struct Grid2D {  // 40 bytes (0x28)
    uint32_t width;  // grid width (cells)
    uint32_t height;  // grid height (cells)
    char _reserved[16];
    void * data;  // heap-allocated uint8[width * height]
    uint8_t owns_memory;  // 1 = free data on resize/destroy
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
    SSOString260 name;  // pre-descriptor region (rendering state, transform)
    PathMeta16 name_meta;
    int32_t xml_version;  // t3Terrain.xml version (default 115)
    uint8_t _pad_124[4];
    int32_t grid_width;
    int32_t grid_height;
    float x_offset;  // world-space origin
    float y_offset;
    float z_offset;
    float x_offset_2;
    float y_offset_2;
    float z_offset_2;
    float quantize_bias;  // from t3Terrain.xml heightMap attrs
    float quantize_scale;
    float cell_width;  // default 1.0f
    float cell_height;  // default 1.0f
    float uv_tiling_x;  // default 1.0f
    float uv_tiling_y;  // default 1.0f
    float standard_height;  // default 1.0f
    uint8_t _pad_164[4];
    int32_t heightmap_flags;
    uint8_t _pad_16C[4];
    SSOString8 heightmap_name;  // "t3HeightMap"
    SSOString80 tile_set;  // 88B
    SSOString80 texture_sets[8];  // 8 x 88B = 704B
    SSOString40 textures[64];  // 64 x 48B = 3072B
    int32_t block_grid_w;  // (grid_width-1)>>3
    int32_t block_grid_h;  // (grid_height-1)>>3
    void * block_grid_data;  // 4B per cell, zeroed
    DynArray cliff_sets;  // 56B stride, 24B descriptor
    DynArray ramps;  // 240B stride; each entry starts with an 8-byte object header
    DynArray cliff_doodads;  // 416B stride; each entry starts with an 8-byte object header
    Grid2D cell_flags;  // width*height byte grid
    SSOString8 cellflags_name;  // "t3CellFlags"
    int32_t halfres_w;  // (grid_width-1)>>1
    int32_t halfres_h;  // (grid_height-1)>>1
    void * halfres_data;  // 12B per cell, zeroed
    SSOString8 texmask_name;  // "t3TextureMasks"
    int32_t texmask_version;  // default 102
    uint8_t _pad_114C[20];
    void * tex_surface[2];  // GPU texture surface objects
    int32_t vertcol_count;
    uint8_t _pad_1174[4];
    int32_t vertcol_capacity;
    int32_t vertcol_flags;  // default 8
    void * vertcol_data;  // 56B per VertColEntry
    SSOString8 vertcol_name;  // "t3VertCol"
    DynArray hardtile_groups;  // 120B stride (HardTileGroup)
    SSOString8 hardtile_name;
    DynArray fluffdoodad;  // 12B stride (FluffDoodadEntry)
    SSOString8 fluffdoodad_name;
    DynArray water_bodies;  // 368B stride; each entry starts with an 8-byte object header
    DynArray water_wave_entries;  // 112B stride; each entry starts with an 8-byte object header
};
static_assert(sizeof(CTerrain3) == 4632, "CTerrain3");
static_assert(offsetof(CTerrain3, name) == 0x0, "CTerrain3.name");
static_assert(offsetof(CTerrain3, name_meta) == 0x110, "CTerrain3.name_meta");
static_assert(offsetof(CTerrain3, xml_version) == 0x120, "CTerrain3.xml_version");
static_assert(offsetof(CTerrain3, _pad_124) == 0x124, "CTerrain3._pad_124");
static_assert(offsetof(CTerrain3, grid_width) == 0x128, "CTerrain3.grid_width");
static_assert(offsetof(CTerrain3, grid_height) == 0x12C, "CTerrain3.grid_height");
static_assert(offsetof(CTerrain3, x_offset) == 0x130, "CTerrain3.x_offset");
static_assert(offsetof(CTerrain3, y_offset) == 0x134, "CTerrain3.y_offset");
static_assert(offsetof(CTerrain3, z_offset) == 0x138, "CTerrain3.z_offset");
static_assert(offsetof(CTerrain3, x_offset_2) == 0x13C, "CTerrain3.x_offset_2");
static_assert(offsetof(CTerrain3, y_offset_2) == 0x140, "CTerrain3.y_offset_2");
static_assert(offsetof(CTerrain3, z_offset_2) == 0x144, "CTerrain3.z_offset_2");
static_assert(offsetof(CTerrain3, quantize_bias) == 0x148, "CTerrain3.quantize_bias");
static_assert(offsetof(CTerrain3, quantize_scale) == 0x14C, "CTerrain3.quantize_scale");
static_assert(offsetof(CTerrain3, cell_width) == 0x150, "CTerrain3.cell_width");
static_assert(offsetof(CTerrain3, cell_height) == 0x154, "CTerrain3.cell_height");
static_assert(offsetof(CTerrain3, uv_tiling_x) == 0x158, "CTerrain3.uv_tiling_x");
static_assert(offsetof(CTerrain3, uv_tiling_y) == 0x15C, "CTerrain3.uv_tiling_y");
static_assert(offsetof(CTerrain3, standard_height) == 0x160, "CTerrain3.standard_height");
static_assert(offsetof(CTerrain3, _pad_164) == 0x164, "CTerrain3._pad_164");
static_assert(offsetof(CTerrain3, heightmap_flags) == 0x168, "CTerrain3.heightmap_flags");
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
static_assert(offsetof(CTerrain3, texmask_version) == 0x1148, "CTerrain3.texmask_version");
static_assert(offsetof(CTerrain3, _pad_114C) == 0x114C, "CTerrain3._pad_114C");
static_assert(offsetof(CTerrain3, tex_surface) == 0x1160, "CTerrain3.tex_surface");
static_assert(offsetof(CTerrain3, vertcol_count) == 0x1170, "CTerrain3.vertcol_count");
static_assert(offsetof(CTerrain3, _pad_1174) == 0x1174, "CTerrain3._pad_1174");
static_assert(offsetof(CTerrain3, vertcol_capacity) == 0x1178, "CTerrain3.vertcol_capacity");
static_assert(offsetof(CTerrain3, vertcol_flags) == 0x117C, "CTerrain3.vertcol_flags");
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
    uint32_t count;  // current byte count
    char _pad_4[4];
    uint32_t capacity;  // allocated capacity
    int32_t flags;  // bit 31: allocator selector; bits 0-30: grow hint
    void * data;  // heap-allocated byte buffer
};
static_assert(sizeof(DynBuffer) == 24, "DynBuffer");
static_assert(offsetof(DynBuffer, count) == 0x0, "DynBuffer.count");
static_assert(offsetof(DynBuffer, _pad_4) == 0x4, "DynBuffer._pad_4");
static_assert(offsetof(DynBuffer, capacity) == 0x8, "DynBuffer.capacity");
static_assert(offsetof(DynBuffer, flags) == 0xC, "DynBuffer.flags");
static_assert(offsetof(DynBuffer, data) == 0x10, "DynBuffer.data");

// domain: terrain
struct TerrainPatchCell {  // 112 bytes (0x70)
    uint32_t sub_object_count;
    char _pad_4[12];  // bounds or flags
    void ** sub_objects;  // array of ptrs to render objects
    char _rendering_state[88];  // LOD, visibility, culling data
};
static_assert(sizeof(TerrainPatchCell) == 112, "TerrainPatchCell");
static_assert(offsetof(TerrainPatchCell, sub_object_count) == 0x0, "TerrainPatchCell.sub_object_count");
static_assert(offsetof(TerrainPatchCell, _pad_4) == 0x4, "TerrainPatchCell._pad_4");
static_assert(offsetof(TerrainPatchCell, sub_objects) == 0x10, "TerrainPatchCell.sub_objects");
static_assert(offsetof(TerrainPatchCell, _rendering_state) == 0x18, "TerrainPatchCell._rendering_state");

// domain: terrain
struct TerrainVertex {  // 40 bytes (0x28)
    uint32_t state;  // not initialized by allocator (implicitly 0)
    float world_x;  // world-space X position
    float world_y;  // world-space Y position
    float world_z;  // combined: base_height + height_adjust
    float base_height;  // heightBase * quantizeScale - quantizeBias
    float height_adjust;  // heightAdjustments * quantizeScale - quantizeBias
    float base_height_saved;  // copy of base_height (undo reference)
    uint16_t terrain_mask;  // from t3HeightMapCell.mask; bit 0x9000 = cliff
    int32_t default_height;  // engine default height constant
    int32_t alpha;  // default 255 (vertex opacity)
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
    int32_t field_0;
    char _pad_4[12];
    void * data_ptr;  // heap-allocated texture buffer
    char _pad_18[24];
    char sso1[16];  // SSOString (cap=4, inline name)
    char _pad_40[72];  // material properties, UV params
    void * render_resource;  // GPU handle; checked on teardown
    char _pad_90[8];
    char sso2[16];  // SSOString (shader/material path)
    char _pad_A8[72];  // additional shader params
    int32_t dyn_count;  // 12-byte-stride sub-entries
    int32_t dyn_capacity;
    int32_t dyn_flags;  // bit 31 = allocator selector
    void * dyn_data;  // 12 bytes per entry (cell coords + flags?)
    char _pad_104[4];
};
static_assert(sizeof(TerrainZone) == 264, "TerrainZone");
static_assert(offsetof(TerrainZone, field_0) == 0x0, "TerrainZone.field_0");
static_assert(offsetof(TerrainZone, _pad_4) == 0x4, "TerrainZone._pad_4");
static_assert(offsetof(TerrainZone, data_ptr) == 0x10, "TerrainZone.data_ptr");
static_assert(offsetof(TerrainZone, _pad_18) == 0x18, "TerrainZone._pad_18");
static_assert(offsetof(TerrainZone, sso1) == 0x30, "TerrainZone.sso1");
static_assert(offsetof(TerrainZone, _pad_40) == 0x40, "TerrainZone._pad_40");
static_assert(offsetof(TerrainZone, render_resource) == 0x88, "TerrainZone.render_resource");
static_assert(offsetof(TerrainZone, _pad_90) == 0x90, "TerrainZone._pad_90");
static_assert(offsetof(TerrainZone, sso2) == 0x98, "TerrainZone.sso2");
static_assert(offsetof(TerrainZone, _pad_A8) == 0xA8, "TerrainZone._pad_A8");
static_assert(offsetof(TerrainZone, dyn_count) == 0xF0, "TerrainZone.dyn_count");
static_assert(offsetof(TerrainZone, dyn_capacity) == 0xF4, "TerrainZone.dyn_capacity");
static_assert(offsetof(TerrainZone, dyn_flags) == 0xF8, "TerrainZone.dyn_flags");
static_assert(offsetof(TerrainZone, dyn_data) == 0xFC, "TerrainZone.dyn_data");
static_assert(offsetof(TerrainZone, _pad_104) == 0x104, "TerrainZone._pad_104");

// domain: terrain
struct t3CellFlagsHeader {  // 24 bytes (0x18)
    uint32_t magic;  // 'LFCT' (0x5443464C LE)
    uint32_t version;  // max 102 (0x66)
    char _pad_8[16];  // zeros
};
static_assert(sizeof(t3CellFlagsHeader) == 24, "t3CellFlagsHeader");
static_assert(offsetof(t3CellFlagsHeader, magic) == 0x0, "t3CellFlagsHeader.magic");
static_assert(offsetof(t3CellFlagsHeader, version) == 0x4, "t3CellFlagsHeader.version");
static_assert(offsetof(t3CellFlagsHeader, _pad_8) == 0x8, "t3CellFlagsHeader._pad_8");

// domain: terrain
struct t3FluffDoodadEntry {  // 12 bytes (0xC)
    int32_t pos_x;  // cell X coordinate
    int32_t pos_y;  // cell Y coordinate
    int32_t flag;  // v103: uint8 flag stored as int32; v102: always 0
};
static_assert(sizeof(t3FluffDoodadEntry) == 12, "t3FluffDoodadEntry");
static_assert(offsetof(t3FluffDoodadEntry, pos_x) == 0x0, "t3FluffDoodadEntry.pos_x");
static_assert(offsetof(t3FluffDoodadEntry, pos_y) == 0x4, "t3FluffDoodadEntry.pos_y");
static_assert(offsetof(t3FluffDoodadEntry, flag) == 0x8, "t3FluffDoodadEntry.flag");

// domain: terrain
struct t3HardTileGroup {  // 120 bytes (0x78)
    uint32_t tile_count;  // number of tile entries in this group
    char _pad_4[4];
    uint32_t capacity;  // tile array allocated capacity
    uint32_t grow_factor;  // default 8
    t3HardTileTileEntry * tiles;  // heap array of tile entries
    char name[88];  // SSOString80 — group name (88 bytes)
    uint8_t flag_a;
    uint8_t flag_b;
    uint8_t flag_c;
    char _pad_73;
    int32_t model_index;  // -1 = none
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
    int32_t pos_x;
    int32_t pos_y;
    int32_t pos_z;
    float normal_x;  // unit normal, validated [0.99, 1.01] magnitude
    float normal_y;
    float normal_z;
    int32_t field_18;  // geometry/material data (6 fields)
    int32_t field_1C;
    int32_t field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2C;
    float scale;  // must be >= 0.0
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
    uint32_t sizeX;
    uint32_t sizeY;
    t3HeightMapCell * cells;  // heap-allocated, (sizeX*sizeY+16)&~0xF entries
    float quantizeBias;  // from t3Terrain.xml
    float quantizeScale;  // from t3Terrain.xml
    float standardHeight;  // from t3Terrain.xml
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
    uint16_t heightBase;  // primary height (plateau/base elevation)
    uint16_t heightAdjustments;  // fine height offset (dents/jitters)
    uint16_t mask;  // terrain layer mask
};
static_assert(sizeof(t3HeightMapCell) == 6, "t3HeightMapCell");
static_assert(offsetof(t3HeightMapCell, heightBase) == 0x0, "t3HeightMapCell.heightBase");
static_assert(offsetof(t3HeightMapCell, heightAdjustments) == 0x2, "t3HeightMapCell.heightAdjustments");
static_assert(offsetof(t3HeightMapCell, mask) == 0x4, "t3HeightMapCell.mask");

// domain: terrain
struct t3HeightMapHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 'HMAP' (0x50414D48 LE)
    uint32_t version;  // must be exactly 101 (0x65)
    uint32_t sizeX;  // terrain grid width (cells)
    uint32_t sizeY;  // terrain grid height (cells)
    uint8_t padding[16];
};
static_assert(sizeof(t3HeightMapHeader) == 32, "t3HeightMapHeader");
static_assert(offsetof(t3HeightMapHeader, magic) == 0x0, "t3HeightMapHeader.magic");
static_assert(offsetof(t3HeightMapHeader, version) == 0x4, "t3HeightMapHeader.version");
static_assert(offsetof(t3HeightMapHeader, sizeX) == 0x8, "t3HeightMapHeader.sizeX");
static_assert(offsetof(t3HeightMapHeader, sizeY) == 0xC, "t3HeightMapHeader.sizeY");
static_assert(offsetof(t3HeightMapHeader, padding) == 0x10, "t3HeightMapHeader.padding");

// domain: terrain
struct t3SyncCliffLevelGrid {  // 65552 bytes (0x10010)
    int32_t origin_x;  // centering offset for maps > 256 cells (else 0)
    int32_t origin_y;
    int32_t width;  // effective width  = origin_x + 256 when centered, else map width
    int32_t height;  // effective height = origin_y + 256 when centered, else map height
    uint8_t cliff_levels[65536];  // 256 x 256, row stride 256, 4-bit dequantized cliff levels
};
static_assert(sizeof(t3SyncCliffLevelGrid) == 65552, "t3SyncCliffLevelGrid");
static_assert(offsetof(t3SyncCliffLevelGrid, origin_x) == 0x0, "t3SyncCliffLevelGrid.origin_x");
static_assert(offsetof(t3SyncCliffLevelGrid, origin_y) == 0x4, "t3SyncCliffLevelGrid.origin_y");
static_assert(offsetof(t3SyncCliffLevelGrid, width) == 0x8, "t3SyncCliffLevelGrid.width");
static_assert(offsetof(t3SyncCliffLevelGrid, height) == 0xC, "t3SyncCliffLevelGrid.height");
static_assert(offsetof(t3SyncCliffLevelGrid, cliff_levels) == 0x10, "t3SyncCliffLevelGrid.cliff_levels");

// domain: terrain
struct t3SyncCliffLevelState {  // 204848 bytes (0x32030)
    t3SyncCliffLevelGrid grid[3];  // grid[0] populated; grid[1]/grid[2] replicated copies
    uint8_t extra_state[8192];  // 8,192-byte zeroed post-load scratch
};
static_assert(sizeof(t3SyncCliffLevelState) == 204848, "t3SyncCliffLevelState");
static_assert(offsetof(t3SyncCliffLevelState, grid) == 0x0, "t3SyncCliffLevelState.grid");
static_assert(offsetof(t3SyncCliffLevelState, extra_state) == 0x30030, "t3SyncCliffLevelState.extra_state");

// domain: terrain
struct t3SyncTextureInfoCell {  // 8 bytes (0x8)
    uint32_t texture_index;  // texture within the set (0..7) — low byte of the disk dword
    uint32_t texture_set;  // texture-set index (0..7); version >= 101 only (else 0)
};
static_assert(sizeof(t3SyncTextureInfoCell) == 8, "t3SyncTextureInfoCell");
static_assert(offsetof(t3SyncTextureInfoCell, texture_index) == 0x0, "t3SyncTextureInfoCell.texture_index");
static_assert(offsetof(t3SyncTextureInfoCell, texture_set) == 0x4, "t3SyncTextureInfoCell.texture_set");

// domain: terrain
struct t3SyncTextureInfoState {  // 527376 bytes (0x80C10)
    int32_t origin_x;  // centering offset for maps > 256 cells (else 0)
    int32_t origin_y;
    int32_t width;  // effective width  = origin_x + 256 when centered
    int32_t height;  // effective height = origin_y + 256 when centered
    t3SyncTextureInfoCell cells[65536];  // 256 x 256, row stride 256 — 0x80000 bytes
    SSOString40 texture_names[64];  // up to 8 texture-sets x 8 names (stride 48)
};
static_assert(sizeof(t3SyncTextureInfoState) == 527376, "t3SyncTextureInfoState");
static_assert(offsetof(t3SyncTextureInfoState, origin_x) == 0x0, "t3SyncTextureInfoState.origin_x");
static_assert(offsetof(t3SyncTextureInfoState, origin_y) == 0x4, "t3SyncTextureInfoState.origin_y");
static_assert(offsetof(t3SyncTextureInfoState, width) == 0x8, "t3SyncTextureInfoState.width");
static_assert(offsetof(t3SyncTextureInfoState, height) == 0xC, "t3SyncTextureInfoState.height");
static_assert(offsetof(t3SyncTextureInfoState, cells) == 0x10, "t3SyncTextureInfoState.cells");
static_assert(offsetof(t3SyncTextureInfoState, texture_names) == 0x80010, "t3SyncTextureInfoState.texture_names");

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
    uint8_t enabled;  // v104: (file_field_7 != 0); v103: 0
    char _pad_1[3];
    int32_t texture_index;  // first int32 from file
    int32_t layer_index;  // second int32 from file
    int32_t color_data[4];  // 4 × int32 color/weight components
    int32_t blend_mode;  // v104: file_field_8; v103: 0
    DynBuffer sub_data;  // 24-byte dynamic buffer (see below)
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
    uint32_t magic;  // 'VTCL' (0x4C435456 LE)
    uint32_t version;  // 103 or 104
    uint32_t entry_count;  // number of vertex color entries
    char _pad_C[20];  // zeros
};
static_assert(sizeof(t3VertColHeader) == 32, "t3VertColHeader");
static_assert(offsetof(t3VertColHeader, magic) == 0x0, "t3VertColHeader.magic");
static_assert(offsetof(t3VertColHeader, version) == 0x4, "t3VertColHeader.version");
static_assert(offsetof(t3VertColHeader, entry_count) == 0x8, "t3VertColHeader.entry_count");
static_assert(offsetof(t3VertColHeader, _pad_C) == 0xC, "t3VertColHeader._pad_C");

// domain: terrain
struct t3WaterHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 'WATR' (0x52544157 LE)
    uint32_t version;  // 104–110
    uint32_t wave_entry_count;  // global wave entries (section 2)
    uint32_t body_count;  // water body count (section 1)
    char _pad_10[16];  // zeros
};
static_assert(sizeof(t3WaterHeader) == 32, "t3WaterHeader");
static_assert(offsetof(t3WaterHeader, magic) == 0x0, "t3WaterHeader.magic");
static_assert(offsetof(t3WaterHeader, version) == 0x4, "t3WaterHeader.version");
static_assert(offsetof(t3WaterHeader, wave_entry_count) == 0x8, "t3WaterHeader.wave_entry_count");
static_assert(offsetof(t3WaterHeader, body_count) == 0xC, "t3WaterHeader.body_count");
static_assert(offsetof(t3WaterHeader, _pad_10) == 0x10, "t3WaterHeader._pad_10");

// domain: terrain
struct t3WaterWaveRecord {  // 116 bytes (0x74)
    char base_data[32];  // 8 × float (position/direction/extent)
    int32_t field_20;  // 4 B
    char field_24[16];  // 4 × float (RGBA or bounds)
    int32_t field_34;  // 4 B
    int32_t field_38;  // v108+: read from stream; v<108: 0
    int32_t field_3C;  // 4 B
    int32_t field_40;  // 4 B
    char field_44[16];  // 4 × float
    int32_t field_54;  // 4 B
    float uv_scale_u;  // default 1.0f; see version notes
    float uv_scale_v;  // default 1.0f; see version notes
    int32_t field_60;  // 4 B
    int32_t field_64;  // 4 B
    int32_t field_68;  // 4 B
    int32_t field_6C;  // 4 B
    int32_t field_70;  // 4 B
};
static_assert(sizeof(t3WaterWaveRecord) == 116, "t3WaterWaveRecord");
static_assert(offsetof(t3WaterWaveRecord, base_data) == 0x0, "t3WaterWaveRecord.base_data");
static_assert(offsetof(t3WaterWaveRecord, field_20) == 0x20, "t3WaterWaveRecord.field_20");
static_assert(offsetof(t3WaterWaveRecord, field_24) == 0x24, "t3WaterWaveRecord.field_24");
static_assert(offsetof(t3WaterWaveRecord, field_34) == 0x34, "t3WaterWaveRecord.field_34");
static_assert(offsetof(t3WaterWaveRecord, field_38) == 0x38, "t3WaterWaveRecord.field_38");
static_assert(offsetof(t3WaterWaveRecord, field_3C) == 0x3C, "t3WaterWaveRecord.field_3C");
static_assert(offsetof(t3WaterWaveRecord, field_40) == 0x40, "t3WaterWaveRecord.field_40");
static_assert(offsetof(t3WaterWaveRecord, field_44) == 0x44, "t3WaterWaveRecord.field_44");
static_assert(offsetof(t3WaterWaveRecord, field_54) == 0x54, "t3WaterWaveRecord.field_54");
static_assert(offsetof(t3WaterWaveRecord, uv_scale_u) == 0x58, "t3WaterWaveRecord.uv_scale_u");
static_assert(offsetof(t3WaterWaveRecord, uv_scale_v) == 0x5C, "t3WaterWaveRecord.uv_scale_v");
static_assert(offsetof(t3WaterWaveRecord, field_60) == 0x60, "t3WaterWaveRecord.field_60");
static_assert(offsetof(t3WaterWaveRecord, field_64) == 0x64, "t3WaterWaveRecord.field_64");
static_assert(offsetof(t3WaterWaveRecord, field_68) == 0x68, "t3WaterWaveRecord.field_68");
static_assert(offsetof(t3WaterWaveRecord, field_6C) == 0x6C, "t3WaterWaveRecord.field_6C");
static_assert(offsetof(t3WaterWaveRecord, field_70) == 0x70, "t3WaterWaveRecord.field_70");

#pragma pack(pop)

}  // namespace sc2
