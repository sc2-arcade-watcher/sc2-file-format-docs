# PathRoot — Product Configuration System

## Overview

`PathRoot` is the engine's master product configuration singleton. It holds every product-specific string, file extension, mod path, expansion descriptor, cheat code, cursor name, and UI constant needed to differentiate StarCraft II from Heroes of the Storm — both products share the same binary.

A two-entry product table maps product IDs (0 = SC2, 1 = Heroes) to their respective initialization functions. SC2 is hardcoded as the default product; there is no command-line switch or runtime configuration to select the product at startup. The Heroes product entry exists in the product table but is dead code in the SC2 binary.

Each product's initialization function populates the `g_PathRoot` singleton with all product-specific values described in this document. The singleton is lazy-initialized on first access and is called from 50+ locations across the codebase.

For dependency loading and mod resolution, see [archive-system.md](archive-system.md).

---

### Product IDs are PE Resource Identifiers

At the start of initialization the client stores two product IDs: SC2 sets `1101`, Heroes sets `1101` and `1102`. They are Windows PE resource IDs, not product selection flags:

| ID | Resource | Content |
|----|----------|---------|
| 1101 | `RT_RCDATA` | Embedded configuration read at window creation (window title, icon) |
| 1102 | `RT_RCDATA` | Localized error strings |

Both are loaded with `FindResourceExW(NULL, RT_RCDATA, id, locale)` and parsed as `key=value\r\n` text; a lookup matches a key prefix and returns the text after `=`.

## Product Table

A two-entry product table maps product IDs to a record in read-only data:

| Index | Product ID | Name | Payment Code |
|-------|-----------|------|--------------|
| 0 | 1 | "Heroes" | `BLZHROPAY` |
| 1 | 0 | "SC2" | `BLZSC2PAY` |

```c
struct ProductEntry {
  /* +0x00 */ uint32_t  product_id;     // 0 = SC2, 1 = Heroes
  /* +0x04 */ uint32_t  pad;
  /* +0x08 */ char*     short_name;     // "SC2" or "Heroes"
  /* +0x10 */ void*     init_fn;        // routine that populates PathRoot for this product
};
```

---

## PathRoot Struct Layout (SC2 values)

The singleton is 1232 bytes (0x4D0). Field names are descriptive; `field_NN` marks fields whose role is not established. Values shown are the SC2 initialization values.

