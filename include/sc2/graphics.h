// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: graphics (6 definitions).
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
    uint8_t reserved[16];  // zero; the writer stores 16 zero bytes
    uint32_t magic;  // bytes 'MSER' on disk (0x5245534D); the loader rejects any other value
    uint32_t format_version;  // must be 8
    uint32_t sec1_offset;  // file offset of section 1. The writer produces 160, or 0 (with size 0) when it writes no section 1
    uint32_t sec1_size;  // byte size of section 1; 0 if absent
    uint32_t blob_offset;  // file offset of the first shader blob; blob cursor starts here
    uint32_t blob_total_size;  // byte size of the blob region. Written by the client, not read by the loader
    uint32_t index_offset;  // file offset of the index records
    uint32_t index_size;  // byte size of the index records
    uint32_t profile_count;  // must be 25; compared together with cache_version
    uint32_t cache_version;  // shader-format version, 41359 in build 96921; a mismatch rejects the whole file
    uint32_t stamp;  // value copied from a client global by the writer; the loader does not check it
    uint32_t profile_sig[25];  // one signature per shader profile; a mismatch drops only that profile's entries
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
    uint32_t tail_len_and_blob_size;  // low 8 bits: tail length (key_len + 12). High 24 bits: blob byte size
    uint32_t crc_tail;  // CRC-32 (zlib) of the tail bytes that start at +0x0C
    uint32_t crc_blob;  // CRC-32 (zlib) of the blob bytes
    uint32_t key_len;  // byte length of the key that follows; two u32 (list selector, stage mask) come after the key
};
static_assert(sizeof(GFX_ShaderCacheIndexRec) == 16, "GFX_ShaderCacheIndexRec");
static_assert(offsetof(GFX_ShaderCacheIndexRec, tail_len_and_blob_size) == 0x0, "GFX_ShaderCacheIndexRec.tail_len_and_blob_size");
static_assert(offsetof(GFX_ShaderCacheIndexRec, crc_tail) == 0x4, "GFX_ShaderCacheIndexRec.crc_tail");
static_assert(offsetof(GFX_ShaderCacheIndexRec, crc_blob) == 0x8, "GFX_ShaderCacheIndexRec.crc_blob");
static_assert(offsetof(GFX_ShaderCacheIndexRec, key_len) == 0xC, "GFX_ShaderCacheIndexRec.key_len");

// domain: graphics
struct ScenePresentFields {  // 3028 bytes (0xBD4)
    uint8_t _pad_0[2947];
    uint8_t spin_wait;  // non-zero: use frame_limit even in single-player, and wait by yielding in a Sleep(0) loop
    uint32_t frame_limit;  // target fps, unless single-player with spin_wait clear (then 30). 0 = no throttle
    uint32_t present_count;  // incremented once per present; ring index is present_count mod 12
    uint32_t last_present_ms;  // tick count (ms) stored after the present call returns; the next throttle wait is measured from it
    float ts_ring[12];  // timestamps in ms of the last 12 presents, taken before the throttle wait
    uint8_t _pad_BC0[16];
    float fps;  // 11000 / (newest - oldest timestamp); unchanged while the oldest slot is 0 or the span is not positive
};
static_assert(sizeof(ScenePresentFields) == 3028, "ScenePresentFields");
static_assert(offsetof(ScenePresentFields, _pad_0) == 0x0, "ScenePresentFields._pad_0");
static_assert(offsetof(ScenePresentFields, spin_wait) == 0xB83, "ScenePresentFields.spin_wait");
static_assert(offsetof(ScenePresentFields, frame_limit) == 0xB84, "ScenePresentFields.frame_limit");
static_assert(offsetof(ScenePresentFields, present_count) == 0xB88, "ScenePresentFields.present_count");
static_assert(offsetof(ScenePresentFields, last_present_ms) == 0xB8C, "ScenePresentFields.last_present_ms");
static_assert(offsetof(ScenePresentFields, ts_ring) == 0xB90, "ScenePresentFields.ts_ring");
static_assert(offsetof(ScenePresentFields, _pad_BC0) == 0xBC0, "ScenePresentFields._pad_BC0");
static_assert(offsetof(ScenePresentFields, fps) == 0xBD0, "ScenePresentFields.fps");

#pragma pack(pop)

int64_t ComputeMaxTextureQuality();

int64_t GetGPUCapabilityTier();

}  // namespace sc2
