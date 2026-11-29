# PathRoot — Product Configuration System

## Overview

`PathRoot` is the engine's master product configuration singleton. It holds every product-specific string, file extension, mod path, expansion descriptor, cheat code, cursor name, and UI constant needed to differentiate StarCraft II from Heroes of the Storm — both products share the same binary.

A two-entry product table maps product IDs (0 = SC2, 1 = Heroes) to their respective initialization functions. SC2 is hardcoded as the default product; there is no command-line switch or runtime configuration to select the product at startup. The Heroes product entry exists in the product table but is dead code in the SC2 binary.

Each product's initialization function populates the `g_PathRoot` singleton with all product-specific values described in this document. The singleton is lazy-initialized on first access and is called from 50+ locations across the codebase.

For dependency loading and mod resolution, see [archive-system.md](archive-system.md).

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

Each record is 16 bytes: a path pointer and a 64-bit `requires_prev` flag (0 = standalone, 1 = stacks on the previous entry). The `meleeMod` CVar selects how far up the chain is loaded (see [archive-system.md](archive-system.md)).

### Expansion Base Mods (4 entries)

Probed in order at startup to decide which expansions are installed. Each record is 16 bytes: a path pointer and a 64-bit `skip_check` flag (0 = verify the mod on disk, non-zero = skip the check). All four entries have `skip_check = 0`.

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

## CVar Default Values

PathRoot seeds initial default values for 13 CVars at engine startup, before user overrides from `Variables.txt` are applied. Audio defaults in particular come from PathRoot float fields.

| CVar Name | Type | SC2 Default | HotS Default |
|-----------|------|-------------|--------------|
| `camerafollow` | bool | (from init) | (from init) |
| `controlgroupmode` | int | (from init) | (from init) |
| `mousescrollspeed` | int | 20 | 50 |
| `musicvolume` | float | 0.5 | 1.0 |
| `sounduivolume` | float | 0.8 | 1.0 |
| `soundeffectsvolume` | float | 0.8 | 1.0 |
| `soundambiencevolume` | float | 0.8 | 1.0 |
| `displayunitstatus` | int | (from init) | (from init) |
| `voicechat` | bool | false | (from init) |
| `RejoinSaveInterval` | int | 0 | 90000 |
| `sharedPath` | string | `Mods/Core.SC2Mod` | `Mods/Core.SC2Mod` |
| `meleeMod` | string | `Void` | (from init) |
| `CachePath` | string | `Mods/Liberty.SC2Mod` path | (from init) |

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

| Cheat Code | Pop Culture Reference |
|-----------|----------------------|
| HanShotFirst | Star Wars |
| LetsJustBugOutAndCallItEven | Aliens |
| CatFoodForPrawnGuns | District 9 |
| ImADoctorNotARoachJim | Star Trek |
| Bunker55AliveInside | Left 4 Dead |
| MoreDotsMoreDots | Onyxia Wipe Animation (WoW) |
| WhoRunBarterTown | Mad Max |
| TerribleTerribleDamage | Blizzard meme |
| SpectralTiger | WoW TCG mount |
| NeverGiveUpNeverSurrender | Galaxy Quest |
| TyuHasLeftTheGame | SC2 community meme |
| DradisContact | Battlestar Galactica |
| TookTheRedPill | The Matrix |
| SoSayWeAll | Battlestar Galactica |
| Jaynestown | Firefly |
| GoTeamVenture | The Venture Bros |
| IAmIronMan | Marvel / Iron Man |
| RealMenDrillDeep | Gurren Lagann |
| WhatIsBestInLife | Conan the Barbarian |
| LeaveYourSleep | Song by Akira Yamaoka |
| EyeOfSauron | Lord of the Rings |
| StayClassyMarSara | Anchorman |
| WhySoSerious | The Dark Knight |
| HoradricCube | Diablo II |