```c
struct PathRoot {                                              // 1232 bytes (0x4D0)

  // --- Identity & Display Names ---
  /* +0x000 */ wchar_t* app_user_model_id;                    // L"BlizzardEntertainment.StarCraftII.StarCraftII"
  /* +0x008 */ wchar_t* editor_user_model_id;                 // L"BlizzardEntertainment.StarCraftII.StarCraftIIEditor"
  /* +0x010 */ uint16_t field_10;                              // 101
  /* +0x018 */ wchar_t* process_name;                          // L"SC2_x64.exe"
  /* +0x020 */ char*    display_name;                          // "StarCraft II"
  /* +0x028 */ char*    display_name_test;                     // "StarCraft II Public Test"
  /* +0x030 */ char*    exe_name_test;                         // "StarCraft II Public Test.exe"
  /* +0x038 */ char*    exe_name;                              // "StarCraft II.exe"
  /* +0x040 */ char*    switcher_exe;                          // "SC2Switcher_x64.exe"
  /* +0x048 */ char*    editor_exe;                            // "StarCraft II Editor_x64 .exe"
  /* +0x050 */ char*    temp_dir;                              // "StarCraftIITemp\\"

  // --- File Extensions (16 types) ---
  /* +0x058 */ char*    ext_assets;                            // ".SC2Assets"
  /* +0x060 */ char*    ext_data;                              // ".SC2Data"
  /* +0x068 */ char*    ext_bank;                              // ".SC2Bank"
  /* +0x070 */ char*    ext_campaign;                          // ".SC2Campaign"
  /* +0x078 */ char*    ext_cutscene;                          // ".SC2Cutscene"
  /* +0x080 */ char*    ext_hotkeys;                           // ".SC2Hotkeys"
  /* +0x088 */ char*    ext_interface;                         // ".SC2Interface"
  /* +0x090 */ char*    ext_map;                               // ".SC2Map"
  /* +0x098 */ char*    ext_mod;                               // ".SC2Mod"
  /* +0x0A0 */ char*    ext_replay;                            // ".SC2Replay"
  /* +0x0A8 */ char*    ext_save;                              // ".SC2Save"
  /* +0x0B0 */ char*    ext_layout;                            // ".SC2Layout"
  /* +0x0B8 */ char*    ext_scene;                             // ".SC2Scene"
  /* +0x0C0 */ char*    ext_style;                             // ".SC2Style"
  /* +0x0C8 */ char*    ext_game;                              // ".game"

  // --- Mod & Content Paths ---
  /* +0x0D0 */ LocaleModEntry* locale_mod_table;  // 21-entry mod/campaign path table (see Locale Mod Dependency Table)
  /* +0x0D8 */ uint32_t locale_mod_count;                      // 21
  /* +0x0E0 */ char*    dev_mod_path;                          // "Mods/Dev.SC2Mod"
  /* +0x0E8 */ char*    core_mod_path;                         // "Mods/Core.SC2Mod"
  /* +0x0F0 */ char*    protocol_name;                         // "starcraft"
  /* +0x0F8 */ char*    url_protocol;                          // "URL:StarCraft Protocol"
  /* +0x100 */ char*    locale_index;                          // "Index.SC2Locale"
  /* +0x108 */ uint8_t  cvar_default_camerafollow;             // set by the init routine (CVar "camerafollow")
  /* +0x10C */ uint32_t cvar_default_controlgroupmode;         // set by the init routine (CVar "controlgroupmode")
  /* +0x110 */ uint32_t cvar_default_mousescrollspeed;         // 20 (CVar "mousescrollspeed")
  /* +0x118 */ char**   base_mod_paths;                        // {"Mods/Liberty.SC2Mod","Mods/Swarm.SC2Mod","Mods/Void.SC2Mod"}
  /* +0x120 */ uint32_t base_mod_count;                        // 3
  /* +0x128 */ char**   extra_mod_paths;                       // {"Mods/Liberty.SC2Mod","Mods/War3.SC2Mod","Campaigns/Liberty.SC2Campaign"}
  /* +0x130 */ uint32_t extra_mod_count;                       // 3

  // --- CVar Default Values (Audio) ---
  /* +0x134 */ float    cvar_default_musicvolume;              // 0.5 (CVar "musicvolume")
  /* +0x138 */ float    cvar_default_sounduivolume;            // 0.8 (CVar "sounduivolume")
  /* +0x13C */ float    cvar_default_soundeffectsvolume;       // 0.8 (CVar "soundeffectsvolume")
  /* +0x140 */ float    cvar_default_soundambiencevolume;      // 0.8 (CVar "soundambiencevolume")

  /* +0x144 */ uint32_t cvar_default_displayunitstatus;        // set by the init routine (CVar "displayunitstatus")

  // --- UI Status Strings & Product Descriptors ---
  /* +0x148 */ void*    unit_status_extra;                     // -> Unit Status Expansion Header
  /* +0x150 */ char**   unit_status_table;                     // -> Unit Status Strings
  /* +0x158 */ uint32_t unit_status_count;                     // 5
  /* +0x15C */ uint16_t field_15C;                             // 256 (low byte = voicechat default, false)
  /* +0x160 */ uint32_t product_fourcc_short;                  // 0x5332 = "S2" (little-endian)
  /* +0x168 */ char*    editor_display_name;                   // "StarCraft II Editor"
  /* +0x170 */ char*    retail_name;                           // "StarCraft II Retail"
  /* +0x178 */ char*    base_maps_dir;                         // "Base.SC2Maps"
  /* +0x180 */ uint16_t field_180;                             // 2560 (0x0A00)
  /* +0x182 */ uint8_t  field_182;                             // 16
  /* +0x188 */ char*    app_name_game;                         // "StarCraft II Game Application"
  /* +0x190 */ char*    app_name_editor;                       // "StarCraft II Editor Application"
  /* +0x198 */ char*    app_name_repair;                       // "StarCraft II Repair"
  /* +0x1A0 */ char*    app_name_game_global;                  // "StarCraft II Game Application (Global)"
  /* +0x1A8 */ char*    app_name_editor_global;                // "StarCraft II Editor Application (Global)"
  /* +0x1B0 */ char*    app_name_repair_global;                // "StarCraft II Repair (Global)"
  /* +0x1B8 */ char*    global_repair_path;                    // "Global\\StarCraft II Repair (Global)"

  // --- Version & Editor Config ---
  /* +0x1C0 */ uint8_t  version_major;                         // 5
  /* +0x1C1 */ uint8_t  version_minor;                         // 0
  /* +0x1C2 */ uint8_t  version_patch;                         // 15
  /* +0x1C8 */ char*    short_name;                            // "SC2"
  /* +0x1D0 */ uint32_t cvar_default_RejoinSaveInterval;       // 0 (CVar "RejoinSaveInterval")
  /* +0x1D8 */ char*    s2_tag;                                // "S2"
  /* +0x1E0 */ char*    s2_strings_xml;                        // "S2Strings.xml"
  /* +0x1E8 */ char*    editor_short_name;                     // "SC2Editor"
  /* +0x1F0 */ char*    editor_display;                        // "StarCraft II"
  /* +0x1F8 */ char*    docs_url;                              // "http://www.blizzard.com/SC2Docs/"

  // --- Additional File Extensions (Editor) ---
  /* +0x200 */ char*    ext_components;                        // ".SC2Components"
  /* +0x208 */ char*    ext_prefs;                             // ".SC2Prefs"
  /* +0x210 */ char*    ext_controls;                          // ".SC2Controls"
  /* +0x218 */ char*    ext_lighting;                          // ".SC2Lighting"
  /* +0x220 */ char*    ext_lib;                               // ".SC2Lib"
  /* +0x228 */ char*    ext_camera;                            // ".SC2Camera"
  /* +0x230 */ char*    ext_test_config;                       // ".SC2TestConfig"
  /* +0x238 */ char*    ext_publish;                           // ".SC2Publish"

  // --- Expansion & Campaign System ---
  /* +0x240 */ ModDescriptor* expansion_table;                  // -> Mod Descriptor Table
  /* +0x248 */ uint32_t expansion_count;                       // 22
  /* +0x250 */ char**   extra_mod_list;                        // -> Extra Mod List (9 entries)
  /* +0x258 */ uint32_t extra_mod_list_count;                  // 9
  /* +0x260 */ char**   race_fourcc_table;                     // -> {"Terr","Prot","Zerg"}
  /* +0x268 */ uint32_t race_fourcc_count;                     // 3
  /* +0x270 */ char**   expansion_era_table;                   // -> Expansion Eras
  /* +0x278 */ uint32_t expansion_era_count;                   // 6 (3 pairs: name+id)
  /* +0x280 */ char*    cheat_codes[25];                       // 25 slots to +0x340; slot 1 (+0x288) is NULL; 24 live strings (see Cheat Codes)


  // --- UI Layout, Fonts & Localization ---
  /* +0x348 */ char*    desc_index_layout;                     // "UI/Layout/DescIndex.SC2Layout"
  /* +0x350 */ char*    font_styles;                           // "UI/FontStyles.SC2Style"
  /* +0x358 */ char*    font_styles_localized;                 // "LocalizedData/FontStyles.SC2Style"
  /* +0x360 */ char*    base_data_dir;                         // "Base.SC2Data"
  /* +0x368 */ char*    game_strings;                          // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
  /* +0x370 */ char*    logos_mod;                             // "Logos.SC2Mod"
  /* +0x378 */ char*    editor_shared_mem;                     // "StarCraft II Editor Shared Memory"
  /* +0x380 */ char*    game_shared_mem;                       // "StarCraft II Game Shared Memory"

  // --- Product Identification ---
  /* +0x388 */ void*    cursor_name_table;                     // -> Cursor Names
  /* +0x390 */ uint32_t product_fourcc;                        // 0x53433248 = "SC2H" (big-endian FourCC)
  /* +0x394 */ uint8_t  field_394;                             // 1
  /* +0x398 */ char*    fourcc_short_1;                        // "SC2" (offset+920)
  /* +0x3A0 */ uint32_t field_3A0;                             // 1
  /* +0x3A8 */ char*    fourcc_short_2;                        // "SC2" (offset+936)
  /* +0x3B0 */ char*    url_scheme;                            // "starcraft:"
  /* +0x3B8 */ ExpansionBaseMod* expansion_base_mods;           // -> 4 entries: Liberty, Swarm, Void, VoidMulti
  /* +0x3C0 */ uint32_t expansion_base_mod_count;              // 4
  /* +0x3C8 */ char*    latest_expansion_name;                 // "Void"
  /* +0x3D0 */ void*    multi_expansion_mods;                  // -> multiplayer expansion names
  /* +0x3D8 */ void*    multi_mod_pairs;                       // -> {path, NULL/flag} pairs
  /* +0x3E0 */ uint32_t multi_mod_pair_count;                  // 4
  /* +0x3E8 */ void*    glue_mod_table;                        // -> {"Mods/Glue.SC2Mod", NULL, "Glue", NULL}
  /* +0x3F0 */ uint32_t glue_mod_entry_count;                  // 1
  /* +0x3F8 */ void*    glue_name_table;                       // -> "Glue"

  // --- Replay, Save & IPC ---
  /* +0x400 */ char*    multi_replay;                          // "Multi.SC2Replay"
  /* +0x408 */ char*    multi_save;                            // "Multi.SC2Save"
  /* +0x410 */ uint32_t table_1_count;                         // 3
  /* +0x418 */ void*    table_1_ptr;                           // -> Default Expansion IDs (first copy)
  /* +0x420 */ uint32_t table_2_count;                         // 3
  /* +0x428 */ void*    table_2_ptr;                           // -> Default Expansion IDs (second copy)
  /* +0x430 */ char*    campaign_first_map;                    // "Campaign/Void/PStory01.SC2Map"
  /* +0x438 */ uint32_t campaign_first_map_flags;              // 1
  /* +0x440 */ char*    ipc_mem_name;                          // "StarCraft II IPC Mem"
  /* +0x448 */ char*    replay_magic;                          // "StarCraft II replay\x1B"
  /* +0x450 */ char*    save_magic;                            // "StarCraft II save\x1B"
  /* +0x458 */ char*    dev_mod_path_2;                        // "Mods/Dev.SC2Mod"
  /* +0x460 */ char*    base_data_dir_2;                       // "Base.SC2Data"
  /* +0x468 */ char*    liberty_mod;                           // "Mods/Liberty.SC2Mod"
  /* +0x470 */ char*    shader_archive;                        // "Shaders.SC2Archive"
  /* +0x478 */ void*    campaign_map_table;                    // -> campaign base maps + expansion IDs
  /* +0x480 */ uint32_t campaign_map_count;                    // 6

  // --- Configuration & Payment ---
  /* +0x488 */ int64_t  field_488;                             // 0
  /* +0x490 */ uint32_t field_490;                             // 0
  /* +0x494 */ uint32_t config_flags;                          // 0x01010101 (packed byte flags)
  /* +0x498 */ uint32_t field_498;                             // 225
  /* +0x49C */ uint32_t field_49C;                             // 150
  /* +0x4A0 */ uint32_t field_4A0;                             // 6
  /* +0x4A4 */ uint32_t field_4A4;                             // 0x00010001
  /* +0x4A8 */ uint8_t  field_4A8;                             // 0
  /* +0x4B0 */ char*    open_paren;                            // " ("
  /* +0x4B8 */ char*    payment_code;                          // "BLZSC2PAY"
  /* +0x4C0 */ char*    engine_tag;                            // "SC2"
};
```

