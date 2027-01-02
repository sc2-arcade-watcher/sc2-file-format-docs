// SPDX-License-Identifier: MIT
// T3SyncTextureInfo: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 4294967295.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct T3SyncTextureInfoFileCell {
    std::uint32_t texture_index{};
    std::uint32_t texture_set{0u};
};
template <> inline constexpr std::array<field_info, 2> fields<T3SyncTextureInfoFileCell>{{
    {"texture_index", 0, 4, "u32", 0, last_version, "only the low byte is kept"},
    {"texture_set", 4, 4, "u32", 101, last_version, ""},
}};

struct T3SyncTextureInfo {
    struct params {};
    std::uint32_t magic{};
    std::uint32_t version{};
    std::uint32_t width{};
    std::uint32_t height{};
    std::uint32_t set_count{1u};
    std::vector<std::string> texture_names;
    std::vector<T3SyncTextureInfoFileCell> cells;
};
template <> inline constexpr std::array<field_info, 7> fields<T3SyncTextureInfo>{{
    {"magic", 0, 4, "u32", 0, last_version, ""},
    {"version", 4, 4, "u32", 0, last_version, ""},
    {"width", 8, 4, "u32", 0, last_version, ""},
    {"height", 12, 4, "u32", 0, last_version, ""},
    {"set_count", 16, 4, "u32", 101, last_version, "number of texture sets"},
    {"texture_names", no_offset, 0, "strz[]", 0, last_version, "8 names per set: index = set * 8 + slot"},
    {"cells", no_offset, 0, "T3SyncTextureInfoFileCell[]", 0, last_version, "row by row: index = y * width + x"},
}};

namespace detail {

struct T3SyncTextureInfo_context {
    T3SyncTextureInfo::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3SyncTextureInfoFileCell(cursor& c, T3SyncTextureInfoFileCell& o, [[maybe_unused]] const T3SyncTextureInfo_context& x) {
    if (!c.scalar(o.texture_index, "texture_index")) return false;
    if (x.version >= 101u) {
        if (!c.scalar(o.texture_set, "texture_set")) return false;
    }
    return true;
}

inline bool parse_T3SyncTextureInfo(cursor& c, T3SyncTextureInfo& o, [[maybe_unused]] T3SyncTextureInfo_context& x) {
    if (!c.scalar(o.magic, "magic")) return false;
    if (o.magic != 0x54585452u) return c.fail(errc::bad_magic, "magic", 4);
    if (!c.scalar(o.version, "version")) return false;
    x.version = o.version;
    if (!c.scalar(o.width, "width")) return false;
    if (!c.scalar(o.height, "height")) return false;
    if (x.version >= 101u) {
        if (!c.scalar(o.set_count, "set_count")) return false;
    }
    if (!c.repeat(safe_count(o.set_count) * 8, 1, "texture_names", [&] {
            return c.cstring(o.texture_names.emplace_back(), "texture_names", 40);
        })) return false;
    if (!c.repeat(safe_count(o.width) * safe_count(o.height), 4, "cells", [&] {
            return parse_T3SyncTextureInfoFileCell(c, o.cells.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3SyncTextureInfo& o, const T3SyncTextureInfo::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3SyncTextureInfo_context x{p};
    return detail::parse_T3SyncTextureInfo(c, o, x);
}

}  // namespace sc2::format
