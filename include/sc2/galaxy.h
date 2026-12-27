// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: galaxy (1 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: galaxy
struct GalaxyNativeEntry {  // 24 bytes (0x18)
    uint64_t name_enc;
    uint8_t param_count;  // number of parameters (0-13)
    char return_type;  // ASCII type code of the return value, e.g. '-' = void, '4' = int
    char param_types[14];  // one ASCII type code per parameter; a lone '-' when there are none
};
static_assert(sizeof(GalaxyNativeEntry) == 24, "GalaxyNativeEntry");
static_assert(offsetof(GalaxyNativeEntry, name_enc) == 0x0, "GalaxyNativeEntry.name_enc");
static_assert(offsetof(GalaxyNativeEntry, param_count) == 0x8, "GalaxyNativeEntry.param_count");
static_assert(offsetof(GalaxyNativeEntry, return_type) == 0x9, "GalaxyNativeEntry.return_type");
static_assert(offsetof(GalaxyNativeEntry, param_types) == 0xA, "GalaxyNativeEntry.param_types");

#pragma pack(pop)

}  // namespace sc2