Sub-structure records referenced by the pointer fields are given with their tables below.

---

## File Extension Catalog

SC2 uses the following file extensions, each associated with a specific content type:

| Extension | Content Type |
|-----------|-------------|
| `.SC2Assets` | Asset bundle |
| `.SC2Data` | Data archive |
| `.SC2Bank` | Player bank (save data) |
| `.SC2Campaign` | Campaign archive |
| `.SC2Cutscene` | Cutscene |
| `.SC2Hotkeys` | Hotkey profile |
| `.SC2Interface` | UI interface |
| `.SC2Map` | Map file |
| `.SC2Mod` | Mod archive |
| `.SC2Replay` | Replay recording |
| `.SC2Save` | Saved game |
| `.SC2Layout` | UI layout |
| `.SC2Scene` | Scene |
| `.SC2Style` | Style sheet |
| `.game` | Generic game file |
| `.SC2Components` | Component bundle (editor) |
| `.SC2Prefs` | Preferences (editor) |
| `.SC2Controls` | Control scheme (editor) |
| `.SC2Lighting` | Lighting settings (editor) |
| `.SC2Lib` | Script library (editor) |
| `.SC2Camera` | Camera settings (editor) |
| `.SC2TestConfig` | Test configuration (editor) |
| `.SC2Publish` | Publish package (editor) |
| `.SC2Locale` | Locale index |
| `.SC2Archive` | Generic archive (e.g., `Shaders.SC2Archive`) |

