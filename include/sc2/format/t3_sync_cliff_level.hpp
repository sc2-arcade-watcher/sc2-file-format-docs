// SPDX-License-Identifier: MIT
// T3SyncCliffLevel: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// The file has no magic and no version. The caller supplies the terrain grid size in cells.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct T3SyncCliffLevel {
    struct params { std::uint32_t width = 0; std::uint32_t height = 0; };
    std::vector<std::uint16_t> cells;
};
template <> inline constexpr std::array<field_info, 2> fields<T3SyncCliffLevel>{{
    {"", 0, 32, "bytes[32]", 0, last_version, "header, not used"},
    {"cells", 32, 0, "u16[]", 0, last_version, "row by row; the client raises each value to at least (base level * 64), then keeps (value + 8) >> 4 as a byte in quarter cliff levels"},
}};

namespace detail {

struct T3SyncCliffLevel_context {
    T3SyncCliffLevel::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3SyncCliffLevel(cursor& c, T3SyncCliffLevel& o, [[maybe_unused]] T3SyncCliffLevel_context& x) {
    if (!c.skip(32, "(skipped)")) return false;
    if (!c.scalars(o.cells, safe_count(x.p.height) * safe_count(x.p.width), "cells")) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3SyncCliffLevel& o, const T3SyncCliffLevel::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3SyncCliffLevel_context x{p};
    return detail::parse_T3SyncCliffLevel(c, o, x);
}

}  // namespace sc2::format
