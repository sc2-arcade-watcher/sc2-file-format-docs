// SPDX-License-Identifier: MIT
// mapinfo.md: every version from 4 to 39, every limit of the read-order table.
#include "test.hpp"

#include <sc2/format/map_info.hpp>

#include <type_traits>

using namespace sc2::format;

namespace {

constexpr std::uint32_t first_version = 4, final_version = 39;

struct Options {
    std::uint32_t lighting = 1;  // lighting_type
    bool texts = true;           // false: all texts are empty, which gives the smallest records
    bool images = true;          // both previews have a path
};

void put_pairs(File& f, std::string_view field, std::uint32_t size, std::uint32_t bit_count, std::uint8_t first) {
    f.part(field, "PairBits", [&] {
        const std::size_t n = f.u32("size", size);
        const std::size_t bits = f.u32("bit_count", bit_count);
        f.block("bits", bits != 0 ? (bits + 7) / 8 : (n * (n + 1) + 15) / 16, [&](std::size_t k) { return first + k; });
    });
}

void put_core(File& f, std::uint32_t v, const Options& o) {
    const auto text = [&](std::string_view s) { return o.texts ? s : std::string_view(); };
    if (v >= 24) f.u64("integrity", 0x8877665544332211u);
    f.u32("map_width", 200);
    f.u32("map_height", 180);
    if (f.u32("small_preview_type", o.images ? 2 : 1) == 2) f.strz("small_preview_path", text("Small.tga"));
    if (v >= 22 && f.u32("preview_image_type", o.images ? 2 : 0) == 2) f.strz("preview_image_path", text("Preview.tga"));
    if (v >= 28) f.strz("minimap_image_path", text("Minimap.tga"));
    if (v >= 37) f.strz("hover_image_path", text("Hover.tga"));
    if (v >= 29) f.u32("minimap_res", 4);
    if (v >= 11) f.u32("user_difficulty", 2);
    f.strz("fog_mask_style", text("Black"));
    f.strz("tile_set", text("Agria"));
    if (v <= 4) f.strz(skipped, text("unused"));
    if (v >= 8 && v <= 11) {  // no limits in these versions
        f.i32("bounds_left", -5);
        f.i32("bounds_bottom", -6);
        f.i32("bounds_right", 300);
        f.i32("bounds_top", 0x01020304);
    }
    if (v >= 12) {
        f.i32("bounds_left", 8);
        f.i32("bounds_bottom", 9);
        f.i32("bounds_right", 190);
        f.i32("bounds_top", 171);
    }
    if (v >= 19) f.i32("base_height", -4096);
    if (v >= 14) f.u32("loading_screen_type", 1);
    if (v >= 14) f.strz("loading_image_path", text("Loading.dds"));
    if (v >= 23) f.str16("loading_bar_name", text("Bar"));
    if (v >= 20) {
        f.u32("loading_image_scale", 2);
        f.i32("loading_text_anchor", 7);
        f.i32("loading_text_offset_x", -1500);
        f.i32("loading_text_offset_y", 1100);
        f.i32("loading_text_size_x", 1599);
        f.i32("loading_text_size_y", 1199);
    }
    if (v >= 14 && v <= 16) f.list(skipped, 3, 1, [&](std::size_t) { f.strz(skipped, text("old")); });
    if (v >= 35) f.strz("custom_layout_path", text("UI/Load.SC2Layout"));
    if (v >= 35) f.str16("custom_layout_locale_key", text("UI/Key"));
    if (v >= 39) f.str16("str_27", text("reserved?"));
    if (v >= 18) f.u32("game_options_flags", 0x80012005u);
    if (v >= 21) f.i32("field_80c", -1);
    if (v >= 30) f.u32("publish_mode", 1);
    if (v >= 32) f.i32("light_scale", -12288);
    if (v >= 25) f.u32("field_818", 0x81881881u);
    if (v >= 25) f.u32("field_81c", 0x81C81C81u);
    if (v >= 31) f.u8("default_observed_player", 0xF3);
    if (v >= 26) {
        const std::uint32_t n = f.u32("tag_count", 2);
        f.list("tags", n, 1 + 4, [&](std::size_t i) {
            f.part("", "MapInfoTag", [&] {
                f.strz("name", text(i == 0 ? "Tag" : "Second"));
                f.u32("field_58", 0x58000000u + static_cast<std::uint32_t>(i));
                if (v >= 27) f.u32("flags", 0x80000001u);
                if (v >= 36) f.u32("field_60", 0x60000000u + static_cast<std::uint32_t>(i));
            });
        });
    }
    if (v >= 38) f.str16("loading_music_path", text("Music.ogg"));
}

void put_player(File& f, std::uint32_t v, const Options& o, std::size_t i) {
    const auto n = static_cast<std::uint32_t>(i);
    f.u8("player_id", static_cast<std::uint8_t>(0xF0 + n));
    f.u32("control_type", n % 5);
    if (v <= 16) f.strz("name", o.texts ? "Player" : "");
    if (v <= 9) f.skip(4);
    if (v >= 10 && v <= 12) f.u32("color_mask", 0x80000000u >> n);
    if (v >= 13) f.i32("color_index", 5 - static_cast<std::int32_t>(n) * 6);
    f.strz("races", o.texts ? "Terr,Zerg" : "");
    f.i32("field_170", -170 - static_cast<std::int32_t>(n));
    if (v >= 6) f.i32("start_loc", -1000 - static_cast<std::int32_t>(n));
    if (v >= 15) f.u32("ai_difficulty", 0x0A000000u + n);
    if (v >= 16) f.strz("decal", o.texts ? "Decal" : "");
}

void put_teams(File& f, std::uint32_t v, const Options& o) {
    const std::uint32_t starts = f.u32("start_loc_count", 3);
    f.numbers("start_loc_ids", starts, 4, [&](std::size_t i) { f.u32("start_loc_ids", 0x01000000u + static_cast<std::uint32_t>(i)); });
    put_pairs(f, "alliance_flags", 4, 10, 0xA0);  // 10 bits: 2 bytes
    const std::uint32_t slots = f.u32("team_slot_count", 2);
    f.numbers("team_slot_ids", slots, 4, [&](std::size_t i) { f.u32("team_slot_ids", 0x02000000u + static_cast<std::uint32_t>(i)); });
    const std::uint32_t teams = f.u32("team_count", 2);
    f.list("teams", teams, 4, [&](std::size_t i) {
        f.part("", "MapInfoTeam", [&] {
            if (v <= 16) f.strz("name", o.texts ? "Team" : "");
            f.u32("member_mask", 0x80000001u << (i % 32));
        });
    });
    put_pairs(f, "enemy_flags", 7, 0, 0xE0);  // no bit count: 7 * 8 / 2 = 28 bits in 4 bytes
}

void put_lighting(File& f, std::uint32_t v, const Options& o) {
    const std::uint32_t type = f.u32("lighting_type", o.lighting);
    if (type == 1) f.i32("lighting_param1", 1);
    if (type == 1) f.i32("lighting_param2", 2);
    if (type == 2) f.u32("lighting_preset", 3);
    if (type == 3) f.u32("lighting_mode", 1);
    if (type == 3) f.u32("lighting_value", 8);
    if (v >= 34) f.u32("camera_type", 2);
    f.i32("camera_left", -400);
    f.i32("camera_bottom", -300);
    f.i32("camera_right", 200);
    f.i32("camera_top", 100);
}

File make(std::uint32_t v, const Options& o = {}, Change change = {}) {
    File f("MapInfo", std::move(change));
    f.u32("magic", 0x4D617049);  // the bytes IpaM
    f.u32("format_version", v);
    f.part("core", "MapInfoCore", [&] { put_core(f, v, o); });
    const std::uint32_t players = f.u32("player_count", 3);
    // The smallest player of any version: u8, u32, empty name, u32, empty races, u32 of versions 4 and 5.
    f.list("players", players, 1 + 4 + 1 + 4 + 1 + 4, [&](std::size_t i) { f.part("", "MapInfoPlayer", [&] { put_player(f, v, o, i); }); });
    if (v >= 7) f.part("teams", "MapInfoTeams", [&] { put_teams(f, v, o); });
    if (v >= 33) f.part("lighting", "MapInfoLighting", [&] { put_lighting(f, v, o); });
    return f;
}

// The stored value from version `since` on, else the one that the page gives after "otherwise".
template <class T>
T from(std::uint32_t v, std::uint32_t since, T stored, std::type_identity_t<T> otherwise) {
    return v >= since ? stored : otherwise;
}

void check_values(const MapInfo& m, std::uint32_t v, const Options& o) {
    const auto text = [v](std::uint32_t since, const char* s) { return std::string(v >= since ? s : ""); };
    CHECK(m.magic == 0x4D617049 && m.format_version == v);
    const MapInfoCore& c = m.core;
    CHECK(c.integrity == from(v, 24, std::uint64_t{0x8877665544332211u}, 0u) && c.map_width == 200 && c.map_height == 180);
    CHECK(c.small_preview_type == 2 && c.small_preview_path == "Small.tga");
    CHECK(c.preview_image_type == from(v, 22, 2u, 1u) && c.preview_image_path == text(22, "Preview.tga"));
    CHECK(c.minimap_image_path == text(28, "Minimap.tga") && c.hover_image_path == text(37, "Hover.tga"));
    CHECK(c.minimap_res == from(v, 29, 4u, 1u) && c.user_difficulty == from(v, 11, 2u, 0u) && c.fog_mask_style == "Black" && c.tile_set == "Agria");
    CHECK(c.bounds_left == (v >= 12 ? 8 : v >= 8 ? -5 : 0) && c.bounds_bottom == (v >= 12 ? 9 : v >= 8 ? -6 : 0));
    CHECK(c.bounds_right == (v >= 12 ? 190 : v >= 8 ? 300 : 0) && c.bounds_top == (v >= 12 ? 171 : v >= 8 ? 0x01020304 : 0));
    CHECK(c.base_height == from(v, 19, -4096, 0) && c.loading_screen_type == from(v, 14, 1u, 0u) && c.loading_image_path == text(14, "Loading.dds"));
    CHECK(c.loading_bar_name == text(23, "Bar") && c.loading_image_scale == from(v, 20, 2u, 0u) && c.loading_text_anchor == from(v, 20, 7, -1));
    CHECK(c.loading_text_offset_x == from(v, 20, -1500, 0) && c.loading_text_offset_y == from(v, 20, 1100, 0));
    CHECK(c.loading_text_size_x == from(v, 20, 1599, 800) && c.loading_text_size_y == from(v, 20, 1199, 600));
    CHECK(c.custom_layout_path == text(35, "UI/Load.SC2Layout") && c.custom_layout_locale_key == text(35, "UI/Key") && c.str_27 == text(39, "reserved?"));
    CHECK(c.game_options_flags == from(v, 18, 0x80012005u, 0u) && c.field_80c == from(v, 21, -1, 1));
    if (v >= 30) CHECK(c.publish_mode == 1);
    CHECK(c.light_scale == from(v, 32, -12288, 8192) && c.field_818 == from(v, 25, 0x81881881u, 0u) && c.field_81c == from(v, 25, 0x81C81C81u, 0u));
    CHECK(c.default_observed_player == (v >= 31 ? 0xF3 : 16) && c.tag_count == from(v, 26, 2u, 0u) && c.tags.size() == c.tag_count);
    for (std::size_t i = 0; i < c.tags.size(); ++i) {
        const MapInfoTag& t = c.tags[i];
        CHECK(t.name == (i == 0 ? "Tag" : "Second") && t.field_58 == 0x58000000u + i && t.flags == from(v, 27, 0x80000001u, 0u));
        CHECK(t.field_60 == (v >= 36 ? 0x60000000u + i : 100));
    }
    CHECK(c.loading_music_path == text(38, "Music.ogg"));

    CHECK(m.player_count == 3 && m.players.size() == 3);
    for (std::size_t i = 0; i < m.players.size(); ++i) {
        const MapInfoPlayer& p = m.players[i];
        const auto n = static_cast<std::int32_t>(i);
        CHECK(p.player_id == 0xF0 + n && p.control_type == i && p.name == (v <= 16 ? "Player" : "") && p.races == "Terr,Zerg");
        CHECK(p.color_mask == (v >= 10 && v <= 12 ? 0x80000000u >> n : 0u) && p.color_index == (v >= 13 ? 5 - n * 6 : -1));
        CHECK(p.field_170 == -170 - n && p.start_loc == (v >= 6 ? -1000 - n : 0));
        CHECK(p.ai_difficulty == (v >= 15 ? 0x0A000000u + i : 0u) && p.decal == text(16, "Decal"));
    }

    const MapInfoTeams& t = m.teams;
    if (v >= 7) {
        CHECK(t.start_loc_count == 3 && t.start_loc_ids == std::vector<std::uint32_t>{0x01000000u, 0x01000001u, 0x01000002u});
        CHECK(t.alliance_flags.size == 4 && t.alliance_flags.bit_count == 10 && same_text(t.alliance_flags.bits, "\xA0\xA1"));
        CHECK(t.team_slot_count == 2 && t.team_slot_ids == std::vector<std::uint32_t>{0x02000000u, 0x02000001u});
        CHECK(t.team_count == 2 && t.teams.size() == 2);
        for (std::size_t i = 0; i < t.teams.size(); ++i) CHECK(t.teams[i].name == (v <= 16 ? "Team" : "") && t.teams[i].member_mask == 0x80000001u << i);
        CHECK(t.enemy_flags.size == 7 && t.enemy_flags.bit_count == 0 && same_text(t.enemy_flags.bits, "\xE0\xE1\xE2\xE3"));
    } else {
        CHECK(t.start_loc_count == 0 && t.start_loc_ids.empty() && t.team_slot_ids.empty() && t.teams.empty() && t.alliance_flags.bits.empty() && t.enemy_flags.bits.empty());
    }

    if (v < 33) return;
    const MapInfoLighting& l = m.lighting;
    CHECK(l.lighting_type == o.lighting && l.lighting_param1 == (o.lighting == 1 ? 1 : 0) && l.lighting_param2 == (o.lighting == 1 ? 2 : 0));
    CHECK(l.lighting_preset == (o.lighting == 2 ? 3 : 4294967295u) && l.lighting_mode == (o.lighting == 3 ? 1 : 4294967295u));
    CHECK(l.lighting_value == (o.lighting == 3 ? 8u : 0u));
    if (v >= 34) CHECK(l.camera_type == 2);
    CHECK(l.camera_left == -400 && l.camera_bottom == -300 && l.camera_right == 200 && l.camera_top == 100);
}

struct Limit {
    std::string_view type, field;
    std::int64_t least, most;
    std::uint32_t since;
    std::uint32_t lighting = 1;
};
// "at least", "at most" and the version of the page. A u32 has no "at least"; -1 is then 4294967295.
constexpr Limit limits[] = {
    {"MapInfoCore", "map_width", 1, 256, 4},
    {"MapInfoCore", "map_height", 1, 256, 4},
    {"MapInfoCore", "small_preview_type", 0, 2, 4},
    {"MapInfoCore", "preview_image_type", 0, 2, 22},
    {"MapInfoCore", "minimap_res", 1, 4, 29},
    {"MapInfoCore", "user_difficulty", 0, 2, 11},
    {"MapInfoCore", "bounds_left", 0, 256, 12},
    {"MapInfoCore", "bounds_bottom", 0, 256, 12},
    {"MapInfoCore", "bounds_right", 0, 256, 12},
    {"MapInfoCore", "bounds_top", 0, 256, 12},
    {"MapInfoCore", "loading_screen_type", 0, 1, 14},
    {"MapInfoCore", "loading_image_scale", 0, 2, 20},
    {"MapInfoCore", "loading_text_anchor", -1, 8, 20},
    {"MapInfoCore", "loading_text_offset_x", -1600, 1600, 20},
    {"MapInfoCore", "loading_text_offset_y", -1200, 1200, 20},
    {"MapInfoCore", "loading_text_size_x", 0, 1600, 20},
    {"MapInfoCore", "loading_text_size_y", 0, 1200, 20},
    {"MapInfoCore", "field_80c", -1, 1, 21},
    {"MapInfoCore", "publish_mode", 0, 2, 30},
    {"MapInfoCore", "tag_count", 0, 999, 26},
    {"MapInfo", "player_count", 0, 16, 4},
    {"MapInfoPlayer", "control_type", 0, 4, 4},
    {"PairBits", "size", 0, 256, 7},
    {"PairBits", "bit_count", 0, 65536, 7},
    {"MapInfoTeams", "start_loc_count", 0, 256, 7},
    {"MapInfoTeams", "team_slot_count", 0, 256, 7},
    {"MapInfoTeams", "team_count", 0, 255, 7},
    {"MapInfoLighting", "lighting_type", 0, 3, 33},
    {"MapInfoLighting", "lighting_param1", 0, 2, 33, 1},
    {"MapInfoLighting", "lighting_param2", 0, 2, 33, 1},
    {"MapInfoLighting", "lighting_preset", 0, 3, 33, 2},
    {"MapInfoLighting", "lighting_mode", 0, 1, 33, 3},
    {"MapInfoLighting", "lighting_value", 0, 8, 33, 3},
    {"MapInfoLighting", "camera_type", 0, 2, 34},
    {"MapInfoLighting", "camera_left", -512, 512, 33},
    {"MapInfoLighting", "camera_bottom", -512, 512, 33},
    {"MapInfoLighting", "camera_right", -512, 512, 33},
    {"MapInfoLighting", "camera_top", -512, 512, 33},
};

struct Cap {
    std::string_view type, field;
    std::size_t cap;  // the NUL is included
    std::uint32_t since, until;
};
constexpr Cap caps[] = {
    {"MapInfoTag", "name", 80, 26, final_version},
    {"MapInfoCore", "small_preview_path", 260, 4, final_version},
    {"MapInfoCore", "preview_image_path", 260, 22, final_version},
    {"MapInfoCore", "minimap_image_path", 260, 28, final_version},
    {"MapInfoCore", "hover_image_path", 260, 37, final_version},
    {"MapInfoCore", "fog_mask_style", 80, 4, final_version},
    {"MapInfoCore", "tile_set", 80, 4, final_version},
    {"MapInfoCore", skipped, 80, 4, 4},
    {"MapInfoCore", skipped, 80, 14, 16},
    {"MapInfoCore", "loading_image_path", 260, 14, final_version},
    {"MapInfoCore", "custom_layout_path", 260, 35, final_version},
    {"MapInfoPlayer", "name", 80, 4, 16},
    {"MapInfoPlayer", "races", 256, 4, final_version},
    {"MapInfoPlayer", "decal", 40, 16, final_version},
    {"MapInfoTeam", "name", 80, 7, 16},
};

}  // namespace

