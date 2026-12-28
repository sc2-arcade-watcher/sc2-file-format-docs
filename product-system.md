# PathRoot — Product Configuration System

## Overview

`PathRoot` is the engine's master product configuration singleton. It holds every product-specific string, file extension, mod path, expansion descriptor, cheat code, cursor name, and UI constant needed to differentiate StarCraft II from Heroes of the Storm — both products share the same binary.

A two-entry product table maps product IDs (0 = SC2, 1 = Heroes) to their respective initialization functions. SC2 is hardcoded as the default product; there is no command-line switch or runtime configuration to select the product at startup. The Heroes product entry exists in the product table but is dead code in the SC2 binary.

Each product's initialization function populates the `g_PathRoot` singleton with all product-specific values described in this document. The singleton is lazy-initialized on first access and is called from 50+ locations across the codebase.

For dependency loading and mod resolution, see [archive-system.md](archive-system.md). File extensions, mods with their dependencies and expansions are also available as [product-96921.json](data/product-96921.json) and as C++ tables in [product.hpp](include/sc2/catalog/product.hpp).

---

### Product IDs are PE Resource Identifiers

At the start of initialization, SC2 and Heroes both store the same two IDs, `1101` and `1102`. They are Windows PE resource IDs, not product selection flags:

| ID | Resource | Content |
|----|----------|---------|
| 1101 | `RT_RCDATA` | Embedded UI strings, such as the window title (the window icon is a separate icon resource, ID 101) |
| 1102 | `RT_RCDATA` | Localized error strings |

Both are loaded with `FindResourceExW(NULL, RT_RCDATA, id, locale)` and parsed as `key=value\r\n` text; a lookup matches a key prefix and returns the text after `=`.

## Product Table

A two-entry product table maps product IDs to a record in read-only data:

| Index | Product ID | Name | Payment Code |
|-------|-----------|------|--------------|
| 0 | 1 | "Heroes" | `BLZHROPAY` |
| 1 | 0 | "SC2" | `BLZSC2PAY` |

<!-- generated: struct:ProductEntry -->
```c
struct ProductEntry {                   // 24 bytes (0x18)
    /* +0x00 */ uint32_t         product_id;  // 0 = SC2, 1 = Heroes
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ char *           short_name;  // "SC2" or "Heroes"
    /* +0x10 */ void (*init_fn)(void *);      // routine that populates PathRoot for this product
};
```
<!-- /generated: struct:ProductEntry -->

---

## PathRoot Struct Layout (SC2 values)

The singleton is <!-- generated: size:PathRoot -->1232<!-- /generated: size:PathRoot --> bytes (0x4D0). Field names are descriptive; `field_NN` marks fields whose role is not established. Values shown are the SC2 initialization values.

