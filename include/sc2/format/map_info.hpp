// SPDX-License-Identifier: MIT
// MapInfo: reader for StarCraft II files, from client build 96921 (generated; do not edit).
// Versions: 4 to 39.
// integrity is computed from the tile set name, the map size, the bounds and the option flags; the client rejects a file whose value differs. This reader does not compare it.
#pragma once
#include "core.hpp"

namespace sc2::format {

struct MapInfoTag {
    std::string name;
    std::uint32_t field_58{};
    std::uint32_t flags{0u};
    std::uint32_t field_60{100u};
};
template <> inline constexpr std::array<field_info, 4> fields<MapInfoTag>{{
    {"name", 0, 0, "strz", 0, last_version, ""},
    {"field_58", no_offset, 4, "u32", 0, last_version, "meaning unknown"},
    {"flags", no_offset, 4, "u32", 27, last_version, "the Editor sets and clears bit 0"},
    {"field_60", no_offset, 4, "u32", 36, last_version, "meaning unknown"},
}};

struct MapInfoCore {
    std::uint64_t integrity{0u};
    std::uint32_t map_width{};
    std::uint32_t map_height{};
    std::uint32_t small_preview_type{};
    std::string small_preview_path;
    std::uint32_t preview_image_type{1u};
    std::string preview_image_path;
    std::string minimap_image_path;
    std::string hover_image_path;
    std::uint32_t minimap_res{1u};
    std::uint32_t user_difficulty{0u};
    std::string fog_mask_style;
    std::string tile_set;
    std::int32_t bounds_left{0};
    std::int32_t bounds_bottom{0};
    std::int32_t bounds_right{0};
    std::int32_t bounds_top{0};
    std::int32_t base_height{0};
    std::uint32_t loading_screen_type{0u};
    std::string loading_image_path;
    std::string loading_bar_name;
    std::uint32_t loading_image_scale{0u};
    std::int32_t loading_text_anchor{-1};
    std::int32_t loading_text_offset_x{0};
    std::int32_t loading_text_offset_y{0};
    std::int32_t loading_text_size_x{800};
    std::int32_t loading_text_size_y{600};
    std::string custom_layout_path;
    std::string custom_layout_locale_key;
    std::string str_27;
    std::uint32_t game_options_flags{0u};
    std::int32_t field_80c{1};
    std::uint32_t publish_mode{};
    std::int32_t light_scale{8192};
    std::uint32_t field_818{0u};
    std::uint32_t field_81c{0u};
    std::uint8_t default_observed_player{16};
    std::uint32_t tag_count{0u};
    std::vector<MapInfoTag> tags;
    std::string loading_music_path;
};
template <> inline constexpr std::array<field_info, 46> fields<MapInfoCore>{{
    {"integrity", 0, 8, "u64", 24, last_version, "check value, see https://github.com/sc2-arcade-watcher/sc2-file-format-docs/blob/main/mapinfo.md"},
    {"map_width", no_offset, 4, "u32", 0, last_version, "cells"},
    {"map_height", no_offset, 4, "u32", 0, last_version, "cells"},
    {"small_preview_type", no_offset, 4, "u32", 0, last_version, "2 = the path follows"},
    {"small_preview_path", no_offset, 0, "strz", 0, last_version, ""},
    {"preview_image_type", no_offset, 4, "u32", 22, last_version, "2 = the path follows"},
    {"preview_image_path", no_offset, 0, "strz", 22, last_version, ""},
    {"minimap_image_path", no_offset, 0, "strz", 28, last_version, ""},
    {"hover_image_path", no_offset, 0, "strz", 37, last_version, ""},
    {"minimap_res", no_offset, 4, "u32", 29, last_version, ""},
    {"user_difficulty", no_offset, 4, "u32", 11, last_version, ""},
    {"fog_mask_style", no_offset, 0, "strz", 0, last_version, ""},
    {"tile_set", no_offset, 0, "strz", 0, last_version, "ID of the terrain tile set"},
    {"", no_offset, 0, "strz", 0, 4, ""},
    {"bounds_left", no_offset, 4, "i32", 8, 11, "as stored; the client then adds the margins of the default tile set, see https://github.com/sc2-arcade-watcher/sc2-file-format-docs/blob/main/mapinfo.md"},
    {"bounds_bottom", no_offset, 4, "i32", 8, 11, ""},
    {"bounds_right", no_offset, 4, "i32", 8, 11, ""},
    {"bounds_top", no_offset, 4, "i32", 8, 11, ""},
    {"bounds_left", no_offset, 4, "i32", 12, last_version, ""},
    {"bounds_bottom", no_offset, 4, "i32", 12, last_version, ""},
    {"bounds_right", no_offset, 4, "i32", 12, last_version, ""},
    {"bounds_top", no_offset, 4, "i32", 12, last_version, ""},
    {"base_height", no_offset, 4, "i32", 19, last_version, "height * 4096"},
    {"loading_screen_type", no_offset, 4, "u32", 14, last_version, ""},
    {"loading_image_path", no_offset, 0, "strz", 14, last_version, ""},
    {"loading_bar_name", no_offset, 0, "str16", 23, last_version, ""},
    {"loading_image_scale", no_offset, 4, "u32", 20, last_version, ""},
    {"loading_text_anchor", no_offset, 4, "i32", 20, last_version, "-1 = unset"},
    {"loading_text_offset_x", no_offset, 4, "i32", 20, last_version, ""},
    {"loading_text_offset_y", no_offset, 4, "i32", 20, last_version, ""},
    {"loading_text_size_x", no_offset, 4, "i32", 20, last_version, ""},
    {"loading_text_size_y", no_offset, 4, "i32", 20, last_version, ""},
    {"", no_offset, 0, "strz[3]", 14, 16, ""},
    {"custom_layout_path", no_offset, 0, "strz", 35, last_version, ""},
    {"custom_layout_locale_key", no_offset, 0, "str16", 35, last_version, ""},
    {"str_27", no_offset, 0, "str16", 39, last_version, "meaning unknown"},
    {"game_options_flags", no_offset, 4, "u32", 18, last_version, ""},
    {"field_80c", no_offset, 4, "i32", 21, last_version, "map type computed by the Editor: 0 = Melee, 1 = Custom; see publish_mode"},
    {"publish_mode", no_offset, 4, "u32", 30, last_version, "before version 30 the client uses 1 if field_80c is 0, else 2"},
    {"light_scale", no_offset, 4, "i32", 32, last_version, "scale * 4096"},
    {"field_818", no_offset, 4, "u32", 25, last_version, "Unix time in seconds: lighting last generated (Editor)"},
    {"field_81c", no_offset, 4, "u32", 25, last_version, "Unix time in seconds: a lighting setting last changed (Editor)"},
    {"default_observed_player", no_offset, 1, "u8", 31, last_version, "16 = none (unverified)"},
    {"tag_count", no_offset, 4, "u32", 26, last_version, ""},
    {"tags", no_offset, 0, "MapInfoTag[]", 26, last_version, ""},
    {"loading_music_path", no_offset, 0, "str16", 38, last_version, ""},
}};

struct MapInfoPlayer {
    std::uint8_t player_id{};
    std::uint32_t control_type{};
    std::string name;
    std::uint32_t color_mask{0u};
    std::int32_t color_index{-1};
    std::string races;
    std::int32_t field_170{};
    std::int32_t start_loc{0};
    std::uint32_t ai_difficulty{0u};
    std::string decal;
};
template <> inline constexpr std::array<field_info, 11> fields<MapInfoPlayer>{{
    {"player_id", 0, 1, "u8", 0, last_version, ""},
    {"control_type", 1, 4, "u32", 0, last_version, "0 none, 1 user, 2 computer, 3 neutral, 4 hostile"},
    {"name", 5, 0, "strz", 0, 16, "later versions take it from the localized strings"},
    {"", no_offset, 4, "u32", 0, 9, ""},
    {"color_mask", no_offset, 4, "u32", 10, 12, "one bit, whose number is the color index; anything else = no color"},
    {"color_index", no_offset, 4, "i32", 13, last_version, "-1 = any. A slot without a stored color gets 0 for control_type 3 and 4, else -1"},
    {"races", no_offset, 0, "strz", 0, last_version, "race IDs separated by commas, empty = any"},
    {"field_170", no_offset, 4, "i32", 0, last_version, "meaning unknown"},
    {"start_loc", no_offset, 4, "i32", 6, last_version, "ID of the start location, 0 = none"},
    {"ai_difficulty", no_offset, 4, "u32", 15, last_version, "0 = any"},
    {"decal", no_offset, 0, "strz", 16, last_version, "empty = default"},
}};

// One bit for every unordered pair of `size` elements, an element paired with itself included.
struct PairBits {
    std::uint32_t size{};
    std::uint32_t bit_count{};
    std::vector<std::byte> bits;
};
template <> inline constexpr std::array<field_info, 4> fields<PairBits>{{
    {"size", 0, 4, "u32", 0, last_version, ""},
    {"bit_count", 4, 4, "u32", 0, last_version, ""},
    {"bits", 8, 0, "bytes[]", 0, last_version, ""},
    {"bits", no_offset, 0, "bytes[]", 0, last_version, "a bit count of 0 does not mean that no bytes follow"},
}};

struct MapInfoTeam {
    std::string name;
    std::uint32_t member_mask{};
};
template <> inline constexpr std::array<field_info, 2> fields<MapInfoTeam>{{
    {"name", 0, 0, "strz", 0, 16, "later versions take it from the localized strings"},
    {"member_mask", no_offset, 4, "u32", 0, last_version, "bit i = entry i of team_slot_ids belongs to the team"},
}};

struct MapInfoTeams {
    std::uint32_t start_loc_count{};
    std::vector<std::uint32_t> start_loc_ids;
    PairBits alliance_flags{};
    std::uint32_t team_slot_count{};
    std::vector<std::uint32_t> team_slot_ids;
    std::uint32_t team_count{};
    std::vector<MapInfoTeam> teams;
    PairBits enemy_flags{};
};
template <> inline constexpr std::array<field_info, 8> fields<MapInfoTeams>{{
    {"start_loc_count", 0, 4, "u32", 0, last_version, ""},
    {"start_loc_ids", 4, 0, "u32[]", 0, last_version, ""},
    {"alliance_flags", no_offset, 0, "PairBits", 0, last_version, "pairs of start locations"},
    {"team_slot_count", no_offset, 4, "u32", 0, last_version, ""},
    {"team_slot_ids", no_offset, 0, "u32[]", 0, last_version, "start location IDs"},
    {"team_count", no_offset, 4, "u32", 0, last_version, ""},
    {"teams", no_offset, 0, "MapInfoTeam[]", 0, last_version, ""},
    {"enemy_flags", no_offset, 0, "PairBits", 0, last_version, "pairs of teams"},
}};

// The names of this block are guesses; the ranges are those of the client.
struct MapInfoLighting {
    std::uint32_t lighting_type{};
    std::int32_t lighting_param1{0};
    std::int32_t lighting_param2{0};
    std::uint32_t lighting_preset{4294967295u};
    std::uint32_t lighting_mode{4294967295u};
    std::uint32_t lighting_value{0u};
    std::uint32_t camera_type{};
    std::int32_t camera_left{};
    std::int32_t camera_bottom{};
    std::int32_t camera_right{};
    std::int32_t camera_top{};
};
template <> inline constexpr std::array<field_info, 11> fields<MapInfoLighting>{{
    {"lighting_type", 0, 4, "u32", 0, last_version, ""},
    {"lighting_param1", 4, 4, "i32", 0, last_version, ""},
    {"lighting_param2", no_offset, 4, "i32", 0, last_version, ""},
    {"lighting_preset", no_offset, 4, "u32", 0, last_version, ""},
    {"lighting_mode", no_offset, 4, "u32", 0, last_version, ""},
    {"lighting_value", no_offset, 4, "u32", 0, last_version, ""},
    {"camera_type", no_offset, 4, "u32", 34, last_version, "version 33: the client uses 1 if left >= right or bottom >= top, else 2"},
    {"camera_left", no_offset, 4, "i32", 0, last_version, ""},
    {"camera_bottom", no_offset, 4, "i32", 0, last_version, ""},
    {"camera_right", no_offset, 4, "i32", 0, last_version, ""},
    {"camera_top", no_offset, 4, "i32", 0, last_version, ""},
}};

struct MapInfo {
    struct params {};
    std::uint32_t magic{};
    std::uint32_t format_version{};
    MapInfoCore core{};
    std::uint32_t player_count{};
    std::vector<MapInfoPlayer> players;
    MapInfoTeams teams{};
    MapInfoLighting lighting{};
};
template <> inline constexpr std::array<field_info, 7> fields<MapInfo>{{
    {"magic", 0, 4, "u32", 0, last_version, ""},
    {"format_version", 4, 4, "u32", 0, last_version, ""},
    {"core", 8, 0, "MapInfoCore", 0, last_version, ""},
    {"player_count", no_offset, 4, "u32", 0, last_version, ""},
    {"players", no_offset, 0, "MapInfoPlayer[]", 0, last_version, ""},
    {"teams", no_offset, 0, "MapInfoTeams", 7, last_version, ""},
    {"lighting", no_offset, 0, "MapInfoLighting", 33, last_version, ""},
}};

namespace detail {

struct MapInfo_context {
    MapInfo::params p;
    std::uint32_t version = 0;
};

inline bool parse_MapInfoTag(cursor& c, MapInfoTag& o, [[maybe_unused]] const MapInfo_context& x) {
    if (!c.cstring(o.name, "name", 80)) return false;
    if (!c.scalar(o.field_58, "field_58")) return false;
    if (x.version >= 27u) {
        if (!c.scalar(o.flags, "flags")) return false;
    }
    if (x.version >= 36u) {
        if (!c.scalar(o.field_60, "field_60")) return false;
    }
    return true;
}

inline bool parse_MapInfoCore(cursor& c, MapInfoCore& o, [[maybe_unused]] const MapInfo_context& x) {
    if (x.version >= 24u) {
        if (!c.scalar(o.integrity, "integrity")) return false;
    }
    if (!c.scalar(o.map_width, "map_width")) return false;
    if (o.map_width < 1u || o.map_width > 256u) return c.fail(errc::bad_value, "map_width", 4);
    if (!c.scalar(o.map_height, "map_height")) return false;
    if (o.map_height < 1u || o.map_height > 256u) return c.fail(errc::bad_value, "map_height", 4);
    if (!c.scalar(o.small_preview_type, "small_preview_type")) return false;
    if (o.small_preview_type > 2u) return c.fail(errc::bad_value, "small_preview_type", 4);
    if (o.small_preview_type == 2u) {
        if (!c.cstring(o.small_preview_path, "small_preview_path", 260)) return false;
    }
    if (x.version >= 22u) {
        if (!c.scalar(o.preview_image_type, "preview_image_type")) return false;
        if (o.preview_image_type > 2u) return c.fail(errc::bad_value, "preview_image_type", 4);
    }
    if (x.version >= 22u && o.preview_image_type == 2u) {
        if (!c.cstring(o.preview_image_path, "preview_image_path", 260)) return false;
    }
    if (x.version >= 28u) {
        if (!c.cstring(o.minimap_image_path, "minimap_image_path", 260)) return false;
    }
    if (x.version >= 37u) {
        if (!c.cstring(o.hover_image_path, "hover_image_path", 260)) return false;
    }
    if (x.version >= 29u) {
        if (!c.scalar(o.minimap_res, "minimap_res")) return false;
        if (o.minimap_res < 1u || o.minimap_res > 4u) return c.fail(errc::bad_value, "minimap_res", 4);
    }
    if (x.version >= 11u) {
        if (!c.scalar(o.user_difficulty, "user_difficulty")) return false;
        if (o.user_difficulty > 2u) return c.fail(errc::bad_value, "user_difficulty", 4);
    }
    if (!c.cstring(o.fog_mask_style, "fog_mask_style", 80)) return false;
    if (!c.cstring(o.tile_set, "tile_set", 80)) return false;
    if (x.version <= 4u) {
        std::string skipped;
        if (!c.cstring(skipped, "(skipped)", 80)) return false;
    }
    if (x.version >= 8u && x.version <= 11u) {
        if (!c.scalar(o.bounds_left, "bounds_left")) return false;
    }
    if (x.version >= 8u && x.version <= 11u) {
        if (!c.scalar(o.bounds_bottom, "bounds_bottom")) return false;
    }
    if (x.version >= 8u && x.version <= 11u) {
        if (!c.scalar(o.bounds_right, "bounds_right")) return false;
    }
    if (x.version >= 8u && x.version <= 11u) {
        if (!c.scalar(o.bounds_top, "bounds_top")) return false;
    }
    if (x.version >= 12u) {
        if (!c.scalar(o.bounds_left, "bounds_left")) return false;
        if (o.bounds_left < 0 || o.bounds_left > 256) return c.fail(errc::bad_value, "bounds_left", 4);
    }
    if (x.version >= 12u) {
        if (!c.scalar(o.bounds_bottom, "bounds_bottom")) return false;
        if (o.bounds_bottom < 0 || o.bounds_bottom > 256) return c.fail(errc::bad_value, "bounds_bottom", 4);
    }
    if (x.version >= 12u) {
        if (!c.scalar(o.bounds_right, "bounds_right")) return false;
        if (o.bounds_right < 0 || o.bounds_right > 256) return c.fail(errc::bad_value, "bounds_right", 4);
    }
    if (x.version >= 12u) {
        if (!c.scalar(o.bounds_top, "bounds_top")) return false;
        if (o.bounds_top < 0 || o.bounds_top > 256) return c.fail(errc::bad_value, "bounds_top", 4);
    }
    if (x.version >= 19u) {
        if (!c.scalar(o.base_height, "base_height")) return false;
    }
    if (x.version >= 14u) {
        if (!c.scalar(o.loading_screen_type, "loading_screen_type")) return false;
        if (o.loading_screen_type > 1u) return c.fail(errc::bad_value, "loading_screen_type", 4);
    }
    if (x.version >= 14u) {
        if (!c.cstring(o.loading_image_path, "loading_image_path", 260)) return false;
    }
    if (x.version >= 23u) {
        if (!c.pstring(o.loading_bar_name, "loading_bar_name")) return false;
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_image_scale, "loading_image_scale")) return false;
        if (o.loading_image_scale > 2u) return c.fail(errc::bad_value, "loading_image_scale", 4);
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_text_anchor, "loading_text_anchor")) return false;
        if (o.loading_text_anchor < -1 || o.loading_text_anchor > 8) return c.fail(errc::bad_value, "loading_text_anchor", 4);
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_text_offset_x, "loading_text_offset_x")) return false;
        if (o.loading_text_offset_x < -1600 || o.loading_text_offset_x > 1600) return c.fail(errc::bad_value, "loading_text_offset_x", 4);
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_text_offset_y, "loading_text_offset_y")) return false;
        if (o.loading_text_offset_y < -1200 || o.loading_text_offset_y > 1200) return c.fail(errc::bad_value, "loading_text_offset_y", 4);
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_text_size_x, "loading_text_size_x")) return false;
        if (o.loading_text_size_x < 0 || o.loading_text_size_x > 1600) return c.fail(errc::bad_value, "loading_text_size_x", 4);
    }
    if (x.version >= 20u) {
        if (!c.scalar(o.loading_text_size_y, "loading_text_size_y")) return false;
        if (o.loading_text_size_y < 0 || o.loading_text_size_y > 1200) return c.fail(errc::bad_value, "loading_text_size_y", 4);
    }
    if (x.version >= 14u && x.version <= 16u) {
        if (!c.repeat(3, 1, "(skipped)", [&] {
                std::string skipped;
                return c.cstring(skipped, "(skipped)", 80);
            })) return false;
    }
    if (x.version >= 35u) {
        if (!c.cstring(o.custom_layout_path, "custom_layout_path", 260)) return false;
    }
    if (x.version >= 35u) {
        if (!c.pstring(o.custom_layout_locale_key, "custom_layout_locale_key")) return false;
    }
    if (x.version >= 39u) {
        if (!c.pstring(o.str_27, "str_27")) return false;
    }
    if (x.version >= 18u) {
        if (!c.scalar(o.game_options_flags, "game_options_flags")) return false;
    }
    if (x.version >= 21u) {
        if (!c.scalar(o.field_80c, "field_80c")) return false;
        if (o.field_80c < -1 || o.field_80c > 1) return c.fail(errc::bad_value, "field_80c", 4);
    }
    if (x.version >= 30u) {
        if (!c.scalar(o.publish_mode, "publish_mode")) return false;
        if (o.publish_mode > 2u) return c.fail(errc::bad_value, "publish_mode", 4);
    }
    if (x.version >= 32u) {
        if (!c.scalar(o.light_scale, "light_scale")) return false;
    }
    if (x.version >= 25u) {
        if (!c.scalar(o.field_818, "field_818")) return false;
    }
    if (x.version >= 25u) {
        if (!c.scalar(o.field_81c, "field_81c")) return false;
    }
    if (x.version >= 31u) {
        if (!c.scalar(o.default_observed_player, "default_observed_player")) return false;
    }
    if (x.version >= 26u) {
        if (!c.scalar(o.tag_count, "tag_count")) return false;
        if (o.tag_count > 999u) return c.fail(errc::bad_value, "tag_count", 4);
    }
    if (x.version >= 26u) {
        if (!c.repeat(o.tag_count, 5, "tags", [&] {
                return parse_MapInfoTag(c, o.tags.emplace_back(), x);
            })) return false;
    }
    if (x.version >= 38u) {
        if (!c.pstring(o.loading_music_path, "loading_music_path")) return false;
    }
    return true;
}

