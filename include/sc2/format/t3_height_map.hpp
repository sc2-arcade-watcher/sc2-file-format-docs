// SPDX-License-Identifier: MIT
// T3HeightMap: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 101.
// The client also requires size_x and size_y to equal the terrain's grid size; compare them if you have the terrain.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_HEIGHT_MAP_HEADER
#define SC2_FORMAT_RECORD_T3_HEIGHT_MAP_HEADER
struct T3HeightMapHeader {  // 32 bytes in the file
    le<std::uint32_t> magic;  // 'HMAP' (0x50414D48)
    le<std::uint32_t> version;  // must be 101
    le<std::uint32_t> size_x;  // grid points in X: map width in cells + 1; must equal the first value of <heightMap dim>
    le<std::uint32_t> size_y;  // grid points in Y: map height in cells + 1; must equal the second value of <heightMap dim>
    std::array<std::uint8_t, 16> padding;  // read with the header, not used
};
static_assert(sizeof(T3HeightMapHeader) == 32 && alignof(T3HeightMapHeader) == 1);
static_assert(offsetof(T3HeightMapHeader, magic) == 0);
static_assert(offsetof(T3HeightMapHeader, version) == 4);
static_assert(offsetof(T3HeightMapHeader, size_x) == 8);
static_assert(offsetof(T3HeightMapHeader, size_y) == 12);
static_assert(offsetof(T3HeightMapHeader, padding) == 16);
template <> inline constexpr std::array<field_info, 5> fields<T3HeightMapHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'HMAP' (0x50414D48)"},
    {"version", 4, 4, "u32", 0, last_version, "must be 101"},
    {"size_x", 8, 4, "u32", 0, last_version, "grid points in X: map width in cells + 1; must equal the first value of <heightMap dim>"},
    {"size_y", 12, 4, "u32", 0, last_version, "grid points in Y: map height in cells + 1; must equal the second value of <heightMap dim>"},
    {"padding", 16, 16, "u8[16]", 0, last_version, "read with the header, not used"},
}};
#endif

#ifndef SC2_FORMAT_RECORD_T3_HEIGHT_MAP_CELL
#define SC2_FORMAT_RECORD_T3_HEIGHT_MAP_CELL
struct T3HeightMapCell {  // 6 bytes in the file
    le<std::uint16_t> height_base;  // base height; height = value * quantizeScale - quantizeBias
    le<std::uint16_t> height_adjustments;  // height offset, scaled the same way and added to the base height
    le<std::uint16_t> mask;  // terrain layer mask, copied unchanged to the vertex grid; 1 when no file is read
};
static_assert(sizeof(T3HeightMapCell) == 6 && alignof(T3HeightMapCell) == 1);
static_assert(offsetof(T3HeightMapCell, height_base) == 0);
static_assert(offsetof(T3HeightMapCell, height_adjustments) == 2);
static_assert(offsetof(T3HeightMapCell, mask) == 4);
template <> inline constexpr std::array<field_info, 3> fields<T3HeightMapCell>{{
    {"height_base", 0, 2, "u16", 0, last_version, "base height; height = value * quantizeScale - quantizeBias"},
    {"height_adjustments", 2, 2, "u16", 0, last_version, "height offset, scaled the same way and added to the base height"},
    {"mask", 4, 2, "u16", 0, last_version, "terrain layer mask, copied unchanged to the vertex grid; 1 when no file is read"},
}};
#endif

struct T3HeightMap {
    struct params {};
    T3HeightMapHeader header{};
    std::vector<T3HeightMapCell> cells;
};
template <> inline constexpr std::array<field_info, 2> fields<T3HeightMap>{{
    {"header", 0, 32, "T3HeightMapHeader", 0, last_version, ""},
    {"cells", 32, 0, "T3HeightMapCell[]", 0, last_version, "row by row: index = y * size_x + x"},
}};

namespace detail {

struct T3HeightMap_context {
    T3HeightMap::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3HeightMap(cursor& c, T3HeightMap& o, [[maybe_unused]] T3HeightMap_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x50414D48u) return c.fail(errc::bad_magic, "magic", 32);
    x.version = o.header.version;
    if (x.version != 101u) return c.fail(errc::bad_version, "version", 28);
    if (!c.array(o.cells, safe_count(o.header.size_y) * safe_count(o.header.size_x), "cells")) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3HeightMap& o, const T3HeightMap::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3HeightMap_context x{p};
    return detail::parse_T3HeightMap(c, o, x);
}

}  // namespace sc2::format
