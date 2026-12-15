// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: engine (23 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: engine
struct PathMeta16 {  // 16 bytes (0x10)
    uint32_t len;
    int32_t root_end;
    int32_t file_start;
    int32_t ext_start;
};
static_assert(sizeof(PathMeta16) == 16, "PathMeta16");
static_assert(offsetof(PathMeta16, len) == 0x0, "PathMeta16.len");
static_assert(offsetof(PathMeta16, root_end) == 0x4, "PathMeta16.root_end");
static_assert(offsetof(PathMeta16, file_start) == 0x8, "PathMeta16.file_start");
static_assert(offsetof(PathMeta16, ext_start) == 0xC, "PathMeta16.ext_start");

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
struct Md5Context {  // 88 bytes (0x58)
    uint64_t bit_count;
    uint32_t state[4];
    uint8_t buffer[64];
};
static_assert(sizeof(Md5Context) == 88, "Md5Context");
static_assert(offsetof(Md5Context, bit_count) == 0x0, "Md5Context.bit_count");
static_assert(offsetof(Md5Context, state) == 0x8, "Md5Context.state");
static_assert(offsetof(Md5Context, buffer) == 0x18, "Md5Context.buffer");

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

// domain: engine
struct PathStr288 {  // 288 bytes (0x120)
    SSOString260 str;
    PathMeta16 meta;
};
static_assert(sizeof(PathStr288) == 288, "PathStr288");
static_assert(offsetof(PathStr288, str) == 0x0, "PathStr288.str");
static_assert(offsetof(PathStr288, meta) == 0x110, "PathStr288.meta");

// domain: engine
struct SSOStringHeader {  // 8 bytes (0x8)
    uint32_t size_x4;
    uint32_t cap_flags;
};
static_assert(sizeof(SSOStringHeader) == 8, "SSOStringHeader");
static_assert(offsetof(SSOStringHeader, size_x4) == 0x0, "SSOStringHeader.size_x4");
static_assert(offsetof(SSOStringHeader, cap_flags) == 0x4, "SSOStringHeader.cap_flags");

// domain: engine
struct ThreadStartDesc {  // 56 bytes (0x38)
    void * fn;
    char name[32];
    uint32_t stack_size;
    uint32_t affinity_mask;  // 0 = unchanged; else SetThreadAffinityMask (masked by the process mask)
    uint32_t priority;
    uint32_t _pad_34;
};
static_assert(sizeof(ThreadStartDesc) == 56, "ThreadStartDesc");
static_assert(offsetof(ThreadStartDesc, fn) == 0x0, "ThreadStartDesc.fn");
static_assert(offsetof(ThreadStartDesc, name) == 0x8, "ThreadStartDesc.name");
static_assert(offsetof(ThreadStartDesc, stack_size) == 0x28, "ThreadStartDesc.stack_size");
static_assert(offsetof(ThreadStartDesc, affinity_mask) == 0x2C, "ThreadStartDesc.affinity_mask");
static_assert(offsetof(ThreadStartDesc, priority) == 0x30, "ThreadStartDesc.priority");
static_assert(offsetof(ThreadStartDesc, _pad_34) == 0x34, "ThreadStartDesc._pad_34");

#pragma pack(pop)

void Filesystem_DirWatcher_OnChange(FilesystemDirWatcher * watcher, uint8_t timer_or_wait_fired);

uint32_t Filesystem_DirWatcher_SetPath(FilesystemDirWatcher * watcher, const PathView * path, bool recursive, bool force);

void Path_CopyCachedCurrentDirectory(PathStr288 * dst);

void Path_GetCurrentDirectoryNormalized(PathStr288 * out);

void Path_GetDocumentsAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetLocalAppDataAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetRoamingAppDataAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetTempAppDir(PathStr288 * out, const uint32_t * flags);

bool Path_MakeUniqueFilename(PathStr288 * path);

void Path_SetCurrentDirectoryCached(const PathView * dir);

SSOStringHeader * SSOString_AppendHex32(SSOStringHeader * str, uint32_t value);

uint32_t Thread_RunDescriptor(ThreadStartDesc * desc);

}  // namespace sc2
