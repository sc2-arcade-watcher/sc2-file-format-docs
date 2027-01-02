// SPDX-License-Identifier: MIT
// T3CellFlags: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 102.
// Version 100 and below store a list of marked cells instead of the byte grid.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_CELL_FLAGS_HEADER
#define SC2_FORMAT_RECORD_T3_CELL_FLAGS_HEADER
struct T3CellFlagsHeader {  // 24 bytes in the file
    le<std::uint32_t> magic;  // 'LFCT' (0x5443464C)
    le<std::uint32_t> version;  // at most 102; 100 and below use the sparse layout, 101 and 102 the flat byte grid
    std::array<char, 16> _pad_08;  // read with the header, not used
};
static_assert(sizeof(T3CellFlagsHeader) == 24 && alignof(T3CellFlagsHeader) == 1);
static_assert(offsetof(T3CellFlagsHeader, magic) == 0);
static_assert(offsetof(T3CellFlagsHeader, version) == 4);
static_assert(offsetof(T3CellFlagsHeader, _pad_08) == 8);
template <> inline constexpr std::array<field_info, 3> fields<T3CellFlagsHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'LFCT' (0x5443464C)"},
    {"version", 4, 4, "u32", 0, last_version, "at most 102; 100 and below use the sparse layout, 101 and 102 the flat byte grid"},
    {"_pad_08", 8, 16, "char[16]", 0, last_version, "read with the header, not used"},
}};
#endif

struct T3CellFlags {
    struct params {};
    T3CellFlagsHeader header{};
    std::uint32_t old_width{};
    std::uint32_t index_count{};
    std::vector<std::int32_t> cell_indices;
    std::uint32_t width{};
    std::uint32_t height{};
    std::vector<std::byte> flags;
};
template <> inline constexpr std::array<field_info, 7> fields<T3CellFlags>{{
    {"header", 0, 24, "T3CellFlagsHeader", 0, last_version, ""},
    {"old_width", 24, 4, "u32", 0, 100, "width of the grid that the indices refer to"},
    {"index_count", no_offset, 4, "u32", 0, 100, ""},
    {"cell_indices", no_offset, 0, "i32[]", 0, 100, "each sets flag 0x02 at column index % old_width, row index / old_width, if that cell is inside the terrain grid"},
    {"width", no_offset, 4, "u32", 101, last_version, ""},
    {"height", no_offset, 4, "u32", 101, last_version, ""},
    {"flags", no_offset, 0, "bytes[]", 101, last_version, "one byte per cell, row by row"},
}};

namespace detail {

struct T3CellFlags_context {
    T3CellFlags::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3CellFlags(cursor& c, T3CellFlags& o, [[maybe_unused]] T3CellFlags_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x5443464Cu) return c.fail(errc::bad_magic, "magic", 24);
    x.version = o.header.version;
    if (x.version > 102u) return c.fail(errc::bad_version, "version", 20);
    if (x.version <= 100u) {
        if (!c.scalar(o.old_width, "old_width")) return false;
    }
    if (x.version <= 100u) {
        if (!c.scalar(o.index_count, "index_count")) return false;
    }
    if (x.version <= 100u) {
        if (!c.scalars(o.cell_indices, o.index_count, "cell_indices")) return false;
    }
    if (x.version >= 101u) {
        if (!c.scalar(o.width, "width")) return false;
    }
    if (x.version >= 101u) {
        if (!c.scalar(o.height, "height")) return false;
    }
    if (x.version >= 101u) {
        if (!c.array(o.flags, safe_count(o.width) * safe_count(o.height), "flags")) return false;
    }
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3CellFlags& o, const T3CellFlags::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3CellFlags_context x{p};
    return detail::parse_T3CellFlags(c, o, x);
}

}  // namespace sc2::format
