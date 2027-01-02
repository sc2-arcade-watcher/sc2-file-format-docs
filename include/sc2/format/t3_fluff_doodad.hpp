// SPDX-License-Identifier: MIT
// T3FluffDoodad: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 101 to 103.
// The client reads nothing from a file of another version.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_FLUFF_DOODAD_HEADER
#define SC2_FORMAT_RECORD_T3_FLUFF_DOODAD_HEADER
struct T3FluffDoodadHeader {  // 24 bytes in the file
    le<std::uint32_t> magic;  // 'DLFT' (0x54464C44)
    le<std::uint32_t> version;  // 101, 102 or 103; each has its own entry layout
    std::array<std::uint8_t, 16> padding;  // read with the header, not used; written as zeros
};
static_assert(sizeof(T3FluffDoodadHeader) == 24 && alignof(T3FluffDoodadHeader) == 1);
static_assert(offsetof(T3FluffDoodadHeader, magic) == 0);
static_assert(offsetof(T3FluffDoodadHeader, version) == 4);
static_assert(offsetof(T3FluffDoodadHeader, padding) == 8);
template <> inline constexpr std::array<field_info, 3> fields<T3FluffDoodadHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'DLFT' (0x54464C44)"},
    {"version", 4, 4, "u32", 0, last_version, "101, 102 or 103; each has its own entry layout"},
    {"padding", 8, 16, "u8[16]", 0, last_version, "read with the header, not used; written as zeros"},
}};
#endif

struct T3FluffDoodadFileEntry {
    std::int32_t pos_x{};
    std::int32_t pos_y{};
    std::uint8_t flag{0};
};
template <> inline constexpr std::array<field_info, 6> fields<T3FluffDoodadFileEntry>{{
    {"pos_x", 0, 4, "i32", 0, last_version, ""},
    {"pos_y", 4, 4, "i32", 0, last_version, ""},
    {"", 8, 4, "u32", 0, 101, ""},
    {"", no_offset, 0, "strz[4]", 0, 101, ""},
    {"", no_offset, 16, "u32[4]", 0, 101, ""},
    {"flag", no_offset, 1, "u8", 103, last_version, ""},
}};

struct T3FluffDoodad {
    struct params {};
    T3FluffDoodadHeader header{};
    std::uint32_t entry_count{};
    std::vector<T3FluffDoodadFileEntry> entries;
};
template <> inline constexpr std::array<field_info, 3> fields<T3FluffDoodad>{{
    {"header", 0, 24, "T3FluffDoodadHeader", 0, last_version, ""},
    {"entry_count", 24, 4, "u32", 0, last_version, ""},
    {"entries", 28, 0, "T3FluffDoodadFileEntry[]", 0, last_version, ""},
}};

namespace detail {

struct T3FluffDoodad_context {
    T3FluffDoodad::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3FluffDoodadFileEntry(cursor& c, T3FluffDoodadFileEntry& o, [[maybe_unused]] const T3FluffDoodad_context& x) {
    if (!c.scalar(o.pos_x, "pos_x")) return false;
    if (!c.scalar(o.pos_y, "pos_y")) return false;
    if (x.version <= 101u) {
        if (!c.skip(4, "(skipped)")) return false;
    }
    if (x.version <= 101u) {
        if (!c.repeat(4, 1, "(skipped)", [&] {
                std::string skipped;
                return c.cstring(skipped, "(skipped)", 80);
            })) return false;
    }
    if (x.version <= 101u) {
        if (!c.skip_array(4, 4, "(skipped)")) return false;
    }
    if (x.version >= 103u) {
        if (!c.scalar(o.flag, "flag")) return false;
    }
    return true;
}

inline bool parse_T3FluffDoodad(cursor& c, T3FluffDoodad& o, [[maybe_unused]] T3FluffDoodad_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x54464C44u) return c.fail(errc::bad_magic, "magic", 24);
    x.version = o.header.version;
    if (x.version < 101u || x.version > 103u) return c.fail(errc::bad_version, "version", 20);
    if (!c.scalar(o.entry_count, "entry_count")) return false;
    if (!c.repeat(o.entry_count, 8, "entries", [&] {
            return parse_T3FluffDoodadFileEntry(c, o.entries.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3FluffDoodad& o, const T3FluffDoodad::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3FluffDoodad_context x{p};
    return detail::parse_T3FluffDoodad(c, o, x);
}

}  // namespace sc2::format
