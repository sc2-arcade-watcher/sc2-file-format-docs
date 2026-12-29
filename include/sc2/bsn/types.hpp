// SPDX-License-Identifier: MIT
// The types of the Battle.net files .s2gs, .s2mh, .s2mi and .s2qh, from the message schema of client build 96921.
// Generated; do not edit. Names follow the schema: m_playerList is player_list. `schema<T>` below holds the original names, tags and limits.
#pragma once
#include "decode.hpp"

namespace sc2 {

namespace bsn::S2Map {

struct Handle {
    field<std::uint32_t> id;
    field<std::uint32_t> version;
};

enum class LinkEntryType : std::uint8_t {
    primary = 0,
    optional = 1,
    dependency = 2,
};

struct LinkEntry {
    field<Handle> handle;
    field<LinkEntryType> type;
};

struct Link {
    field<std::uint8_t> variant_index;
    field<fourcc> speed;
    field<std::vector<LinkEntry>> extra_entries;
};
}

namespace bsn::S2Master {

struct InstanceHandle {
    field<std::uint32_t> instance_id;
    field<std::uint32_t> server_label;
    field<std::int32_t> server_epoch;
};
}

namespace bsn::Attribute {

enum class Scope : std::uint8_t {
    slot1 = 0,
    slot2 = 1,
    slot3 = 2,
    slot4 = 3,
    slot5 = 4,
    slot6 = 5,
    slot7 = 6,
    slot8 = 7,
    slot9 = 8,
    slot10 = 9,
    slot11 = 10,
    slot12 = 11,
    slot13 = 12,
    slot14 = 13,
    slot15 = 14,
    slot16 = 15,
    max_slot = 15,
    num_slots = 16,
    num_unusable_slots = 0,
    game = 20,
    slot = 21,
    none = 22,
};
}

namespace bsn::Toon {

struct Handle {
    field<std::uint8_t> region;
    field<fourcc> program_id;
    field<std::uint32_t> realm;
    field<std::uint64_t> id;
};
}

namespace bsn::Profile {

struct RecordAddress {
    field<std::uint32_t> label;
    field<std::uint64_t> id;
};
}

namespace bsn::Result {

struct PlayerObjectType_Player {
    field<bsn::Toon::Handle> toon_handle;
    field<bsn::Profile::RecordAddress> toon_profile_address;
};

struct PlayerObjectType {
    std::int64_t tag{-1};
    std::variant<std::monostate, PlayerObjectType_Player, bool, bool> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const PlayerObjectType_Player* as_player() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const bool* as_computer() const noexcept { return std::get_if<2>(&value); }
    [[nodiscard]] const bool* as_empty() const noexcept { return std::get_if<3>(&value); }
};

struct PlayerObject {
    field<bsn::Attribute::Scope> scope;
    field<PlayerObjectType> player_object_type;
};
}

namespace bsn::S2Game {

enum class PlayerResultCode : std::uint8_t {
    win = 0,
    loss = 1,
    tie = 2,
    undecided = 3,
    bailer = 4,
    disagree = 5,
    watcher = 6,
    leaver = 7,
};
}

namespace bsn::S2Game::Summary {

struct ParticipantRole {
    field<bsn::S2Game::PlayerResultCode> result_code;
};

struct Role {
    std::int64_t tag{-1};
    std::variant<std::monostate, ParticipantRole, null> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const ParticipantRole* as_participant() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const null* as_watcher() const noexcept { return std::get_if<2>(&value); }
};

struct PlayerData_Game_GameSC2 {
    field<fourcc> actual_race;
    field<fourcc> commander;
};

struct PlayerData_Game_GameHero {
    field<fourcc> hero;
    field<fourcc> skin;
    field<std::uint32_t> gold_count_deprecated;
    field<fourcc> mount;
};

struct PlayerData_Game {
    std::int64_t tag{-1};
    std::variant<std::monostate, PlayerData_Game_GameSC2, PlayerData_Game_GameHero> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const PlayerData_Game_GameSC2* as_game_sc2() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const PlayerData_Game_GameHero* as_game_hero() const noexcept { return std::get_if<2>(&value); }
};

struct PlayerData {
    field<bsn::Result::PlayerObject> player_object;
    field<Role> role;
    field<fourcc> actual_race;
    field<PlayerData_Game> game;
};
}

namespace bsn::Attribute {

struct DefinitionHandle {
    field<std::uint32_t> name_space;
    field<std::uint32_t> id;
};

struct LocalizedString {
    field<std::uint32_t> color_hint;
    field<std::uint8_t> file_index;
    field<std::uint16_t> id;
};

struct ArtId {
    field<std::uint8_t> visual_file_index;
    field<std::uint16_t> top;
    field<std::uint16_t> left;
    field<std::uint16_t> height;
    field<std::uint16_t> width;
};

struct Visual {
    field<LocalizedString> text;
    field<LocalizedString> tip;
    field<ArtId> art;
};

struct Requirement {
    field<std::string> attribute_value;
};

struct Entry {
    field<fourcc> code;
    field<Visual> visual;
    field<std::vector<Requirement>> requirements;
};

struct Address {
    field<Scope> scope;
    field<DefinitionHandle> definition_handle;
};

struct Parent {
    field<Address> address;
    field<std::vector<fourcc>> set;
};

enum class Arbitration : std::uint8_t {
    none = 0,
    fcfs = 1,
};

enum class Visibility : std::uint8_t {
    no_one = 0,
    self = 1,
    special = 2,
    everyone = 3,
};

enum class Access : std::uint8_t {
    no_one = 0,
    self = 1,
    special = 2,
    everyone = 3,
};

struct NearInstance {
    field<std::uint16_t> index;
    field<bool> baked;
};

struct NearInstanceList {
    std::int64_t tag{-1};
    std::variant<std::monostate, NearInstance, std::vector<NearInstance>> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const NearInstance* as_game() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const std::vector<NearInstance>* as_slot() const noexcept { return std::get_if<2>(&value); }
};

struct Definition {
    field<DefinitionHandle> handle;
    field<std::vector<Entry>> table;
    field<Visual> visual;
    field<std::vector<Parent>> parents;
    field<Arbitration> arbitration;
    field<Visibility> visibility;
    field<Access> access;
    field<std::uint32_t> flags;
    field<NearInstanceList> defaults;
    field<std::uint16_t> sort_order;
};

struct Instance {
    field<DefinitionHandle> definition_handle;
    field<NearInstanceList> data;
};

struct LocaleTableEntry {
    field<fourcc> locale;
    field<std::vector<std::array<std::byte, 40>>> string_file_table;
};

struct VisibilityOverride {
    field<DefinitionHandle> handle;
    field<bool> hidden;
};

struct IndexRestriction_Data_AllSlots {
    field<bit_array> by_index;
};

struct IndexRestriction_Data_PerSlot {
    field<std::vector<bit_array>> by_slot;
};

struct IndexRestriction_Data {
    std::int64_t tag{-1};
    std::variant<std::monostate, IndexRestriction_Data_AllSlots, IndexRestriction_Data_PerSlot> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const IndexRestriction_Data_AllSlots* as_all_slots() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const IndexRestriction_Data_PerSlot* as_per_slot() const noexcept { return std::get_if<2>(&value); }
};

struct IndexRestriction {
    field<DefinitionHandle> handle;
    field<IndexRestriction_Data> data;
};
}

namespace bsn::Permission {

struct Handle {
    field<fourcc> scope;
    field<std::uint64_t> id;
};
}

namespace bsn::Attribute {

struct PermissionRestriction {
    field<DefinitionHandle> handle;
    field<bit_array> indexes;
    field<std::vector<bsn::Permission::Handle>> required_permissions;
};

struct WorkingSet {
    field<LocalizedString> name;
    field<LocalizedString> description;
    field<ArtId> thumbnail;
    field<ArtId> big_map;
    field<std::uint8_t> max_players;
    field<Scope> special_scope;
    field<std::vector<Instance>> instances;
    field<std::vector<std::array<std::byte, 40>>> visual_files;
    field<std::vector<LocaleTableEntry>> locales;
    field<std::vector<VisibilityOverride>> visibility_overrides;
    field<std::vector<IndexRestriction>> index_restrictions;
    field<std::vector<PermissionRestriction>> permission_restrictions;
};
}

namespace bsn::S2Game::Summary {

struct RoundData {
    field<fourcc> winning_team_code;
    field<std::vector<std::optional<fourcc>>> player_heroes;
};

struct Data {
    field<bsn::S2Map::Link> map_link;
    field<std::array<std::byte, 40>> replay_cache_handle;
    field<bsn::S2Master::InstanceHandle> instance_handle;
    field<std::vector<PlayerData>> player_list;
    field<std::array<std::byte, 4>> seed;
    field<std::vector<bsn::Attribute::Definition>> definition_list;
    field<bsn::Attribute::WorkingSet> working_set;
    field<std::int32_t> simulation_time;
    field<std::int32_t> end_time;
    field<std::array<std::byte, 40>> results_cache_handle;
    field<std::vector<RoundData>> round_list;
};
}

namespace bsn::Result {

struct Container {
    field<bsn::Attribute::DefinitionHandle> handle;
    field<std::uint32_t> order_hint;
};

enum class Form : std::uint8_t {
    score_template = 0,
    summary_template = 1,
    heading = 2,
    value = 3,
    event = 4,
    build_order_template = 5,
    comment = 6,
    comment_template = 7,
    current_ladder_template = 8,
    value_pane_4_template = 9,
    graph_template = 10,
    callout_template = 11,
    experience_template = 12,
    performance_template = 13,
    ladder_template = 14,
};

struct Definition {
    field<std::string> name;
    field<bsn::Attribute::DefinitionHandle> handle;
    field<bsn::Attribute::Visual> visual;
    field<std::vector<Container>> containers;
    field<Form> form;
    field<std::uint32_t> flags;
    field<std::uint64_t> achievement;
    field<fourcc> performance_measure;
    field<fourcc> specific_hero;
    field<fourcc> unique_tag;
};

struct DefinitionListContainer {
    field<std::vector<Definition>> definition_list;
};

struct PlayerListContainer {
    field<std::vector<PlayerObject>> player_list;
};

struct Value {
    field<std::uint32_t> value;
    field<std::uint32_t> max_value;
    field<std::int32_t> time;
};

struct Instance {
    field<bsn::Attribute::DefinitionHandle> handle;
    field<std::vector<std::vector<Value>>> values;
};

struct InstanceListContainer {
    field<std::vector<Instance>> instance_list;
};
}

namespace bsn::S2Map {

struct MapSize {
    field<std::uint16_t> horizontal;
    field<std::uint16_t> vertical;
};

struct VariantId {
    field<std::uint8_t> category;
    field<std::uint8_t> mode;
};
}

namespace bsn::Attribute {

struct DefinitionLock {
    field<DefinitionHandle> handle;
    field<bit_array> locked_scopes;
};
}

namespace bsn::S2Map {

struct PremiumVariantInfo {
    field<std::uint64_t> license;
};

struct VariantInfo {
    field<VariantId> variant_id;
    field<bsn::Attribute::LocalizedString> category_name;
    field<bsn::Attribute::LocalizedString> mode_name;
    field<bsn::Attribute::LocalizedString> category_description;
    field<bsn::Attribute::LocalizedString> mode_description;
    field<bsn::Attribute::Visual> visual;
    field<std::vector<bsn::Attribute::Instance>> instances;
    field<std::vector<bsn::Attribute::DefinitionLock>> locked_attributes;
    field<std::uint8_t> max_team_size;
    field<std::vector<bsn::Attribute::VisibilityOverride>> visibility_overrides;
    field<std::vector<bsn::Attribute::IndexRestriction>> instance_restrictions;
    field<std::vector<fourcc>> achievement_tags;
    field<std::uint8_t> max_human_players;
    field<std::uint8_t> max_open_slots;
    field<PremiumVariantInfo> premium_info;
    field<std::vector<bsn::Attribute::LocalizedString>> team_names;
};

struct Screenshot {
    field<bsn::Attribute::ArtId> picture;
    field<bsn::Attribute::LocalizedString> caption;
};

enum class SectionType : std::uint8_t {
    bulleted_list = 0,
    numbered_list = 1,
    no_list = 2,
};

struct SectionHeader {
    field<bsn::Attribute::LocalizedString> title;
    field<std::uint32_t> start_offset;
    field<SectionType> list_type;
    field<bsn::Attribute::LocalizedString> subtitle;
};

struct ArcadeDataSection {
    field<std::vector<SectionHeader>> headers;
    field<std::vector<bsn::Attribute::LocalizedString>> section_data;
};

struct ShortLink {
    field<std::uint8_t> variant_index;
    field<fourcc> speed;
    field<std::vector<LinkEntry>> entries;
};

struct ArcadeGameInfo {
    field<std::vector<std::array<std::byte, 40>>> visualization_files;
    field<std::vector<bsn::Attribute::LocaleTableEntry>> localization_files;
    field<std::vector<Screenshot>> game_info_screenshots;
    field<std::vector<Screenshot>> how_to_play_screenshots;
    field<ArcadeDataSection> how_to_play_sections;
    field<ArcadeDataSection> patch_note_sections;
    field<bsn::Attribute::ArtId> map_icon;
    field<ShortLink> tutorial_link;
    field<std::vector<fourcc>> matchmaker_tags;
    field<bsn::Attribute::LocalizedString> website;
};

struct BnetHeader {
    field<Handle> handle;
    field<std::string> name;
    field<std::array<std::byte, 40>> archive_cache_handle;
    field<std::uint32_t> map_namespace;
    field<bsn::Attribute::WorkingSet> working_set;
    field<std::vector<bsn::Attribute::Definition>> definitions;
    field<std::vector<bsn::Result::Definition>> result_definitions;
    field<std::vector<bsn::Attribute::LocaleTableEntry>> locales;
    field<MapSize> size;
    field<bsn::Attribute::LocalizedString> tileset;
    field<std::uint8_t> default_variant_index;
    field<std::vector<VariantInfo>> variants;
    field<std::vector<Handle>> extra_dependencies;
    field<bool> add_default_permissions;
    field<std::vector<bsn::Permission::Handle>> relevant_permissions;
    field<std::vector<bsn::Permission::Handle>> required_permissions;
    field<std::vector<fourcc>> labels;
    field<ArcadeGameInfo> arcade_data;
    field<bool> add_multi_mod;
    field<std::vector<std::string>> resource_list;
};

struct GameHeader {
    field<bool> dummy;
};

struct Header {
    field<BnetHeader> bnet;
    field<GameHeader> game;
};
}

namespace bsn::Toon {

struct FullName {
    field<std::uint8_t> region;
    field<fourcc> program_id;
    field<std::uint32_t> realm;
    field<std::string> name;
};
}

namespace bsn::S2Map {

struct InfoBase {
    field<Handle> handle;
    field<std::array<std::byte, 40>> header_cache_handle;
    field<std::int32_t> upload_time;
    field<bool> is_linked;
    field<bool> is_locked;
    field<bool> is_private;
    field<std::uint32_t> map_size;
    field<std::string> name;
    field<bsn::Profile::RecordAddress> profile_record_address;
    field<bool> is_mod;
    field<bsn::Toon::FullName> author_toon_name;
    field<bool> is_latest_version;
    field<fourcc> main_locale;
    field<bsn::Toon::Handle> author_toon_handle;
    field<bool> is_skip_initial_download;
    field<std::int32_t> created_time;
    field<std::vector<fourcc>> labels;
    field<bool> is_melee;
    field<bool> is_cluster;
    field<std::uint32_t> cluster_parent;
    field<std::vector<std::uint32_t>> cluster_children;
    field<bool> is_hidden_lobby;
    field<bool> is_extension_mod;
    field<std::uint8_t> transition_id;
    field<std::int32_t> last_publish_time;
    field<std::int32_t> first_public_publish_time;
    field<bool> is_approved;
    field<bool> is_under_moderation;
};

struct Info {
    field<InfoBase> info_base;
    // Tag 1 is not exposed: it can hold the real name of a person. It is skipped and listed in `unknown`.
};
}

namespace bsn::MatchMaker {

struct JitterOptions {
    field<std::uint8_t> proportion;
    field<float> distance;
    field<float> cutoff;
};

struct TournamentSettings {
    field<std::uint16_t> max_entrants;
    field<std::uint16_t> max_entrants_per_group;
    field<std::uint16_t> max_group_selection;
    field<std::uint8_t> group_match_number_games;
    field<std::uint8_t> bracket_match_number_games;
    field<std::uint8_t> bracket_match_final_number_games;
    field<std::uint8_t> points_win;
    field<std::uint8_t> points_draw;
    field<std::int32_t> entrant_registration_seconds;
    field<std::int32_t> entrant_lock_seconds;
    field<std::int32_t> group_play_seconds;
    field<std::int32_t> group_lock_seconds;
    field<std::int32_t> bracket_play_seconds;
    field<std::int32_t> bracket_lock_seconds;
    field<std::int32_t> wait_group_entrant_seconds;
    field<std::int32_t> wait_group_result_seconds;
    field<std::int32_t> wait_bracket_entrant_seconds;
    field<std::int32_t> wait_bracket_result_seconds;
    field<std::uint16_t> min_entrants;
    field<std::int32_t> wait_for_registration_seconds;
    field<std::uint8_t> group_stage_elimination_count;
    field<std::uint32_t> first_place_trophy_definition_id;
    field<std::uint32_t> second_place_trophy_definition_id;
    field<std::int32_t> portal_total_registration_seconds;
    field<std::int32_t> portal_confirm_registration_seconds;
    field<std::int32_t> wait_final_round_result_seconds;
};

struct Key {
    field<std::uint8_t> region;
    field<fourcc> program_id;
    field<std::uint32_t> id;
};

struct TournamentConfig {
    field<bool> is_enabled;
    field<TournamentSettings> settings;
    field<std::uint16_t> game_duration_index;
    field<Key> ladder_queue;
    field<std::uint16_t> final_round_game_duration_index;
};

struct AllowedGroupType {
    field<std::uint8_t> group_size;
};
}

namespace bsn::MapRotation {

struct Map {
    field<bsn::S2Map::ShortLink> link;
    field<bsn::S2Map::LinkEntry> description;
};

struct HeroesBrawlInfo {
    field<std::uint64_t> weekly_reward_achv_id;
    field<std::uint64_t> weekly_reward_crit_id;
};

struct Interval {
    field<std::int32_t> start;
    field<std::int32_t> finish;
    field<std::vector<Map>> maps;
    field<fourcc> map_group_id;
    field<HeroesBrawlInfo> heroes_brawl_info;
};

struct Settings {
    field<bool> enabled;
    field<std::vector<Interval>> rotations;
};
}

namespace bsn::MatchMaker {

struct CutoffList {
    field<std::uint32_t> meta_release;
    field<std::int32_t> mmr_expansion_start_secs;
    field<std::int32_t> mmr_expansion_end_secs;
    field<std::int32_t> mmr_expansion_blowout_secs;
    field<std::uint32_t> mmr_cdf_distance_max_start;
    field<std::uint32_t> mmr_cdf_distance_max_end;
    field<std::uint32_t> gather_count_minimum;
    field<std::uint32_t> gather_count_maximum;
    field<std::uint32_t> extra_hold_count_maximum;
    field<std::int32_t> hold_expand_start_secs;
    field<std::int32_t> hold_expand_end_secs;
    field<std::int32_t> batch_time_limit_secs;
    field<std::uint32_t> single_game_time_limit_ms;
    field<std::int32_t> party_size_check_end_secs;
    field<std::int32_t> win_rate_check_end_secs;
    field<std::uint32_t> meta_consideration_count;
    field<std::uint32_t> acceptable_individual_winrate_diff;
    field<std::uint32_t> acceptable_game_winrate_diff;
    field<std::uint32_t> max_holds_per_focus_party;
    field<std::uint32_t> mmr_clamp_value;
};

struct GameCountRuleConfig {
    field<std::uint32_t> ratio_numerator;
    field<std::uint32_t> ratio_denominator;
    field<std::uint32_t> graduation;
    field<std::uint32_t> floor;
    field<std::int32_t> expand_begin_secs;
    field<std::int32_t> expand_end_secs;
};

struct RankDifferenceRuleConfig {
    field<std::uint32_t> max_difference_start;
    field<std::uint32_t> max_difference_end;
    field<std::int32_t> expansion_start_secs;
    field<std::int32_t> expansion_end_secs;
    field<std::int32_t> exempt_secs;
};

struct AIDifficultyConfig {
    field<std::int32_t> expand_difference_interval_secs;
};

struct AlliedCommanderSettings {
    field<std::uint32_t> min_commander_level;
};

struct OptimizerConfig {
    field<std::uint32_t> max_time_in_queue;
    field<std::uint32_t> max_time_in_leaver_queue;
    field<float> disable_preferred_game_site_above_mmr_value;
    field<float> reservation_pad_multiplier;
    field<float> required_percent_of_reservation;
    field<std::uint32_t> max_legal_latency;
    field<std::uint32_t> max_latency_without_penalty;
    field<std::uint32_t> max_time_for_latency_penalty;
    field<std::int64_t> coeff_hidden_rating_scalar;
    field<std::int64_t> coeff_hidden_uncertainty_scalar;
    field<std::int64_t> coeff_rating_spread_quadratic_divisor;
    field<std::int64_t> coeff_rating_spread_max;
    field<std::int64_t> coeff_uncertainty_spread_max;
    field<std::int64_t> coeff_rating_variance_spread_quadratic_divisor;
    field<std::int64_t> coeff_rating_variance_spread_max;
    field<std::int64_t> coeff_in_game_base;
    field<std::int64_t> coeff_in_game_stacking_bonus_per_second;
    field<std::int64_t> coeff_in_game_stacking_bonus_max;
    field<std::int64_t> coeff_illegal_game;
    field<std::int64_t> weight_linear_utility;
    field<std::int64_t> weight_normalized_utility;
    field<float> self_evaluation_map_new;
    field<float> self_evaluation_map_trainee;
    field<float> self_evaluation_map_experienced;
    field<float> self_evaluation_map_expert;
    field<float> self_evaluation_map_unanswered;
};

struct HeaderBase {
    field<std::vector<bsn::Attribute::LocaleTableEntry>> locales;
    field<std::vector<std::array<std::byte, 40>>> visual_files;
    field<bsn::Attribute::LocalizedString> name;
    field<bsn::Attribute::LocalizedString> short_name;
    field<bsn::Attribute::LocalizedString> description;
    field<bsn::Attribute::ArtId> icon;
    field<std::uint8_t> team_size;
    field<std::uint8_t> team_count;
    field<std::uint8_t> computer_team_count;
    field<fourcc> premade_teams_attribute;
    field<std::uint8_t> ui_sort_order;
    field<std::vector<bsn::Attribute::DefinitionHandle>> definition_handle_list;
    field<std::vector<fourcc>> tags;
    field<std::vector<bsn::Permission::Handle>> required_permissions;
    field<bool> active;
    field<bool> is_counts_toward_popularity;
    field<bool> allows_arranged_teams;
    field<JitterOptions> jitter_options;
    field<float> min_variance;
    field<float> initial_variance;
    field<std::vector<std::uint32_t>> required_unlocks;
    field<bool> allow_leavers;
    field<bool> count_leavers;
    field<bool> decrement_leave_count;
    field<std::vector<bsn::Attribute::DefinitionHandle>> draft_definition_handle_list;
    field<TournamentConfig> tournament_config;
    field<std::vector<AllowedGroupType>> allowed_group_type_list;
    field<bsn::MapRotation::Settings> map_rotation_settings;
    field<CutoffList> cutoffs;
    field<GameCountRuleConfig> game_count_rule_config;
    field<RankDifferenceRuleConfig> rank_difference_rule_config;
    field<AIDifficultyConfig> ai_difficulty_rule_config;
    field<AlliedCommanderSettings> allied_commander_settings;
    field<std::uint8_t> party_league_difference_max;
    field<std::vector<std::uint64_t>> forbidden_licenses;
    field<OptimizerConfig> optimizer_config;
};

struct Handle {
    field<std::uint8_t> region;
    field<fourcc> program_id;
    field<std::uint32_t> id;
    field<std::uint16_t> version;
};
}

namespace bsn::Attribute {

struct DeltaRequest_NewSpecialScope {
    field<Scope> scope;
};

struct DeltaRequest_NewInstance {
    field<Address> address;
    field<fourcc> code;
};

struct DeltaRequest {
    std::int64_t tag{-1};
    std::variant<std::monostate, DeltaRequest_NewSpecialScope, null, DeltaRequest_NewInstance> value;  // monostate: no choice read, or an unknown tag
    [[nodiscard]] const DeltaRequest_NewSpecialScope* as_new_special_scope() const noexcept { return std::get_if<1>(&value); }
    [[nodiscard]] const null* as_new_max_players() const noexcept { return std::get_if<2>(&value); }
    [[nodiscard]] const DeltaRequest_NewInstance* as_new_instance() const noexcept { return std::get_if<3>(&value); }
};
}

namespace bsn::MatchMaker {

struct MapSpec {
    field<bsn::S2Map::Link> link;
    field<std::vector<bsn::Attribute::DeltaRequest>> deltas;
};

struct Header {
    field<HeaderBase> header_base;
    field<Handle> handle;
    field<std::vector<MapSpec>> maps;
};
}

namespace bsn {

template <> struct schema<bsn::S2Map::Handle> {
    static constexpr std::string_view name = "Battlenet::S2Map::Handle";
    using members = list<
        member<0, &bsn::S2Map::Handle::id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::S2Map::Handle::version, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_id", "m_version"};
};

template <> struct schema<bsn::S2Map::LinkEntryType> {
    static constexpr std::string_view name = "Battlenet::S2Map::LinkEntryType::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 3> values{{
        {0, "PRIMARY"},
        {1, "OPTIONAL"},
        {2, "DEPENDENCY"},
    }};
};