inline bool parse_MapInfoPlayer(cursor& c, MapInfoPlayer& o, [[maybe_unused]] const MapInfo_context& x) {
    if (!c.scalar(o.player_id, "player_id")) return false;
    if (!c.scalar(o.control_type, "control_type")) return false;
    if (o.control_type > 4u) return c.fail(errc::bad_value, "control_type", 4);
    if (x.version <= 16u) {
        if (!c.cstring(o.name, "name", 80)) return false;
    }
    if (x.version <= 9u) {
        if (!c.skip(4, "(skipped)")) return false;
    }
    if (x.version >= 10u && x.version <= 12u) {
        if (!c.scalar(o.color_mask, "color_mask")) return false;
    }
    if (x.version >= 13u) {
        if (!c.scalar(o.color_index, "color_index")) return false;
    }
    if (!c.cstring(o.races, "races", 256)) return false;
    if (!c.scalar(o.field_170, "field_170")) return false;
    if (x.version >= 6u) {
        if (!c.scalar(o.start_loc, "start_loc")) return false;
    }
    if (x.version >= 15u) {
        if (!c.scalar(o.ai_difficulty, "ai_difficulty")) return false;
    }
    if (x.version >= 16u) {
        if (!c.cstring(o.decal, "decal", 40)) return false;
    }
    return true;
}

