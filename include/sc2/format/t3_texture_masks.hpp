// SPDX-License-Identifier: MIT
// T3TextureMasks: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 102.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct T3TextureMasks {
    struct params {};
    std::uint32_t magic{};
    std::uint32_t version{};
    std::uint32_t reserved{};
    std::uint32_t width{};
    std::uint32_t height{};
    std::vector<std::byte> planes;
    std::vector<std::array<std::byte, 2048>> tiles;
};
template <> inline constexpr std::array<field_info, 8> fields<T3TextureMasks>{{
    {"magic", 0, 4, "u32", 0, last_version, ""},
    {"version", 4, 4, "u32", 0, last_version, ""},
    {"reserved", 8, 4, "u32", 0, last_version, ""},
    {"width", 12, 4, "u32", 0, last_version, ""},
    {"height", 16, 4, "u32", 0, last_version, ""},
    {"", 20, 44, "bytes[44]", 0, last_version, ""},
    {"planes", 64, 0, "bytes[]", 0, 101, ""},
    {"tiles", no_offset, 0, "bytes[2048][]", 102, last_version, ""},
}};

namespace detail {

struct T3TextureMasks_context {
    T3TextureMasks::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3TextureMasks(cursor& c, T3TextureMasks& o, [[maybe_unused]] T3TextureMasks_context& x) {
    if (!c.scalar(o.magic, "magic")) return false;
    if (o.magic != 0x4B53414Du) return c.fail(errc::bad_magic, "magic", 4);
    if (!c.scalar(o.version, "version")) return false;
    x.version = o.version;
    if (x.version > 102u) return c.fail(errc::bad_version, "version", 4);
    if (!c.scalar(o.reserved, "reserved")) return false;
    if (o.reserved != 0u) return c.fail(errc::bad_value, "reserved", 4);
    if (!c.scalar(o.width, "width")) return false;
    if (o.width != 0u && o.width != 64u && o.width != 128u && o.width != 192u && o.width != 256u && o.width != 320u && o.width != 384u && o.width != 448u && o.width != 512u && o.width != 576u && o.width != 640u && o.width != 704u && o.width != 768u && o.width != 832u && o.width != 896u && o.width != 960u && o.width != 1024u && o.width != 1088u && o.width != 1152u && o.width != 1216u && o.width != 1280u && o.width != 1344u && o.width != 1408u && o.width != 1472u && o.width != 1536u && o.width != 1600u && o.width != 1664u && o.width != 1728u && o.width != 1792u && o.width != 1856u && o.width != 1920u && o.width != 1984u && o.width != 2048u) return c.fail(errc::bad_value, "width", 4);
    if (!c.scalar(o.height, "height")) return false;
    if (o.height != 0u && o.height != 64u && o.height != 128u && o.height != 192u && o.height != 256u && o.height != 320u && o.height != 384u && o.height != 448u && o.height != 512u && o.height != 576u && o.height != 640u && o.height != 704u && o.height != 768u && o.height != 832u && o.height != 896u && o.height != 960u && o.height != 1024u && o.height != 1088u && o.height != 1152u && o.height != 1216u && o.height != 1280u && o.height != 1344u && o.height != 1408u && o.height != 1472u && o.height != 1536u && o.height != 1600u && o.height != 1664u && o.height != 1728u && o.height != 1792u && o.height != 1856u && o.height != 1920u && o.height != 1984u && o.height != 2048u) return c.fail(errc::bad_value, "height", 4);
    if (!c.skip(44, "(skipped)")) return false;
    if (x.version <= 101u) {
        if (!c.array(o.planes, 4 * safe_count(o.width) * safe_count(o.height), "planes")) return false;
    }
    if (x.version >= 102u) {
        if (!c.array(o.tiles, 8 * ceil_div(safe_count(o.width), 64) * ceil_div(safe_count(o.height), 64), "tiles")) return false;
    }
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3TextureMasks& o, const T3TextureMasks::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3TextureMasks_context x{p};
    return detail::parse_T3TextureMasks(c, o, x);
}

}  // namespace sc2::format