template <> struct schema<bsn::S2Map::LinkEntry> {
    static constexpr std::string_view name = "Battlenet::S2Map::LinkEntry";
    using members = list<
        member<0, &bsn::S2Map::LinkEntry::handle, record<bsn::S2Map::Handle>>,
        member<1, &bsn::S2Map::LinkEntry::type, integer<bsn::S2Map::LinkEntryType, std::uint8_t{0u}, std::uint8_t{15u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_type"};
};

template <> struct schema<bsn::S2Map::Link> {
    static constexpr std::string_view name = "Battlenet::S2Map::Link";
    using members = list<
        member<0, &bsn::S2Map::Link::variant_index, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{32u}>>,
        member<1, &bsn::S2Map::Link::speed, four>,
        member<3, &bsn::S2Map::Link::extra_entries, array<0, 32, record<bsn::S2Map::LinkEntry>>>>;
    static constexpr std::array<std::string_view, 3> names{"m_variantIndex", "m_speed", "m_extraEntries"};
};

template <> struct schema<bsn::S2Master::InstanceHandle> {
    static constexpr std::string_view name = "Battlenet::S2Master::InstanceHandle";
    using members = list<
        member<0, &bsn::S2Master::InstanceHandle::instance_id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::S2Master::InstanceHandle::server_label, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<2, &bsn::S2Master::InstanceHandle::server_epoch, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 3> names{"m_instanceId", "m_serverLabel", "m_serverEpoch"};
};

template <> struct schema<bsn::Attribute::Scope> {
    static constexpr std::string_view name = "Battlenet::Attribute::Scope::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 20> values{{
        {0, "SLOT1"},
        {1, "SLOT2"},
        {2, "SLOT3"},
        {3, "SLOT4"},
        {4, "SLOT5"},
        {5, "SLOT6"},
        {6, "SLOT7"},
        {7, "SLOT8"},
        {8, "SLOT9"},
        {9, "SLOT10"},
        {10, "SLOT11"},
        {11, "SLOT12"},
        {12, "SLOT13"},
        {13, "SLOT14"},
        {14, "SLOT15"},
        {15, "SLOT16"},
        {16, "NUM_SLOTS"},
        {20, "GAME"},
        {21, "SLOT"},
        {22, "NONE"},
    }};
};