<!-- generated: struct:PathRoot -->
```c
struct PathRoot {                       // 1232 bytes (0x4D0)
    /* +0x000 */ const wchar_t *  app_user_model_id;          // L"BlizzardEntertainment.StarCraftII.StarCraftII"
    /* +0x008 */ const wchar_t *  editor_user_model_id;       // L"BlizzardEntertainment.StarCraftII.StarCraftIIEditor"
    /* +0x010 */ uint16_t         field_10;                   // 101; resource ID of the window icon
    /* +0x012 */ char             _pad_12[6];
    /* +0x018 */ const wchar_t *  process_name;               // L"SC2_x64.exe"
    /* +0x020 */ const char *     display_name;               // "StarCraft II"
    /* +0x028 */ const char *     display_name_test;          // "StarCraft II Public Test"
    /* +0x030 */ const char *     exe_name_test;              // "StarCraft II Public Test.exe"
    /* +0x038 */ const char *     exe_name;                   // "StarCraft II.exe"
    /* +0x040 */ const char *     switcher_exe;               // "SC2Switcher_x64.exe"
    /* +0x048 */ const char *     editor_exe;                 // "StarCraft II Editor_x64 .exe"
    /* +0x050 */ const char *     temp_dir;                   // "StarCraftIITemp\\"
    /* +0x058 */ const char *     ext_assets;                 // ".SC2Assets"
    /* +0x060 */ const char *     ext_data;                   // ".SC2Data"
    /* +0x068 */ const char *     ext_bank;                   // ".SC2Bank"
    /* +0x070 */ const char *     ext_campaign;               // ".SC2Campaign"
    /* +0x078 */ const char *     ext_cutscene;               // ".SC2Cutscene"
    /* +0x080 */ const char *     ext_hotkeys;                // ".SC2Hotkeys"
    /* +0x088 */ const char *     ext_interface;              // ".SC2Interface"
    /* +0x090 */ const char *     ext_map;                    // ".SC2Map"
    /* +0x098 */ const char *     ext_mod;                    // ".SC2Mod"
    /* +0x0A0 */ const char *     ext_replay;                 // ".SC2Replay"
    /* +0x0A8 */ const char *     ext_save;                   // ".SC2Save"
    /* +0x0B0 */ const char *     ext_layout;                 // ".SC2Layout"
    /* +0x0B8 */ const char *     ext_scene;                  // ".SC2Scene"
    /* +0x0C0 */ const char *     ext_style;                  // ".SC2Style"
    /* +0x0C8 */ const char *     ext_game;                   // ".game"
    /* +0x0D0 */ LocaleModEntry * locale_mod_table;           // -> 21 LocaleModEntry records: a mod path and the mods it depends on
    /* +0x0D8 */ uint32_t         locale_mod_count;           // 21
    /* +0x0DC */ char             _pad_DC[4];
    /* +0x0E0 */ const char *     dev_mod_path;               // "Mods/Dev.SC2Mod"
    /* +0x0E8 */ const char *     core_mod_path;              // "Mods/Core.SC2Mod"; default of CVar "sharedPath"
    /* +0x0F0 */ const char *     protocol_name;              // "starcraft"
    /* +0x0F8 */ const char *     url_protocol;               // "URL:StarCraft Protocol"
    /* +0x100 */ const char *     locale_index;               // "Index.SC2Locale"
    /* +0x108 */ uint8_t          cvar_default_camerafollow;  // default of CVar "camerafollow"; 0 for SC2 (not written by the init routine), 1 for Heroes
    /* +0x109 */ char             _pad_109[3];
    /* +0x10C */ uint32_t         cvar_default_controlgroupmode;  // default of CVar "controlgroupmode"; 0 for SC2
    /* +0x110 */ uint32_t         cvar_default_mousescrollspeed;  // 20 (CVar "mousescrollspeed")
    /* +0x114 */ char             _pad_114[4];
    /* +0x118 */ const char **    base_mod_paths;             // {"Mods/Liberty.SC2Mod","Mods/Swarm.SC2Mod","Mods/Void.SC2Mod"}
    /* +0x120 */ uint32_t         base_mod_count;             // 3
    /* +0x124 */ char             _pad_124[4];
    /* +0x128 */ const char **    extra_mod_paths;            // {"Mods/Liberty.SC2Mod","Mods/War3.SC2Mod","Campaigns/Liberty.SC2Campaign"}
    /* +0x130 */ uint32_t         extra_mod_count;            // 3
    /* +0x134 */ float            cvar_default_musicvolume;   // 0.5 (CVar "musicvolume")
    /* +0x138 */ float            cvar_default_sounduivolume;  // 0.8 (CVar "sounduivolume")
    /* +0x13C */ float            cvar_default_soundeffectsvolume;  // 0.8 (CVar "soundeffectsvolume")
    /* +0x140 */ float            cvar_default_soundambiencevolume;  // 0.8 (CVar "soundambiencevolume")
    /* +0x144 */ uint32_t         cvar_default_displayunitstatus;  // default of CVar "displayunitstatus"; 0 for SC2
    /* +0x148 */ const void *     unit_status_extra;          // -> one uint32 per unit-status option, parallel to unit_status_table: the value of that option
    /* +0x150 */ const char **    unit_status_table;          // -> unit_status_count string keys, "@UI/UnitStatusNormal" ... "@UI/UnitStatusAlways"
    /* +0x158 */ uint32_t         unit_status_count;          // 5
    /* +0x15C */ uint16_t         field_15C;                  // 256; low byte is the default of CVar "voicechat" (false)
    /* +0x15E */ char             _pad_15E[2];
    /* +0x160 */ uint32_t         product_fourcc_short;       // 0x5332, the multi-character code 'S2'
    /* +0x164 */ char             _pad_164[4];
    /* +0x168 */ const char *     editor_display_name;        // "StarCraft II Editor"
    /* +0x170 */ const char *     retail_name;                // "StarCraft II Retail"
    /* +0x178 */ const char *     base_maps_dir;              // "Base.SC2Maps"
    /* +0x180 */ uint16_t         field_180;                  // 2560 (0x0A00)
    /* +0x182 */ uint8_t          field_182;                  // 16
    /* +0x183 */ char             _pad_183[5];
    /* +0x188 */ const char *     app_name_game;              // "StarCraft II Game Application"
    /* +0x190 */ const char *     app_name_editor;            // "StarCraft II Editor Application"
    /* +0x198 */ const char *     app_name_repair;            // "StarCraft II Repair"
    /* +0x1A0 */ const char *     app_name_game_global;       // "StarCraft II Game Application (Global)"
    /* +0x1A8 */ const char *     app_name_editor_global;     // "StarCraft II Editor Application (Global)"
    /* +0x1B0 */ const char *     app_name_repair_global;     // "StarCraft II Repair (Global)"
    /* +0x1B8 */ const char *     global_repair_path;         // "Global\\StarCraft II Repair (Global)"
    /* +0x1C0 */ uint8_t          version_major;              // 5
    /* +0x1C1 */ uint8_t          version_minor;              // 0
    /* +0x1C2 */ uint8_t          version_patch;              // 15
    /* +0x1C3 */ char             _pad_1C3[5];
    /* +0x1C8 */ const char *     short_name;                 // "SC2"
    /* +0x1D0 */ uint32_t         cvar_default_RejoinSaveInterval;  // 0 (CVar "RejoinSaveInterval")
    /* +0x1D4 */ char             _pad_1D4[4];
    /* +0x1D8 */ const char *     s2_tag;                     // "S2"
    /* +0x1E0 */ const char *     s2_strings_xml;             // "S2Strings.xml"
    /* +0x1E8 */ const char *     editor_short_name;          // "SC2Editor"
    /* +0x1F0 */ const char *     editor_display;             // "StarCraft II"
    /* +0x1F8 */ const char *     docs_url;                   // "http://www.blizzard.com/SC2Docs/"
    /* +0x200 */ const char *     ext_components;             // ".SC2Components"
    /* +0x208 */ const char *     ext_prefs;                  // ".SC2Prefs"
    /* +0x210 */ const char *     ext_controls;               // ".SC2Controls"
    /* +0x218 */ const char *     ext_lighting;               // ".SC2Lighting"
    /* +0x220 */ const char *     ext_lib;                    // ".SC2Lib"
    /* +0x228 */ const char *     ext_camera;                 // ".SC2Camera"
    /* +0x230 */ const char *     ext_test_config;            // ".SC2TestConfig"
    /* +0x238 */ const char *     ext_publish;                // ".SC2Publish"
    /* +0x240 */ ModDescriptor *  expansion_table;            // -> expansion_count ModDescriptor records
    /* +0x248 */ uint32_t         expansion_count;            // 22
    /* +0x24C */ char             _pad_24C[4];
    /* +0x250 */ const char **    extra_mod_list;             // -> extra_mod_list_count mod paths
    /* +0x258 */ uint32_t         extra_mod_list_count;       // 9
    /* +0x25C */ char             _pad_25C[4];
    /* +0x260 */ const char **    race_fourcc_table;          // -> {"Terr","Prot","Zerg"}
    /* +0x268 */ uint32_t         race_fourcc_count;          // 3
    /* +0x26C */ char             _pad_26C[4];
    /* +0x270 */ const void *     expansion_era_table;        // -> expansion_era_count EraEntry records
    /* +0x278 */ uint32_t         expansion_era_count;        // 6, the number of EraEntry records
    /* +0x27C */ char             _pad_27C[4];
    /* +0x280 */ const char *     cheat_codes[25];            // 25 cheat-code strings indexed by debug command slot; slot 1 is NULL, the other 24 are set
    /* +0x348 */ const char *     desc_index_layout;          // "UI/Layout/DescIndex.SC2Layout"
    /* +0x350 */ const char *     font_styles;                // "UI/FontStyles.SC2Style"
    /* +0x358 */ const char *     font_styles_localized;      // "LocalizedData/FontStyles.SC2Style"
    /* +0x360 */ const char *     base_data_dir;              // "Base.SC2Data"
    /* +0x368 */ const char *     game_strings;               // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
    /* +0x370 */ const char *     logos_mod;                  // "Logos.SC2Mod"
    /* +0x378 */ const char *     editor_shared_mem;          // "StarCraft II Editor Shared Memory"
    /* +0x380 */ const char *     game_shared_mem;            // "StarCraft II Game Shared Memory"
    /* +0x388 */ const void *     cursor_name_table;          // -> 12 cursor name strings, "Arrow" ... "GripClosed"
    /* +0x390 */ uint32_t         product_fourcc;             // 0x53433248, the multi-character code 'SC2H'
    /* +0x394 */ uint8_t          field_394;                  // 1
    /* +0x395 */ char             _pad_395[3];
    /* +0x398 */ const char *     fourcc_short_1;             // "SC2"
    /* +0x3A0 */ uint32_t         field_3A0;                  // 1
    /* +0x3A4 */ char             _pad_3A4[4];
    /* +0x3A8 */ const char *     fourcc_short_2;             // "SC2"
    /* +0x3B0 */ const char *     url_scheme;                 // "starcraft:"
    /* +0x3B8 */ ExpansionBaseMod * expansion_base_mods;      // -> 4 ExpansionBaseMod records: Liberty, Swarm, Void, VoidMulti
    /* +0x3C0 */ uint32_t         expansion_base_mod_count;   // 4
    /* +0x3C4 */ char             _pad_3C4[4];
    /* +0x3C8 */ const char *     latest_expansion_name;      // "Void"; default of CVar "meleeMod"
    /* +0x3D0 */ const void *     multi_expansion_mods;       // -> names "Liberty", "Swarm", "Void", "Balance", parallel to multi_mod_pairs
    /* +0x3D8 */ const void *     multi_mod_pairs;            // -> multi_mod_pair_count MultiModEntry records
    /* +0x3E0 */ uint32_t         multi_mod_pair_count;       // 4
    /* +0x3E4 */ char             _pad_3E4[4];
    /* +0x3E8 */ const void *     glue_mod_table;             // -> {"Mods/Glue.SC2Mod", NULL, "Glue", NULL}
    /* +0x3F0 */ uint32_t         glue_mod_entry_count;       // 1
    /* +0x3F4 */ char             _pad_3F4[4];
    /* +0x3F8 */ const void *     glue_name_table;            // -> "Glue"
    /* +0x400 */ const char *     multi_replay;               // "Multi.SC2Replay"
    /* +0x408 */ const char *     multi_save;                 // "Multi.SC2Save"
    /* +0x410 */ uint32_t         table_1_count;              // 3
    /* +0x414 */ char             _pad_414[4];
    /* +0x418 */ const void *     table_1_ptr;                // -> uint32 values {0,1,2} (first copy), walked when storage paths are set up
    /* +0x420 */ uint32_t         table_2_count;              // 3
    /* +0x424 */ char             _pad_424[4];
    /* +0x428 */ const void *     table_2_ptr;                // -> uint32 values {0,1,2} (second copy), walked when storage paths are set up
    /* +0x430 */ const char *     campaign_first_map;         // "Campaign/Void/PStory01.SC2Map"
    /* +0x438 */ uint32_t         campaign_first_map_flags;   // 1
    /* +0x43C */ char             _pad_43C[4];
    /* +0x440 */ const char *     ipc_mem_name;               // "StarCraft II IPC Mem"
    /* +0x448 */ const char *     replay_magic;               // "StarCraft II replay\x1B"
    /* +0x450 */ const char *     save_magic;                 // "StarCraft II save\x1B"
    /* +0x458 */ const char *     dev_mod_path_2;             // "Mods/Dev.SC2Mod"
    /* +0x460 */ const char *     base_data_dir_2;            // "Base.SC2Data"
    /* +0x468 */ const char *     liberty_mod;                // "Mods/Liberty.SC2Mod"; default of CVar "CachePath"
    /* +0x470 */ const char *     shader_archive;             // "Shaders.SC2Archive"
    /* +0x478 */ const void *     campaign_map_table;         // -> campaign_map_count CampaignMapEntry records
    /* +0x480 */ uint32_t         campaign_map_count;         // 6
    /* +0x484 */ char             _pad_484[4];
    /* +0x488 */ int64_t          field_488;                  // 0
    /* +0x490 */ uint32_t         field_490;                  // 0
    /* +0x494 */ uint32_t         config_flags;               // 0x01010101: four byte flags, each tested on its own
    /* +0x498 */ uint32_t         field_498;                  // 225
    /* +0x49C */ uint32_t         field_49C;                  // 150
    /* +0x4A0 */ uint32_t         field_4A0;                  // 6
    /* +0x4A4 */ uint32_t         field_4A4;                  // 0x01010001: four byte flags, each tested on its own
    /* +0x4A8 */ uint8_t          field_4A8;                  // 1
    /* +0x4A9 */ char             _pad_4A9[7];
    /* +0x4B0 */ const char *     open_paren;                 // " ("
    /* +0x4B8 */ const char *     payment_code;               // "BLZSC2PAY"
    /* +0x4C0 */ const char *     engine_tag;                 // "SC2"
    /* +0x4C8 */ char             _pad_4C8[8];
};
```
<!-- /generated: struct:PathRoot -->