---

## Expansion Eras

Three expansion eras are defined, each with a name string and an integer ID:

| Era | Internal Name | ID |
|-----|--------------|-----|
| Wings of Liberty | `Liberty` | 162 (0xA2) |
| Heart of the Swarm | `Swarm` | 259 (0x103) |
| Legacy of the Void | `Void` | 261 (0x105) |

Each era is stored as a 16-byte record: a name string pointer followed by a 64-bit integer ID. The era ID is used in campaign map entries and as a version discriminator in various subsystems.

```c
struct EraEntry {                        // 0x10 bytes, 3 entries
    /* +0x00 */ const char *name;        // era name string
    /* +0x08 */ uint64    era_id;        // integer era identifier
};
```

---

## Mod and Campaign Structure

### Mod Descriptor Table (22 entries)

Each mod descriptor records a short name, archive path, type flags, era index, and an optional FourCC brand tag. The table is static configuration data: it is the authoritative list of recognised expansion/campaign/mod identities, but it is not iterated at runtime by the dependency manager.

```c
struct ModDescriptor {                // 32 bytes (0x20)
    /* +0x00 */ const char *name;     // short key: "Core", "LibertyMod", ...
    /* +0x08 */ const char *path;     // archive path: "Mods/Core.SC2Mod", ...
    /* +0x10 */ uint32_t    type_flags; // bits below
    /* +0x14 */ uint32_t    era_idx;  // 0 = WoL/none, 1 = HotS, 2 = LotV
    /* +0x18 */ uint32_t    fourcc;   // little-endian FourCC brand tag; 0 = none
    /* +0x1C */ uint32_t    _pad;
};
```