template <> struct schema<bsn::Toon::Handle> {
    static constexpr std::string_view name = "Battlenet::Toon::Handle";
    using members = list<
        member<0, &bsn::Toon::Handle::region, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<1, &bsn::Toon::Handle::program_id, four>,
        member<2, &bsn::Toon::Handle::realm, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<3, &bsn::Toon::Handle::id, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>;
    static constexpr std::array<std::string_view, 4> names{"m_region", "m_programId", "m_realm", "m_id"};
};

template <> struct schema<bsn::Profile::RecordAddress> {
    static constexpr std::string_view name = "Battlenet::Profile::RecordAddress";
    using members = list<
        member<0, &bsn::Profile::RecordAddress::label, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::Profile::RecordAddress::id, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_label", "m_id"};
};

template <> struct schema<bsn::Result::PlayerObjectType_Player> {
    static constexpr std::string_view name = "Battlenet::Result::PlayerObjectType::Player";
    using members = list<
        member<0, &bsn::Result::PlayerObjectType_Player::toon_handle, record<bsn::Toon::Handle>>,
        member<1, &bsn::Result::PlayerObjectType_Player::toon_profile_address, optional<record<bsn::Profile::RecordAddress>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_toonHandle", "m_toonProfileAddress"};
};

template <> struct schema<bsn::Result::PlayerObjectType> {
    static constexpr std::string_view name = "Battlenet::Result::PlayerObjectType";
    using members = list<
        variant<0, record<bsn::Result::PlayerObjectType_Player>>,
        variant<1, boolean>,
        variant<2, boolean>>;
    static constexpr std::array<std::string_view, 3> names{"Player", "Computer", "Empty"};
};

template <> struct schema<bsn::Result::PlayerObject> {
    static constexpr std::string_view name = "Battlenet::Result::PlayerObject";
    using members = list<
        member<0, &bsn::Result::PlayerObject::scope, integer<bsn::Attribute::Scope, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<1, &bsn::Result::PlayerObject::player_object_type, choice<bsn::Result::PlayerObjectType, 0, 255>>>;
    static constexpr std::array<std::string_view, 2> names{"m_scope", "m_playerObjectType"};
};

template <> struct schema<bsn::S2Game::PlayerResultCode> {
    static constexpr std::string_view name = "Battlenet::S2Game::PlayerResultCode::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 8> values{{
        {0, "WIN"},
        {1, "LOSS"},
        {2, "TIE"},
        {3, "UNDECIDED"},
        {4, "BAILER"},
        {5, "DISAGREE"},
        {6, "WATCHER"},
        {7, "LEAVER"},
    }};
};

template <> struct schema<bsn::S2Game::Summary::ParticipantRole> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::ParticipantRole";
    using members = list<
        member<0, &bsn::S2Game::Summary::ParticipantRole::result_code, integer<bsn::S2Game::PlayerResultCode, std::uint8_t{0u}, std::uint8_t{31u}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_resultCode"};
};

template <> struct schema<bsn::S2Game::Summary::Role> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::Role";
    using members = list<
        variant<0, record<bsn::S2Game::Summary::ParticipantRole>>,
        variant<1, nothing>>;
    static constexpr std::array<std::string_view, 2> names{"Participant", "Watcher"};
};

template <> struct schema<bsn::S2Game::Summary::PlayerData_Game_GameSC2> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::PlayerData::Game::GameSC2";
    using members = list<
        member<0, &bsn::S2Game::Summary::PlayerData_Game_GameSC2::actual_race, optional<four>>,
        member<1, &bsn::S2Game::Summary::PlayerData_Game_GameSC2::commander, optional<four>>>;
    static constexpr std::array<std::string_view, 2> names{"m_actualRace", "m_commander"};
};

template <> struct schema<bsn::S2Game::Summary::PlayerData_Game_GameHero> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::PlayerData::Game::GameHero";
    using members = list<
        member<0, &bsn::S2Game::Summary::PlayerData_Game_GameHero::hero, four>,
        member<1, &bsn::S2Game::Summary::PlayerData_Game_GameHero::skin, four>,
        member<2, &bsn::S2Game::Summary::PlayerData_Game_GameHero::gold_count_deprecated, optional<integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<3, &bsn::S2Game::Summary::PlayerData_Game_GameHero::mount, four>>;
    static constexpr std::array<std::string_view, 4> names{"m_hero", "m_skin", "m_goldCountDeprecated", "m_mount"};
};

template <> struct schema<bsn::S2Game::Summary::PlayerData_Game> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::PlayerData::Game";
    using members = list<
        variant<0, record<bsn::S2Game::Summary::PlayerData_Game_GameSC2>>,
        variant<1, record<bsn::S2Game::Summary::PlayerData_Game_GameHero>>>;
    static constexpr std::array<std::string_view, 2> names{"gameSC2", "gameHero"};
};

template <> struct schema<bsn::S2Game::Summary::PlayerData> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::PlayerData";
    using members = list<
        member<0, &bsn::S2Game::Summary::PlayerData::player_object, record<bsn::Result::PlayerObject>>,
        member<1, &bsn::S2Game::Summary::PlayerData::role, choice<bsn::S2Game::Summary::Role, 0, 65534>>,
        member<2, &bsn::S2Game::Summary::PlayerData::actual_race, optional<four>>,
        member<3, &bsn::S2Game::Summary::PlayerData::game, choice<bsn::S2Game::Summary::PlayerData_Game, 0, 1>>>;
    static constexpr std::array<std::string_view, 4> names{"m_playerObject", "m_role", "m_actualRace", "m_game"};
};

template <> struct schema<bsn::Attribute::DefinitionHandle> {
    static constexpr std::string_view name = "Battlenet::Attribute::DefinitionHandle";
    using members = list<
        member<0, &bsn::Attribute::DefinitionHandle::name_space, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::Attribute::DefinitionHandle::id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_nameSpace", "m_id"};
};

template <> struct schema<bsn::Attribute::LocalizedString> {
    static constexpr std::string_view name = "Battlenet::Attribute::LocalizedString";
    using members = list<
        member<0, &bsn::Attribute::LocalizedString::color_hint, optional<integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<1, &bsn::Attribute::LocalizedString::file_index, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{32u}>>,
        member<2, &bsn::Attribute::LocalizedString::id, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>>;
    static constexpr std::array<std::string_view, 3> names{"m_colorHint", "m_fileIndex", "m_id"};
};