`s2_strings_xml` holds `"S2Strings.xml"`.

Sub-structure records referenced by the pointer fields are given with their tables below.

---

## File Extension Catalog

SC2 uses the following file extensions, each associated with a specific content type:

<!-- generated: table:product_file_extensions -->
| Extension | Content Type |
|---|---|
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
<!-- /generated: table:product_file_extensions -->

---

## Expansion Eras

Six era records are defined (three expansions and three Nova packs), each with a name string and an integer ID:

<!-- generated: table:product_eras -->
| Era | Internal Name | ID (low 32 bits) | Upper 32 bits |
|---|---|---|---|
| Wings of Liberty | `Liberty` | 162 (0xA2) | 0 |
| Heart of the Swarm | `Swarm` | 259 (0x103) | 0 |
| Legacy of the Void | `Void` | 261 (0x105) | 0 |
| Nova pack 1 | `Nova1` | 16515 (0x4083) | 1 |
| Nova pack 2 | `Nova2` | 16533 (0x4095) | 1 |
| Nova pack 3 | `Nova3` | 16534 (0x4096) | 1 |
<!-- /generated: table:product_eras -->

Each era is stored as a 16-byte record: a name string pointer followed by a 64-bit integer ID. On the three Nova records the upper 32 bits are 1; the ID is the lower 32 bits. The era ID is used in campaign map entries and as a version discriminator in various subsystems.