`type_flags` bit meanings:
- `0x01` — single-player mod
- `0x02` — multiplayer mod
- `0x04` — campaign
- `0x08` — story campaign
- `0x10` — misc/optional
- `0x20` — glue/UI
- `0x40` — co-op component
- `0x61` — co-op combined (`0x40 | 0x20 | 0x01`)

| # | Name | Path | type_flags | era_idx | FourCC |
|---|------|------|-----------|---------|--------|
| 0 | Core | Mods/Core.SC2Mod | 0x00 | 0 | — |
| 1 | LibertyMod | Mods/Liberty.SC2Mod | 0x01 | 0 | WoL |
| 2 | LibertyMultiMod | Mods/LibertyMulti.SC2Mod | 0x02 | 0 | WoLX |
| 3 | LibertyCampaign | Campaigns/Liberty.SC2Campaign | 0x04 | 0 | — |
| 4 | LibertyStoryCampaign | Campaigns/LibertyStory.SC2Campaign | 0x08 | 0 | — |
| 5 | SwarmMod | Mods/Swarm.SC2Mod | 0x01 | 1 | HotS |
| 6 | SwarmMultiMod | Mods/SwarmMulti.SC2Mod | 0x02 | 1 | HoSX |
| 7 | SwarmCampaign | Campaigns/Swarm.SC2Campaign | 0x04 | 1 | — |
| 8 | SwarmStoryCampaign | Campaigns/SwarmStory.SC2Campaign | 0x08 | 1 | — |
| 9 | VoidMod | Mods/Void.SC2Mod | 0x01 | 2 | LotV |
| 10 | VoidMultiMod | Mods/VoidMulti.SC2Mod | 0x02 | 2 | LoVX |
| 11 | VoidCampaign | Campaigns/Void.SC2Campaign | 0x04 | 2 | — |
| 12 | VoidStoryCampaign | Campaigns/VoidStory.SC2Campaign | 0x08 | 2 | — |
| 13 | War3 | Mods/War3.SC2Mod | 0x10 | 0 | — |
| 14 | NovaStoryAssets | Mods/NovaStoryAssets.SC2Mod | 0x10 | 0 | — |
| 15 | StarCoop | Mods/StarCoop/StarCoop.SC2Mod | 0x61 | 0 | — |
| 16 | Glue | Mods/Glue.SC2Mod | 0x20 | 0 | Glue |
| 17 | BalanceMultiMod | Mods/BalanceMulti.SC2Mod | 0x02 | 2 | Blnc |
| 18 | WarCoop | Mods/WarCoop.SC2Mod | 0x10 | 0 | — |
| 19 | WarClassic | Mods/WarCoop/WarClassic.SC2Mod | 0x01 | 0 | — |
| 20 | WarClassicSystem | Mods/WarCoop/WarClassicSystem.SC2Mod | 0x01 | 0 | — |
| 21 | WarCoopData | Mods/WarCoop/WarCoopData.SC2Mod | 0x61 | 0 | — |

