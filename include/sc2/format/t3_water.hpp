// SPDX-License-Identifier: MIT
// T3Water: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 104 to 110.
#pragma once
#include "core.hpp"

namespace sc2::format {

#ifndef SC2_FORMAT_RECORD_T3_WATER_HEADER
#define SC2_FORMAT_RECORD_T3_WATER_HEADER
struct T3WaterHeader {  // 32 bytes in the file
    le<std::uint32_t> magic;  // 'WATR' (0x52544157)
    le<std::uint32_t> version;  // 104 to 110
    le<std::uint32_t> wave_entry_count;  // number of 56-byte entries stored after the water bodies
    le<std::uint32_t> body_count;  // number of water bodies
    std::array<char, 16> _pad_10;  // read with the header, not used
};
static_assert(sizeof(T3WaterHeader) == 32 && alignof(T3WaterHeader) == 1);
static_assert(offsetof(T3WaterHeader, magic) == 0);
static_assert(offsetof(T3WaterHeader, version) == 4);
static_assert(offsetof(T3WaterHeader, wave_entry_count) == 8);
static_assert(offsetof(T3WaterHeader, body_count) == 12);
static_assert(offsetof(T3WaterHeader, _pad_10) == 16);
template <> inline constexpr std::array<field_info, 5> fields<T3WaterHeader>{{
    {"magic", 0, 4, "u32", 0, last_version, "'WATR' (0x52544157)"},
    {"version", 4, 4, "u32", 0, last_version, "104 to 110"},
    {"wave_entry_count", 8, 4, "u32", 0, last_version, "number of 56-byte entries stored after the water bodies"},
    {"body_count", 12, 4, "u32", 0, last_version, "number of water bodies"},
    {"_pad_10", 16, 16, "char[16]", 0, last_version, "read with the header, not used"},
}};
#endif

struct T3WaterFileState {
    std::string name;
    float height{};
    std::vector<float> color;
    float color_falloff{};
    float specularity{};
    float specular_scaler{};
    std::vector<float> uv_rate;
    float uv_rotate{};
    float reflection_distortion{};
    float refraction_distortion{};
    float shadow_distortion{};
    float min_reflection{};
    float reflectivity_power{};
    float mesh_roughness{1.0f};
    float texture_roughness{1.0f};
    float caustics_falloff{0.0f};
};
template <> inline constexpr std::array<field_info, 17> fields<T3WaterFileState>{{
    {"name", 0, 32, "char[32]", 0, last_version, ""},
    {"height", 32, 4, "f32", 0, last_version, ""},
    {"color", 36, 16, "f32[4]", 0, last_version, ""},
    {"color_falloff", 52, 4, "f32", 0, last_version, ""},
    {"specularity", 56, 4, "f32", 0, last_version, ""},
    {"specular_scaler", 60, 4, "f32", 0, last_version, ""},
    {"uv_rate", 64, 16, "f32[4]", 0, last_version, ""},
    {"uv_rotate", 80, 4, "f32", 0, last_version, ""},
    {"reflection_distortion", 84, 4, "f32", 0, last_version, ""},
    {"refraction_distortion", 88, 4, "f32", 0, last_version, ""},
    {"shadow_distortion", 92, 4, "f32", 0, last_version, ""},
    {"min_reflection", 96, 4, "f32", 0, last_version, ""},
    {"reflectivity_power", 100, 4, "f32", 0, last_version, ""},
    {"mesh_roughness", 104, 4, "f32", 106, 109, "also sets texture_roughness"},
    {"mesh_roughness", no_offset, 4, "f32", 110, last_version, ""},
    {"texture_roughness", no_offset, 4, "f32", 110, last_version, ""},
    {"caustics_falloff", no_offset, 4, "f32", 108, last_version, ""},
}};

struct T3WaterFileBody {
    std::string name;
    std::string lookup_name;
    std::uint8_t receive_shadows{};
    std::uint8_t is_lava{0};
    std::uint32_t extra_name_count{0u};
    std::uint32_t wave_count{};
    std::vector<T3WaterFileState> waves;
    T3WaterFileState state{};
    std::vector<std::int32_t> footer;
};
template <> inline constexpr std::array<field_info, 11> fields<T3WaterFileBody>{{
    {"name", 0, 40, "char[40]", 0, last_version, ""},
    {"lookup_name", 40, 40, "char[40]", 0, last_version, ""},
    {"", 80, 80, "bytes[40][2]", 107, 109, ""},
    {"receive_shadows", no_offset, 1, "u8", 0, last_version, ""},
    {"is_lava", no_offset, 1, "u8", 105, last_version, ""},
    {"extra_name_count", no_offset, 4, "u32", 109, 109, ""},
    {"", no_offset, 0, "bytes[40][]", 109, 109, ""},
    {"wave_count", no_offset, 4, "u32", 0, last_version, ""},
    {"waves", no_offset, 0, "T3WaterFileState[]", 0, last_version, ""},
    {"state", no_offset, 0, "T3WaterFileState", 0, last_version, ""},
    {"footer", no_offset, 12, "i32[3]", 0, last_version, ""},
}};

struct T3WaterFileEntry {
    std::string name;
    std::array<std::byte, 16> data{};
};
template <> inline constexpr std::array<field_info, 2> fields<T3WaterFileEntry>{{
    {"name", 0, 40, "char[40]", 0, last_version, ""},
    {"data", 40, 16, "bytes[16]", 0, last_version, ""},
}};

struct T3Water {
    struct params {};
    T3WaterHeader header{};
    std::vector<T3WaterFileBody> bodies;
    std::vector<T3WaterFileEntry> entries;
};
template <> inline constexpr std::array<field_info, 3> fields<T3Water>{{
    {"header", 0, 32, "T3WaterHeader", 0, last_version, ""},
    {"bodies", 32, 0, "T3WaterFileBody[]", 0, last_version, ""},
    {"entries", no_offset, 0, "T3WaterFileEntry[]", 0, last_version, ""},
}};

namespace detail {

struct T3Water_context {
    T3Water::params p;
    std::uint32_t version = 0;
};

inline bool parse_T3WaterFileState(cursor& c, T3WaterFileState& o, [[maybe_unused]] const T3Water_context& x) {
    if (!c.fixed(o.name, 32, "name")) return false;
    if (!c.scalar(o.height, "height")) return false;
    if (!c.scalars(o.color, 4, "color")) return false;
    if (!c.scalar(o.color_falloff, "color_falloff")) return false;
    if (!c.scalar(o.specularity, "specularity")) return false;
    if (!c.scalar(o.specular_scaler, "specular_scaler")) return false;
    if (!c.scalars(o.uv_rate, 4, "uv_rate")) return false;
    if (!c.scalar(o.uv_rotate, "uv_rotate")) return false;
    if (!c.scalar(o.reflection_distortion, "reflection_distortion")) return false;
    if (!c.scalar(o.refraction_distortion, "refraction_distortion")) return false;
    if (!c.scalar(o.shadow_distortion, "shadow_distortion")) return false;
    if (!c.scalar(o.min_reflection, "min_reflection")) return false;
    if (!c.scalar(o.reflectivity_power, "reflectivity_power")) return false;
    if (x.version >= 106u && x.version <= 109u) {
        if (!c.scalar(o.mesh_roughness, "mesh_roughness")) return false;
        o.texture_roughness = o.mesh_roughness;
    }
    if (x.version >= 110u) {
        if (!c.scalar(o.mesh_roughness, "mesh_roughness")) return false;
    }
    if (x.version >= 110u) {
        if (!c.scalar(o.texture_roughness, "texture_roughness")) return false;
    }
    if (x.version >= 108u) {
        if (!c.scalar(o.caustics_falloff, "caustics_falloff")) return false;
    }
    return true;
}

inline bool parse_T3WaterFileBody(cursor& c, T3WaterFileBody& o, [[maybe_unused]] const T3Water_context& x) {
    if (!c.fixed(o.name, 40, "name")) return false;
    if (!c.fixed(o.lookup_name, 40, "lookup_name")) return false;
    if (x.version >= 107u && x.version <= 109u) {
        if (!c.skip_array(2, 40, "(skipped)")) return false;
    }
    if (!c.scalar(o.receive_shadows, "receive_shadows")) return false;
    if (x.version >= 105u) {
        if (!c.scalar(o.is_lava, "is_lava")) return false;
    }
    if (x.version == 109u) {
        if (!c.scalar(o.extra_name_count, "extra_name_count")) return false;
    }
    if (x.version == 109u) {
        if (!c.skip_array(o.extra_name_count, 40, "(skipped)")) return false;
    }
    if (!c.scalar(o.wave_count, "wave_count")) return false;
    if (o.wave_count > 1000u) return c.fail(errc::bad_value, "wave_count", 4);
    if (!c.repeat(o.wave_count, 104, "waves", [&] {
            return parse_T3WaterFileState(c, o.waves.emplace_back(), x);
        })) return false;
    if (!parse_T3WaterFileState(c, o.state, x)) return false;
    if (!c.scalars(o.footer, 3, "footer")) return false;
    return true;
}

inline bool parse_T3WaterFileEntry(cursor& c, T3WaterFileEntry& o, [[maybe_unused]] const T3Water_context& x) {
    if (!c.fixed(o.name, 40, "name")) return false;
    if (!c.read(o.data, "data")) return false;
    return true;
}

inline bool parse_T3Water(cursor& c, T3Water& o, [[maybe_unused]] T3Water_context& x) {
    if (!c.read(o.header, "header")) return false;
    if (o.header.magic != 0x52544157u) return c.fail(errc::bad_magic, "magic", 32);
    x.version = o.header.version;
    if (x.version < 104u || x.version > 110u) return c.fail(errc::bad_version, "version", 28);
    if (!c.repeat(o.header.body_count, 201, "bodies", [&] {
            return parse_T3WaterFileBody(c, o.bodies.emplace_back(), x);
        })) return false;
    if (!c.repeat(o.header.wave_entry_count, 56, "entries", [&] {
            return parse_T3WaterFileEntry(c, o.entries.emplace_back(), x);
        })) return false;
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, T3Water& o, const T3Water::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::T3Water_context x{p};
    return detail::parse_T3Water(c, o, x);
}

}  // namespace sc2::format
