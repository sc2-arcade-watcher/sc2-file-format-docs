// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: audio (5 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: audio
struct FMOD_REVERB_PROPERTIES {  // 80 bytes (0x50)
    int32_t Instance;  // [0,3] slot index
    int32_t Environment;  // [-1,25]; -1 = custom preset
    float EnvDiffusion;  // [0,1]
    int32_t Room;  // [-10000,0]; generic preset -10000
    int32_t RoomHF;  // [-10000,0]
    int32_t RoomLF;  // [-10000,0]
    float DecayTime;  // [0.1,20]
    float DecayHFRatio;  // [0.1,2]
    float DecayLFRatio;  // [0.1,2]
    int32_t Reflections;  // [-10000,1000]; generic preset -2602
    float ReflectionsDelay;  // [0,0.3]
    int32_t Reverb;  // [-10000,2000]; generic preset 200
    float ReverbDelay;  // [0,0.1]; generic preset 0.011
    float ModulationTime;  // [0.04,4]
    float ModulationDepth;  // [0,1]
    float HFReference;  // [1000,20000]; default 5000
    float LFReference;  // [20,1000]; default 256
    float Diffusion;  // [0,100]
    float Density;  // [0,100]
    uint32_t Flags;  // default 0x33F
};
static_assert(sizeof(FMOD_REVERB_PROPERTIES) == 80, "FMOD_REVERB_PROPERTIES");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Instance) == 0x0, "FMOD_REVERB_PROPERTIES.Instance");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Environment) == 0x4, "FMOD_REVERB_PROPERTIES.Environment");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, EnvDiffusion) == 0x8, "FMOD_REVERB_PROPERTIES.EnvDiffusion");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Room) == 0xC, "FMOD_REVERB_PROPERTIES.Room");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, RoomHF) == 0x10, "FMOD_REVERB_PROPERTIES.RoomHF");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, RoomLF) == 0x14, "FMOD_REVERB_PROPERTIES.RoomLF");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, DecayTime) == 0x18, "FMOD_REVERB_PROPERTIES.DecayTime");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, DecayHFRatio) == 0x1C, "FMOD_REVERB_PROPERTIES.DecayHFRatio");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, DecayLFRatio) == 0x20, "FMOD_REVERB_PROPERTIES.DecayLFRatio");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Reflections) == 0x24, "FMOD_REVERB_PROPERTIES.Reflections");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, ReflectionsDelay) == 0x28, "FMOD_REVERB_PROPERTIES.ReflectionsDelay");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Reverb) == 0x2C, "FMOD_REVERB_PROPERTIES.Reverb");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, ReverbDelay) == 0x30, "FMOD_REVERB_PROPERTIES.ReverbDelay");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, ModulationTime) == 0x34, "FMOD_REVERB_PROPERTIES.ModulationTime");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, ModulationDepth) == 0x38, "FMOD_REVERB_PROPERTIES.ModulationDepth");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, HFReference) == 0x3C, "FMOD_REVERB_PROPERTIES.HFReference");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, LFReference) == 0x40, "FMOD_REVERB_PROPERTIES.LFReference");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Diffusion) == 0x44, "FMOD_REVERB_PROPERTIES.Diffusion");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Density) == 0x48, "FMOD_REVERB_PROPERTIES.Density");
static_assert(offsetof(FMOD_REVERB_PROPERTIES, Flags) == 0x4C, "FMOD_REVERB_PROPERTIES.Flags");

// domain: audio
struct NamedSharedMem {  // 24 bytes (0x18)
    uint32_t size;  // mapped region size (0x2000)
    char _pad_4[4];
    void * mapped_view;  // MapViewOfFile base pointer
    void * file_mapping_handle;  // CreateFileMappingW handle
};
static_assert(sizeof(NamedSharedMem) == 24, "NamedSharedMem");
static_assert(offsetof(NamedSharedMem, size) == 0x0, "NamedSharedMem.size");
static_assert(offsetof(NamedSharedMem, _pad_4) == 0x4, "NamedSharedMem._pad_4");
static_assert(offsetof(NamedSharedMem, mapped_view) == 0x8, "NamedSharedMem.mapped_view");
static_assert(offsetof(NamedSharedMem, file_mapping_handle) == 0x10, "NamedSharedMem.file_mapping_handle");

// domain: audio
struct PlacedObjCmd {  // 84 bytes (0x54)
    uint32_t slot_id;  // slot lookup for the placed doodad
    uint8_t data[80];  // u32[2] + u32[18]: placement data
};
static_assert(sizeof(PlacedObjCmd) == 84, "PlacedObjCmd");
static_assert(offsetof(PlacedObjCmd, slot_id) == 0x0, "PlacedObjCmd.slot_id");
static_assert(offsetof(PlacedObjCmd, data) == 0x4, "PlacedObjCmd.data");

// domain: audio
struct PointEntityCmd {  // 20 bytes (0x14)
    uint32_t slot_id;  // slot lookup for the point entity
    int32_t pos_x;  // position pair
    int32_t pos_y;
    int32_t field_C;
    int32_t field_10;
};
static_assert(sizeof(PointEntityCmd) == 20, "PointEntityCmd");
static_assert(offsetof(PointEntityCmd, slot_id) == 0x0, "PointEntityCmd.slot_id");
static_assert(offsetof(PointEntityCmd, pos_x) == 0x4, "PointEntityCmd.pos_x");
static_assert(offsetof(PointEntityCmd, pos_y) == 0x8, "PointEntityCmd.pos_y");
static_assert(offsetof(PointEntityCmd, field_C) == 0xC, "PointEntityCmd.field_C");
static_assert(offsetof(PointEntityCmd, field_10) == 0x10, "PointEntityCmd.field_10");

// domain: audio
struct ReverbSlot {  // 112 bytes (0x70)
    FMOD_REVERB_PROPERTIES props;
    float reverb_weight[8];  // per-mix-channel send, default 1.0
};
static_assert(sizeof(ReverbSlot) == 112, "ReverbSlot");
static_assert(offsetof(ReverbSlot, props) == 0x0, "ReverbSlot.props");
static_assert(offsetof(ReverbSlot, reverb_weight) == 0x50, "ReverbSlot.reverb_weight");

#pragma pack(pop)

}  // namespace sc2