template <> struct schema<bsn::Attribute::ArtId> {
    static constexpr std::string_view name = "Battlenet::Attribute::ArtId";
    using members = list<
        member<0, &bsn::Attribute::ArtId::visual_file_index, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{32u}>>,
        member<1, &bsn::Attribute::ArtId::top, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<2, &bsn::Attribute::ArtId::left, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<3, &bsn::Attribute::ArtId::height, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<4, &bsn::Attribute::ArtId::width, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>>;
    static constexpr std::array<std::string_view, 5> names{"m_visualFileIndex", "m_top", "m_left", "m_height", "m_width"};
};

template <> struct schema<bsn::Attribute::Visual> {
    static constexpr std::string_view name = "Battlenet::Attribute::Visual";
    using members = list<
        member<0, &bsn::Attribute::Visual::text, optional<record<bsn::Attribute::LocalizedString>>>,
        member<1, &bsn::Attribute::Visual::tip, optional<record<bsn::Attribute::LocalizedString>>>,
        member<2, &bsn::Attribute::Visual::art, optional<record<bsn::Attribute::ArtId>>>>;
    static constexpr std::array<std::string_view, 3> names{"m_text", "m_tip", "m_art"};
};

template <> struct schema<bsn::Attribute::Requirement> {
    static constexpr std::string_view name = "Battlenet::Attribute::Requirement";
    using members = list<
        member<1, &bsn::Attribute::Requirement::attribute_value, text<0, 50>>>;
    static constexpr std::array<std::string_view, 1> names{"m_attributeValue"};
};

template <> struct schema<bsn::Attribute::Entry> {
    static constexpr std::string_view name = "Battlenet::Attribute::Entry";
    using members = list<
        member<0, &bsn::Attribute::Entry::code, four>,
        member<1, &bsn::Attribute::Entry::visual, record<bsn::Attribute::Visual>>,
        member<2, &bsn::Attribute::Entry::requirements, array<0, 4, record<bsn::Attribute::Requirement>>>>;
    static constexpr std::array<std::string_view, 3> names{"m_code", "m_visual", "m_requirements"};
};

template <> struct schema<bsn::Attribute::Address> {
    static constexpr std::string_view name = "Battlenet::Attribute::Address";
    using members = list<
        member<0, &bsn::Attribute::Address::scope, integer<bsn::Attribute::Scope, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<1, &bsn::Attribute::Address::definition_handle, record<bsn::Attribute::DefinitionHandle>>>;
    static constexpr std::array<std::string_view, 2> names{"m_scope", "m_definitionHandle"};
};

template <> struct schema<bsn::Attribute::Parent> {
    static constexpr std::string_view name = "Battlenet::Attribute::Parent";
    using members = list<
        member<0, &bsn::Attribute::Parent::address, record<bsn::Attribute::Address>>,
        member<1, &bsn::Attribute::Parent::set, array<0, 1024, four>>>;
    static constexpr std::array<std::string_view, 2> names{"m_address", "m_set"};
};

template <> struct schema<bsn::Attribute::Arbitration> {
    static constexpr std::string_view name = "Battlenet::Attribute::Arbitration::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 2> values{{
        {0, "NONE"},
        {1, "FCFS"},
    }};
};

template <> struct schema<bsn::Attribute::Visibility> {
    static constexpr std::string_view name = "Battlenet::Attribute::Visibility::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 4> values{{
        {0, "NO_ONE"},
        {1, "SELF"},
        {2, "SPECIAL"},
        {3, "EVERYONE"},
    }};
};

template <> struct schema<bsn::Attribute::Access> {
    static constexpr std::string_view name = "Battlenet::Attribute::Access::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 4> values{{
        {0, "NO_ONE"},
        {1, "SELF"},
        {2, "SPECIAL"},
        {3, "EVERYONE"},
    }};
};

template <> struct schema<bsn::Attribute::NearInstance> {
    static constexpr std::string_view name = "Battlenet::Attribute::NearInstance";
    using members = list<
        member<0, &bsn::Attribute::NearInstance::index, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{1023u}>>,
        member<1, &bsn::Attribute::NearInstance::baked, boolean>>;
    static constexpr std::array<std::string_view, 2> names{"m_index", "m_baked"};
};

template <> struct schema<bsn::Attribute::NearInstanceList> {
    static constexpr std::string_view name = "Battlenet::Attribute::NearInstanceList";
    using members = list<
        variant<0, record<bsn::Attribute::NearInstance>>,
        variant<1, array<0, 16, record<bsn::Attribute::NearInstance>>>>;
    static constexpr std::array<std::string_view, 2> names{"game", "slot"};
};

template <> struct schema<bsn::Attribute::Definition> {
    static constexpr std::string_view name = "Battlenet::Attribute::Definition";
    using members = list<
        member<0, &bsn::Attribute::Definition::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::Definition::table, array<0, 1024, record<bsn::Attribute::Entry>>>,
        member<2, &bsn::Attribute::Definition::visual, record<bsn::Attribute::Visual>>,
        member<3, &bsn::Attribute::Definition::parents, array<0, 16, record<bsn::Attribute::Parent>>>,
        member<4, &bsn::Attribute::Definition::arbitration, integer<bsn::Attribute::Arbitration, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<5, &bsn::Attribute::Definition::visibility, integer<bsn::Attribute::Visibility, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<6, &bsn::Attribute::Definition::access, integer<bsn::Attribute::Access, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<7, &bsn::Attribute::Definition::flags, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<8, &bsn::Attribute::Definition::defaults, choice<bsn::Attribute::NearInstanceList, 0, 255>>,
        member<9, &bsn::Attribute::Definition::sort_order, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{256u}>>>;
    static constexpr std::array<std::string_view, 10> names{"m_handle", "m_table", "m_visual", "m_parents", "m_arbitration", "m_visibility", "m_access", "m_flags", "m_defaults", "m_sortOrder"};
};

template <> struct schema<bsn::Attribute::Instance> {
    static constexpr std::string_view name = "Battlenet::Attribute::Instance";
    using members = list<
        member<0, &bsn::Attribute::Instance::definition_handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::Instance::data, choice<bsn::Attribute::NearInstanceList, 0, 255>>>;
    static constexpr std::array<std::string_view, 2> names{"m_definitionHandle", "m_data"};
};

template <> struct schema<bsn::Attribute::LocaleTableEntry> {
    static constexpr std::string_view name = "Battlenet::Attribute::LocaleTableEntry";
    using members = list<
        member<0, &bsn::Attribute::LocaleTableEntry::locale, four>,
        member<1, &bsn::Attribute::LocaleTableEntry::string_file_table, array<0, 32, block<40>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_locale", "m_stringFileTable"};
};

template <> struct schema<bsn::Attribute::VisibilityOverride> {
    static constexpr std::string_view name = "Battlenet::Attribute::VisibilityOverride";
    using members = list<
        member<0, &bsn::Attribute::VisibilityOverride::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::VisibilityOverride::hidden, boolean>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_hidden"};
};

template <> struct schema<bsn::Attribute::IndexRestriction_Data_AllSlots> {
    static constexpr std::string_view name = "Battlenet::Attribute::IndexRestriction::Data::AllSlots";
    using members = list<
        member<0, &bsn::Attribute::IndexRestriction_Data_AllSlots::by_index, bits<0, 1024>>>;
    static constexpr std::array<std::string_view, 1> names{"m_byIndex"};
};

template <> struct schema<bsn::Attribute::IndexRestriction_Data_PerSlot> {
    static constexpr std::string_view name = "Battlenet::Attribute::IndexRestriction::Data::PerSlot";
    using members = list<
        member<0, &bsn::Attribute::IndexRestriction_Data_PerSlot::by_slot, array<0, 16, bits<0, 1024>>>>;
    static constexpr std::array<std::string_view, 1> names{"m_bySlot"};
};

template <> struct schema<bsn::Attribute::IndexRestriction_Data> {
    static constexpr std::string_view name = "Battlenet::Attribute::IndexRestriction::Data";
    using members = list<
        variant<0, record<bsn::Attribute::IndexRestriction_Data_AllSlots>>,
        variant<1, record<bsn::Attribute::IndexRestriction_Data_PerSlot>>>;
    static constexpr std::array<std::string_view, 2> names{"AllSlots", "PerSlot"};
};

template <> struct schema<bsn::Attribute::IndexRestriction> {
    static constexpr std::string_view name = "Battlenet::Attribute::IndexRestriction";
    using members = list<
        member<0, &bsn::Attribute::IndexRestriction::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::IndexRestriction::data, choice<bsn::Attribute::IndexRestriction_Data, 0, 1>>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_data"};
};

template <> struct schema<bsn::Permission::Handle> {
    static constexpr std::string_view name = "Battlenet::Permission::Handle";
    using members = list<
        member<0, &bsn::Permission::Handle::scope, four>,
        member<1, &bsn::Permission::Handle::id, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_scope", "m_id"};
};

template <> struct schema<bsn::Attribute::PermissionRestriction> {
    static constexpr std::string_view name = "Battlenet::Attribute::PermissionRestriction";
    using members = list<
        member<0, &bsn::Attribute::PermissionRestriction::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::PermissionRestriction::indexes, bits<0, 1024>>,
        member<2, &bsn::Attribute::PermissionRestriction::required_permissions, array<0, 16, record<bsn::Permission::Handle>>>>;
    static constexpr std::array<std::string_view, 3> names{"m_handle", "m_indexes", "m_requiredPermissions"};
};

template <> struct schema<bsn::Attribute::WorkingSet> {
    static constexpr std::string_view name = "Battlenet::Attribute::WorkingSet";
    using members = list<
        member<0, &bsn::Attribute::WorkingSet::name, record<bsn::Attribute::LocalizedString>>,
        member<1, &bsn::Attribute::WorkingSet::description, record<bsn::Attribute::LocalizedString>>,
        member<2, &bsn::Attribute::WorkingSet::thumbnail, optional<record<bsn::Attribute::ArtId>>>,
        member<3, &bsn::Attribute::WorkingSet::big_map, optional<record<bsn::Attribute::ArtId>>>,
        member<4, &bsn::Attribute::WorkingSet::max_players, integer<std::uint8_t, std::uint8_t{1u}, std::uint8_t{16u}>>,
        member<5, &bsn::Attribute::WorkingSet::special_scope, integer<bsn::Attribute::Scope, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<6, &bsn::Attribute::WorkingSet::instances, array<0, 256, record<bsn::Attribute::Instance>>>,
        member<7, &bsn::Attribute::WorkingSet::visual_files, array<0, 32, block<40>>>,
        member<8, &bsn::Attribute::WorkingSet::locales, array<0, 16, record<bsn::Attribute::LocaleTableEntry>>>,
        member<9, &bsn::Attribute::WorkingSet::visibility_overrides, array<0, 255, record<bsn::Attribute::VisibilityOverride>>>,
        member<10, &bsn::Attribute::WorkingSet::index_restrictions, array<0, 255, record<bsn::Attribute::IndexRestriction>>>,
        member<11, &bsn::Attribute::WorkingSet::permission_restrictions, array<0, 256, record<bsn::Attribute::PermissionRestriction>>>>;
    static constexpr std::array<std::string_view, 12> names{"m_name", "m_description", "m_thumbnail", "m_bigMap", "m_maxPlayers", "m_specialScope", "m_instances", "m_visualFiles", "m_locales", "m_visibilityOverrides", "m_indexRestrictions", "m_permissionRestrictions"};
};

template <> struct schema<bsn::S2Game::Summary::RoundData> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::RoundData";
    using members = list<
        member<0, &bsn::S2Game::Summary::RoundData::winning_team_code, optional<four>>,
        member<1, &bsn::S2Game::Summary::RoundData::player_heroes, array<0, 16, optional<four>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_winningTeamCode", "m_playerHeroes"};
};