inline bool parse_PairBits(cursor& c, PairBits& o, [[maybe_unused]] const MapInfo_context& x) {
    if (!c.scalar(o.size, "size")) return false;
    if (o.size > 256u) return c.fail(errc::bad_value, "size", 4);
    if (!c.scalar(o.bit_count, "bit_count")) return false;
    if (o.bit_count > 65536u) return c.fail(errc::bad_value, "bit_count", 4);
    if (o.bit_count != 0u) {
        if (!c.array(o.bits, ceil_div(safe_count(o.bit_count), 8), "bits")) return false;
    }
    if (o.bit_count == 0u) {
        if (!c.array(o.bits, ceil_div(safe_count(o.size) * (safe_count(o.size) + 1), 16), "bits")) return false;
    }
    return true;
}

inline bool parse_MapInfoTeam(cursor& c, MapInfoTeam& o, [[maybe_unused]] const MapInfo_context& x) {
    if (x.version <= 16u) {
        if (!c.cstring(o.name, "name", 80)) return false;
    }
    if (!c.scalar(o.member_mask, "member_mask")) return false;
    return true;
}

inline bool parse_MapInfoTeams(cursor& c, MapInfoTeams& o, [[maybe_unused]] const MapInfo_context& x) {
    if (!c.scalar(o.start_loc_count, "start_loc_count")) return false;
    if (o.start_loc_count > 256u) return c.fail(errc::bad_value, "start_loc_count", 4);
    if (!c.scalars(o.start_loc_ids, o.start_loc_count, "start_loc_ids")) return false;
    if (!parse_PairBits(c, o.alliance_flags, x)) return false;
    if (!c.scalar(o.team_slot_count, "team_slot_count")) return false;
    if (o.team_slot_count > 256u) return c.fail(errc::bad_value, "team_slot_count", 4);
    if (!c.scalars(o.team_slot_ids, o.team_slot_count, "team_slot_ids")) return false;
    if (!c.scalar(o.team_count, "team_count")) return false;
    if (o.team_count > 255u) return c.fail(errc::bad_value, "team_count", 4);
    if (!c.repeat(o.team_count, 4, "teams", [&] {
            return parse_MapInfoTeam(c, o.teams.emplace_back(), x);
        })) return false;
    if (!parse_PairBits(c, o.enemy_flags, x)) return false;
    return true;
}