void test_map_info() {
    for (std::uint32_t v = first_version; v <= final_version; ++v) {
        context = "MapInfo version " + std::to_string(v);
        for (std::uint32_t lighting = 0; lighting <= (v >= 33 ? 3u : 0u); ++lighting) {
            const Options o{lighting, true, true};
            const File f = make(v, o);
            check_table<MapInfo>(f, "MapInfo", v);
            check_table<MapInfoCore>(f, "MapInfoCore", v);
            if (v >= 26) check_table<MapInfoTag>(f, "MapInfoTag", v);
            check_table<MapInfoPlayer>(f, "MapInfoPlayer", v);
            if (v >= 7) {
                check_table<MapInfoTeams>(f, "MapInfoTeams", v);
                check_table<MapInfoTeam>(f, "MapInfoTeam", v);
                check_table<PairBits>(f, "PairBits", v, {"bits"});  // one row for each of the two sizes
            }
            if (v >= 33) {
                check_table<MapInfoLighting>(f, "MapInfoLighting", v,
                                             {"lighting_param1", "lighting_param2", "lighting_preset", "lighting_mode", "lighting_value"});
            }
            const auto r = check_file<MapInfo>(f);
            if (r) check_values(*r, v, o);
        }
        const auto smallest = check_file<MapInfo>(make(v, {0, false, false}));
        if (smallest) CHECK(smallest->core.small_preview_type == 1 && smallest->core.small_preview_path.empty() && smallest->core.preview_image_path.empty());

        const File f = make(v);
        for (std::size_t i = 0; i < 4; ++i) CHECK_ERROR(read<MapInfo>(patched(f.data, i, 0, 1)), bad_magic, 0, "magic");
        for (const std::uint32_t bad : {1u, 2u, 3u, 40u, 41u, 0x80000000u, 0xFFFFFFFFu}) CHECK_ERROR(read<MapInfo>(patched(f.data, 4, bad)), bad_version, 4, "version");

        // Both ends of every range, and the values next to them.
        for (const Limit& l : limits) {
            if (v < l.since) continue;
            context = "MapInfo version " + std::to_string(v) + ", " + std::string(l.field);
            const auto with = [&](std::int64_t value) { return make(v, {l.lighting, true, true}, {l.type, l.field, value}); };
            CHECK(read<MapInfo>(with(l.least).data));
            CHECK(read<MapInfo>(with(l.most).data));
            const std::size_t at = f.at(l.type, l.field == "lighting_preset" || l.field == "lighting_mode" ? "lighting_param1" : l.field == "lighting_value" ? "lighting_param2" : l.field);
            CHECK_ERROR(read<MapInfo>(patched(with(l.least).data, at, static_cast<std::uint64_t>(l.least - 1))), bad_value, at, l.field);
            CHECK_ERROR(read<MapInfo>(patched(with(l.most).data, at, static_cast<std::uint64_t>(l.most + 1))), bad_value, at, l.field);
        }
        for (const Cap& c : caps) {
            if (v < c.since || v > c.until) continue;
            context = "MapInfo version " + std::to_string(v) + ", " + std::string(c.field);
            const auto with = [&](std::size_t n) { return make(v, {}, {c.type, c.field, 0, std::string(n, 'n')}).data; };
            CHECK(read<MapInfo>(with(c.cap - 1)));
            CHECK_ERROR(read<MapInfo>(with(c.cap)), limit_exceeded, f.at(c.type, c.field), c.field);
        }

        // Counts within their limit, but larger than the file.
        context = "MapInfo version " + std::to_string(v);
        struct Count {
            std::string_view type, field, elements;
            std::uint32_t most, since;
        };
        for (const Count& c : {Count{"MapInfoCore", "tag_count", "tags", 999, 26}, Count{"MapInfoTeams", "start_loc_count", "start_loc_ids", 256, 7},
                               Count{"MapInfoTeams", "team_slot_count", "team_slot_ids", 256, 7}, Count{"MapInfoTeams", "team_count", "teams", 255, 7}}) {
            if (v < c.since) continue;
            const std::size_t at = f.at(c.type, c.field);
            CHECK_ERROR(read<MapInfo>(patched(f.data, at, c.most)), truncated, at + 4, c.elements);
        }
        if (v >= 7) {
            const std::size_t at = f.at("PairBits", "size");
            CHECK_ERROR(read<MapInfo>(patched(f.data, at + 4, 65536)), truncated, at + 8, "bits");
            CHECK_ERROR(read<MapInfo>(patched(patched(f.data, at, 256), at + 4, 0)), truncated, at + 8, "bits");
        }
        const Options bare{0, false, false};
        const File few = make(v, bare);
        const std::size_t players = few.at("MapInfo", "player_count");
        if (few.data.size() - players - 4 < 16 * 15) CHECK_ERROR(read<MapInfo>(patched(few.data, players, 16)), truncated, players + 4, "players");
    }
}