<!-- generated: struct:EraEntry -->
```c
struct EraEntry {                       // 16 bytes (0x10)
    /* +0x00 */ const char *     name;    // era name string
    /* +0x08 */ uint64_t         era_id;  // era identifier in the low 32 bits; the high 32 bits are 1 on the Nova records and 0 on the others
};
```
<!-- /generated: struct:EraEntry -->

---

## Mod and Campaign Structure

### Mod Descriptor Table (22 entries)

Each mod descriptor records a short name, archive path, era index, type flags, and an optional FourCC brand tag. The table is static configuration data: it is the authoritative list of recognised expansion/campaign/mod identities, but it is not iterated at runtime by the dependency manager.

<!-- generated: struct:ModDescriptor -->
```c
struct ModDescriptor {                  // 32 bytes (0x20)
    /* +0x00 */ const char *     name;        // short key: "Core", "LibertyMod", ...
    /* +0x08 */ const char *     path;        // archive path: "Mods/Core.SC2Mod", ...
    /* +0x10 */ uint32_t         era_idx;     // era index: 0 = Wings of Liberty or none, 1 = Heart of the Swarm, 2 = Legacy of the Void
    /* +0x14 */ uint32_t         type_flags;  // bits: 0x01 mod, 0x02 multiplayer mod, 0x04 campaign, 0x08 story campaign; 0x10, 0x20, 0x40 also occur (unverified)
    /* +0x18 */ uint32_t         fourcc;      // multi-character code, first character in the most significant byte; 0 = none
    /* +0x1C */ uint32_t         _pad;
};
```
<!-- /generated: struct:ModDescriptor -->

