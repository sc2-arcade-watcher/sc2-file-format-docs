// SPDX-License-Identifier: MIT
// DocumentHeader: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 0 to 8.
// fourcc is the product: this value for StarCraft II. The two groups of unused values at the end of versions 4 and 5 belong to older programs.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct DocumentText {
    std::string key;
    std::uint32_t locale_id{};
    std::string value;
};
template <> inline constexpr std::array<field_info, 3> fields<DocumentText>{{
    {"key", 0, 0, "str16", 0, last_version, "for example DocInfo/Name"},
    {"locale_id", no_offset, 4, "u32", 0, last_version, "locale FourCC; the bytes SUne are enUS"},
    {"value", no_offset, 0, "str16", 0, last_version, ""},
}};

struct DocumentHeader {
    struct params {};
    std::uint32_t fourcc{};
    std::uint32_t format_version{};
    std::uint32_t flags{};
    std::uint8_t build_major{0};
    std::uint8_t build_minor{0};
    std::uint8_t build_revision{0};
    std::uint8_t build_flag{0};
    std::uint32_t build_lo{0u};
    std::uint32_t build_hi{0u};
    std::int32_t field_18{};
    std::uint32_t field_1c{0u};
    std::uint32_t field_20{0u};
    std::uint32_t field_24{};
    std::uint32_t field_28{};
    std::uint32_t dep_count{0u};
    std::vector<std::string> dependencies;
    std::uint32_t locale_count{0u};
    std::vector<DocumentText> texts;
};
template <> inline constexpr std::array<field_info, 23> fields<DocumentHeader>{{
    {"fourcc", 0, 4, "u32", 0, last_version, ""},
    {"format_version", 4, 4, "u32", 0, last_version, ""},
    {"flags", 8, 4, "u32", 0, last_version, ""},
    {"", 12, 8, "bytes[8]", 0, 0, ""},
    {"build_major", no_offset, 1, "u8", 1, last_version, ""},
    {"build_minor", no_offset, 1, "u8", 1, last_version, ""},
    {"build_revision", no_offset, 1, "u8", 1, last_version, ""},
    {"build_flag", no_offset, 1, "u8", 1, last_version, ""},
    {"build_lo", no_offset, 4, "u32", 1, 4, "also sets build_hi"},
    {"build_lo", no_offset, 4, "u32", 5, last_version, ""},
    {"build_hi", no_offset, 4, "u32", 5, last_version, ""},
    {"field_18", no_offset, 4, "i32", 0, last_version, "meaning unknown"},
    {"field_1c", no_offset, 4, "u32", 2, last_version, "meaning unknown"},
    {"field_20", no_offset, 4, "u32", 3, last_version, "meaning unknown"},
    {"", no_offset, 0, "strz", 0, 7, ""},
    {"field_24", no_offset, 4, "u32", 0, last_version, "meaning unknown"},
    {"field_28", no_offset, 4, "u32", 0, last_version, "meaning unknown"},
    {"dep_count", no_offset, 4, "u32", 7, last_version, ""},
    {"dependencies", no_offset, 0, "strz[]", 7, last_version, "bnet:<name>/<major>.<minor>/<id> or file:<path>, or both with a comma between them; the client leaves out entries that it cannot parse"},
    {"locale_count", no_offset, 4, "u32", 4, last_version, ""},
    {"texts", no_offset, 0, "DocumentText[]", 4, last_version, ""},
    {"", no_offset, 4, "u32", 4, 5, ""},
    {"", no_offset, 14, "bytes[14]", 4, 5, ""},
}};

namespace detail {

struct DocumentHeader_context {
    DocumentHeader::params p;
    std::uint32_t version = 0;
};

inline bool parse_DocumentText(cursor& c, DocumentText& o, [[maybe_unused]] const DocumentHeader_context& x) {
    if (!c.pstring(o.key, "key")) return false;
    if (!c.scalar(o.locale_id, "locale_id")) return false;
    if (!c.pstring(o.value, "value")) return false;
    return true;
}

inline bool parse_DocumentHeader(cursor& c, DocumentHeader& o, [[maybe_unused]] DocumentHeader_context& x) {
    if (!c.scalar(o.fourcc, "fourcc")) return false;
    if (o.fourcc != 0x53433248u) return c.fail(errc::bad_magic, "magic", 4);
    if (!c.scalar(o.format_version, "format_version")) return false;
    x.version = o.format_version;
    if (x.version > 8u) return c.fail(errc::bad_version, "version", 4);
    if (!c.scalar(o.flags, "flags")) return false;
    if (x.version <= 0u) {
        if (!c.skip(8, "(skipped)")) return false;
    }
    if (x.version >= 1u) {
        if (!c.scalar(o.build_major, "build_major")) return false;
    }
    if (x.version >= 1u) {
        if (!c.scalar(o.build_minor, "build_minor")) return false;
    }
    if (x.version >= 1u) {
        if (!c.scalar(o.build_revision, "build_revision")) return false;
    }
    if (x.version >= 1u) {
        if (!c.scalar(o.build_flag, "build_flag")) return false;
    }
    if (x.version >= 1u && x.version <= 4u) {
        if (!c.scalar(o.build_lo, "build_lo")) return false;
        o.build_hi = o.build_lo;
    }
    if (x.version >= 5u) {
        if (!c.scalar(o.build_lo, "build_lo")) return false;
    }
    if (x.version >= 5u) {
        if (!c.scalar(o.build_hi, "build_hi")) return false;
    }
    if (!c.scalar(o.field_18, "field_18")) return false;
    if (x.version >= 2u) {
        if (!c.scalar(o.field_1c, "field_1c")) return false;
    }
    if (x.version >= 3u) {
        if (!c.scalar(o.field_20, "field_20")) return false;
    }
    if (x.version <= 7u) {
        std::string skipped;
        if (!c.cstring(skipped, "(skipped)", 256)) return false;
    }
    if (!c.scalar(o.field_24, "field_24")) return false;
    if (!c.scalar(o.field_28, "field_28")) return false;
    if (x.version >= 7u) {
        if (!c.scalar(o.dep_count, "dep_count")) return false;
    }
    if (x.version >= 7u) {
        if (!c.repeat(o.dep_count, 1, "dependencies", [&] {
                return c.cstring(o.dependencies.emplace_back(), "dependencies", 1024);
            })) return false;
    }
    if (x.version >= 4u) {
        if (!c.scalar(o.locale_count, "locale_count")) return false;
    }
    if (x.version >= 4u) {
        if (!c.repeat(o.locale_count, 8, "texts", [&] {
                return parse_DocumentText(c, o.texts.emplace_back(), x);
            })) return false;
    }
    if (x.version >= 4u && x.version <= 5u) {
        if (!c.skip(4, "(skipped)")) return false;
    }
    if (x.version >= 4u && x.version <= 5u) {
        if (!c.skip(14, "(skipped)")) return false;
    }
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, DocumentHeader& o, const DocumentHeader::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::DocumentHeader_context x{p};
    return detail::parse_DocumentHeader(c, o, x);
}

}  // namespace sc2::format
