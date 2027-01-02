// SPDX-License-Identifier: MIT
// T3SyncHeightMap: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 4294967295.
// The file has no magic. The caller supplies the number of samples: the terrain grid size in cells plus 1, at most 257 each.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct T3SyncHeightMapSample {
    std::uint16_t height{};
    std::int16_t second{};
};
template <> inline constexpr std::array<field_info, 2> fields<T3SyncHeightMapSample>{{
    {"height", 0, 2, "u16", 0, last_version, "up to version 101 the client keeps (height * scale - offset) >> 4; later versions are kept as read"},
    {"second", 2, 2, "i16", 101, last_version, "only the low byte is kept"},
}};

struct T3SyncHeightMap {
    struct params { std::uint32_t columns = 0; std::uint32_t rows = 0; };
    std::uint32_t unknown_00{};
    std::uint32_t version{};
    std::uint32_t unknown_08{};
    std::uint32_t unknown_0c{};
    std::vector<std::int32_t> metadata_1;
    std::vector<std::int32_t> metadata_2;
    std::int32_t height_offset{};
    std::int32_t height_scale{};
    std::vector<std::int32_t> metadata_3;
    std::vector<T3SyncHeightMapSample> samples;
};
template <> inline constexpr std::array<field_info, 10> fields<T3SyncHeightMap>{{
    {"unknown_00", 0, 4, "u32", 0, last_version, "not used (unverified meaning)"},
    {"version", 4, 4, "u32", 0, last_version, ""},
    {"unknown_08", 8, 4, "u32", 0, last_version, "not used (unverified meaning)"},
    {"unknown_0c", 12, 4, "u32", 0, last_version, "not used (unverified meaning)"},
    {"metadata_1", 16, 12, "i32[3]", 0, last_version, "not used (unverified meaning)"},
    {"metadata_2", 28, 12, "i32[3]", 0, last_version, "not used (unverified meaning)"},
    {"height_offset", 40, 4, "i32", 0, last_version, "used up to version 101"},
    {"height_scale", 44, 4, "i32", 0, last_version, "used up to version 101"},
    {"metadata_3", 48, 16, "i32[4]", 0, last_version, "not used (unverified meaning)"},
    {"samples", 64, 0, "T3SyncHeightMapSample[]", 0, last_version, "row by row: index = row * columns + column"},
}};

namespace detail {

struct T3SyncHeightMap_context {
    T3SyncHeightMap::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3SyncHeightMapSample(cursor& c, T3SyncHeightMapSample& o, [[maybe_unused]] const T3SyncHeightMap_context& x) {
    if (!c.scalar(o.height, "height")) return false;
    if (x.version >= 101u) {
        if (!c.scalar(o.second, "second")) return false;
    }
    return true;
}

inline bool parse_T3SyncHeightMap(cursor& c, T3SyncHeightMap& o, [[maybe_unused]] T3SyncHeightMap_context& x) {
    if (!c.scalar(o.unknown_00, "unknown_00")) return false;
    if (!c.scalar(o.version, "version")) return false;
    x.version = o.version;
    if (!c.scalar(o.unknown_08, "unknown_08")) return false;
    if (!c.scalar(o.unknown_0c, "unknown_0c")) return false;
    if (!c.scalars(o.metadata_1, 3, "metadata_1")) return false;
    if (!c.scalars(o.metadata_2, 3, "metadata_2")) return false;
    if (!c.scalar(o.height_offset, "height_offset")) return false;
    if (!c.scalar(o.height_scale, "height_scale")) return false;
    if (!c.scalars(o.metadata_3, 4, "metadata_3")) return false;
    if (!c.repeat(safe_count(x.p.rows) * safe_count(x.p.columns), 2, "samples", [&] {
            return parse_T3SyncHeightMapSample(c, o.samples.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3SyncHeightMap& o, const T3SyncHeightMap::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3SyncHeightMap_context x{p};
    return detail::parse_T3SyncHeightMap(c, o, x);
}

}  // namespace sc2::format