template <> struct schema<bsn::S2Game::Summary::Data> {
    static constexpr std::string_view name = "Battlenet::S2Game::Summary::Data";
    using members = list<
        member<0, &bsn::S2Game::Summary::Data::map_link, record<bsn::S2Map::Link>>,
        member<1, &bsn::S2Game::Summary::Data::replay_cache_handle, optional<block<40>>>,
        member<2, &bsn::S2Game::Summary::Data::instance_handle, record<bsn::S2Master::InstanceHandle>>,
        member<3, &bsn::S2Game::Summary::Data::player_list, array<0, 16, record<bsn::S2Game::Summary::PlayerData>>>,
        member<4, &bsn::S2Game::Summary::Data::seed, block<4>>,
        member<5, &bsn::S2Game::Summary::Data::definition_list, array<0, 256, record<bsn::Attribute::Definition>>>,
        member<6, &bsn::S2Game::Summary::Data::working_set, record<bsn::Attribute::WorkingSet>>,
        member<7, &bsn::S2Game::Summary::Data::simulation_time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<8, &bsn::S2Game::Summary::Data::end_time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<9, &bsn::S2Game::Summary::Data::results_cache_handle, optional<block<40>>>,
        member<10, &bsn::S2Game::Summary::Data::round_list, array<0, 16, record<bsn::S2Game::Summary::RoundData>>>>;
    static constexpr std::array<std::string_view, 11> names{"m_mapLink", "m_replayCacheHandle", "m_instanceHandle", "m_playerList", "m_seed", "m_definitionList", "m_workingSet", "m_simulationTime", "m_endTime", "m_resultsCacheHandle", "m_roundList"};
};

template <> struct schema<bsn::Result::Container> {
    static constexpr std::string_view name = "Battlenet::Result::Container";
    using members = list<
        member<0, &bsn::Result::Container::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Result::Container::order_hint, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_orderHint"};
};

template <> struct schema<bsn::Result::Form> {
    static constexpr std::string_view name = "Battlenet::Result::Form::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 15> values{{
        {0, "SCORE_TEMPLATE"},
        {1, "SUMMARY_TEMPLATE"},
        {2, "HEADING"},
        {3, "VALUE"},
        {4, "EVENT"},
        {5, "BUILD_ORDER_TEMPLATE"},
        {6, "COMMENT"},
        {7, "COMMENT_TEMPLATE"},
        {8, "CURRENT_LADDER_TEMPLATE"},
        {9, "VALUE_PANE_4_TEMPLATE"},
        {10, "GRAPH_TEMPLATE"},
        {11, "CALLOUT_TEMPLATE"},
        {12, "EXPERIENCE_TEMPLATE"},
        {13, "PERFORMANCE_TEMPLATE"},
        {14, "LADDER_TEMPLATE"},
    }};
};

template <> struct schema<bsn::Result::Definition> {
    static constexpr std::string_view name = "Battlenet::Result::Definition";
    using members = list<
        member<0, &bsn::Result::Definition::name, text<0, 31>>,
        member<1, &bsn::Result::Definition::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<2, &bsn::Result::Definition::visual, record<bsn::Attribute::Visual>>,
        member<3, &bsn::Result::Definition::containers, array<0, 8, record<bsn::Result::Container>>>,
        member<4, &bsn::Result::Definition::form, integer<bsn::Result::Form, std::uint8_t{0u}, std::uint8_t{31u}>>,
        member<5, &bsn::Result::Definition::flags, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<6, &bsn::Result::Definition::achievement, optional<integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>,
        member<7, &bsn::Result::Definition::performance_measure, optional<four>>,
        member<8, &bsn::Result::Definition::specific_hero, optional<four>>,
        member<9, &bsn::Result::Definition::unique_tag, optional<four>>>;
    static constexpr std::array<std::string_view, 10> names{"m_name", "m_handle", "m_visual", "m_containers", "m_form", "m_flags", "m_achievement", "m_performanceMeasure", "m_specificHero", "m_uniqueTag"};
};

template <> struct schema<bsn::Result::DefinitionListContainer> {
    static constexpr std::string_view name = "Battlenet::Result::DefinitionListContainer";
    using members = list<
        member<0, &bsn::Result::DefinitionListContainer::definition_list, array<0, 4096, record<bsn::Result::Definition>>>>;
    static constexpr std::array<std::string_view, 1> names{"m_definitionList"};
};

template <> struct schema<bsn::Result::PlayerListContainer> {
    static constexpr std::string_view name = "Battlenet::Result::PlayerListContainer";
    using members = list<
        member<0, &bsn::Result::PlayerListContainer::player_list, array<0, 16, record<bsn::Result::PlayerObject>>>>;
    static constexpr std::array<std::string_view, 1> names{"m_playerList"};
};

template <> struct schema<bsn::Result::Value> {
    static constexpr std::string_view name = "Battlenet::Result::Value";
    using members = list<
        member<0, &bsn::Result::Value::value, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::Result::Value::max_value, optional<integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<2, &bsn::Result::Value::time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 3> names{"m_value", "m_maxValue", "m_time"};
};

template <> struct schema<bsn::Result::Instance> {
    static constexpr std::string_view name = "Battlenet::Result::Instance";
    using members = list<
        member<0, &bsn::Result::Instance::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Result::Instance::values, array<0, 16, array<0, 32, record<bsn::Result::Value>>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_values"};
};

template <> struct schema<bsn::Result::InstanceListContainer> {
    static constexpr std::string_view name = "Battlenet::Result::InstanceListContainer";
    using members = list<
        member<0, &bsn::Result::InstanceListContainer::instance_list, array<0, 10, record<bsn::Result::Instance>>>>;
    static constexpr std::array<std::string_view, 1> names{"m_instanceList"};
};

template <> struct schema<bsn::S2Map::MapSize> {
    static constexpr std::string_view name = "Battlenet::S2Map::MapSize";
    using members = list<
        member<0, &bsn::S2Map::MapSize::horizontal, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<1, &bsn::S2Map::MapSize::vertical, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_horizontal", "m_vertical"};
};

template <> struct schema<bsn::S2Map::VariantId> {
    static constexpr std::string_view name = "Battlenet::S2Map::VariantId";
    using members = list<
        member<0, &bsn::S2Map::VariantId::category, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<1, &bsn::S2Map::VariantId::mode, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_category", "m_mode"};
};

template <> struct schema<bsn::Attribute::DefinitionLock> {
    static constexpr std::string_view name = "Battlenet::Attribute::DefinitionLock";
    using members = list<
        member<0, &bsn::Attribute::DefinitionLock::handle, record<bsn::Attribute::DefinitionHandle>>,
        member<1, &bsn::Attribute::DefinitionLock::locked_scopes, optional<bits<16, 16>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_handle", "m_lockedScopes"};
};

template <> struct schema<bsn::S2Map::PremiumVariantInfo> {
    static constexpr std::string_view name = "Battlenet::S2Map::PremiumVariantInfo";
    using members = list<
        member<0, &bsn::S2Map::PremiumVariantInfo::license, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_license"};
};

template <> struct schema<bsn::S2Map::VariantInfo> {
    static constexpr std::string_view name = "Battlenet::S2Map::VariantInfo";
    using members = list<
        member<0, &bsn::S2Map::VariantInfo::variant_id, record<bsn::S2Map::VariantId>>,
        member<1, &bsn::S2Map::VariantInfo::category_name, record<bsn::Attribute::LocalizedString>>,
        member<2, &bsn::S2Map::VariantInfo::mode_name, record<bsn::Attribute::LocalizedString>>,
        member<3, &bsn::S2Map::VariantInfo::category_description, optional<record<bsn::Attribute::LocalizedString>>>,
        member<4, &bsn::S2Map::VariantInfo::mode_description, optional<record<bsn::Attribute::LocalizedString>>>,
        member<5, &bsn::S2Map::VariantInfo::visual, record<bsn::Attribute::Visual>>,
        member<6, &bsn::S2Map::VariantInfo::instances, array<0, 256, record<bsn::Attribute::Instance>>>,
        member<7, &bsn::S2Map::VariantInfo::locked_attributes, array<0, 256, record<bsn::Attribute::DefinitionLock>>>,
        member<8, &bsn::S2Map::VariantInfo::max_team_size, integer<std::uint8_t, std::uint8_t{1u}, std::uint8_t{16u}>>,
        member<9, &bsn::S2Map::VariantInfo::visibility_overrides, array<0, 255, record<bsn::Attribute::VisibilityOverride>>>,
        member<10, &bsn::S2Map::VariantInfo::instance_restrictions, array<0, 255, record<bsn::Attribute::IndexRestriction>>>,
        member<11, &bsn::S2Map::VariantInfo::achievement_tags, array<0, 63, four>>,
        member<12, &bsn::S2Map::VariantInfo::max_human_players, optional<integer<std::uint8_t, std::uint8_t{1u}, std::uint8_t{16u}>>>,
        member<13, &bsn::S2Map::VariantInfo::max_open_slots, optional<integer<std::uint8_t, std::uint8_t{1u}, std::uint8_t{16u}>>>,
        member<14, &bsn::S2Map::VariantInfo::premium_info, optional<record<bsn::S2Map::PremiumVariantInfo>>>,
        member<15, &bsn::S2Map::VariantInfo::team_names, array<0, 15, record<bsn::Attribute::LocalizedString>>>>;
    static constexpr std::array<std::string_view, 16> names{"m_variantId", "m_categoryName", "m_modeName", "m_categoryDescription", "m_modeDescription", "m_visual", "m_instances", "m_lockedAttributes", "m_maxTeamSize", "m_visibilityOverrides", "m_instanceRestrictions", "m_achievementTags", "m_maxHumanPlayers", "m_maxOpenSlots", "m_premiumInfo", "m_teamNames"};
};

template <> struct schema<bsn::S2Map::Screenshot> {
    static constexpr std::string_view name = "Battlenet::S2Map::Screenshot";
    using members = list<
        member<0, &bsn::S2Map::Screenshot::picture, record<bsn::Attribute::ArtId>>,
        member<1, &bsn::S2Map::Screenshot::caption, record<bsn::Attribute::LocalizedString>>>;
    static constexpr std::array<std::string_view, 2> names{"m_picture", "m_caption"};
};

template <> struct schema<bsn::S2Map::SectionType> {
    static constexpr std::string_view name = "Battlenet::S2Map::SectionType::Enum";
    static constexpr std::array<std::pair<std::int64_t, std::string_view>, 3> values{{
        {0, "BULLETED_LIST"},
        {1, "NUMBERED_LIST"},
        {2, "NO_LIST"},
    }};
};

template <> struct schema<bsn::S2Map::SectionHeader> {
    static constexpr std::string_view name = "Battlenet::S2Map::SectionHeader";
    using members = list<
        member<0, &bsn::S2Map::SectionHeader::title, record<bsn::Attribute::LocalizedString>>,
        member<1, &bsn::S2Map::SectionHeader::start_offset, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<2, &bsn::S2Map::SectionHeader::list_type, integer<bsn::S2Map::SectionType, std::uint8_t{0u}, std::uint8_t{2u}>>,
        member<3, &bsn::S2Map::SectionHeader::subtitle, record<bsn::Attribute::LocalizedString>>>;
    static constexpr std::array<std::string_view, 4> names{"m_title", "m_startOffset", "m_listType", "m_subtitle"};
};

template <> struct schema<bsn::S2Map::ArcadeDataSection> {
    static constexpr std::string_view name = "Battlenet::S2Map::ArcadeDataSection";
    using members = list<
        member<0, &bsn::S2Map::ArcadeDataSection::headers, array<0, 10, record<bsn::S2Map::SectionHeader>>>,
        member<1, &bsn::S2Map::ArcadeDataSection::section_data, array<0, 100, record<bsn::Attribute::LocalizedString>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_headers", "m_sectionData"};
};