`type_flags` bit meanings (inferred from the names of the records that carry each bit; unverified):
- `0x01` — single-player mod
- `0x02` — multiplayer mod
- `0x04` — campaign
- `0x08` — story campaign
- `0x10` — misc/optional
- `0x20` — glue/UI
- `0x40` — co-op component
- `0x61` — co-op combined (`0x40 | 0x20 | 0x01`)

<!-- generated: table:product_mods -->
| # | Name | Path | type_flags | era_idx | FourCC |
|---|---|---|---|---|---|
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
<!-- /generated: table:product_mods -->

The "X"-suffixed FourCCs (WoLX, HoSX, LoVX) are the cross-expansion multiplayer mod tags.

### Extra Mod List (9 entries)

Additional mods loaded outside the main descriptor table:

<!-- generated: table:product_extra_mods -->
| # | Path |
|---|---|
| 0 | Campaigns/SwarmStoryUtil.SC2Mod |
| 1 | Mods/Challenges.SC2Mod |
| 2 | Mods/AlliedCommanders.SC2Mod |
| 3 | Mods/VoidPrologue.SC2Mod |
| 4 | Campaigns/SwarmDev.SC2Campaign |
| 5 | Mods/War3Data.SC2Mod |
| 6 | Mods/War3Multi.SC2Mod |
| 7 | Mods/MissionPacks/CampaignCommon.SC2Mod |
| 8 | Mods/MissionPacks/NovaCampaign.SC2Mod |
<!-- /generated: table:product_extra_mods -->

### Locale Mod Dependency Table (21 entries)

Each entry is a mod path paired with up to 4 direct dependencies, used for loading locale data. For archive loading and resolution, see [archive-system.md](archive-system.md). Each record is 40 bytes: the mod's own path followed by an array of up to 4 parent paths (NULL-terminated). The dependencies of a dependency are not collected from this table. Whether locale data loads parent-first is unverified. A mod that has no entry in this table has its locale sub-archives skipped.

<!-- generated: struct:LocaleModEntry -->
```c
struct LocaleModEntry {                 // 40 bytes (0x28)
    /* +0x00 */ const char *     mod;        // this mod's path
    /* +0x08 */ const char *     parent[4];  // paths of up to 4 direct dependencies; the list ends at the first NULL or empty one
};
```
<!-- /generated: struct:LocaleModEntry -->