The "X"-suffixed FourCCs (WoLX, HoSX, LoVX) are the cross-expansion multiplayer mod tags.

### Extra Mod List (9 entries)

Additional mods loaded outside the main descriptor table:

| # | Path |
|---|------|
| 0 | Campaigns/SwarmStoryUtil.SC2Mod |
| 1 | Mods/Challenges.SC2Mod |
| 2 | Mods/AlliedCommanders.SC2Mod |
| 3 | Mods/VoidPrologue.SC2Mod |
| 4 | Campaigns/SwarmDev.SC2Campaign |
| 5 | Mods/War3Data.SC2Mod |
| 6 | Mods/War3Multi.SC2Mod |
| 7 | Mods/MissionPacks/CampaignCommon.SC2Mod |
| 8 | Mods/MissionPacks/NovaCampaign.SC2Mod |

### Locale Mod Dependency Table (21 entries)

Each entry is a mod path paired with an ordered dependency chain (up to 4 parents) that defines the load order for locale data. For archive loading and resolution, see [archive-system.md](archive-system.md). Each record is 40 bytes: the mod's own path followed by an array of up to 4 parent paths (NULL-terminated). The parents are resolved parent-first, so a mod's locale data loads after that of every mod it depends on. A mod that has no entry in this table has its locale sub-archives skipped.

```c
struct LocaleModEntry {                  // 0x28 bytes, 21 entries
    /* +0x00 */ const char *mod;         // this mod's path
    /* +0x08 */ const char *parent[4];   // dependency chain (NULL-terminated)
};
```

| # | Primary Mod | Dependencies |
|---|-------------|-------------|
| 0 | Mods/Liberty.SC2Mod | — |
| 1 | Mods/LibertyMulti.SC2Mod | Liberty |
| 2 | Campaigns/Liberty.SC2Campaign | Liberty |
| 3 | Campaigns/LibertyStory.SC2Campaign | Liberty Campaign |
| 4 | Mods/Swarm.SC2Mod | Liberty |
| 5 | Mods/SwarmMulti.SC2Mod | Swarm |
| 6 | Campaigns/Swarm.SC2Campaign | Liberty Campaign, Swarm |
| 7 | Campaigns/SwarmStory.SC2Campaign | Swarm Campaign |
| 8 | Campaigns/SwarmDev.SC2Campaign | SwarmStory Campaign |
| 9 | Mods/Void.SC2Mod | Swarm |
| 10 | Mods/VoidMulti.SC2Mod | Void |
| 11 | Campaigns/Void.SC2Campaign | Swarm Campaign, Void |
| 12 | Campaigns/VoidStory.SC2Campaign | Void Campaign |
| 13 | Mods/War3.SC2Mod | — |
| 14 | Mods/NovaStoryAssets.SC2Mod | Void Campaign |
| 15 | Mods/Glue.SC2Mod | — |
| 16 | Mods/BalanceMulti.SC2Mod | Void |
| 17 | Mods/StarCoop/StarCoop.SC2Mod | Void Campaign |
| 18 | Mods/WarCoop/WarClassic.SC2Mod | Liberty, War3 |
| 19 | Mods/WarCoop/WarClassicSystem.SC2Mod | WarClassic |
| 20 | Mods/WarCoop/WarCoopData.SC2Mod | WarClassicSystem |

### Campaign Base Maps (6 entries)

Campaign base map archives and their associated expansion eras: Each record is 24 bytes: maps path pointer, era name pointer, 64-bit era ID.

```c
struct CampaignMapEntry {                // 0x18 bytes, 6 entries
    /* +0x00 */ const char *maps_path;   // e.g. "Campaigns/Liberty.SC2Campaign/Base.SC2Maps"
    /* +0x08 */ const char *era_name;    // e.g. "Liberty"
    /* +0x10 */ uint64    era_id;        // integer era identifier
};
```

