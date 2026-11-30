// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: graphics (5 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: graphics
enum class GFX_ErrorCode : uint32_t {
    e_gfxOk = 0x20060000,
    e_gfxErrorIdCreationFailed = 0x20060001,
    e_gfxErrorIdFileNotFound = 0x20060002,
    e_gfxErrorIdInvalidFormat = 0x20060003,
    e_gfxErrorShaderCompileFailed = 0x20060005,
    e_gfxErrorFailedToInitialize = 0x20060006,
    e_gfxErrorOutofVideoMemory = 0x20060007,
    e_gfxErrorOutofMemory = 0x20060008,
    e_gfxErrorUnsupported = 0x20060009,
    e_gfxErrorDeviceUnavailable = 0x2006000A,
    e_gfxErrorWeRequireAdditionalVShaders = 0x2006000C,
    e_gfxErrorNoHardwareAcceleration = 0x2006000D,
    e_gfxErrorFailedToInitDueToExclusiveAccess = 0x2006000E,
    e_gfxErrorFailedToInitializeD3D = 0x2006000F,
    e_gfxErrorBadDriver = 0x20060010,
    e_gfxErrorOutOfCacheSpace = 0x20060011,
    e_gfxErrorD3D11NotFound = 0x20060012,
    e_gfxErrorAPIError = 0x20060013,
    e_gfxErrorDeviceReferencedExternally = 0x20060016,
    e_gfxResetDone = 0x20080005,
};
static_assert(sizeof(GFX_ErrorCode) == 4, "GFX_ErrorCode");

// domain: graphics
struct GFX_ShaderCacheHeader {  // 160 bytes (0xA0)
    uint8_t reserved[16];  // all zero in the sample
    uint32_t magic;  // 'MSER' = 0x5245534D  (required)
    uint32_t format_version;  // must be 8           (required)
    uint32_t sec1_offset;  // 160
    uint32_t sec1_size;  // 527
    uint32_t blob_offset;  // 687
    uint32_t blob_total_size;  // 842815
    uint32_t index_offset;  // 843502
    uint32_t index_size;  // 150506
    uint32_t profile_count;  // 25  \  checked together as one
    uint32_t cache_version;  // 41359 /  64-bit compare, see below
    uint32_t stamp;  // 0x548836CB
    uint32_t profile_sig[25];  // 100 bytes, read as a second block
};
static_assert(sizeof(GFX_ShaderCacheHeader) == 160, "GFX_ShaderCacheHeader");
static_assert(offsetof(GFX_ShaderCacheHeader, reserved) == 0x0, "GFX_ShaderCacheHeader.reserved");
static_assert(offsetof(GFX_ShaderCacheHeader, magic) == 0x10, "GFX_ShaderCacheHeader.magic");
static_assert(offsetof(GFX_ShaderCacheHeader, format_version) == 0x14, "GFX_ShaderCacheHeader.format_version");
static_assert(offsetof(GFX_ShaderCacheHeader, sec1_offset) == 0x18, "GFX_ShaderCacheHeader.sec1_offset");
static_assert(offsetof(GFX_ShaderCacheHeader, sec1_size) == 0x1C, "GFX_ShaderCacheHeader.sec1_size");
static_assert(offsetof(GFX_ShaderCacheHeader, blob_offset) == 0x20, "GFX_ShaderCacheHeader.blob_offset");
static_assert(offsetof(GFX_ShaderCacheHeader, blob_total_size) == 0x24, "GFX_ShaderCacheHeader.blob_total_size");
static_assert(offsetof(GFX_ShaderCacheHeader, index_offset) == 0x28, "GFX_ShaderCacheHeader.index_offset");
static_assert(offsetof(GFX_ShaderCacheHeader, index_size) == 0x2C, "GFX_ShaderCacheHeader.index_size");
static_assert(offsetof(GFX_ShaderCacheHeader, profile_count) == 0x30, "GFX_ShaderCacheHeader.profile_count");
static_assert(offsetof(GFX_ShaderCacheHeader, cache_version) == 0x34, "GFX_ShaderCacheHeader.cache_version");
static_assert(offsetof(GFX_ShaderCacheHeader, stamp) == 0x38, "GFX_ShaderCacheHeader.stamp");
static_assert(offsetof(GFX_ShaderCacheHeader, profile_sig) == 0x3C, "GFX_ShaderCacheHeader.profile_sig");

// domain: graphics
struct GFX_ShaderCacheIndexRec {  // 16 bytes (0x10)
    uint32_t tail_len_and_blob_size;  // low 8 bits = tail_len,
    uint32_t crc_tail;  // ~CRC32 over tail_len bytes at +0x0C
    uint32_t crc_blob;  // ~CRC32 over the blob
    uint32_t key_len;
};
static_assert(sizeof(GFX_ShaderCacheIndexRec) == 16, "GFX_ShaderCacheIndexRec");
static_assert(offsetof(GFX_ShaderCacheIndexRec, tail_len_and_blob_size) == 0x0, "GFX_ShaderCacheIndexRec.tail_len_and_blob_size");
static_assert(offsetof(GFX_ShaderCacheIndexRec, crc_tail) == 0x4, "GFX_ShaderCacheIndexRec.crc_tail");
static_assert(offsetof(GFX_ShaderCacheIndexRec, crc_blob) == 0x8, "GFX_ShaderCacheIndexRec.crc_blob");
static_assert(offsetof(GFX_ShaderCacheIndexRec, key_len) == 0xC, "GFX_ShaderCacheIndexRec.key_len");

#pragma pack(pop)

int64_t ComputeMaxTextureQuality();

int64_t GetGPUCapabilityTier();

}  // namespace sc2