template <> struct schema<bsn::S2Map::ShortLink> {
    static constexpr std::string_view name = "Battlenet::S2Map::ShortLink";
    using members = list<
        member<0, &bsn::S2Map::ShortLink::variant_index, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{32u}>>,
        member<1, &bsn::S2Map::ShortLink::speed, four>,
        member<2, &bsn::S2Map::ShortLink::entries, array<0, 5, record<bsn::S2Map::LinkEntry>>>>;
    static constexpr std::array<std::string_view, 3> names{"m_variantIndex", "m_speed", "m_entries"};
};

template <> struct schema<bsn::S2Map::ArcadeGameInfo> {
    static constexpr std::string_view name = "Battlenet::S2Map::ArcadeGameInfo";
    using members = list<
        member<0, &bsn::S2Map::ArcadeGameInfo::visualization_files, array<0, 32, block<40>>>,
        member<1, &bsn::S2Map::ArcadeGameInfo::localization_files, array<0, 16, record<bsn::Attribute::LocaleTableEntry>>>,
        member<2, &bsn::S2Map::ArcadeGameInfo::game_info_screenshots, array<0, 10, record<bsn::S2Map::Screenshot>>>,
        member<3, &bsn::S2Map::ArcadeGameInfo::how_to_play_screenshots, array<0, 10, record<bsn::S2Map::Screenshot>>>,
        member<4, &bsn::S2Map::ArcadeGameInfo::how_to_play_sections, record<bsn::S2Map::ArcadeDataSection>>,
        member<5, &bsn::S2Map::ArcadeGameInfo::patch_note_sections, record<bsn::S2Map::ArcadeDataSection>>,
        member<6, &bsn::S2Map::ArcadeGameInfo::map_icon, optional<record<bsn::Attribute::ArtId>>>,
        member<7, &bsn::S2Map::ArcadeGameInfo::tutorial_link, optional<record<bsn::S2Map::ShortLink>>>,
        member<8, &bsn::S2Map::ArcadeGameInfo::matchmaker_tags, array<0, 16, four>>,
        member<9, &bsn::S2Map::ArcadeGameInfo::website, record<bsn::Attribute::LocalizedString>>>;
    static constexpr std::array<std::string_view, 10> names{"m_visualizationFiles", "m_localizationFiles", "m_gameInfoScreenshots", "m_howToPlayScreenshots", "m_howToPlaySections", "m_patchNoteSections", "m_mapIcon", "m_tutorialLink", "m_matchmakerTags", "m_website"};
};

template <> struct schema<bsn::S2Map::BnetHeader> {
    static constexpr std::string_view name = "Battlenet::S2Map::BnetHeader";
    using members = list<
        member<0, &bsn::S2Map::BnetHeader::handle, record<bsn::S2Map::Handle>>,
        member<1, &bsn::S2Map::BnetHeader::name, text<0, 80>>,
        member<2, &bsn::S2Map::BnetHeader::archive_cache_handle, block<40>>,
        member<3, &bsn::S2Map::BnetHeader::map_namespace, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<4, &bsn::S2Map::BnetHeader::working_set, record<bsn::Attribute::WorkingSet>>,
        member<5, &bsn::S2Map::BnetHeader::definitions, array<0, 256, record<bsn::Attribute::Definition>>>,
        member<7, &bsn::S2Map::BnetHeader::result_definitions, array<0, 4096, record<bsn::Result::Definition>>>,
        member<8, &bsn::S2Map::BnetHeader::locales, array<0, 16, record<bsn::Attribute::LocaleTableEntry>>>,
        member<9, &bsn::S2Map::BnetHeader::size, optional<record<bsn::S2Map::MapSize>>>,
        member<10, &bsn::S2Map::BnetHeader::tileset, optional<record<bsn::Attribute::LocalizedString>>>,
        member<12, &bsn::S2Map::BnetHeader::default_variant_index, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{32u}>>,
        member<13, &bsn::S2Map::BnetHeader::variants, array<0, 32, record<bsn::S2Map::VariantInfo>>>,
        member<14, &bsn::S2Map::BnetHeader::extra_dependencies, array<0, 32, record<bsn::S2Map::Handle>>>,
        member<15, &bsn::S2Map::BnetHeader::add_default_permissions, boolean>,
        member<16, &bsn::S2Map::BnetHeader::relevant_permissions, array<0, 100, record<bsn::Permission::Handle>>>,
        member<17, &bsn::S2Map::BnetHeader::required_permissions, array<0, 100, record<bsn::Permission::Handle>>>,
        member<18, &bsn::S2Map::BnetHeader::labels, array<0, 16, four>>,
        member<19, &bsn::S2Map::BnetHeader::arcade_data, optional<record<bsn::S2Map::ArcadeGameInfo>>>,
        member<22, &bsn::S2Map::BnetHeader::add_multi_mod, boolean>,
        member<23, &bsn::S2Map::BnetHeader::resource_list, array<0, 4294967295, text<0, 50>>>>;
    static constexpr std::array<std::string_view, 20> names{"m_handle", "m_name", "m_archiveCacheHandle", "m_mapNamespace", "m_workingSet", "m_definitions", "m_resultDefinitions", "m_locales", "m_size", "m_tileset", "m_defaultVariantIndex", "m_variants", "m_extraDependencies", "m_addDefaultPermissions", "m_relevantPermissions", "m_requiredPermissions", "m_labels", "m_arcadeData", "m_addMultiMod", "m_resourceList"};
};

template <> struct schema<bsn::S2Map::GameHeader> {
    static constexpr std::string_view name = "Battlenet::S2Map::GameHeader";
    using members = list<
        member<0, &bsn::S2Map::GameHeader::dummy, boolean>>;
    static constexpr std::array<std::string_view, 1> names{"m_dummy"};
};

template <> struct schema<bsn::S2Map::Header> {
    static constexpr std::string_view name = "Battlenet::S2Map::Header";
    using members = list<
        member<0, &bsn::S2Map::Header::bnet, record<bsn::S2Map::BnetHeader>>,
        member<1, &bsn::S2Map::Header::game, record<bsn::S2Map::GameHeader>>>;
    static constexpr std::array<std::string_view, 2> names{"m_bnet", "m_game"};
};

template <> struct schema<bsn::Toon::FullName> {
    static constexpr std::string_view name = "Battlenet::Toon::FullName";
    using members = list<
        member<0, &bsn::Toon::FullName::region, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<1, &bsn::Toon::FullName::program_id, four>,
        member<2, &bsn::Toon::FullName::realm, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<3, &bsn::Toon::FullName::name, text<2, 25>>>;
    static constexpr std::array<std::string_view, 4> names{"m_region", "m_programId", "m_realm", "m_name"};
};

template <> struct schema<bsn::S2Map::InfoBase> {
    static constexpr std::string_view name = "Battlenet::S2Map::InfoBase";
    using members = list<
        member<0, &bsn::S2Map::InfoBase::handle, record<bsn::S2Map::Handle>>,
        member<1, &bsn::S2Map::InfoBase::header_cache_handle, block<40>>,
        member<2, &bsn::S2Map::InfoBase::upload_time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<3, &bsn::S2Map::InfoBase::is_linked, boolean>,
        member<4, &bsn::S2Map::InfoBase::is_locked, boolean>,
        member<5, &bsn::S2Map::InfoBase::is_private, boolean>,
        member<6, &bsn::S2Map::InfoBase::map_size, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<7, &bsn::S2Map::InfoBase::name, text<0, 80>>,
        member<8, &bsn::S2Map::InfoBase::profile_record_address, record<bsn::Profile::RecordAddress>>,
        member<9, &bsn::S2Map::InfoBase::is_mod, boolean>,
        member<11, &bsn::S2Map::InfoBase::author_toon_name, record<bsn::Toon::FullName>>,
        member<12, &bsn::S2Map::InfoBase::is_latest_version, boolean>,
        member<13, &bsn::S2Map::InfoBase::main_locale, optional<four>>,
        member<14, &bsn::S2Map::InfoBase::author_toon_handle, record<bsn::Toon::Handle>>,
        member<15, &bsn::S2Map::InfoBase::is_skip_initial_download, boolean>,
        member<16, &bsn::S2Map::InfoBase::created_time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<17, &bsn::S2Map::InfoBase::labels, array<0, 16, four>>,
        member<18, &bsn::S2Map::InfoBase::is_melee, boolean>,
        member<19, &bsn::S2Map::InfoBase::is_cluster, boolean>,
        member<20, &bsn::S2Map::InfoBase::cluster_parent, optional<integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<21, &bsn::S2Map::InfoBase::cluster_children, array<0, 2048, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<22, &bsn::S2Map::InfoBase::is_hidden_lobby, boolean>,
        member<23, &bsn::S2Map::InfoBase::is_extension_mod, boolean>,
        member<24, &bsn::S2Map::InfoBase::transition_id, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<25, &bsn::S2Map::InfoBase::last_publish_time, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<26, &bsn::S2Map::InfoBase::first_public_publish_time, optional<integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>,
        member<27, &bsn::S2Map::InfoBase::is_approved, boolean>,
        member<28, &bsn::S2Map::InfoBase::is_under_moderation, boolean>>;
    static constexpr std::array<std::string_view, 28> names{"m_handle", "m_headerCacheHandle", "m_uploadTime", "m_isLinked", "m_isLocked", "m_isPrivate", "m_mapSize", "m_name", "m_profileRecordAddress", "m_isMod", "m_authorToonName", "m_isLatestVersion", "m_mainLocale", "m_authorToonHandle", "m_isSkipInitialDownload", "m_createdTime", "m_labels", "m_isMelee", "m_isCluster", "m_clusterParent", "m_clusterChildren", "m_isHiddenLobby", "m_isExtensionMod", "m_transitionId", "m_lastPublishTime", "m_firstPublicPublishTime", "m_isApproved", "m_isUnderModeration"};
};

template <> struct schema<bsn::S2Map::Info> {
    static constexpr std::string_view name = "Battlenet::S2Map::Info";
    using members = list<
        member<0, &bsn::S2Map::Info::info_base, record<bsn::S2Map::InfoBase>>>;
    static constexpr std::array<std::string_view, 1> names{"InfoBase"};
};

template <> struct schema<bsn::MatchMaker::JitterOptions> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::JitterOptions";
    using members = list<
        member<0, &bsn::MatchMaker::JitterOptions::proportion, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{100u}>>,
        member<1, &bsn::MatchMaker::JitterOptions::distance, real32>,
        member<2, &bsn::MatchMaker::JitterOptions::cutoff, real32>>;
    static constexpr std::array<std::string_view, 3> names{"m_proportion", "m_distance", "m_cutoff"};
};

