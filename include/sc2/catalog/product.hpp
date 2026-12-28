// SPDX-License-Identifier: MIT
// Product constants: file extensions, mods, expansions of build 96921. Generated; do not edit.
// Source: data of the SC2 product in the client executable, build 96921.
#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace sc2::catalog {

struct file_extension {
    std::string_view extension;
    std::string_view content;  // what such a file holds; our words, not the client's
};

struct era {
    std::string_view name;
    std::string_view internal_name;
    std::uint32_t id;
    std::uint32_t id_high;
};

struct mod {
    std::string_view name;
    std::string_view path;
    std::uint32_t type_flags;  // 0x01 mod, 0x02 multiplayer mod, 0x04 campaign, 0x08 story campaign; 0x10, 0x20 and 0x40 are not known
    std::uint32_t era_index;   // 0 = Wings of Liberty or none, 1 = Heart of the Swarm, 2 = Legacy of the Void
    std::string_view label;    // short label, empty if the client has none
};

struct mod_dependency {
    std::string_view mod;
    std::string_view depends_on;  // one direct dependency; a mod with several has several rows, one with none has no row
};

inline constexpr std::array<file_extension, 25> file_extensions{{
    {".SC2Assets", "Asset bundle"},
    {".SC2Data", "Data archive"},
    {".SC2Bank", "Player bank (save data)"},
    {".SC2Campaign", "Campaign archive"},
    {".SC2Cutscene", "Cutscene"},
    {".SC2Hotkeys", "Hotkey profile"},
    {".SC2Interface", "UI interface"},
    {".SC2Map", "Map file"},
    {".SC2Mod", "Mod archive"},
    {".SC2Replay", "Replay recording"},
    {".SC2Save", "Saved game"},
    {".SC2Layout", "UI layout"},
    {".SC2Scene", "Scene"},
    {".SC2Style", "Style sheet"},
    {".game", "Generic game file"},
    {".SC2Components", "Component bundle (editor)"},
    {".SC2Prefs", "Preferences (editor)"},
    {".SC2Controls", "Control scheme (editor)"},
    {".SC2Lighting", "Lighting settings (editor)"},
    {".SC2Lib", "Script library (editor)"},
    {".SC2Camera", "Camera settings (editor)"},
    {".SC2TestConfig", "Test configuration (editor)"},
    {".SC2Publish", "Publish package (editor)"},
    {".SC2Locale", "Locale index"},
    {".SC2Archive", "Generic archive (e.g., Shaders.SC2Archive)"},
}};

inline constexpr std::array<era, 6> eras{{
    {"Wings of Liberty", "Liberty", 162, 0},
    {"Heart of the Swarm", "Swarm", 259, 0},
    {"Legacy of the Void", "Void", 261, 0},
    {"Nova pack 1", "Nova1", 16515, 1},
    {"Nova pack 2", "Nova2", 16533, 1},
    {"Nova pack 3", "Nova3", 16534, 1},
}};

