// SPDX-License-Identifier: MIT
// ShaderCache: reader for StarCraft II shader caches (userCache.bin, baselineCache.bin, deltaCache.bin), from client build 96921.
// Written by hand. Versions: format 8, shader-format version 41359 (params.cache_version).
//
// Returns every index record with its key and blob, after checking both CRCs. The client additionally skips records whose stage mask or
// shader profile does not fit the running machine; compare header.profile_sig and stage_mask yourself if you need the same selection.
// Section 1 and the blobs are returned as raw bytes: their contents are not decoded here.
#pragma once
#include "core.hpp"

#include <algorithm>

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_SHADER_CACHE_HEADER
#define SC2_FORMAT_RECORD_SHADER_CACHE_HEADER
struct ShaderCacheHeader {  // 160 bytes in the file
    std::array<std::uint8_t, 16> reserved;  // written as zeros
    le<std::uint32_t> magic;                // bytes 'MSER' (0x5245534D)
    le<std::uint32_t> format_version;       // must be 8
    le<std::uint32_t> sec1_offset;          // file offset of section 1; 0 if absent
    le<std::uint32_t> sec1_size;            // byte size of section 1; 0 if absent
    le<std::uint32_t> blob_offset;          // file offset of the first blob
    le<std::uint32_t> blob_total_size;      // byte size of all blobs; not used for reading
    le<std::uint32_t> index_offset;         // file offset of the index records
    le<std::uint32_t> index_size;           // byte size of the index records
    le<std::uint32_t> profile_count;        // must be 25
    le<std::uint32_t> cache_version;        // shader-format version
    le<std::uint32_t> stamp;                // not checked
    std::array<le<std::uint32_t>, 25> profile_sig;  // one signature per shader profile
};
static_assert(sizeof(ShaderCacheHeader) == 160 && alignof(ShaderCacheHeader) == 1);
static_assert(offsetof(ShaderCacheHeader, magic) == 16);
static_assert(offsetof(ShaderCacheHeader, sec1_offset) == 24);
static_assert(offsetof(ShaderCacheHeader, blob_offset) == 32);
static_assert(offsetof(ShaderCacheHeader, index_offset) == 40);
static_assert(offsetof(ShaderCacheHeader, profile_count) == 48);
static_assert(offsetof(ShaderCacheHeader, profile_sig) == 60);
template <> inline constexpr std::array<field_info, 13> fields<ShaderCacheHeader>{{
    {"reserved", 0, 16, "u8[16]", 0, last_version, "written as zeros"},
    {"magic", 16, 4, "u32", 0, last_version, "bytes 'MSER' (0x5245534D)"},
    {"format_version", 20, 4, "u32", 0, last_version, "must be 8"},
    {"sec1_offset", 24, 4, "u32", 0, last_version, "file offset of section 1; 0 if absent"},
    {"sec1_size", 28, 4, "u32", 0, last_version, "byte size of section 1; 0 if absent"},
    {"blob_offset", 32, 4, "u32", 0, last_version, "file offset of the first blob"},
    {"blob_total_size", 36, 4, "u32", 0, last_version, "byte size of all blobs; not used for reading"},
    {"index_offset", 40, 4, "u32", 0, last_version, "file offset of the index records"},
    {"index_size", 44, 4, "u32", 0, last_version, "byte size of the index records"},
    {"profile_count", 48, 4, "u32", 0, last_version, "must be 25"},
    {"cache_version", 52, 4, "u32", 0, last_version, "shader-format version"},
    {"stamp", 56, 4, "u32", 0, last_version, "not checked"},
    {"profile_sig", 60, 100, "u32[25]", 0, last_version, "one signature per shader profile"},
}};
#endif

#ifndef SC2_FORMAT_RECORD_SHADER_CACHE_INDEX_HEADER
#define SC2_FORMAT_RECORD_SHADER_CACHE_INDEX_HEADER
struct ShaderCacheIndexHeader {  // 16 bytes in the file
    le<std::uint32_t> tail_len_and_blob_size;  // low 8 bits: bytes after the first 12; high 24 bits: blob byte size
    le<std::uint32_t> crc_tail;                // CRC-32 (zlib) of the bytes after the first 12
    le<std::uint32_t> crc_blob;                // CRC-32 (zlib) of the blob
    le<std::uint32_t> key_len;                 // byte length of the key that follows
};
static_assert(sizeof(ShaderCacheIndexHeader) == 16 && alignof(ShaderCacheIndexHeader) == 1);
static_assert(offsetof(ShaderCacheIndexHeader, crc_tail) == 4);
static_assert(offsetof(ShaderCacheIndexHeader, crc_blob) == 8);
static_assert(offsetof(ShaderCacheIndexHeader, key_len) == 12);
template <> inline constexpr std::array<field_info, 4> fields<ShaderCacheIndexHeader>{{
    {"tail_len_and_blob_size", 0, 4, "u32", 0, last_version, "low 8 bits: bytes after the first 12; high 24 bits: blob byte size"},
    {"crc_tail", 4, 4, "u32", 0, last_version, "CRC-32 (zlib) of the bytes after the first 12"},
    {"crc_blob", 8, 4, "u32", 0, last_version, "CRC-32 (zlib) of the blob"},
    {"key_len", 12, 4, "u32", 0, last_version, "byte length of the key that follows"},
}};
#endif

struct ShaderCacheEntry {
    ShaderCacheIndexHeader header{};
    std::vector<std::byte> key;
    std::uint32_t list_sel = 0;    // selects one of two lists of the loaded cache
    std::uint32_t stage_mask = 0;  // compared with the stages that a load pass asks for
    std::vector<std::byte> blob;
};

