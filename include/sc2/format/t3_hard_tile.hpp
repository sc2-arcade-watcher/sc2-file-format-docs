// SPDX-License-Identifier: MIT
// T3HardTile: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 102.
// The client discards every group when a normal's length is outside 0.99 to 1.01; this reader does not test that.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_HARD_TILE_HEADER
#define SC2_FORMAT_RECORD_T3_HARD_TILE_HEADER
struct T3HardTileHeader {  // 24 bytes in the file
    le<std::uint32_t> magic;  // 'HRDT' (0x54445248)
    le<std::uint32_t> version;  // must be 102
    std::array<std::uint8_t, 16> padding;  // read with the header, not used; written as zeros
};
static_assert(sizeof(T3HardTileHeader) == 24 && alignof(T3HardTileHeader) == 1);
static_assert(offsetof(T3HardTileHeader, magic) == 0);
static_assert(offsetof(T3HardTileHeader, version) == 4);
static_assert(offsetof(T3HardTileHeader, padding) == 8);
template <> inline constexpr std::array<field_info, 3> fields<T3HardTileHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'HRDT' (0x54445248)"},
    {"version", 4, 4, "u32", 0, last_version, "must be 102"},
    {"padding", 8, 16, "u8[16]", 0, last_version, "read with the header, not used; written as zeros"},
}};
#endif

struct T3HardTileFileTile {
    float pos_x{};
    float pos_y{};
    float pos_z{};
    float normal_x{};
    float normal_y{};
    float normal_z{};
    float field_18{};
    float field_1c{};
    float field_20{};
    std::int32_t field_24{};
    std::int32_t field_28{};
    std::int32_t field_2c{};
    float scale{};
    std::int32_t field_34{};
    std::uint8_t flag_a{};
    std::uint8_t flag_b{};
};
template <> inline constexpr std::array<field_info, 16> fields<T3HardTileFileTile>{{
    {"pos_x", 0, 4, "f32", 0, last_version, ""},
    {"pos_y", 4, 4, "f32", 0, last_version, ""},
    {"pos_z", 8, 4, "f32", 0, last_version, ""},
    {"normal_x", 12, 4, "f32", 0, last_version, ""},
    {"normal_y", 16, 4, "f32", 0, last_version, ""},
    {"normal_z", 20, 4, "f32", 0, last_version, ""},
    {"field_18", 24, 4, "f32", 0, last_version, ""},
    {"field_1c", 28, 4, "f32", 0, last_version, ""},
    {"field_20", 32, 4, "f32", 0, last_version, ""},
    {"field_24", 36, 4, "i32", 0, last_version, ""},
    {"field_28", 40, 4, "i32", 0, last_version, ""},
    {"field_2c", 44, 4, "i32", 0, last_version, ""},
    {"scale", 48, 4, "f32", 0, last_version, ""},
    {"field_34", 52, 4, "i32", 0, last_version, ""},
    {"flag_a", 56, 1, "u8", 0, last_version, ""},
    {"flag_b", 57, 1, "u8", 0, last_version, ""},
}};

struct T3HardTileFileGroup {
    std::uint32_t tile_count{};
    std::vector<T3HardTileFileTile> tiles;
    std::uint8_t flag_a{};
    std::uint8_t flag_b{};
    std::uint8_t flag_c{};
    std::string name;
    std::int32_t model_index{};
};
template <> inline constexpr std::array<field_info, 7> fields<T3HardTileFileGroup>{{
    {"tile_count", 0, 4, "u32", 0, last_version, ""},
    {"tiles", 4, 0, "T3HardTileFileTile[]", 0, last_version, ""},
    {"flag_a", no_offset, 1, "u8", 0, last_version, ""},
    {"flag_b", no_offset, 1, "u8", 0, last_version, ""},
    {"flag_c", no_offset, 1, "u8", 0, last_version, ""},
    {"name", no_offset, 0, "strz", 0, last_version, ""},
    {"model_index", no_offset, 4, "i32", 0, last_version, ""},
}};

struct T3HardTile {
    struct params {};
    T3HardTileHeader header{};
    std::uint32_t group_count{};
    std::vector<T3HardTileFileGroup> groups;
};
template <> inline constexpr std::array<field_info, 3> fields<T3HardTile>{{
    {"header", 0, 24, "T3HardTileHeader", 0, last_version, ""},
    {"group_count", 24, 4, "u32", 0, last_version, ""},
    {"groups", 28, 0, "T3HardTileFileGroup[]", 0, last_version, ""},
}};

namespace detail {

struct T3HardTile_context {
    T3HardTile::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3HardTileFileTile(cursor& c, T3HardTileFileTile& o, [[maybe_unused]] const T3HardTile_context& x) {
    if (!c.scalar(o.pos_x, "pos_x")) return false;
    if (!c.scalar(o.pos_y, "pos_y")) return false;
    if (!c.scalar(o.pos_z, "pos_z")) return false;
    if (!c.scalar(o.normal_x, "normal_x")) return false;
    if (!c.scalar(o.normal_y, "normal_y")) return false;
    if (!c.scalar(o.normal_z, "normal_z")) return false;
    if (!c.scalar(o.field_18, "field_18")) return false;
    if (!c.scalar(o.field_1c, "field_1c")) return false;
    if (!c.scalar(o.field_20, "field_20")) return false;
    if (!c.scalar(o.field_24, "field_24")) return false;
    if (!c.scalar(o.field_28, "field_28")) return false;
    if (!c.scalar(o.field_2c, "field_2c")) return false;
    if (!c.scalar(o.scale, "scale")) return false;
    if (!(o.scale >= 0.0f)) return c.fail(errc::bad_value, "scale", 4);
    if (!c.scalar(o.field_34, "field_34")) return false;
    if (!c.scalar(o.flag_a, "flag_a")) return false;
    if (!c.scalar(o.flag_b, "flag_b")) return false;
    return true;
}

inline bool parse_T3HardTileFileGroup(cursor& c, T3HardTileFileGroup& o, [[maybe_unused]] const T3HardTile_context& x) {
    if (!c.scalar(o.tile_count, "tile_count")) return false;
    if (!c.repeat(o.tile_count, 58, "tiles", [&] {
            return parse_T3HardTileFileTile(c, o.tiles.emplace_back(), x);
        })) return false;
    if (!c.scalar(o.flag_a, "flag_a")) return false;
    if (!c.scalar(o.flag_b, "flag_b")) return false;
    if (!c.scalar(o.flag_c, "flag_c")) return false;
    if (!c.cstring(o.name, "name", 80)) return false;
    if (!c.scalar(o.model_index, "model_index")) return false;
    return true;
}

inline bool parse_T3HardTile(cursor& c, T3HardTile& o, [[maybe_unused]] T3HardTile_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x54445248u) return c.fail(errc::bad_magic, "magic", 24);
    x.version = o.header.version;
    if (x.version != 102u) return c.fail(errc::bad_version, "version", 20);
    if (!c.scalar(o.group_count, "group_count")) return false;
    if (!c.repeat(o.group_count, 12, "groups", [&] {
            return parse_T3HardTileFileGroup(c, o.groups.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3HardTile& o, const T3HardTile::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3HardTile_context x{p};
    return detail::parse_T3HardTile(c, o, x);
}

}  // namespace sc2::format