inline constexpr std::array<mod, 22> mods{{
    {"Core", "Mods/Core.SC2Mod", 0x00, 0, ""},
    {"LibertyMod", "Mods/Liberty.SC2Mod", 0x01, 0, "WoL"},
    {"LibertyMultiMod", "Mods/LibertyMulti.SC2Mod", 0x02, 0, "WoLX"},
    {"LibertyCampaign", "Campaigns/Liberty.SC2Campaign", 0x04, 0, ""},
    {"LibertyStoryCampaign", "Campaigns/LibertyStory.SC2Campaign", 0x08, 0, ""},
    {"SwarmMod", "Mods/Swarm.SC2Mod", 0x01, 1, "HotS"},
    {"SwarmMultiMod", "Mods/SwarmMulti.SC2Mod", 0x02, 1, "HoSX"},
    {"SwarmCampaign", "Campaigns/Swarm.SC2Campaign", 0x04, 1, ""},
    {"SwarmStoryCampaign", "Campaigns/SwarmStory.SC2Campaign", 0x08, 1, ""},
    {"VoidMod", "Mods/Void.SC2Mod", 0x01, 2, "LotV"},
    {"VoidMultiMod", "Mods/VoidMulti.SC2Mod", 0x02, 2, "LoVX"},
    {"VoidCampaign", "Campaigns/Void.SC2Campaign", 0x04, 2, ""},
    {"VoidStoryCampaign", "Campaigns/VoidStory.SC2Campaign", 0x08, 2, ""},
    {"War3", "Mods/War3.SC2Mod", 0x10, 0, ""},
    {"NovaStoryAssets", "Mods/NovaStoryAssets.SC2Mod", 0x10, 0, ""},
    {"StarCoop", "Mods/StarCoop/StarCoop.SC2Mod", 0x61, 0, ""},
    {"Glue", "Mods/Glue.SC2Mod", 0x20, 0, "Glue"},
    {"BalanceMultiMod", "Mods/BalanceMulti.SC2Mod", 0x02, 2, "Blnc"},
    {"WarCoop", "Mods/WarCoop.SC2Mod", 0x10, 0, ""},
    {"WarClassic", "Mods/WarCoop/WarClassic.SC2Mod", 0x01, 0, ""},
    {"WarClassicSystem", "Mods/WarCoop/WarClassicSystem.SC2Mod", 0x01, 0, ""},
    {"WarCoopData", "Mods/WarCoop/WarCoopData.SC2Mod", 0x61, 0, ""},
}};

inline constexpr std::array<mod_dependency, 21> mod_dependencies{{
    {"Mods/LibertyMulti.SC2Mod", "Mods/Liberty.SC2Mod"},
    {"Campaigns/Liberty.SC2Campaign", "Mods/Liberty.SC2Mod"},
    {"Campaigns/LibertyStory.SC2Campaign", "Campaigns/Liberty.SC2Campaign"},
    {"Mods/Swarm.SC2Mod", "Mods/Liberty.SC2Mod"},
    {"Mods/SwarmMulti.SC2Mod", "Mods/Swarm.SC2Mod"},
    {"Campaigns/Swarm.SC2Campaign", "Campaigns/Liberty.SC2Campaign"},
    {"Campaigns/Swarm.SC2Campaign", "Mods/Swarm.SC2Mod"},
    {"Campaigns/SwarmStory.SC2Campaign", "Campaigns/Swarm.SC2Campaign"},
    {"Campaigns/SwarmDev.SC2Campaign", "Campaigns/SwarmStory.SC2Campaign"},
    {"Mods/Void.SC2Mod", "Mods/Swarm.SC2Mod"},
    {"Mods/VoidMulti.SC2Mod", "Mods/Void.SC2Mod"},
    {"Campaigns/Void.SC2Campaign", "Campaigns/Swarm.SC2Campaign"},
    {"Campaigns/Void.SC2Campaign", "Mods/Void.SC2Mod"},
    {"Campaigns/VoidStory.SC2Campaign", "Campaigns/Void.SC2Campaign"},
    {"Mods/NovaStoryAssets.SC2Mod", "Campaigns/Void.SC2Campaign"},
    {"Mods/BalanceMulti.SC2Mod", "Mods/Void.SC2Mod"},
    {"Mods/StarCoop/StarCoop.SC2Mod", "Campaigns/Void.SC2Campaign"},
    {"Mods/WarCoop/WarClassic.SC2Mod", "Mods/Liberty.SC2Mod"},
    {"Mods/WarCoop/WarClassic.SC2Mod", "Mods/War3.SC2Mod"},
    {"Mods/WarCoop/WarClassicSystem.SC2Mod", "Mods/WarCoop/WarClassic.SC2Mod"},
    {"Mods/WarCoop/WarCoopData.SC2Mod", "Mods/WarCoop/WarClassicSystem.SC2Mod"},
}};

}  // namespace sc2::catalog
