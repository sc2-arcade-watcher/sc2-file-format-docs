// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: graphics (31 definitions).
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
struct HuffmanTable {  // 56 bytes (0x38)
    DynArray codes;  // 8-byte rows {u16 symbol, u8 length, u32 code}, used for writing
    DynArray tree;  // 4-byte nodes {u16 child for bit 0, u16 child for bit 1}; the root is the last node; a leaf has 0 first and the symbol second
    int64_t _pad_30;
};
static_assert(sizeof(HuffmanTable) == 56, "HuffmanTable");
static_assert(offsetof(HuffmanTable, codes) == 0x0, "HuffmanTable.codes");
static_assert(offsetof(HuffmanTable, tree) == 0x18, "HuffmanTable.tree");
static_assert(offsetof(HuffmanTable, _pad_30) == 0x30, "HuffmanTable._pad_30");

// domain: graphics
struct ShaderArenaBlock {  // 16 bytes (0x10)
    ShaderArenaBlock * next;  // next block, null at the end
    uint8_t * cursor;  // first free byte of this block
};
static_assert(sizeof(ShaderArenaBlock) == 16, "ShaderArenaBlock");
static_assert(offsetof(ShaderArenaBlock, next) == 0x0, "ShaderArenaBlock.next");
static_assert(offsetof(ShaderArenaBlock, cursor) == 0x8, "ShaderArenaBlock.cursor");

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
struct ShaderCacheKey {  // 16 bytes (0x10)
    uint8_t * data;  // key with its zero runs shortened
    uint32_t size_and_owned;  // low 31 bits: byte length; bit 31: the buffer is freed with the key
    uint32_t _pad_C;
};
static_assert(sizeof(ShaderCacheKey) == 16, "ShaderCacheKey");
static_assert(offsetof(ShaderCacheKey, data) == 0x0, "ShaderCacheKey.data");
static_assert(offsetof(ShaderCacheKey, size_and_owned) == 0x8, "ShaderCacheKey.size_and_owned");
static_assert(offsetof(ShaderCacheKey, _pad_C) == 0xC, "ShaderCacheKey._pad_C");

// domain: graphics
struct ShaderCode {  // 56 bytes (0x38)
    uint16_t entry_count;  // number of 8-byte entries
    uint16_t pair_count;  // number of elements of both u16 arrays
    uint32_t _pad_4;
    void * entries;  // entries of four u16; the second and third are an offset and a size
    uint16_t * pairs_a;
    uint16_t * pairs_b;
    uint32_t code_profile;  // 1 to 5 vertex shader, 6 to 13 pixel shader; 3 = vs_3_0, 11 = ps_3_0
    uint32_t code_size;  // byte size of the bytecode
    uint8_t * code;  // bytecode; the arrays follow it in the same allocation
    uint32_t _pad_30;  // first value of an encoded blob; meaning not known
    uint32_t _pad_34;
};
static_assert(sizeof(ShaderCode) == 56, "ShaderCode");
static_assert(offsetof(ShaderCode, entry_count) == 0x0, "ShaderCode.entry_count");
static_assert(offsetof(ShaderCode, pair_count) == 0x2, "ShaderCode.pair_count");
static_assert(offsetof(ShaderCode, _pad_4) == 0x4, "ShaderCode._pad_4");
static_assert(offsetof(ShaderCode, entries) == 0x8, "ShaderCode.entries");
static_assert(offsetof(ShaderCode, pairs_a) == 0x10, "ShaderCode.pairs_a");
static_assert(offsetof(ShaderCode, pairs_b) == 0x18, "ShaderCode.pairs_b");
static_assert(offsetof(ShaderCode, code_profile) == 0x20, "ShaderCode.code_profile");
static_assert(offsetof(ShaderCode, code_size) == 0x24, "ShaderCode.code_size");
static_assert(offsetof(ShaderCode, code) == 0x28, "ShaderCode.code");
static_assert(offsetof(ShaderCode, _pad_30) == 0x30, "ShaderCode._pad_30");
static_assert(offsetof(ShaderCode, _pad_34) == 0x34, "ShaderCode._pad_34");