template <> struct schema<bsn::MatchMaker::TournamentSettings> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::TournamentSettings";
    using members = list<
        member<0, &bsn::MatchMaker::TournamentSettings::max_entrants, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<1, &bsn::MatchMaker::TournamentSettings::max_entrants_per_group, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<2, &bsn::MatchMaker::TournamentSettings::max_group_selection, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<3, &bsn::MatchMaker::TournamentSettings::group_match_number_games, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<4, &bsn::MatchMaker::TournamentSettings::bracket_match_number_games, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<5, &bsn::MatchMaker::TournamentSettings::bracket_match_final_number_games, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<6, &bsn::MatchMaker::TournamentSettings::points_win, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<7, &bsn::MatchMaker::TournamentSettings::points_draw, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<8, &bsn::MatchMaker::TournamentSettings::entrant_registration_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<9, &bsn::MatchMaker::TournamentSettings::entrant_lock_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<10, &bsn::MatchMaker::TournamentSettings::group_play_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<11, &bsn::MatchMaker::TournamentSettings::group_lock_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<12, &bsn::MatchMaker::TournamentSettings::bracket_play_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<13, &bsn::MatchMaker::TournamentSettings::bracket_lock_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<14, &bsn::MatchMaker::TournamentSettings::wait_group_entrant_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<15, &bsn::MatchMaker::TournamentSettings::wait_group_result_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<16, &bsn::MatchMaker::TournamentSettings::wait_bracket_entrant_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<17, &bsn::MatchMaker::TournamentSettings::wait_bracket_result_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<18, &bsn::MatchMaker::TournamentSettings::min_entrants, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<19, &bsn::MatchMaker::TournamentSettings::wait_for_registration_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<20, &bsn::MatchMaker::TournamentSettings::group_stage_elimination_count, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<21, &bsn::MatchMaker::TournamentSettings::first_place_trophy_definition_id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<22, &bsn::MatchMaker::TournamentSettings::second_place_trophy_definition_id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<26, &bsn::MatchMaker::TournamentSettings::portal_total_registration_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<27, &bsn::MatchMaker::TournamentSettings::portal_confirm_registration_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<28, &bsn::MatchMaker::TournamentSettings::wait_final_round_result_seconds, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 26> names{"m_maxEntrants", "m_maxEntrantsPerGroup", "m_maxGroupSelection", "m_groupMatchNumberGames", "m_bracketMatchNumberGames", "m_bracketMatchFinalNumberGames", "m_pointsWin", "m_pointsDraw", "m_entrantRegistrationSeconds", "m_entrantLockSeconds", "m_groupPlaySeconds", "m_groupLockSeconds", "m_bracketPlaySeconds", "m_bracketLockSeconds", "m_waitGroupEntrantSeconds", "m_waitGroupResultSeconds", "m_waitBracketEntrantSeconds", "m_waitBracketResultSeconds", "m_minEntrants", "m_waitForRegistrationSeconds", "m_groupStageEliminationCount", "m_firstPlaceTrophyDefinitionId", "m_secondPlaceTrophyDefinitionId", "m_portalTotalRegistrationSeconds", "m_portalConfirmRegistrationSeconds", "m_waitFinalRoundResultSeconds"};
};

template <> struct schema<bsn::MatchMaker::Key> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::Key";
    using members = list<
        member<0, &bsn::MatchMaker::Key::region, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<1, &bsn::MatchMaker::Key::program_id, four>,
        member<3, &bsn::MatchMaker::Key::id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 3> names{"m_region", "m_programId", "m_id"};
};

template <> struct schema<bsn::MatchMaker::TournamentConfig> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::TournamentConfig";
    using members = list<
        member<0, &bsn::MatchMaker::TournamentConfig::is_enabled, boolean>,
        member<1, &bsn::MatchMaker::TournamentConfig::settings, record<bsn::MatchMaker::TournamentSettings>>,
        member<2, &bsn::MatchMaker::TournamentConfig::game_duration_index, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>,
        member<3, &bsn::MatchMaker::TournamentConfig::ladder_queue, record<bsn::MatchMaker::Key>>,
        member<4, &bsn::MatchMaker::TournamentConfig::final_round_game_duration_index, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>>;
    static constexpr std::array<std::string_view, 5> names{"m_isEnabled", "m_settings", "m_gameDurationIndex", "m_ladderQueue", "m_finalRoundGameDurationIndex"};
};

template <> struct schema<bsn::MatchMaker::AllowedGroupType> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::AllowedGroupType";
    using members = list<
        member<0, &bsn::MatchMaker::AllowedGroupType::group_size, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_groupSize"};
};

template <> struct schema<bsn::MapRotation::Map> {
    static constexpr std::string_view name = "Battlenet::MapRotation::Map";
    using members = list<
        member<0, &bsn::MapRotation::Map::link, record<bsn::S2Map::ShortLink>>,
        member<1, &bsn::MapRotation::Map::description, record<bsn::S2Map::LinkEntry>>>;
    static constexpr std::array<std::string_view, 2> names{"m_link", "m_description"};
};

template <> struct schema<bsn::MapRotation::HeroesBrawlInfo> {
    static constexpr std::string_view name = "Battlenet::MapRotation::HeroesBrawlInfo";
    using members = list<
        member<1, &bsn::MapRotation::HeroesBrawlInfo::weekly_reward_achv_id, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>,
        member<2, &bsn::MapRotation::HeroesBrawlInfo::weekly_reward_crit_id, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>;
    static constexpr std::array<std::string_view, 2> names{"m_weeklyRewardAchvId", "m_weeklyRewardCritId"};
};

template <> struct schema<bsn::MapRotation::Interval> {
    static constexpr std::string_view name = "Battlenet::MapRotation::Interval";
    using members = list<
        member<0, &bsn::MapRotation::Interval::start, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<1, &bsn::MapRotation::Interval::finish, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<2, &bsn::MapRotation::Interval::maps, array<0, 128, record<bsn::MapRotation::Map>>>,
        member<3, &bsn::MapRotation::Interval::map_group_id, optional<four>>,
        member<4, &bsn::MapRotation::Interval::heroes_brawl_info, optional<record<bsn::MapRotation::HeroesBrawlInfo>>>>;
    static constexpr std::array<std::string_view, 5> names{"m_start", "m_finish", "m_maps", "m_mapGroupId", "m_heroesBrawlInfo"};
};

template <> struct schema<bsn::MapRotation::Settings> {
    static constexpr std::string_view name = "Battlenet::MapRotation::Settings";
    using members = list<
        member<0, &bsn::MapRotation::Settings::enabled, boolean>,
        member<1, &bsn::MapRotation::Settings::rotations, array<0, 255, record<bsn::MapRotation::Interval>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_enabled", "m_rotations"};
};

template <> struct schema<bsn::MatchMaker::CutoffList> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::CutoffList";
    using members = list<
        member<0, &bsn::MatchMaker::CutoffList::meta_release, optional<integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<1, &bsn::MatchMaker::CutoffList::mmr_expansion_start_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<2, &bsn::MatchMaker::CutoffList::mmr_expansion_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<3, &bsn::MatchMaker::CutoffList::mmr_expansion_blowout_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<4, &bsn::MatchMaker::CutoffList::mmr_cdf_distance_max_start, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<5, &bsn::MatchMaker::CutoffList::mmr_cdf_distance_max_end, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<6, &bsn::MatchMaker::CutoffList::gather_count_minimum, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<7, &bsn::MatchMaker::CutoffList::gather_count_maximum, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<8, &bsn::MatchMaker::CutoffList::extra_hold_count_maximum, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<9, &bsn::MatchMaker::CutoffList::hold_expand_start_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<10, &bsn::MatchMaker::CutoffList::hold_expand_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<11, &bsn::MatchMaker::CutoffList::batch_time_limit_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<12, &bsn::MatchMaker::CutoffList::single_game_time_limit_ms, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<13, &bsn::MatchMaker::CutoffList::party_size_check_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<14, &bsn::MatchMaker::CutoffList::win_rate_check_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<15, &bsn::MatchMaker::CutoffList::meta_consideration_count, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<17, &bsn::MatchMaker::CutoffList::acceptable_individual_winrate_diff, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<18, &bsn::MatchMaker::CutoffList::acceptable_game_winrate_diff, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<19, &bsn::MatchMaker::CutoffList::max_holds_per_focus_party, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<20, &bsn::MatchMaker::CutoffList::mmr_clamp_value, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 20> names{"m_metaRelease", "m_mmrExpansionStartSecs", "m_mmrExpansionEndSecs", "m_mmrExpansionBlowoutSecs", "m_mmrCDFDistanceMaxStart", "m_mmrCDFDistanceMaxEnd", "m_gatherCountMinimum", "m_gatherCountMaximum", "m_extraHoldCountMaximum", "m_holdExpandStartSecs", "m_holdExpandEndSecs", "m_batchTimeLimitSecs", "m_singleGameTimeLimitMs", "m_partySizeCheckEndSecs", "m_winRateCheckEndSecs", "m_metaConsiderationCount", "m_acceptableIndividualWinrateDiff", "m_acceptableGameWinrateDiff", "m_maxHoldsPerFocusParty", "m_mmrClampValue"};
};

template <> struct schema<bsn::MatchMaker::GameCountRuleConfig> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::GameCountRuleConfig";
    using members = list<
        member<0, &bsn::MatchMaker::GameCountRuleConfig::ratio_numerator, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::MatchMaker::GameCountRuleConfig::ratio_denominator, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<2, &bsn::MatchMaker::GameCountRuleConfig::graduation, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<3, &bsn::MatchMaker::GameCountRuleConfig::floor, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<4, &bsn::MatchMaker::GameCountRuleConfig::expand_begin_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<5, &bsn::MatchMaker::GameCountRuleConfig::expand_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 6> names{"m_ratioNumerator", "m_ratioDenominator", "m_graduation", "m_floor", "m_expandBeginSecs", "m_expandEndSecs"};
};

template <> struct schema<bsn::MatchMaker::RankDifferenceRuleConfig> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::RankDifferenceRuleConfig";
    using members = list<
        member<2, &bsn::MatchMaker::RankDifferenceRuleConfig::max_difference_start, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<3, &bsn::MatchMaker::RankDifferenceRuleConfig::max_difference_end, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<4, &bsn::MatchMaker::RankDifferenceRuleConfig::expansion_start_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<5, &bsn::MatchMaker::RankDifferenceRuleConfig::expansion_end_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>,
        member<6, &bsn::MatchMaker::RankDifferenceRuleConfig::exempt_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 5> names{"m_maxDifferenceStart", "m_maxDifferenceEnd", "m_expansionStartSecs", "m_expansionEndSecs", "m_exemptSecs"};
};

template <> struct schema<bsn::MatchMaker::AIDifficultyConfig> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::AIDifficultyConfig";
    using members = list<
        member<1, &bsn::MatchMaker::AIDifficultyConfig::expand_difference_interval_secs, integer<std::int32_t, std::int32_t{-2147483648}, std::int32_t{2147483647}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_expandDifferenceIntervalSecs"};
};

template <> struct schema<bsn::MatchMaker::AlliedCommanderSettings> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::AlliedCommanderSettings";
    using members = list<
        member<0, &bsn::MatchMaker::AlliedCommanderSettings::min_commander_level, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_minCommanderLevel"};
};