<!-- generated: table:product_locale_mods -->
| # | Mod | Direct Dependencies |
|---|---|---|
| 0 | Mods/Liberty.SC2Mod | — |
| 1 | Mods/LibertyMulti.SC2Mod | Mods/Liberty.SC2Mod |
| 2 | Campaigns/Liberty.SC2Campaign | Mods/Liberty.SC2Mod |
| 3 | Campaigns/LibertyStory.SC2Campaign | Campaigns/Liberty.SC2Campaign |
| 4 | Mods/Swarm.SC2Mod | Mods/Liberty.SC2Mod |
| 5 | Mods/SwarmMulti.SC2Mod | Mods/Swarm.SC2Mod |
| 6 | Campaigns/Swarm.SC2Campaign | Campaigns/Liberty.SC2Campaign, Mods/Swarm.SC2Mod |
| 7 | Campaigns/SwarmStory.SC2Campaign | Campaigns/Swarm.SC2Campaign |
| 8 | Campaigns/SwarmDev.SC2Campaign | Campaigns/SwarmStory.SC2Campaign |
| 9 | Mods/Void.SC2Mod | Mods/Swarm.SC2Mod |
| 10 | Mods/VoidMulti.SC2Mod | Mods/Void.SC2Mod |
| 11 | Campaigns/Void.SC2Campaign | Campaigns/Swarm.SC2Campaign, Mods/Void.SC2Mod |
| 12 | Campaigns/VoidStory.SC2Campaign | Campaigns/Void.SC2Campaign |
| 13 | Mods/War3.SC2Mod | — |
| 14 | Mods/NovaStoryAssets.SC2Mod | Campaigns/Void.SC2Campaign |
| 15 | Mods/Glue.SC2Mod | — |
| 16 | Mods/BalanceMulti.SC2Mod | Mods/Void.SC2Mod |
| 17 | Mods/StarCoop/StarCoop.SC2Mod | Campaigns/Void.SC2Campaign |
| 18 | Mods/WarCoop/WarClassic.SC2Mod | Mods/Liberty.SC2Mod, Mods/War3.SC2Mod |
| 19 | Mods/WarCoop/WarClassicSystem.SC2Mod | Mods/WarCoop/WarClassic.SC2Mod |
| 20 | Mods/WarCoop/WarCoopData.SC2Mod | Mods/WarCoop/WarClassicSystem.SC2Mod |
<!-- /generated: table:product_locale_mods -->

### Campaign Base Maps (6 entries)

Campaign base map archives and their associated expansion eras. Each record is 24 bytes: maps path pointer, era name pointer, 64-bit era ID.

<!-- generated: struct:CampaignMapEntry -->
```c
struct CampaignMapEntry {               // 24 bytes (0x18)
    /* +0x00 */ const char *     maps_path;  // e.g. "Campaigns/Liberty.SC2Campaign/Base.SC2Maps"
    /* +0x08 */ const char *     era_name;   // e.g. "Liberty"
    /* +0x10 */ uint64_t         era_id;     // integer era identifier
};
```
<!-- /generated: struct:CampaignMapEntry -->

<!-- generated: table:product_campaign_maps -->
| # | Base Maps Path | Era | Era ID |
|---|---|---|---|
| 0 | Campaigns/Liberty.SC2Campaign/Base.SC2Maps | Liberty | 162 (0xA2) |
| 1 | Campaigns/Swarm.SC2Campaign/Base.SC2Maps | Swarm | 259 (0x103) |
| 2 | Campaigns/Void.SC2Campaign/Base.SC2Maps | Void | 261 (0x105) |
| 3 | Mods/NovaStoryAssets.SC2Mod/Base.SC2Maps | Nova1 | 16515 (0x4083) |
| 4 | Mods/NovaStoryAssets.SC2Mod/Base2.SC2Maps | Nova2 | 16533 (0x4095) |
| 5 | Mods/NovaStoryAssets.SC2Mod/Base3.SC2Maps | Nova3 | 16534 (0x4096) |
<!-- /generated: table:product_campaign_maps -->

### Multiplayer Mod Stacking Chain (4 entries)

Multiplayer mods stack cumulatively across expansions (unverified):

<!-- generated: table:product_multi_mods -->
| # | Path | requires_prev | Expansion Name |
|---|---|---|---|
| 0 | Mods/LibertyMulti.SC2Mod | 0 | Liberty |
| 1 | Mods/SwarmMulti.SC2Mod | 1 | Swarm |
| 2 | Mods/VoidMulti.SC2Mod | 1 | Void |
| 3 | Mods/BalanceMulti.SC2Mod | 1 | Balance |
<!-- /generated: table:product_multi_mods -->