// domain: graphics
struct ShaderCodeTables {  // 432 bytes (0x1B0)
    HuffmanTable pair_count;  // 16-bit symbols
    HuffmanTable entry_count;  // 16-bit symbols
    HuffmanTable entry_word0;  // first u16 of an entry
    HuffmanTable entry_word1;  // second u16 of an entry
    HuffmanTable entry_word2;  // third u16 of an entry
    HuffmanTable entry_word3;  // fourth u16 of an entry and both arrays of pairs
    HuffmanTable bytes;  // 8-bit symbols; the only table in use when there is no bytecode codec
    uint8_t _pad_188[24];
    void * bytecode_codec;  // object for Direct3D 9 (id 1) or DXBC (id 2) code; null = none
    uint8_t valid;  // 1 if section 1 was used to the last byte and the byte table has a tree
    uint8_t _pad_1A9[7];
};
static_assert(sizeof(ShaderCodeTables) == 432, "ShaderCodeTables");
static_assert(offsetof(ShaderCodeTables, pair_count) == 0x0, "ShaderCodeTables.pair_count");
static_assert(offsetof(ShaderCodeTables, entry_count) == 0x38, "ShaderCodeTables.entry_count");
static_assert(offsetof(ShaderCodeTables, entry_word0) == 0x70, "ShaderCodeTables.entry_word0");
static_assert(offsetof(ShaderCodeTables, entry_word1) == 0xA8, "ShaderCodeTables.entry_word1");
static_assert(offsetof(ShaderCodeTables, entry_word2) == 0xE0, "ShaderCodeTables.entry_word2");
static_assert(offsetof(ShaderCodeTables, entry_word3) == 0x118, "ShaderCodeTables.entry_word3");
static_assert(offsetof(ShaderCodeTables, bytes) == 0x150, "ShaderCodeTables.bytes");
static_assert(offsetof(ShaderCodeTables, _pad_188) == 0x188, "ShaderCodeTables._pad_188");
static_assert(offsetof(ShaderCodeTables, bytecode_codec) == 0x1A0, "ShaderCodeTables.bytecode_codec");
static_assert(offsetof(ShaderCodeTables, valid) == 0x1A8, "ShaderCodeTables.valid");
static_assert(offsetof(ShaderCodeTables, _pad_1A9) == 0x1A9, "ShaderCodeTables._pad_1A9");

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

/** Reads a code table with 16-bit symbols; returns the bytes used, 0 on an error. */
uint64_t HuffmanTable16_Read(HuffmanTable * self, const uint8_t * data, uint64_t size, bool build_codes, bool build_tree);

/** Writes a code table with 16-bit symbols, sorted by code length, then symbol. */
uint64_t HuffmanTable16_Write(const HuffmanTable * self, uint8_t * out);

/** The same with 8-bit symbols. */
uint64_t HuffmanTable8_Read(HuffmanTable * self, const uint8_t * data, uint64_t size, bool build_codes, bool build_tree);

/** The same with 8-bit symbols. */
uint64_t HuffmanTable8_Write(const HuffmanTable * self, uint8_t * out);

/** Decodes a blob, or copies the key of a reference; 0 on an error. */
uint64_t ShaderBlob_Decode(const ShaderCodeTables * tables, const uint8_t * blob, ShaderCode * out, ShaderCacheKey * reference, bool * is_reference, uint64_t blob_size);

/** Decodes the form that passes every byte through the table with 8-bit symbols. */
uint64_t ShaderBlob_DecodeBytes(const ShaderCodeTables * tables, const uint8_t * data, ShaderCode * out);

/** Encodes shader code, or a reference if one is given; returns the blob size. */
uint64_t ShaderBlob_Encode(const ShaderCodeTables * tables, const ShaderCode * code, uint8_t * out, const ShaderCacheKey * reference);

/** Writes that form; returns its size. */
uint64_t ShaderBlob_EncodeBytes(const ShaderCodeTables * tables, const ShaderCode * code, uint8_t * out);

/** True if the blob holds the key of another entry. */
bool ShaderBlob_IsReference(const uint8_t * blob);

/** Reads the uncompressed form, used without valid code tables. */
void ShaderBlob_ReadRaw(ShaderCode * out, const uint8_t ** cursor);

/** Writes the uncompressed form. */
void ShaderBlob_WriteRaw(const ShaderCode * code, uint8_t ** cursor);

/** Expands the zero runs of a key and returns its byte 6, the index of the shader profile. */
uint8_t ShaderCacheKey_GetProfile(const ShaderCacheKey * key);

/** Composes the paths of the three files: baseline and delta below the shipped folder, the user cache below the user folder. */
bool ShaderCache_BuildPaths(GFX_ShaderCache * self, const SSOString260 * shipped_dir, const SSOString260 * user_dir, bool versioned);

/** Loads one file; tier 0 = baseline, 4 = delta, 8 = user. False if the file is missing or refused. */
bool ShaderCache_Load(GFX_ShaderCache * self, const char * path, int32_t tier, uint32_t stage_filter, ShaderArenaBlock ** arena);

/** Loads the baseline, the delta and, if the graphics device allows it, the user cache, then resolves the references between entries. */
void ShaderCache_LoadAll(GFX_ShaderCache * self, uint32_t stage_filter);

/** Returns the shader-format version, 41359. */
uint32_t ShaderCache_GetVersion();

/** Writes the locally compiled entries to a file; a null path means the user cache. */
bool ShaderCache_WriteUser(GFX_ShaderCache * self, const char * path);

/** Returns the size that section 1 will have. */
uint64_t ShaderCodeTables_GetSize(const ShaderCodeTables * self);

/** Reads section 1; returns the bytes used, 0 on an error. */
uint64_t ShaderCodeTables_Read(ShaderCodeTables * self, const uint8_t * data, uint64_t size);

/** Writes section 1; returns its size. */
uint64_t ShaderCodeTables_Write(const ShaderCodeTables * self, uint8_t * out);

int64_t ComputeMaxTextureQuality();

int64_t GetGPUCapabilityTier();

}  // namespace sc2
