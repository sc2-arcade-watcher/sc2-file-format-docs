// SPDX-License-Identifier: MIT
// Helpers for two values that the generated readers return as they are: the integrity value of MapInfo and the dependency texts of DocumentHeader.
// Written by hand, from client build 96921.
#pragma once
#include <sc2/format/document_header.hpp>
#include <sc2/format/map_info.hpp>
#include <bit>
#include <charconv>
#include <optional>

namespace sc2::format {

// The value that MapInfoCore::integrity must have from version 24 on. Computed as in the client, modulo 2^32.
inline std::uint32_t integrity_of(const MapInfoCore& c) noexcept {
    const std::uint32_t dx = static_cast<std::uint32_t>(c.bounds_right) - static_cast<std::uint32_t>(c.bounds_left);
    const std::uint32_t dy = static_cast<std::uint32_t>(c.bounds_top) - static_cast<std::uint32_t>(c.bounds_bottom);
    return static_cast<std::uint32_t>(c.tile_set.size()) + 7u * c.map_height + 2u * (dx * dx + dy * dy) + 3u * c.map_width -
           static_cast<std::uint32_t>(std::popcount(c.game_options_flags)) - 17u;
}

struct Dependency {
    std::string_view name, path;  // point into the parsed text; either may be empty
    std::uint16_t major = 0, minor = 0;
    std::uint32_t id = 0;
};

// One or two parts separated by a comma, each "bnet:<name>/<major>.<minor>/<id>" or "file:<path>". Empty when the text has another form:
// the client drops such entries. A reference needs exactly two slashes here; the client also checks the path.
inline std::optional<Dependency> parse_dependency(std::string_view s) {
    Dependency d;
    const auto number = [](std::string_view t, auto& out) {
        const auto r = std::from_chars(t.data(), t.data() + t.size(), out);
        return r.ec == std::errc{} && r.ptr == t.data() + t.size();
    };
    const auto part = [&](std::string_view t) {
        if (t.starts_with("file:")) {
            d.path = t.substr(5);
            return true;
        }
        if (!t.starts_with("bnet:")) return false;
        t.remove_prefix(5);
        const auto a = t.find('/'), b = a == t.npos ? a : t.find('/', a + 1);
        if (b == t.npos || t.find('/', b + 1) != t.npos) return false;
        d.name = t.substr(0, a);
        const std::string_view version = t.substr(a + 1, b - a - 1);
        const auto dot = version.find('.');
        return dot != version.npos && number(version.substr(0, dot), d.major) && number(version.substr(dot + 1), d.minor) && number(t.substr(b + 1), d.id);
    };
    const auto comma = s.find(',');
    if (!part(s.substr(0, comma)) || (comma != s.npos && !part(s.substr(comma + 1)))) return std::nullopt;
    return d;
}

}  // namespace sc2::format