<!-- generated: struct:MultiModEntry -->
```c
struct MultiModEntry {                  // 16 bytes (0x10)
    /* +0x00 */ const char *     path;           // mod path
    /* +0x08 */ uint64_t         requires_prev;  // 0=standalone, 1=stacks on previous (unverified)
};
```
<!-- /generated: struct:MultiModEntry -->

Each record is 16 bytes: a path pointer and a 64-bit `requires_prev` flag (0 = standalone, 1 = stacks on the previous entry; this reading is unverified). The `meleeMod` CVar selects how far up the chain is loaded (see [archive-system.md](archive-system.md)).

### Expansion Base Mods (4 entries)

Probed in order at startup to decide which expansions are installed. Each record is 16 bytes: a path pointer and a 64-bit `skip_check` flag (0 = verify the mod on disk, non-zero = normally reported absent without looking). All four entries have `skip_check = 0`.

<!-- generated: struct:ExpansionBaseMod -->
```c
struct ExpansionBaseMod {               // 16 bytes (0x10)
    /* +0x00 */ const char *     path;        // mod path
    /* +0x08 */ uint64_t         skip_check;  // 0 = look for the mod on disk; non-zero = normally reported absent without looking
};
```
<!-- /generated: struct:ExpansionBaseMod -->

<!-- generated: table:product_base_mods -->
| # | Path | skip_check |
|---|---|---|
| 0 | `Mods/Liberty.SC2Mod` | 0 |
| 1 | `Mods/Swarm.SC2Mod` | 0 |
| 2 | `Mods/Void.SC2Mod` | 0 |
| 3 | `Mods/VoidMulti.SC2Mod` | 0 |
<!-- /generated: table:product_base_mods -->

### Base Mod Paths

Three base mods define the core game content for single-player and form the foundation for the multiplayer stacking chain:

<!-- generated: table:product_mod_paths -->
| Field | # | Path |
|---|---|---|
| base_mod_paths | 0 | `Mods/Liberty.SC2Mod` |
| base_mod_paths | 1 | `Mods/Swarm.SC2Mod` |
| base_mod_paths | 2 | `Mods/Void.SC2Mod` |
| extra_mod_paths | 0 | `Mods/Liberty.SC2Mod` |
| extra_mod_paths | 1 | `Mods/War3.SC2Mod` |
| extra_mod_paths | 2 | `Campaigns/Liberty.SC2Campaign` |
<!-- /generated: table:product_mod_paths -->

Rows marked `base_mod_paths` are these three; `extra_mod_paths` is a second list of three paths that the product also stores.

The latest expansion is `Void`; it serves as the default `meleeMod` CVar value.

---

## Race FourCCs

<!-- generated: table:product_race_fourccs -->
| Race | FourCC |
|---|---|
| Terran | `Terr` |
| Protoss | `Prot` |
| Zerg | `Zerg` |
<!-- /generated: table:product_race_fourccs -->

---

## Cursor Names

The cursor name table contains 12 entries, in this order:

<!-- generated: table:product_cursors -->
| # | Cursor |
|---|---|
| 0 | `Arrow` |
| 1 | `Wait` |
| 2 | `Crosshairs` |
| 3 | `DragScroll` |
| 4 | `EditBar` |
| 5 | `ResizeVertical` |
| 6 | `ResizeHorizontal` |
| 7 | `ResizeDiagonalLeft` |
| 8 | `ResizeDiagonalRight` |
| 9 | `Hyperlink` |
| 10 | `GripOpen` |
| 11 | `GripClosed` |
<!-- /generated: table:product_cursors -->

---

## Unit Status Strings and Option Values

Five unit-status strings, each with its option value:

<!-- generated: table:product_unit_status -->
| String | Option Value |
|---|---|
| `@UI/UnitStatusNormal` | 0 |
| `@UI/UnitStatusTargeting` | 1 |
| `@UI/UnitStatusSelected` | 2 |
| `@UI/UnitStatusDamaged` | 3 |
| `@UI/UnitStatusAlways` | 4 |
<!-- /generated: table:product_unit_status -->

`unit_status_extra` points to an array of `uint32` values, one per string and in the same order: the value stored with each option ({0,1,2,3,4} for SC2). In the SC2 data block it sits just before the Mod Descriptor Table, followed by 12 zero bytes of alignment.

<!-- generated: struct:UnitStatusValues -->
```c
struct UnitStatusValues {               // 20 bytes (0x14)
    /* +0x00 */ uint32_t         option_values[5];  // value of each unit-status option, in string-table order; {0,1,2,3,4} for SC2
};
```
<!-- /generated: struct:UnitStatusValues -->

## Default Expansion IDs