inline bool parse_MapInfoLighting(cursor& c, MapInfoLighting& o, [[maybe_unused]] const MapInfo_context& x) {
    if (!c.scalar(o.lighting_type, "lighting_type")) return false;
    if (o.lighting_type > 3u) return c.fail(errc::bad_value, "lighting_type", 4);
    if (o.lighting_type == 1u) {
        if (!c.scalar(o.lighting_param1, "lighting_param1")) return false;
        if (o.lighting_param1 < 0 || o.lighting_param1 > 2) return c.fail(errc::bad_value, "lighting_param1", 4);
    }
    if (o.lighting_type == 1u) {
        if (!c.scalar(o.lighting_param2, "lighting_param2")) return false;
        if (o.lighting_param2 < 0 || o.lighting_param2 > 2) return c.fail(errc::bad_value, "lighting_param2", 4);
    }
    if (o.lighting_type == 2u) {
        if (!c.scalar(o.lighting_preset, "lighting_preset")) return false;
        if (o.lighting_preset > 3u) return c.fail(errc::bad_value, "lighting_preset", 4);
    }
    if (o.lighting_type == 3u) {
        if (!c.scalar(o.lighting_mode, "lighting_mode")) return false;
        if (o.lighting_mode > 1u) return c.fail(errc::bad_value, "lighting_mode", 4);
    }
    if (o.lighting_type == 3u) {
        if (!c.scalar(o.lighting_value, "lighting_value")) return false;
        if (o.lighting_value > 8u) return c.fail(errc::bad_value, "lighting_value", 4);
    }
    if (x.version >= 34u) {
        if (!c.scalar(o.camera_type, "camera_type")) return false;
        if (o.camera_type > 2u) return c.fail(errc::bad_value, "camera_type", 4);
    }
    if (!c.scalar(o.camera_left, "camera_left")) return false;
    if (o.camera_left < -512 || o.camera_left > 512) return c.fail(errc::bad_value, "camera_left", 4);
    if (!c.scalar(o.camera_bottom, "camera_bottom")) return false;
    if (o.camera_bottom < -512 || o.camera_bottom > 512) return c.fail(errc::bad_value, "camera_bottom", 4);
    if (!c.scalar(o.camera_right, "camera_right")) return false;
    if (o.camera_right < -512 || o.camera_right > 512) return c.fail(errc::bad_value, "camera_right", 4);
    if (!c.scalar(o.camera_top, "camera_top")) return false;
    if (o.camera_top < -512 || o.camera_top > 512) return c.fail(errc::bad_value, "camera_top", 4);
    return true;
}

