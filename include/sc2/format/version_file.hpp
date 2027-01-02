// SPDX-License-Identifier: MIT
// VersionFile: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 4294967295.
// Taken from the reader of the map editor; the reader of the game client was not found.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct VersionFile {
    struct params {};
    std::uint32_t magic{};
    std::uint32_t type_tag{};
    std::uint32_t format_version{};
    std::uint32_t build_number{};
    std::uint32_t major_version{};
    std::uint32_t minor_version{};
    std::uint32_t patch_version{0u};
    std::uint32_t build_number_2{0u};
    std::uint32_t entry_count{};
    std::uint32_t timestamp{};
    std::uint32_t terminal{};
};
template <> inline constexpr std::array<field_info, 11> fields<VersionFile>{{
    {"magic", 0, 4, "u32", 0, last_version, ""},
    {"type_tag", 4, 4, "u32", 0, last_version, "FourCC of the component type"},
    {"format_version", 8, 4, "u32", 0, last_version, ""},
    {"build_number", 12, 4, "u32", 0, last_version, ""},
    {"major_version", 16, 4, "u32", 0, last_version, ""},
    {"minor_version", 20, 4, "u32", 0, last_version, ""},
    {"patch_version", 24, 4, "u32", 1, last_version, ""},
    {"build_number_2", no_offset, 4, "u32", 2, last_version, ""},
    {"entry_count", no_offset, 4, "u32", 0, last_version, ""},
    {"timestamp", no_offset, 4, "u32", 0, last_version, "Unix time"},
    {"terminal", no_offset, 4, "u32", 0, last_version, ""},
}};

namespace detail {

struct VersionFile_context {
    VersionFile::params p;
    std::uint32_t version = 0;
};

inline bool parse_VersionFile(cursor& c, VersionFile& o, [[maybe_unused]] VersionFile_context& x) {
    if (!c.scalar(o.magic, "magic")) return false;
    if (o.magic != 0x73656463u) return c.fail(errc::bad_magic, "magic", 4);
    if (!c.scalar(o.type_tag, "type_tag")) return false;
    if (!c.scalar(o.format_version, "format_version")) return false;
    x.version = o.format_version;
    if (!c.scalar(o.build_number, "build_number")) return false;
    if (!c.scalar(o.major_version, "major_version")) return false;
    if (!c.scalar(o.minor_version, "minor_version")) return false;
    if (x.version >= 1u) {
        if (!c.scalar(o.patch_version, "patch_version")) return false;
    }
    if (x.version >= 2u) {
        if (!c.scalar(o.build_number_2, "build_number_2")) return false;
    }
    if (!c.scalar(o.entry_count, "entry_count")) return false;
    if (!c.scalar(o.timestamp, "timestamp")) return false;
    if (!c.scalar(o.terminal, "terminal")) return false;
    if (o.terminal > 1000000u) return c.fail(errc::bad_value, "terminal", 4);
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, VersionFile& o, const VersionFile::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::VersionFile_context x{p};
    return detail::parse_VersionFile(c, o, x);
}

}  // namespace sc2::format