Two identical 3-entry `uint32` tables, `{0, 1, 2}` (WoL, HotS, LotV era indices; this reading is unverified), referenced by the `table_1_ptr` and `table_2_ptr` fields.

---

## CVar Default Values

PathRoot seeds initial default values for 13 CVars at engine startup, before user overrides from `Variables.txt` are applied. Audio defaults in particular come from PathRoot float fields.

| CVar Name | Type | PathRoot Offset | SC2 Default | HotS Default |
|-----------|------|----------------|-------------|--------------|
| `camerafollow` | bool | +0x108 | 0 | 1 |
| `controlgroupmode` | int | +0x10C | 0 | 3 |
| `mousescrollspeed` | int | +0x110 | 20 | 50 |
| `musicvolume` | float | +0x134 | 0.5 | 1.0 |
| `sounduivolume` | float | +0x138 | 0.8 | 1.0 |
| `soundeffectsvolume` | float | +0x13C | 0.8 | 1.0 |
| `soundambiencevolume` | float | +0x140 | 0.8 | 1.0 |
| `displayunitstatus` | int | +0x144 | 0 | 3 |
| `voicechat` | bool | +0x15C | false | false |
| `RejoinSaveInterval` | int | +0x1D0 | 0 | 90000 |
| `sharedPath` | string | +0x0E8 | `core_mod_path` | `core_mod_path` |
| `meleeMod` | string | +0x3C8 | `latest_expansion_name` ("Void") | "HeroesOfTheStorm" |
| `CachePath` | string | +0x468 | `liberty_mod` path | empty |

See [cvariable-list.md](cvariable-list.md) for the full CVar list.

---

## Version Info

A 12-byte version structure is filled on demand: the version parts come from PathRoot fields, the two build numbers from constants.

<!-- generated: struct:VersionInfo -->
```c
struct VersionInfo {                    // 12 bytes (0xC)
    /* +0x00 */ uint8_t          flags;              // set to 1; when bit 0 is clear the version string gets the suffix " (Dev)"
    /* +0x01 */ uint8_t          major;              // version major (e.g. 5)
    /* +0x02 */ uint8_t          minor;              // version minor (e.g. 0)
    /* +0x03 */ uint8_t          patch;              // version patch (e.g. 15)
    /* +0x04 */ uint32_t         build_number;       // compile-time build constant
    /* +0x08 */ uint32_t         data_build_number;  // data build number, a second constant built into the executable
};
```
<!-- /generated: struct:VersionInfo -->

Both numbers in this structure are constants built into the executable. The data build reported at run time for an installed game comes from the version information of the game data and can differ from them; a separate accessor returns it.

The full version string format is `<major>.<minor>.<patch>.<build_number>`.

---

## Cheat Codes

All 24 cheat code strings are stored in PathRoot, in a 25-slot table whose second slot is empty. The slot number is the index into `cheat_codes`. They are registered as debug command names, so typing one dispatches the matching debug command. Heroes of the Storm initialization zeroes all cheat slots — cheats are SC2-only.

<!-- generated: table:product_cheat_codes -->
| Slot | Cheat Code | Pop Culture Reference (not from the client) |
|---|---|---|
| 0 | HanShotFirst | Star Wars |
| 2 | LetsJustBugOutAndCallItEven | Aliens |
| 3 | CatFoodForPrawnGuns | District 9 |
| 4 | ImADoctorNotARoachJim | Star Trek |
| 5 | Bunker55AliveInside | Left 4 Dead |
| 6 | MoreDotsMoreDots | Onyxia Wipe Animation (WoW) |
| 7 | WhoRunBarterTown | Mad Max |
| 8 | TerribleTerribleDamage | Blizzard meme |
| 9 | SpectralTiger | WoW TCG mount |
| 10 | NeverGiveUpNeverSurrender | Galaxy Quest |
| 11 | TyuHasLeftTheGame | SC2 community meme |
| 12 | DradisContact | Battlestar Galactica |
| 13 | TookTheRedPill | The Matrix |
| 14 | SoSayWeAll | Battlestar Galactica |
| 15 | Jaynestown | Firefly |
| 16 | GoTeamVenture | The Venture Bros |
| 17 | IAmIronMan | Marvel / Iron Man |
| 18 | RealMenDrillDeep | Gurren Lagann |
| 19 | WhatIsBestInLife | Conan the Barbarian |
| 20 | LeaveYourSleep | Song by Akira Yamaoka (unverified) |
| 21 | EyeOfSauron | Lord of the Rings |
| 22 | StayClassyMarSara | Anchorman |
| 23 | WhySoSerious | The Dark Knight |
| 24 | HoradricCube | Diablo II |
<!-- /generated: table:product_cheat_codes -->
