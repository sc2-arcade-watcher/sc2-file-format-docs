// SPDX-License-Identifier: MIT
// T3VertCol: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 103 to 104.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_VERT_COL_HEADER
#define SC2_FORMAT_RECORD_T3_VERT_COL_HEADER
struct T3VertColHeader {  // 32 bytes in the file
    le<std::uint32_t> magic;  // 'VTCL' (0x4C435456)
    le<std::uint32_t> version;  // 103 or 104
    le<std::uint32_t> entry_count;  // number of entries that follow
    std::array<char, 20> _pad_0c;  // read with the header, not used; written as zeros
};
static_assert(sizeof(T3VertColHeader) == 32 && alignof(T3VertColHeader) == 1);
static_assert(offsetof(T3VertColHeader, magic) == 0);
static_assert(offsetof(T3VertColHeader, version) == 4);
static_assert(offsetof(T3VertColHeader, entry_count) == 8);
static_assert(offsetof(T3VertColHeader, _pad_0c) == 12);
template <> inline constexpr std::array<field_info, 4> fields<T3VertColHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'VTCL' (0x4C435456)"},
    {"version", 4, 4, "u32", 0, last_version, "103 or 104"},
    {"entry_count", 8, 4, "u32", 0, last_version, "number of entries that follow"},
    {"_pad_0c", 12, 20, "char[20]", 0, last_version, "read with the header, not used; written as zeros"},
}};
#endif

struct T3VertColFileEntry {
    std::int32_t texture_index{};
    std::int32_t layer_index{};
    std::vector<float> color_data;
    std::int32_t enabled_raw{0};
    std::int32_t blend_mode{0};
    std::uint32_t sub_data_size{};
    std::vector<std::byte> sub_data;
};
template <> inline constexpr std::array<field_info, 7> fields<T3VertColFileEntry>{{
    {"texture_index", 0, 4, "i32", 0, last_version, "number that the terrain patch reports; 0 for patches of the height grid"},
    {"layer_index", 4, 4, "i32", 0, last_version, "kind of the patch, one bit; 1 = patch of the height grid"},
    {"color_data", 8, 16, "f32[4]", 0, last_version, "left, bottom, right, top of the patch in world units"},
    {"enabled_raw", 24, 4, "i32", 104, last_version, ""},
    {"blend_mode", no_offset, 4, "i32", 104, last_version, ""},
    {"sub_data_size", no_offset, 4, "u32", 0, last_version, ""},
    {"sub_data", no_offset, 0, "bytes[]", 0, last_version, "one byte per vertex of the patch"},
}};

struct T3VertCol {
    struct params {};
    T3VertColHeader header{};
    std::vector<T3VertColFileEntry> entries;
};
template <> inline constexpr std::array<field_info, 2> fields<T3VertCol>{{
    {"header", 0, 32, "T3VertColHeader", 0, last_version, ""},
    {"entries", 32, 0, "T3VertColFileEntry[]", 0, last_version, ""},
}};

namespace detail {

struct T3VertCol_context {
    T3VertCol::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3VertColFileEntry(cursor& c, T3VertColFileEntry& o, [[maybe_unused]] const T3VertCol_context& x) {
    if (!c.scalar(o.texture_index, "texture_index")) return false;
    if (!c.scalar(o.layer_index, "layer_index")) return false;
    if (!c.scalars(o.color_data, 4, "color_data")) return false;
    if (x.version >= 104u) {
        if (!c.scalar(o.enabled_raw, "enabled_raw")) return false;
    }
    if (x.version >= 104u) {
        if (!c.scalar(o.blend_mode, "blend_mode")) return false;
    }
    if (!c.scalar(o.sub_data_size, "sub_data_size")) return false;
    if (!c.array(o.sub_data, o.sub_data_size, "sub_data")) return false;
    return true;
}

inline bool parse_T3VertCol(cursor& c, T3VertCol& o, [[maybe_unused]] T3VertCol_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x4C435456u) return c.fail(errc::bad_magic, "magic", 32);
    x.version = o.header.version;
    if (x.version < 103u || x.version > 104u) return c.fail(errc::bad_version, "version", 28);
    if (!c.repeat(o.header.entry_count, 28, "entries", [&] {
            return parse_T3VertColFileEntry(c, o.entries.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3VertCol& o, const T3VertCol::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3VertCol_context x{p};
    return detail::parse_T3VertCol(c, o, x);
}

}  // namespace sc2::format