| # | Base Maps Path | Era | Era ID |
|---|---------------|-----|--------|
| 0 | Campaigns/Liberty.SC2Campaign/Base.SC2Maps | Liberty | 162 |
| 1 | Campaigns/Swarm.SC2Campaign/Base.SC2Maps | Swarm | 259 |
| 2 | Campaigns/Void.SC2Campaign/Base.SC2Maps | Void | 261 |
| 3 | Mods/NovaStoryAssets.SC2Mod/Base.SC2Maps | Nova1 | 0x4083 |
| 4 | Mods/NovaStoryAssets.SC2Mod/Base2.SC2Maps | Nova2 | 0x4095 |
| 5 | Mods/NovaStoryAssets.SC2Mod/Base3.SC2Maps | Nova3 | 0x4096 |

### Multiplayer Mod Stacking Chain (4 entries)

Multiplayer mods stack cumulatively across expansions:

| # | Path | Behavior |
|---|------|----------|
| 0 | Mods/LibertyMulti.SC2Mod | Standalone |
| 1 | Mods/SwarmMulti.SC2Mod | Stacks on previous |
| 2 | Mods/VoidMulti.SC2Mod | Stacks on previous |
| 3 | Mods/BalanceMulti.SC2Mod | Stacks on previous |

Multiplayer expansion names: `Liberty`, `Swarm`, `Void`, `Balance`.

```c
struct MultiModEntry {                   // 0x10 bytes, 4 entries
    /* +0x00 */ const char *path;        // mod path
    /* +0x08 */ uint64    requires_prev; // 0=standalone, 1=stacks on previous
};
```

Each record is 16 bytes: a path pointer and a 64-bit `requires_prev` flag (0 = standalone, 1 = stacks on the previous entry). The `meleeMod` CVar selects how far up the chain is loaded (see [archive-system.md](archive-system.md)).

### Expansion Base Mods (4 entries)

Probed in order at startup to decide which expansions are installed. Each record is 16 bytes: a path pointer and a 64-bit `skip_check` flag (0 = verify the mod on disk, non-zero = skip the check). All four entries have `skip_check = 0`.

```c
struct ExpansionBaseMod {                // 0x10 bytes, 4 entries
    /* +0x00 */ const char *path;        // mod path
    /* +0x08 */ uint64    skip_check;    // 0 = verify the mod on disk, non-zero = skip the check
};
```

| # | Path |
|---|------|
| 0 | `Mods/Liberty.SC2Mod` |
| 1 | `Mods/Swarm.SC2Mod` |
| 2 | `Mods/Void.SC2Mod` |
| 3 | `Mods/VoidMulti.SC2Mod` |

### Base Mod Paths

Three base mods define the core game content for single-player and form the foundation for the multiplayer stacking chain:

- `Mods/Liberty.SC2Mod`
- `Mods/Swarm.SC2Mod`
- `Mods/Void.SC2Mod`

The latest expansion is `Void`; it serves as the default `meleeMod` CVar value.

---

## Race FourCCs

| Race | FourCC |
|------|--------|
| Terran | `Terr` |
| Protoss | `Prot` |
| Zerg | `Zerg` |

---

## Cursor Names

The cursor name table contains 12 entries (in order):

`Arrow`, `Wait`, `Crosshairs`, `DragScroll`, `EditBar`, `ResizeVertical`, `ResizeHorizontal`, `ResizeDiagonalLeft`, `ResizeDiagonalRight`, `Hyperlink`, `GripOpen`, `GripClosed`.

---

## Unit Status Strings and Expansion Header

Five unit-status strings: `@UI/UnitStatusNormal`, `@UI/UnitStatusTargeting`, `@UI/UnitStatusSelected`, `@UI/UnitStatusDamaged`, `@UI/UnitStatusAlways`.

A 0x20-byte header sits immediately before the Mod Descriptor Table in the same data block. The `unit_status_extra` field points to it; `expansion_table` skips it and points to the first `ModDescriptor` at +0x20.

```c
struct UnitStatusExpansionHeader {   // 0x20 bytes
    /* +0x00 */ uint32  expansion_group_idx[5];  // {0,1,2,3,4} - maps each unit-status slot to an expansion group
    /* +0x14 */ uint32  _pad[3];
};
// Followed immediately by ModDescriptor[22] at +0x20
```

## Default Expansion IDs

Two identical 3-entry `uint32` tables, `{0, 1, 2}` (WoL, HotS, LotV era indices), referenced by the `table_1_ptr` and `table_2_ptr` fields.