inline bool parse_MapInfo(cursor& c, MapInfo& o, [[maybe_unused]] MapInfo_context& x) {
    if (!c.scalar(o.magic, "magic")) return false;
    if (o.magic != 0x4D617049u) return c.fail(errc::bad_magic, "magic", 4);
    if (!c.scalar(o.format_version, "format_version")) return false;
    x.version = o.format_version;
    if (x.version < 4u || x.version > 39u) return c.fail(errc::bad_version, "version", 4);
    if (!parse_MapInfoCore(c, o.core, x)) return false;
    if (!c.scalar(o.player_count, "player_count")) return false;
    if (o.player_count > 16u) return c.fail(errc::bad_value, "player_count", 4);
    if (!c.repeat(o.player_count, 15, "players", [&] {
            return parse_MapInfoPlayer(c, o.players.emplace_back(), x);
        })) return false;
    if (x.version >= 7u) {
        if (!parse_MapInfoTeams(c, o.teams, x)) return false;
    }
    if (x.version >= 33u) {
        if (!parse_MapInfoLighting(c, o.lighting, x)) return false;
    }
    return true;
}

}  // namespace detail

inline bool parse(cursor& c, MapInfo& o, const MapInfo::params& p) {
    o = {};  // nothing stays from an earlier use of the object
    detail::MapInfo_context x{p};
    return detail::parse_MapInfo(c, o, x);
}

}  // namespace sc2::format
