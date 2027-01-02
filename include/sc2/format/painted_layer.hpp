// SPDX-License-Identifier: MIT
// PaintedLayer: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// PaintedPathingLayer and PaintedCreepLayer have this same layout.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_PAINTED_LAYER_HEADER
#define SC2_FORMAT_RECORD_PAINTED_LAYER_HEADER
struct PaintedLayerHeader {  // 16 bytes in the file
    le<std::int32_t> bounds_min_x;
    le<std::int32_t> bounds_min_y;
    le<std::int32_t> bounds_max_x;
    le<std::int32_t> bounds_max_y;
};
static_assert(sizeof(PaintedLayerHeader) == 16 && alignof(PaintedLayerHeader) == 1);
static_assert(offsetof(PaintedLayerHeader, bounds_min_x) == 0);
static_assert(offsetof(PaintedLayerHeader, bounds_min_y) == 4);
static_assert(offsetof(PaintedLayerHeader, bounds_max_x) == 8);
static_assert(offsetof(PaintedLayerHeader, bounds_max_y) == 12);
template <> inline constexpr std::array<field_info, 4> fields<PaintedLayerHeader>{{
    {"bounds_min_x", 0, 4, "i32", 0, last_version, ""},
    {"bounds_min_y", 4, 4, "i32", 0, last_version, ""},
    {"bounds_max_x", 8, 4, "i32", 0, last_version, ""},
    {"bounds_max_y", 12, 4, "i32", 0, last_version, ""},
}};
#endif

struct PaintedLayer {
    struct params {};
    PaintedLayerHeader header{};
    std::vector<std::byte> paint_values;
};
template <> inline constexpr std::array<field_info, 2> fields<PaintedLayer>{{
    {"header", 0, 16, "PaintedLayerHeader", 0, last_version, ""},
    {"paint_values", 16, 524288, "bytes[524288]", 0, last_version, ""},
}};

namespace detail {

struct PaintedLayer_context {
    PaintedLayer::params p;
    std::uint32_t version = 0;
};

inline bool parse_PaintedLayer(cursor& c, PaintedLayer& o, [[maybe_unused]] PaintedLayer_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (!c.array(o.paint_values, 524288, "paint_values")) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, PaintedLayer& o, const PaintedLayer::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::PaintedLayer_context x{p};
    return detail::parse_PaintedLayer(c, o, x);
}

}  // namespace sc2::format