---

## CVar Default Values

PathRoot seeds initial default values for 13 CVars at engine startup, before user overrides from `Variables.txt` are applied. Audio defaults in particular come from PathRoot float fields.

| CVar Name | Type | PathRoot Offset | SC2 Default | HotS Default |
|-----------|------|----------------|-------------|--------------|
| `camerafollow` | bool | +0x108 | (from init) | (from init) |
| `controlgroupmode` | int | +0x10C | (from init) | (from init) |
| `mousescrollspeed` | int | +0x110 | 20 | 50 |
| `musicvolume` | float | +0x134 | 0.5 | 1.0 |
| `sounduivolume` | float | +0x138 | 0.8 | 1.0 |
| `soundeffectsvolume` | float | +0x13C | 0.8 | 1.0 |
| `soundambiencevolume` | float | +0x140 | 0.8 | 1.0 |
| `displayunitstatus` | int | +0x144 | (from init) | (from init) |
| `voicechat` | bool | +0x15C | false | (from init) |
| `RejoinSaveInterval` | int | +0x1D0 | 0 | 90000 |
| `sharedPath` | string | +0x0E8 | `core_mod_path` | `core_mod_path` |
| `meleeMod` | string | +0x3C8 | `latest_expansion_name` ("Void") | (from init) |
| `CachePath` | string | +0x468 | `liberty_mod` path | (from init) |

See [cvariable-list.md](cvariable-list.md) for the full CVar list.

---

## Version Info

A 12-byte version structure is filled from PathRoot fields on demand:

```c
struct VersionInfo {                    // 12 bytes
    /* +0x00 */ uint8_t  flags;         // always 1
    /* +0x01 */ uint8_t  major;         // version major (e.g. 5)
    /* +0x02 */ uint8_t  minor;         // version minor (e.g. 0)
    /* +0x03 */ uint8_t  patch;         // version patch (e.g. 15)
    /* +0x04 */ uint32_t build_number;  // compile-time build constant
    /* +0x08 */ uint32_t data_build;    // data build number (may diverge from code build in hotfixes)
};
```

In hotfix builds, `data_build` may differ from `build_number` when content is updated without recompiling the executable. Two separate accessors exist for this reason — one returns the code build number and one returns the data build number.

The full version string format is `<major>.<minor>.<patch>.<build_number>`.

---

## Cheat Codes

All 24 cheat code strings are stored in PathRoot, in a 25-slot table whose second slot is empty. They are registered as debug command names, so typing one dispatches the matching debug command. Heroes of the Storm initialization zeroes all cheat slots — cheats are SC2-only.

| Offset | Cheat Code | Pop Culture Reference |
|--------|-----------|----------------------|
| +0x280 | HanShotFirst | Star Wars |
| +0x290 | LetsJustBugOutAndCallItEven | Aliens |
| +0x298 | CatFoodForPrawnGuns | District 9 |
| +0x2A0 | ImADoctorNotARoachJim | Star Trek |
| +0x2A8 | Bunker55AliveInside | Left 4 Dead |
| +0x2B0 | MoreDotsMoreDots | Onyxia Wipe Animation (WoW) |
| +0x2B8 | WhoRunBarterTown | Mad Max |
| +0x2C0 | TerribleTerribleDamage | Blizzard meme |
| +0x2C8 | SpectralTiger | WoW TCG mount |
| +0x2D0 | NeverGiveUpNeverSurrender | Galaxy Quest |
| +0x2D8 | TyuHasLeftTheGame | SC2 community meme |
| +0x2E0 | DradisContact | Battlestar Galactica |
| +0x2E8 | TookTheRedPill | The Matrix |
| +0x2F0 | SoSayWeAll | Battlestar Galactica |
| +0x2F8 | Jaynestown | Firefly |
| +0x300 | GoTeamVenture | The Venture Bros |
| +0x308 | IAmIronMan | Marvel / Iron Man |
| +0x310 | RealMenDrillDeep | Gurren Lagann |
| +0x318 | WhatIsBestInLife | Conan the Barbarian |
| +0x320 | LeaveYourSleep | Song by Akira Yamaoka |
| +0x328 | EyeOfSauron | Lord of the Rings |
| +0x330 | StayClassyMarSara | Anchorman |
| +0x338 | WhySoSerious | The Dark Knight |
| +0x340 | HoradricCube | Diablo II |
