// SPDX-License-Identifier: MIT
// t3water.md: versions 104 to 110.
#include "test.hpp"

#include <sc2/format/t3_water.hpp>

using namespace sc2::format;

namespace {

// One water state: 32 bytes of name, then numbers first, first + 0.25, ... in file order.
void put_state(File& f, std::uint32_t version, std::string_view name, float first) {
    const auto next = [&first] { return first += 0.25f, first - 0.25f; };
    f.fixed("name", name, 32);
    f.f32("height", next());
    f.numbers("color", 4, 4, [&](std::size_t) { f.f32("color", next()); });
    for (const std::string_view field : {"color_falloff", "specularity", "specular_scaler"}) f.f32(field, next());
    f.numbers("uv_rate", 4, 4, [&](std::size_t) { f.f32("uv_rate", next()); });
    for (const std::string_view field : {"uv_rotate", "reflection_distortion", "refraction_distortion", "shadow_distortion", "min_reflection", "reflectivity_power"}) {
        f.f32(field, next());
    }
    if (version >= 106) f.f32("mesh_roughness", next());
    if (version >= 110) f.f32("texture_roughness", next());
    if (version >= 108) f.f32("caustics_falloff", next());
}

void check_state(const T3WaterFileState& s, std::uint32_t version, std::string_view name, float first) {
    const auto n = [first](int k) { return first + static_cast<float>(k) * 0.25f; };
    CHECK(s.name == name && s.height == n(0) && s.color == std::vector<float>{n(1), n(2), n(3), n(4)});
    CHECK(s.color_falloff == n(5) && s.specularity == n(6) && s.specular_scaler == n(7) && s.uv_rate == std::vector<float>{n(8), n(9), n(10), n(11)});
    CHECK(s.uv_rotate == n(12) && s.reflection_distortion == n(13) && s.refraction_distortion == n(14) && s.shadow_distortion == n(15));
    CHECK(s.min_reflection == n(16) && s.reflectivity_power == n(17));
    // Below 106: 1.0 for both. 106 to 109: one number for both. From 110 on: two numbers.
    CHECK(s.mesh_roughness == (version >= 106 ? n(18) : 1.0f));
    CHECK(s.texture_roughness == (version >= 110 ? n(19) : version >= 106 ? n(18) : 1.0f));
    CHECK(s.caustics_falloff == (version >= 110 ? n(20) : version >= 108 ? n(19) : 0.0f));
}

File make_water(std::uint32_t version, std::uint32_t bodies, std::uint32_t waves, std::uint32_t entries) {
    File f("T3Water");
    f.whole("header", "T3WaterHeader", 32, [&] {
        f.u32("magic", magic("WATR"));
        f.u32("version", version);
        f.u32("wave_entry_count", entries);
        f.u32("body_count", bodies);
        f.block("_pad_10", 16, [](std::size_t k) { return k + 1; });
    });
    f.list("bodies", bodies, 40 + 40 + 1 + 4 + 104 + 12, [&](std::size_t b) {
        f.part("", "T3WaterFileBody", [&] {
            f.fixed("name", "Body" + std::to_string(b), 40);
            f.fixed("lookup_name", std::string(40, 'l'), 40);  // no NUL: all 40 characters
            if (version >= 107 && version <= 109) f.skip(80);
            f.u8("receive_shadows", static_cast<std::uint8_t>(0x80 + b));
            if (version >= 105) f.u8("is_lava", static_cast<std::uint8_t>(0x90 + b));
            if (version == 109) {
                f.u32("extra_name_count", 2);
                f.block(skipped, 2 * 40, [](std::size_t) { return 0xEEu; });
            }
            f.u32("wave_count", waves);
            f.list("waves", waves, 104, [&](std::size_t w) {
                f.part("", "T3WaterFileState", [&] { put_state(f, version, "Wave" + std::to_string(w), static_cast<float>(100 * (w + 1))); });
            });
            f.part("state", "T3WaterFileState", [&] { put_state(f, version, "Own", -100.0f); });
            f.numbers("footer", 3, 4, [&](std::size_t i) { f.i32("footer", -1 - static_cast<std::int32_t>(i)); });
        });
    });
    f.list("entries", entries, 56, [&](std::size_t e) {
        f.part("", "T3WaterFileEntry", [&] {
            f.fixed("name", "Entry" + std::to_string(e), 40);
            f.block("data", 16, [e](std::size_t k) { return 0x40 + e * 16 + k; });
        });
    });
    return f;
}

}  // namespace

