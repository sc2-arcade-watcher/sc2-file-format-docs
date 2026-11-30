// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: engine (6 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: engine
struct SSOString260 {  // 272 bytes (0x110)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x410 (cap=260)
    char data[264];
};
static_assert(sizeof(SSOString260) == 272, "SSOString260");
static_assert(offsetof(SSOString260, size_x4) == 0x0, "SSOString260.size_x4");
static_assert(offsetof(SSOString260, cap_flags) == 0x4, "SSOString260.cap_flags");
static_assert(offsetof(SSOString260, data) == 0x8, "SSOString260.data");

// domain: engine
struct SSOString8 {  // 16 bytes (0x10)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x21 (cap=8, flag=1)
    char data[8];
};
static_assert(sizeof(SSOString8) == 16, "SSOString8");
static_assert(offsetof(SSOString8, size_x4) == 0x0, "SSOString8.size_x4");
static_assert(offsetof(SSOString8, cap_flags) == 0x4, "SSOString8.cap_flags");
static_assert(offsetof(SSOString8, data) == 0x8, "SSOString8.data");

// domain: engine
struct SSOString16 {  // 16 bytes (0x10)
    uint32_t size_x4;  // char count × 4 (e.g. 4 = 1-char string)
    uint32_t cap_flags;  // capacity × 4 | flags; bit1=heap-ptr, bit0=refcounted
    uint64_t inline_or_heap;
};
static_assert(sizeof(SSOString16) == 16, "SSOString16");
static_assert(offsetof(SSOString16, size_x4) == 0x0, "SSOString16.size_x4");
static_assert(offsetof(SSOString16, cap_flags) == 0x4, "SSOString16.cap_flags");
static_assert(offsetof(SSOString16, inline_or_heap) == 0x8, "SSOString16.inline_or_heap");

// domain: engine
struct SSOString256 {  // 264 bytes (0x108)
    uint32_t size_x4;
    uint32_t cap_flags;
    char data[256];
};
static_assert(sizeof(SSOString256) == 264, "SSOString256");
static_assert(offsetof(SSOString256, size_x4) == 0x0, "SSOString256.size_x4");
static_assert(offsetof(SSOString256, cap_flags) == 0x4, "SSOString256.cap_flags");
static_assert(offsetof(SSOString256, data) == 0x8, "SSOString256.data");

// domain: engine
struct SSOString24 {  // 24 bytes (0x18)
    uint32_t len_x4;
    uint32_t flags;
    char inline_or_ptr[16];
};
static_assert(sizeof(SSOString24) == 24, "SSOString24");
static_assert(offsetof(SSOString24, len_x4) == 0x0, "SSOString24.len_x4");
static_assert(offsetof(SSOString24, flags) == 0x4, "SSOString24.flags");
static_assert(offsetof(SSOString24, inline_or_ptr) == 0x8, "SSOString24.inline_or_ptr");

// domain: engine
struct SSOString32 {  // 40 bytes (0x28)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x80 (cap=32)
    char data[32];
};
static_assert(sizeof(SSOString32) == 40, "SSOString32");
static_assert(offsetof(SSOString32, size_x4) == 0x0, "SSOString32.size_x4");
static_assert(offsetof(SSOString32, cap_flags) == 0x4, "SSOString32.cap_flags");
static_assert(offsetof(SSOString32, data) == 0x8, "SSOString32.data");

#pragma pack(pop)

}  // namespace sc2