struct ShaderCache {
    struct params {
        std::uint32_t cache_version = 41359;  // shader-format version of the build that reads the file
    };
    ShaderCacheHeader header{};
    std::vector<std::byte> section1;
    std::vector<ShaderCacheEntry> entries;  // in index order, which is also blob order
};
template <> inline constexpr std::array<field_info, 3> fields<ShaderCache>{{
    {"header", 0, 160, "ShaderCacheHeader", 0, last_version, ""},
    {"section1", 0, 0, "bytes", 0, last_version, "sec1_size bytes at sec1_offset"},
    {"entries", 0, 0, "ShaderCacheEntry[]", 0, last_version, "index records at index_offset; blobs follow each other from blob_offset"},
}};

namespace detail {

inline constexpr auto shader_cache_crc_table = [] {
    std::array<std::uint32_t, 256> t{};
    for (std::uint32_t i = 0; i < 256; ++i) {
        std::uint32_t c = i;
        for (int k = 0; k < 8; ++k) c = (c & 1u) != 0 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        t[i] = c;
    }
    return t;
}();

inline std::uint32_t shader_cache_crc(std::span<const std::byte> s) noexcept {
    std::uint32_t c = 0xFFFFFFFFu;
    for (const std::byte b : s) c = shader_cache_crc_table[(c ^ std::to_integer<std::uint32_t>(b)) & 0xFFu] ^ (c >> 8);
    return ~c;
}

}  // namespace detail

inline bool parse(cursor& c, ShaderCache& o, const ShaderCache::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    // The regions are addressed by offsets from the start of the header, so take a view of everything that is left.
    const std::size_t base = c.offset();
    cursor look = c;
    std::span<const std::byte> file;
    if (!look.bytes(look.remaining(), file, "header")) return false;

    // Reports a field at offset `at` from the start of the header (the subtraction may wrap; cursor::fail undoes it).
    const auto fail = [&](errc code, std::string_view field, std::uint64_t at) {
        return c.fail(code, field, c.offset() - base - static_cast<std::size_t>(at));
    };
    const auto region = [&](std::uint64_t at, std::uint64_t n, std::span<const std::byte>& out, std::string_view field) {
        if (at > file.size() || n > file.size() - at) return fail(errc::truncated, field, std::min<std::uint64_t>(at, file.size()));
        out = file.subspan(static_cast<std::size_t>(at), static_cast<std::size_t>(n));
        return true;
    };

    ShaderCacheHeader& h = o.header;
    if (!c.read(h, "header")) return false;
    if (h.magic != 0x5245534Du) return fail(errc::bad_magic, "magic", 16);
    if (h.format_version != 8u) return fail(errc::bad_version, "format_version", 20);
    if (h.profile_count != 25u) return fail(errc::bad_version, "profile_count", 48);
    if (h.cache_version != p.cache_version) return fail(errc::bad_version, "cache_version", 52);
    std::uint64_t end = sizeof(ShaderCacheHeader);

    if (h.sec1_size != 0u) {
        std::span<const std::byte> s;
        if (!region(h.sec1_offset, h.sec1_size, s, "section1")) return false;
        o.section1.assign(s.begin(), s.end());
        end = std::max<std::uint64_t>(end, std::uint64_t{h.sec1_offset} + std::uint64_t{h.sec1_size});
    }

    std::span<const std::byte> index;
    if (!region(h.index_offset, h.index_size, index, "index")) return false;
    end = std::max<std::uint64_t>(end, std::uint64_t{h.index_offset} + std::uint64_t{h.index_size});

    std::uint64_t blob_at = h.blob_offset;
    for (std::size_t pos = 0; pos < index.size();) {
        const std::uint64_t at = std::uint64_t{h.index_offset} + pos;
        const auto rest = index.subspan(pos);
        ShaderCacheEntry e;
        cursor rec(rest);
        if (!rec.read(e.header, "index record")) return fail(errc::truncated, "index record", at);
        const std::uint32_t word = e.header.tail_len_and_blob_size;
        const std::size_t tail = word & 0xFFu;
        const std::uint32_t blob_size = word >> 8;
        const std::size_t key_len = e.header.key_len;
        if (tail < 12) return fail(errc::bad_value, "tail_len", at);
        if (tail + 12 > rest.size()) return fail(errc::truncated, "index record", at);
        if (detail::shader_cache_crc(rest.subspan(12, tail)) != e.header.crc_tail) return fail(errc::bad_value, "crc_tail", at + 4);
        if (key_len > tail - 12) return fail(errc::bad_value, "key_len", at + 12);
        std::span<const std::byte> key;
        if (!rec.bytes(key_len, key, "key") || !rec.scalar(e.list_sel, "list_sel") || !rec.scalar(e.stage_mask, "stage_mask")) {
            return fail(errc::truncated, "index record", at);
        }
        e.key.assign(key.begin(), key.end());

        std::span<const std::byte> blob;
        if (!region(blob_at, blob_size, blob, "blob")) return false;
        if (detail::shader_cache_crc(blob) != e.header.crc_blob) return fail(errc::bad_value, "crc_blob", at + 8);
        e.blob.assign(blob.begin(), blob.end());
        blob_at += blob_size;
        end = (std::max)(end, blob_at);

        o.entries.push_back(std::move(e));
        pos += tail + 12;
    }

    // Consume up to the last byte that a region uses, so that read() reports anything after it.
    return c.skip(static_cast<std::size_t>(end) - (c.offset() - base), "end");
}

}  // namespace sc2::format