// t3water.md
void test_t3_water() {
    for (std::uint32_t v = 104; v <= 110; ++v) {
        set_context("T3Water", v);
        const File f = make_water(v, 2, 2, 3);
        check_table<T3Water>(f, "T3Water", v);
        check_table<T3WaterHeader>(f, "T3WaterHeader", v);
        check_table<T3WaterFileBody>(f, "T3WaterFileBody", v);
        check_table<T3WaterFileState>(f, "T3WaterFileState", v);
        check_table<T3WaterFileEntry>(f, "T3WaterFileEntry", v);
        const auto r = check_file<T3Water>(f);
        if (!r) continue;
        CHECK(r->header.magic == 0x52544157u && r->header.version == v && r->header.wave_entry_count == 3u && r->header.body_count == 2u);
        CHECK(r->header._pad_10[0] == 1 && r->header._pad_10[15] == 16);
        CHECK(r->bodies.size() == 2 && r->entries.size() == 3);
        for (std::size_t b = 0; b < r->bodies.size(); ++b) {
            const T3WaterFileBody& body = r->bodies[b];
            CHECK(body.name == "Body" + std::to_string(b) && body.lookup_name == std::string(40, 'l') && body.receive_shadows == 0x80 + b);
            CHECK(body.is_lava == (v >= 105 ? 0x90 + b : 0) && body.extra_name_count == (v == 109 ? 2u : 0u));
            CHECK(body.wave_count == 2 && body.waves.size() == 2);
            for (std::size_t w = 0; w < body.waves.size(); ++w) check_state(body.waves[w], v, "Wave" + std::to_string(w), static_cast<float>(100 * (w + 1)));
            check_state(body.state, v, "Own", -100.0f);
            CHECK(body.footer == std::vector<std::int32_t>{-1, -2, -3});
        }
        for (std::size_t e = 0; e < r->entries.size(); ++e) {
            CHECK(r->entries[e].name == "Entry" + std::to_string(e));
            for (std::size_t k = 0; k < 16; ++k) CHECK(r->entries[e].data[k] == static_cast<std::byte>(0x40 + e * 16 + k));
        }
        // The page gives the size of a state: 104, 108, 112 or 116 bytes.
        const std::size_t state = v >= 110 ? 116 : v >= 108 ? 112 : v >= 106 ? 108 : 104;
        CHECK(make_water(v, 1, 1, 0).data.size() - make_water(v, 1, 0, 0).data.size() == state);
        CHECK(check_file<T3Water>(make_water(v, 2, 0, 0)));
        CHECK(check_file<T3Water>(make_water(v, 0, 0, 0)));

        check_magic_and_version<T3Water>(f, {0, 103, 111, max_u32});
        check_huge_count<T3Water>(f, 12, 32, "bodies");
        check_huge_count<T3Water>(f, 8, f.at("T3Water", "entries"), "entries");
        if (v == 109) {
            const std::size_t names = f.at("T3WaterFileBody", "extra_name_count");
            check_huge_count<T3Water>(f, names, names + 4, skipped);
        }
        // At most 1000 waves per body.
        CHECK(read<T3Water>(make_water(v, 1, 1000, 0).data));
        const File many = make_water(v, 1, 1001, 0);
        const std::size_t count = f.at("T3WaterFileBody", "wave_count");
        CHECK_ERROR(read<T3Water>(many.data), bad_value, count, "wave_count");
        CHECK_ERROR(read<T3Water>(patched(f.data, count, max_u32)), bad_value, count, "wave_count");
        CHECK_ERROR(read<T3Water>(patched(f.data, count, 1000)), truncated, count + 4, "waves");
    }
}
