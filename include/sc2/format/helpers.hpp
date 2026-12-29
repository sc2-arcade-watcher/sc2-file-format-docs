// SPDX-License-Identifier: MIT
// Helpers for two values that the generated readers return as they are: the integrity value of MapInfo and the dependency texts of DocumentHeader.
// Written by hand, from client build 96921.
#pragma once
#include <sc2/format/document_header.hpp>
#include <sc2/format/map_info.hpp>
#include <algorithm>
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
// the client drops such entries. As in the client, a reference without exactly two slashes loses its first piece, a missing version is 0.0
// and a missing ID 999. The client also checks the path; this function does not.
inline std::optional<Dependency> parse_dependency(std::string_view s) {
    Dependency d;
    const auto number = [](std::string_view t, auto& out) {
        const auto r = std::from_chars(t.data(), t.data() + t.size(), out);
        return r.ec == std::errc{} && r.ptr == t.data() + t.size();
    };
    // The piece before the next separator, which is removed from rest with it. Empty optional at the end of the text.
    const auto next = [](std::string_view& rest, char separator) -> std::optional<std::string_view> {
        if (rest.empty()) return std::nullopt;
        const auto end = rest.find(separator);
        const std::string_view piece = rest.substr(0, end);
        rest = end == rest.npos ? std::string_view{} : rest.substr(end + 1);
        return piece;
    };
    const auto part = [&](std::string_view t) {
        if (t.starts_with("file:")) {
            d.path = t.substr(5);
            return true;
        }
        if (!t.starts_with("bnet:")) return false;
        t.remove_prefix(5);
        if (std::count(t.begin(), t.end(), '/') != 2) next(t, '/');
        const auto name = next(t, '/');
        if (!name) return false;
        d.name = *name;
        d.id = 999;
        auto version = next(t, '/');
        if (!version) return true;
        const auto major = next(*version, '.'), minor = next(*version, '.');
        if (!major || !minor || !number(*major, d.major) || !number(*minor, d.minor)) return false;
        const auto id = next(t, '/');
        return !id || number(*id, d.id);
    };
    const auto first = next(s, ',');
    if (!first || !part(*first)) return std::nullopt;
    const auto second = next(s, ',');
    if (second && (!part(*second) || !s.empty())) return std::nullopt;
    return d;
}

}  // namespace sc2::format