template <> struct schema<bsn::MatchMaker::OptimizerConfig> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::OptimizerConfig";
    using members = list<
        member<0, &bsn::MatchMaker::OptimizerConfig::max_time_in_queue, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<1, &bsn::MatchMaker::OptimizerConfig::max_time_in_leaver_queue, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<2, &bsn::MatchMaker::OptimizerConfig::disable_preferred_game_site_above_mmr_value, real32>,
        member<3, &bsn::MatchMaker::OptimizerConfig::reservation_pad_multiplier, real32>,
        member<4, &bsn::MatchMaker::OptimizerConfig::required_percent_of_reservation, real32>,
        member<5, &bsn::MatchMaker::OptimizerConfig::max_legal_latency, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<6, &bsn::MatchMaker::OptimizerConfig::max_latency_without_penalty, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<7, &bsn::MatchMaker::OptimizerConfig::max_time_for_latency_penalty, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<8, &bsn::MatchMaker::OptimizerConfig::coeff_hidden_rating_scalar, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<9, &bsn::MatchMaker::OptimizerConfig::coeff_hidden_uncertainty_scalar, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<10, &bsn::MatchMaker::OptimizerConfig::coeff_rating_spread_quadratic_divisor, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<11, &bsn::MatchMaker::OptimizerConfig::coeff_rating_spread_max, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<12, &bsn::MatchMaker::OptimizerConfig::coeff_uncertainty_spread_max, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<13, &bsn::MatchMaker::OptimizerConfig::coeff_rating_variance_spread_quadratic_divisor, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<14, &bsn::MatchMaker::OptimizerConfig::coeff_rating_variance_spread_max, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<15, &bsn::MatchMaker::OptimizerConfig::coeff_in_game_base, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<16, &bsn::MatchMaker::OptimizerConfig::coeff_in_game_stacking_bonus_per_second, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<17, &bsn::MatchMaker::OptimizerConfig::coeff_in_game_stacking_bonus_max, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<18, &bsn::MatchMaker::OptimizerConfig::coeff_illegal_game, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<19, &bsn::MatchMaker::OptimizerConfig::weight_linear_utility, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<20, &bsn::MatchMaker::OptimizerConfig::weight_normalized_utility, integer<std::int64_t, std::int64_t{(std::numeric_limits<std::int64_t>::min)()}, std::int64_t{9223372036854775807}>>,
        member<21, &bsn::MatchMaker::OptimizerConfig::self_evaluation_map_new, real32>,
        member<22, &bsn::MatchMaker::OptimizerConfig::self_evaluation_map_trainee, real32>,
        member<23, &bsn::MatchMaker::OptimizerConfig::self_evaluation_map_experienced, real32>,
        member<24, &bsn::MatchMaker::OptimizerConfig::self_evaluation_map_expert, real32>,
        member<25, &bsn::MatchMaker::OptimizerConfig::self_evaluation_map_unanswered, real32>>;
    static constexpr std::array<std::string_view, 26> names{"m_maxTimeInQueue", "m_maxTimeInLeaverQueue", "m_disablePreferredGameSiteAboveMMRValue", "m_reservationPadMultiplier", "m_requiredPercentOfReservation", "m_maxLegalLatency", "m_maxLatencyWithoutPenalty", "m_maxTimeForLatencyPenalty", "m_coeffHiddenRatingScalar", "m_coeffHiddenUncertaintyScalar", "m_coeffRatingSpreadQuadraticDivisor", "m_coeffRatingSpreadMax", "m_coeffUncertaintySpreadMax", "m_coeffRatingVarianceSpreadQuadraticDivisor", "m_coeffRatingVarianceSpreadMax", "m_coeffInGameBase", "m_coeffInGameStackingBonusPerSecond", "m_coeffInGameStackingBonusMax", "m_coeffIllegalGame", "m_weightLinearUtility", "m_weightNormalizedUtility", "m_selfEvaluationMapNew", "m_selfEvaluationMapTrainee", "m_selfEvaluationMapExperienced", "m_selfEvaluationMapExpert", "m_selfEvaluationMapUnanswered"};
};

template <> struct schema<bsn::MatchMaker::HeaderBase> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::HeaderBase";
    using members = list<
        member<2, &bsn::MatchMaker::HeaderBase::locales, array<0, 16, record<bsn::Attribute::LocaleTableEntry>>>,
        member<3, &bsn::MatchMaker::HeaderBase::visual_files, array<0, 32, block<40>>>,
        member<4, &bsn::MatchMaker::HeaderBase::name, record<bsn::Attribute::LocalizedString>>,
        member<5, &bsn::MatchMaker::HeaderBase::short_name, record<bsn::Attribute::LocalizedString>>,
        member<6, &bsn::MatchMaker::HeaderBase::description, record<bsn::Attribute::LocalizedString>>,
        member<7, &bsn::MatchMaker::HeaderBase::icon, record<bsn::Attribute::ArtId>>,
        member<8, &bsn::MatchMaker::HeaderBase::team_size, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<9, &bsn::MatchMaker::HeaderBase::team_count, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<10, &bsn::MatchMaker::HeaderBase::computer_team_count, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<11, &bsn::MatchMaker::HeaderBase::premade_teams_attribute, four>,
        member<12, &bsn::MatchMaker::HeaderBase::ui_sort_order, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<13, &bsn::MatchMaker::HeaderBase::definition_handle_list, array<0, 256, record<bsn::Attribute::DefinitionHandle>>>,
        member<14, &bsn::MatchMaker::HeaderBase::tags, array<0, 16, four>>,
        member<15, &bsn::MatchMaker::HeaderBase::required_permissions, array<0, 100, record<bsn::Permission::Handle>>>,
        member<16, &bsn::MatchMaker::HeaderBase::active, boolean>,
        member<17, &bsn::MatchMaker::HeaderBase::is_counts_toward_popularity, boolean>,
        member<18, &bsn::MatchMaker::HeaderBase::allows_arranged_teams, boolean>,
        member<19, &bsn::MatchMaker::HeaderBase::jitter_options, record<bsn::MatchMaker::JitterOptions>>,
        member<20, &bsn::MatchMaker::HeaderBase::min_variance, real32>,
        member<21, &bsn::MatchMaker::HeaderBase::initial_variance, real32>,
        member<23, &bsn::MatchMaker::HeaderBase::required_unlocks, array<0, 16, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>>,
        member<25, &bsn::MatchMaker::HeaderBase::allow_leavers, boolean>,
        member<26, &bsn::MatchMaker::HeaderBase::count_leavers, boolean>,
        member<27, &bsn::MatchMaker::HeaderBase::decrement_leave_count, boolean>,
        member<29, &bsn::MatchMaker::HeaderBase::draft_definition_handle_list, array<0, 256, record<bsn::Attribute::DefinitionHandle>>>,
        member<30, &bsn::MatchMaker::HeaderBase::tournament_config, record<bsn::MatchMaker::TournamentConfig>>,
        member<31, &bsn::MatchMaker::HeaderBase::allowed_group_type_list, array<0, 16, record<bsn::MatchMaker::AllowedGroupType>>>,
        member<33, &bsn::MatchMaker::HeaderBase::map_rotation_settings, record<bsn::MapRotation::Settings>>,
        member<34, &bsn::MatchMaker::HeaderBase::cutoffs, optional<record<bsn::MatchMaker::CutoffList>>>,
        member<35, &bsn::MatchMaker::HeaderBase::game_count_rule_config, optional<record<bsn::MatchMaker::GameCountRuleConfig>>>,
        member<36, &bsn::MatchMaker::HeaderBase::rank_difference_rule_config, optional<record<bsn::MatchMaker::RankDifferenceRuleConfig>>>,
        member<37, &bsn::MatchMaker::HeaderBase::ai_difficulty_rule_config, optional<record<bsn::MatchMaker::AIDifficultyConfig>>>,
        member<38, &bsn::MatchMaker::HeaderBase::allied_commander_settings, optional<record<bsn::MatchMaker::AlliedCommanderSettings>>>,
        member<39, &bsn::MatchMaker::HeaderBase::party_league_difference_max, optional<integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>>,
        member<40, &bsn::MatchMaker::HeaderBase::forbidden_licenses, array<0, 32768, integer<std::uint64_t, std::uint64_t{0u}, std::uint64_t{18446744073709551615u}>>>,
        member<41, &bsn::MatchMaker::HeaderBase::optimizer_config, record<bsn::MatchMaker::OptimizerConfig>>>;
    static constexpr std::array<std::string_view, 36> names{"m_locales", "m_visualFiles", "m_name", "m_shortName", "m_description", "m_icon", "m_teamSize", "m_teamCount", "m_computerTeamCount", "m_premadeTeamsAttribute", "m_uiSortOrder", "m_definitionHandleList", "m_tags", "m_requiredPermissions", "m_active", "m_isCountsTowardPopularity", "m_allowsArrangedTeams", "m_jitterOptions", "m_minVariance", "m_initialVariance", "m_requiredUnlocks", "m_allowLeavers", "m_countLeavers", "m_decrementLeaveCount", "m_draftDefinitionHandleList", "m_tournamentConfig", "m_allowedGroupTypeList", "m_mapRotationSettings", "m_cutoffs", "m_gameCountRuleConfig", "m_rankDifferenceRuleConfig", "m_aiDifficultyRuleConfig", "m_alliedCommanderSettings", "m_partyLeagueDifferenceMax", "m_forbiddenLicenses", "m_optimizerConfig"};
};

template <> struct schema<bsn::MatchMaker::Handle> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::Handle";
    using members = list<
        member<0, &bsn::MatchMaker::Handle::region, integer<std::uint8_t, std::uint8_t{0u}, std::uint8_t{255u}>>,
        member<1, &bsn::MatchMaker::Handle::program_id, four>,
        member<3, &bsn::MatchMaker::Handle::id, integer<std::uint32_t, std::uint32_t{0u}, std::uint32_t{4294967295u}>>,
        member<4, &bsn::MatchMaker::Handle::version, integer<std::uint16_t, std::uint16_t{0u}, std::uint16_t{65535u}>>>;
    static constexpr std::array<std::string_view, 4> names{"m_region", "m_programId", "m_id", "m_version"};
};

template <> struct schema<bsn::Attribute::DeltaRequest_NewSpecialScope> {
    static constexpr std::string_view name = "Battlenet::Attribute::DeltaRequest::NewSpecialScope";
    using members = list<
        member<0, &bsn::Attribute::DeltaRequest_NewSpecialScope::scope, integer<bsn::Attribute::Scope, std::uint8_t{0u}, std::uint8_t{31u}>>>;
    static constexpr std::array<std::string_view, 1> names{"m_scope"};
};

template <> struct schema<bsn::Attribute::DeltaRequest_NewInstance> {
    static constexpr std::string_view name = "Battlenet::Attribute::DeltaRequest::NewInstance";
    using members = list<
        member<0, &bsn::Attribute::DeltaRequest_NewInstance::address, record<bsn::Attribute::Address>>,
        member<1, &bsn::Attribute::DeltaRequest_NewInstance::code, four>>;
    static constexpr std::array<std::string_view, 2> names{"m_address", "m_code"};
};

template <> struct schema<bsn::Attribute::DeltaRequest> {
    static constexpr std::string_view name = "Battlenet::Attribute::DeltaRequest";
    using members = list<
        variant<0, record<bsn::Attribute::DeltaRequest_NewSpecialScope>>,
        variant<1, nothing>,
        variant<2, record<bsn::Attribute::DeltaRequest_NewInstance>>>;
    static constexpr std::array<std::string_view, 3> names{"NewSpecialScope", "NewMaxPlayers", "NewInstance"};
};

template <> struct schema<bsn::MatchMaker::MapSpec> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::MapSpec";
    using members = list<
        member<0, &bsn::MatchMaker::MapSpec::link, record<bsn::S2Map::Link>>,
        member<1, &bsn::MatchMaker::MapSpec::deltas, array<0, 64, choice<bsn::Attribute::DeltaRequest, 0, 2>>>>;
    static constexpr std::array<std::string_view, 2> names{"m_link", "m_deltas"};
};

template <> struct schema<bsn::MatchMaker::Header> {
    static constexpr std::string_view name = "Battlenet::MatchMaker::Header";
    using members = list<
        member<0, &bsn::MatchMaker::Header::header_base, record<bsn::MatchMaker::HeaderBase>>,
        member<2, &bsn::MatchMaker::Header::handle, record<bsn::MatchMaker::Handle>>,
        member<3, &bsn::MatchMaker::Header::maps, array<0, 256, record<bsn::MatchMaker::MapSpec>>>>;
    static constexpr std::array<std::string_view, 3> names{"HeaderBase", "m_handle", "m_maps"};
};

}  // namespace bsn
}  // namespace sc2
