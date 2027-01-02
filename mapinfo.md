# MapInfo — Map Metadata File Format

Binary file stored as `MapInfo` inside SC2Map archives. Contains map metadata: dimensions, playable bounds, camera limits, player slot configuration, team layout, variant data, lighting, and localized strings. Read during map loading and session setup.

## Binary Format

Sequential binary layout, little-endian. Current max version is **39** (0x27). The structures marked as in-memory below are what the client builds from the file; the read order is the file itself.

### On-Disk Layout (Top-Level)

```
Offset  Size  Field            Notes
──────────────────────────────────────────────────
0x00    4     magic            0x4D617049 (the bytes "IpaM")
0x04    4     version          Format version (0–39)
---     var   core             settings of the map
---     4     player_count     Max 16
---     var   players[]        player_count × player entry
---     var   teams            Version >= 7: start locations, teams, alliances
---     var   lighting         Version >= 33: lighting type + camera rect
```

### Error Codes

| Code | Hex | Condition |
|------|-----|-----------|
| `536936462` | `0x2001000E` | Magic mismatch (not `0x4D617049`) or parse failure |
| `536936463` | `0x2001000F` | Version > 39 — unsupported format version |

### Read order

Fields follow each other without padding. A field exists in the file only in the versions given; otherwise it keeps the value after "otherwise", or stays empty.

<!-- generated: stream:map_info -->
**MapInfo**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `magic` | `u32` |  | all |  |
| `format_version` | `u32` |  | all |  |
| `core` | `MapInfoCore` |  | all |  |
| `player_count` | `u32` |  (at most 16) | all |  |
| `players` | `MapInfoPlayer` | player_count | all |  |
| `teams` | `MapInfoTeams` |  | 7+ |  |
| `lighting` | `MapInfoLighting` |  | 33+ |  |

**MapInfoTag**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `name` | `strz` |  | all | capped at `80` |
| `field_58` | `u32` |  | all | meaning unknown |
| `flags` | `u32` |  | 27+ | otherwise `0`; the Editor sets and clears bit 0 |
| `field_60` | `u32` |  | 36+ | otherwise `100`; meaning unknown |

**MapInfoCore**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `integrity` | `u64` |  | 24+ | otherwise `0`; check value, see the page |
| `map_width` | `u32` |  (at most 256) | all | at least 1; cells |
| `map_height` | `u32` |  (at most 256) | all | at least 1; cells |
| `small_preview_type` | `u32` |  (at most 2) | all | 2 = the path follows |
| `small_preview_path` | `strz` |  | all | only if `small_preview_type == 2`; capped at `260` |
| `preview_image_type` | `u32` |  (at most 2) | 22+ | otherwise `1`; 2 = the path follows |
| `preview_image_path` | `strz` |  | 22+ | only if `preview_image_type == 2`; capped at `260` |
| `minimap_image_path` | `strz` |  | 28+ | capped at `260` |
| `hover_image_path` | `strz` |  | 37+ | capped at `260` |
| `minimap_res` | `u32` |  (at most 4) | 29+ | at least 1; otherwise `1` |
| `user_difficulty` | `u32` |  (at most 2) | 11+ | otherwise `0` |
| `fog_mask_style` | `strz` |  | all | capped at `80` |
| `tile_set` | `strz` |  | all | capped at `80`; ID of the terrain tile set |
|  | `strz` |  | up to 4 | capped at `80`; read and ignored |
| `bounds_left` | `i32` |  | 8–11 | otherwise `0`; as stored; the client then adds the margins of the default tile set, see the page |
| `bounds_bottom` | `i32` |  | 8–11 | otherwise `0` |
| `bounds_right` | `i32` |  | 8–11 | otherwise `0` |
| `bounds_top` | `i32` |  | 8–11 | otherwise `0` |
| `bounds_left` | `i32` |  (at most 256) | 12+ | at least 0; otherwise `0` |
| `bounds_bottom` | `i32` |  (at most 256) | 12+ | at least 0; otherwise `0` |
| `bounds_right` | `i32` |  (at most 256) | 12+ | at least 0; otherwise `0` |
| `bounds_top` | `i32` |  (at most 256) | 12+ | at least 0; otherwise `0` |
| `base_height` | `i32` |  | 19+ | otherwise `0`; height * 4096 |
| `loading_screen_type` | `u32` |  (at most 1) | 14+ | otherwise `0` |
| `loading_image_path` | `strz` |  | 14+ | capped at `260` |
| `loading_bar_name` | `str16` |  | 23+ |  |
| `loading_image_scale` | `u32` |  (at most 2) | 20+ | otherwise `0` |
| `loading_text_anchor` | `i32` |  (at most 8) | 20+ | at least -1; otherwise `-1`; -1 = unset |
| `loading_text_offset_x` | `i32` |  (at most 1600) | 20+ | at least -1600; otherwise `0` |
| `loading_text_offset_y` | `i32` |  (at most 1200) | 20+ | at least -1200; otherwise `0` |
| `loading_text_size_x` | `i32` |  (at most 1600) | 20+ | at least 0; otherwise `800` |
| `loading_text_size_y` | `i32` |  (at most 1200) | 20+ | at least 0; otherwise `600` |
|  | `strz` | 3 | 14–16 | capped at `80`; read and ignored |
| `custom_layout_path` | `strz` |  | 35+ | capped at `260` |
| `custom_layout_locale_key` | `str16` |  | 35+ |  |
| `str_27` | `str16` |  | 39+ | meaning unknown |
| `game_options_flags` | `u32` |  | 18+ | otherwise `0` |
| `field_80c` | `i32` |  (at most 1) | 21+ | at least -1; otherwise `1`; map type computed by the Editor: 0 = Melee, 1 = Custom; see publish_mode |
| `publish_mode` | `u32` |  (at most 2) | 30+ | before version 30 the client uses 1 if field_80c is 0, else 2 |
| `light_scale` | `i32` |  | 32+ | otherwise `8192`; scale * 4096 |
| `field_818` | `u32` |  | 25+ | otherwise `0`; Unix time in seconds: lighting last generated (Editor) |
| `field_81c` | `u32` |  | 25+ | otherwise `0`; Unix time in seconds: a lighting setting last changed (Editor) |
| `default_observed_player` | `u8` |  | 31+ | otherwise `16`; 16 = none (unverified) |
| `tag_count` | `u32` |  (at most 999) | 26+ | otherwise `0` |
| `tags` | `MapInfoTag` | tag_count | 26+ |  |
| `loading_music_path` | `str16` |  | 38+ |  |

**MapInfoPlayer**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `player_id` | `u8` |  | all |  |
| `control_type` | `u32` |  (at most 4) | all | 0 none, 1 user, 2 computer, 3 neutral, 4 hostile |
| `name` | `strz` |  | up to 16 | capped at `80`; later versions take it from the localized strings |
|  | `u32` |  | up to 9 | read and ignored |
| `color_mask` | `u32` |  | 10–12 | otherwise `0`; one bit, whose number is the color index; anything else = no color |
| `color_index` | `i32` |  | 13+ | otherwise `-1`; -1 = any. A slot without a stored color gets 0 for control_type 3 and 4, else -1 |
| `races` | `strz` |  | all | capped at `256`; race IDs separated by commas, empty = any |
| `field_170` | `i32` |  | all | meaning unknown |
| `start_loc` | `i32` |  | 6+ | otherwise `0`; ID of the start location, 0 = none |
| `ai_difficulty` | `u32` |  | 15+ | otherwise `0`; 0 = any |
| `decal` | `strz` |  | 16+ | capped at `40`; empty = default |

**PairBits**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `size` | `u32` |  (at most 256) | all |  |
| `bit_count` | `u32` |  (at most 65536) | all |  |
| `bits` | `raw` | ceil_div(bit_count, 8) | all | only if `bit_count != 0` |
| `bits` | `raw` | ceil_div(size * (size + 1), 16) | all | only if `bit_count == 0`; a bit count of 0 does not mean that no bytes follow |

**MapInfoTeam**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `name` | `strz` |  | up to 16 | capped at `80`; later versions take it from the localized strings |
| `member_mask` | `u32` |  | all | bit i = entry i of team_slot_ids belongs to the team |

**MapInfoTeams**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `start_loc_count` | `u32` |  (at most 256) | all |  |
| `start_loc_ids` | `u32` | start_loc_count | all |  |
| `alliance_flags` | `PairBits` |  | all | pairs of start locations |
| `team_slot_count` | `u32` |  (at most 256) | all |  |
| `team_slot_ids` | `u32` | team_slot_count | all | start location IDs |
| `team_count` | `u32` |  (at most 255) | all |  |
| `teams` | `MapInfoTeam` | team_count | all |  |
| `enemy_flags` | `PairBits` |  | all | pairs of teams |

**MapInfoLighting**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `lighting_type` | `u32` |  (at most 3) | all |  |
| `lighting_param1` | `i32` |  (at most 2) | all | only if `lighting_type == 1`; at least 0; otherwise `0` |
| `lighting_param2` | `i32` |  (at most 2) | all | only if `lighting_type == 1`; at least 0; otherwise `0` |
| `lighting_preset` | `u32` |  (at most 3) | all | only if `lighting_type == 2`; otherwise `4294967295` |
| `lighting_mode` | `u32` |  (at most 1) | all | only if `lighting_type == 3`; otherwise `4294967295` |
| `lighting_value` | `u32` |  (at most 8) | all | only if `lighting_type == 3`; otherwise `0` |
| `camera_type` | `u32` |  (at most 2) | 34+ | version 33: the client uses 1 if left >= right or bottom >= top, else 2 |
| `camera_left` | `i32` |  (at most 512) | all | at least -512 |
| `camera_bottom` | `i32` |  (at most 512) | all | at least -512 |
| `camera_right` | `i32` |  (at most 512) | all | at least -512 |
| `camera_top` | `i32` |  (at most 512) | all | at least -512 |
<!-- /generated: stream:map_info -->

Checked on real files: versions 32, 34 and 39; other versions follow the client's reader.

### String Serialization Modes

The four small strings `loading_bar_name`, `custom_layout_locale_key`, `loading_music_path` and `str_27` are length-prefixed, all others end with a NUL. The stream reader's string read dispatches on `cap_flags & 3` of the destination SSOString:

| `cap_flags & 3` | Mode | On-Disk Format | Used By |
|-----------------|------|----------------|---------|
| `0` | Null-terminated (`strz`) | `[chars...]\x00` | SSOString80 (cap=80), SSOString256 (cap=256), SSOString260 (cap=260), all paths (SSOPath288) |
| `1` or `3` | Length-prefixed (`str16`) | `[uint16 len][len bytes]`; len=0 → empty (2 bytes total); extended encoding for len > 65535 (first u16 = high half, nonzero; then one 0 byte; then u16 low half) | SSOString8 (cap=8): `loading_bar_name`, `custom_layout_locale_key`, `loading_music_path`, `str_27` |

Most MapInfo strings use null-terminated mode (initialization with `cap_flags` low bits 0). The four small SSOStrings (cap=8) are initialized with `cap_flags = 33 = (8<<2)|1`, selecting length-prefixed mode. An empty length-prefixed string is `00 00` (2 bytes) versus `00` (1 byte) for null-terminated — this difference matters for correct stream offset calculation.

SSOPath288 fields are serialized identically to plain SSOStrings on disk; the length and the cached offsets are computed in memory, not stored.

### Versions 0 to 3

The table above starts at version 4. Version 0 holds no map settings at all, and the current client rejects versions 1 to 3:

- **Version 0** has no core fields: `player_count` follows the version directly.
- **Versions 1 to 3** store no map size. The size check (1..256) runs anyway, and the default size is 0, so the client rejects them. Apart from the missing size, they differ from version 4 as follows: versions 1 and 2 have 4 unused bytes in place of `fog_mask_style`; version 1 stores `tile_set` as one FourCC and has no unused string behind it.
- **Versions 0 and 1** store the `races` of a player as one FourCC.

## Integrity Hash

The MapInfo integrity-hash calculation computes a hash from map dimensions and metadata:
```
hash = tile_set_char_count + 7*map_height + 2*(dx² + dy²) + 3*map_width - popcount(game_options_flags) - 17
```
Where:
- `tile_set_char_count` = `tile_set.size_x4 >> 2` (character count of the tile set ID)
- `dx` = `playable_bounds.right - playable_bounds.left`
- `dy` = `playable_bounds.top - playable_bounds.bottom`
- `popcount` = standard Hamming weight (NOT ctz/BSF)

In the read order above the stored value is called `integrity`. The formula was recomputed for real files of versions 32, 34 and 39 and matched in all of them.

The hash is **not stored in the in-memory struct**. On disk (version >= 0x18 only), it is serialized as an 8-byte QWORD immediately before map_width/map_height. During deserialization it is read into a local variable, all core fields are parsed, the hash is recomputed from the loaded fields, and the two values are compared. A mismatch causes a parse failure.

## Core Fields

Read into the struct starting at MapInfo+0x08. Fields are version-gated: each field is only present in the stream from the listed version on. The struct is in memory; its order differs from the order in the file.

<!-- generated: struct:MapInfoCoreFields -->
```c
struct MapInfoCoreFields {              // 2112 bytes (0x840)
    /* +0x000 */ uint32_t         map_width;                 // cells, 1..256; stored from version 4, but checked in every version
    /* +0x004 */ uint32_t         map_height;                // cells, 1..256; stored from version 4, but checked in every version
    /* +0x008 */ int32_t          small_preview_type;        // 0..2, default 1; the path follows only for 2; any value but 1 is a changed map preview
    /* +0x00C */ uint32_t         _pad_C;
    /* +0x010 */ SSOPath288       small_preview_path;        // stored only when small_preview_type is 2
    /* +0x130 */ uint32_t         preview_image_type;        // 0..2, default 1; stored from version 22; the path follows only for 2
    /* +0x134 */ uint32_t         _pad_134;
    /* +0x138 */ SSOPath288       preview_image_path;        // stored from version 22, only when preview_image_type is 2
    /* +0x258 */ SSOPath288       minimap_image_path;        // stored from version 28
    /* +0x378 */ SSOPath288       hover_image_path;          // stored from version 37
    /* +0x498 */ uint32_t         minimap_res;               // 1..4, default 1; stored from version 29
    /* +0x49C */ uint32_t         user_difficulty;           // 0..2, default 0; stored from version 11; any other value than 0 is a changed user difficulty
    /* +0x4A0 */ SSOString80      tile_set;                  // terrain tile set ID, default Aiur; version 1 stores one FourCC. Its length enters the integrity value
    /* +0x4F8 */ SSOString80      fog_mask_style;            // default Dark; stored from version 3
    /* +0x550 */ int32_t          playable_bounds[4];        // left, bottom, right, top; each at most 256; stored from version 8, versions 8 to 11 without the margins of the tile set
    /* +0x560 */ int32_t          base_height;               // height above the base height of the tile set, times 4096; stored from version 19
    /* +0x564 */ uint32_t         _pad_564;
    /* +0x568 */ uint32_t         loading_screen_type;       // 0 melee, 1 custom; stored from version 14
    /* +0x56C */ uint32_t         _pad_56C;
    /* +0x570 */ SSOPath288       loading_image_path;        // stored from version 14
    /* +0x690 */ uint32_t         loading_image_scale;       // 0..2, default 0; stored from version 20
    /* +0x694 */ int32_t          loading_text_anchor;       // -1..8, default -1; the Editor stores its menu position minus 1; stored from version 20
    /* +0x698 */ int32_t          loading_text_offset_x;     // -1600..1600, default 0; stored from version 20
    /* +0x69C */ int32_t          loading_text_offset_y;     // -1200..1200, default 0; stored from version 20
    /* +0x6A0 */ int32_t          loading_text_size_x;       // 0..1600, default 800; stored from version 20
    /* +0x6A4 */ int32_t          loading_text_size_y;       // 0..1200, default 600; stored from version 20
    /* +0x6A8 */ SSOString8       loading_bar_name;          // length-prefixed in the file; stored from version 23
    /* +0x6B8 */ SSOPath288       custom_layout_path;        // stored from version 35
    /* +0x7D8 */ SSOString8       custom_layout_locale_key;  // length-prefixed in the file; stored from version 35
    /* +0x7E8 */ SSOString8       loading_music_path;        // length-prefixed in the file, after the tag entries; stored from version 38
    /* +0x7F8 */ SSOString8       str_27;                    // length-prefixed in the file; stored from version 39
    /* +0x808 */ uint32_t         game_options_flags;        // stored from version 18; the number of set bits enters the integrity value
    /* +0x80C */ int32_t          field_80C;                 // map type computed by the Editor: 0 = Melee, 1 = Custom; -1..1, default 1; stored from version 21. Files before version 30 derive publish_mode from it: 0 gives 1, else 2
    /* +0x810 */ uint32_t         publish_mode;              // 0 passes the melee check, 1 fixed melee, 2 arcade (default); stored from version 30
    /* +0x814 */ int32_t          light_scale;               // light scale times 4096, default 2.0; stored from version 32
    /* +0x818 */ uint32_t         field_818;                 // Unix time in seconds: lighting last generated (Editor); default 0; stored from version 25
    /* +0x81C */ uint32_t         field_81C;                 // Unix time in seconds: a lighting setting last changed (Editor); default 0; stored from version 25
    /* +0x820 */ uint8_t          default_observed_player;   // player shown first to observers, 16 = none (default); stored from version 31 (unverified)
    /* +0x821 */ uint8_t          _pad_821[7];
    /* +0x828 */ uint32_t         tag_count;                 // at most 999; stored from version 26
    /* +0x82C */ uint32_t         _pad_82C;
    /* +0x830 */ uint32_t         tag_capacity;
    /* +0x834 */ uint32_t         tag_grow;                  // minimum number of entries added when the array grows; default 8
    /* +0x838 */ MapInfoTagEntry * tag_entries;
};
```
<!-- /generated: struct:MapInfoCoreFields -->

### Meaning and Editor controls

The controls are those of the map properties dialog of the SC2 Editor.

| Field | Meaning | Editor control |
|-------|---------|----------------|
| `small_preview_type`, `small_preview_path` | small map preview: 0 = none, 1 = map preview, 2 = custom image from the path. The melee check reports a changed preview for any value but 1 | |
| `preview_image_type`, `preview_image_path` | large preview for arcade and lobby: 0 = hidden, 1 = use the map preview, 2 = custom image from the path | `ImageLargeMenu`, `ImageLargeFile` |
| `minimap_image_path` | custom minimap image (arcade, lobby); hidden when empty | `ImageMinimapFile`; the checkbox `ImageMinimapMenu` controls the visibility |
| `hover_image_path` | custom image for hover and highlight (arcade); hidden when empty | `ImageHoverFile`; the checkbox `ImageHoverMenu` controls the visibility |
| `minimap_res` | resolution of the minimap: 1 = normal, 2 = high, 4 = ultra. The reader also accepts 3, for which the Editor has no label | `MinimapResMenu` |
| `user_difficulty` | user difficulty option; the melee check reports a changed user difficulty for any value but 0. The meaning of 1 and 2 is not known | |
| `tile_set` | ID of the terrain tile set in the game data; community parsers call it "planet" or "tileset" | |
| `fog_mask_style` | see [fog mask styles](#fog-mask-styles) | `MaskStyleMenu` |
| `playable_bounds` | left, bottom, right, top. In versions 8 to 11 the client widens the stored rectangle by the margins of the default tile set and limits it to the map; an empty rectangle becomes the whole map | |
| `base_height` | base height of the terrain: stored = (height - height of the tile set) × 4096 | `BaseHeightEdit` |
| `loading_screen_type` | 0 = melee (standard), 1 = custom | `TypeMelee`, `TypeCustom` |
| `loading_image_path` | background image of the loading screen, used when `loading_screen_type` is 1 | `ImagePath` |
| `loading_image_scale` | 0 = normal, 1 = aspect scaled, 2 = stretched | `ImageScaleMenu` |
| `loading_text_anchor` | -1 = unset, 0 to 8 = position from top left to bottom right | `TextAnchorMenu` |
| `loading_text_offset_x`, `_y`, `loading_text_size_x`, `_y` | text block of the loading screen: offset, width and height | `TextOffsetX`, `TextOffsetY`, `TextSizeX`, `TextSizeY` |
| `loading_bar_name` | preset name of the loading bar; the list comes from the game data (default entry `EDSTR_MAPPROPS_LOADING_BAR_DEFAULT`) | `BarMenu` |
| `custom_layout_path`, `custom_layout_locale_key` | SC2Layout file for a custom loading screen, and the locale key that belongs to it | `CustomLayoutPath` (primary and secondary field) |
| `loading_music_path` | music of the loading screen | `LoadingMusicPath` |
| `str_27` | not known; the Editor has no control for it, probably reserved | none |
| `game_options_flags` | see [game option flags](#game-option-flags) | 12 checkboxes of the options tab, and the wait-for-key checkbox of the loading tab |
| `field_80C` | map type that the Editor computes: 0 = Melee, 1 = Custom; -1 probably not determined yet. Before version 30 it decides `publish_mode` | |
| `publish_mode` | publishing category, see [other enumerations](#other-enumerations) | publish radio buttons |
| `light_scale` | static shadow intensity: stored = scale × 4096, default 2.0 | `LightScaleEdit` |
| `field_818`, `field_81C` | Unix times in seconds: lighting last generated, and a lighting setting last changed. The Editor shows the lighting as out of date if `field_818` < `field_81C` | |
| `default_observed_player` | 0-based player that observers see first (0 = player 1 to 15 = player 16), 16 = none (unverified) | `DefaultObservedMenu` |
| `tag_entries` | see [tag entries](#tagentry-layout); `tag_capacity` and `tag_grow` exist only in memory | tag tab |

## Publish Mode and Light Scale

`publish_mode` (core+0x810) is the publishing category and `light_scale` (core+0x814) a fixed-point light factor. Files older than version 0x1E store no publish mode; the reader derives it from `field_80C`: 0 gives 1, any other value gives 2. `field_80C`, `field_818` and `field_81C` are used by the Editor only, for its map status; the client just loads them.

(An earlier version of this document described five of these fields as parameters of a simulation scheduler. That was wrong.)

### Game Option Flags

<!-- generated: enum:MapInfoGameOptionsFlags -->
```c
enum MapInfoGameOptionsFlags : uint32_t {
    GAMEOPTS_DISABLE_REPLAY = 1,
    GAMEOPTS_WAIT_FOR_KEY = 2,
    GAMEOPTS_DISABLE_TRIGGER_PRELOAD = 4,
    GAMEOPTS_CAMERA_HORIZ_FOV = 0x10,
    GAMEOPTS_HIDE_ERRORS_TEST_DOC = 0x20,
    GAMEOPTS_DISABLE_OBSERVERS = 0x40,
    GAMEOPTS_STAGGER_EVENTS = 0x200,
    GAMEOPTS_SHOW_ERRORS_ONLINE = 0x1000,
    GAMEOPTS_SHOW_GAME_COUNTDOWN = 0x2000,
    GAMEOPTS_ALL_UNITS_USE_BASE_HEIGHT = 0x4000,
    GAMEOPTS_DISABLE_VIEW_EVERYONE = 0x8000,
    GAMEOPTS_DISABLE_TAKE_COMMAND = 0x10000,
    GAMEOPTS_DISABLE_RECOVER_GAME = 0x20000,
};
```
<!-- /generated: enum:MapInfoGameOptionsFlags -->

| Value | Editor label |
|-----|--------------|
| 0x1 (bit 0) | Disable Replay Recording |
| 0x2 (bit 1) | Wait For Key (loading tab) |
| 0x4 (bit 2) | Disable Trigger Preloading |
| 0x10 (bit 4) | Use Horizontal Field Of View |
| 0x20 (bit 5) | Hide Errors During Test Document |
| 0x40 (bit 6) | Disable Observers |
| 0x200 (bit 9) | Stagger Periodic Trigger Events |
| 0x1000 (bit 12) | Hide Errors Online, inverted: the bit is SET when errors are shown, the checked box CLEARS it |
| 0x2000 (bit 13) | Show Game Start Countdown |
| 0x4000 (bit 14) | All Units Use Base Height |
| 0x8000 (bit 15) | Disable View Everyone |
| 0x10000 (bit 16) | Disable Take Command |
| 0x20000 (bit 17) | Disable Recover Game |

Bits 0, 1, 4 and 14 were confirmed in code that uses them; the other labels come from the Editor's option table.

The table has exactly 12 entries of 32 bytes: a mask with a single bit, the label key (`EDSTR_MAPPROPS_*`), a second label that is always empty, and an "inverted" value that is 1 only for bit 12. The options tab loops over these 12 entries; bit 1 is not among them, the loading tab sets it.

Bits 3, 7–8, 10–11 and 18–31 are unreferenced in the Editor:

- no entry of the option table and no `EDSTR_MAPPROPS_*` label (69 strings checked) belongs to them;
- the melee check tests only bit 0 (`EDSTR_MAPTYPE_REASON_MAPPROPS_REPLAYDISABLED`) and bit 4 (`EDSTR_MAPTYPE_REASON_MAPPROPS_HORIZFOV`);
- the value is stored without masking, so bits set by other tools survive a round trip.

They may be reserved, set only by the game client when it creates a session, or left over from older builds.

Bit 3 (0x08): some community parsers label this "story mode". This is not confirmed: the "StoryMode" strings of the Editor belong to its model previewer (`PreviewerToggleStoryMode`), not to the MapInfo flags.

### Fog Mask Styles

`fog_mask_style` holds one of three names. They resolve to fog of war entries (`CFoW`) of the game data at run time.

| Value | Editor label | Game data entry |
|-------|--------------|-----------------|
| `None` | Visible (`EDSTR_MAPPROPS_MASKSTYLENONE`) | the default `CFoW` entry, ID 1 |
| `Dark` | Partially Visible (`EDSTR_MAPPROPS_MASKSTYLEDARK`), the default and the melee setting | `Dark` |
| `Black` | Hidden (`EDSTR_MAPPROPS_MASKSTYLEBLACK`) | `Black` |

- The dropdown has only these three entries. The game data also has `BlackNoUnhide`, which the Editor does not offer.
- The "Modify" button changes the color of the game data entry, not this field.
- The melee check compares the text with `Dark`. "Grey Mask" in its message means "Partially Visible", so `Dark`.

### Other Enumerations

<!-- generated: enum:MapInfoPreviewImageType -->
```c
enum MapInfoPreviewImageType : uint32_t {
    PREVIEW_HIDDEN = 0,
    PREVIEW_USE_MAP_IMAGE = 1,
    PREVIEW_CUSTOM = 2,
};
```
<!-- /generated: enum:MapInfoPreviewImageType -->

Values of `preview_image_type`: no preview image; the generated map preview; the image from `preview_image_path`.

<!-- generated: enum:MapInfoSmallPreviewType -->
```c
enum MapInfoSmallPreviewType : uint32_t {
    SMALL_PREVIEW_HIDDEN = 0,
    SMALL_PREVIEW_USE_MAP_IMAGE = 1,
    SMALL_PREVIEW_CUSTOM = 2,
};
```
<!-- /generated: enum:MapInfoSmallPreviewType -->

Values of `small_preview_type`, with the same meaning; 2 uses `small_preview_path`. The name of the type is older than this finding: the field has nothing to do with locales.

<!-- generated: enum:MapInfoLoadingScreenType -->
```c
enum MapInfoLoadingScreenType : uint32_t {
    LOADING_MELEE = 0,
    LOADING_CUSTOM = 1,
};
```
<!-- /generated: enum:MapInfoLoadingScreenType -->

The standard loading screen shows players and minimap; the custom one shows an image with text.

<!-- generated: enum:MapInfoLoadingImageScale -->
```c
enum MapInfoLoadingImageScale : uint32_t {
    IMGSCALE_NORMAL = 0,
    IMGSCALE_ASPECT = 1,
    IMGSCALE_STRETCH = 2,
};
```
<!-- /generated: enum:MapInfoLoadingImageScale -->

Native resolution; scaled with the aspect ratio kept; stretched to fill the screen.

Values of `loading_text_anchor`: -1 unset (default), 0 top left, 1 top, 2 top right, 3 left, 4 center, 5 right, 6 bottom left, 7 bottom, 8 bottom right. The range -1..8 is checked; the order of the nine labels follows the Editor's menu (unverified).

<!-- generated: enum:MapInfoPublishMode -->
```c
enum MapInfoPublishMode : uint32_t {
    PUBLISH_MELEE_EXPANSION = 0,
    PUBLISH_MELEE_STRICT = 1,
    PUBLISH_ARCADE = 2,
};
```
<!-- /generated: enum:MapInfoPublishMode -->

The melee check accepts 0, reports 1 as fixed melee and 2 as arcade. That 0 also allows expansion maps is the Editor's label (unverified). 2 is the default.

<!-- generated: enum:MapInfoUserDifficulty -->
```c
enum MapInfoUserDifficulty : uint32_t {
    USER_DIFFICULTY_0 = 0,
    USER_DIFFICULTY_1 = 1,
    USER_DIFFICULTY_2 = 2,
};
```
<!-- /generated: enum:MapInfoUserDifficulty -->

Values of `user_difficulty`; larger values are a read error. 0 is the default.

<!-- generated: enum:MapInfoPlayerId -->
```c
enum MapInfoPlayerId : uint8_t {
    PLAYER_ID_NEUTRAL = 0,
    PLAYER_ID_1 = 1,
    PLAYER_ID_2 = 2,
    PLAYER_ID_3 = 3,
    PLAYER_ID_4 = 4,
    PLAYER_ID_5 = 5,
    PLAYER_ID_6 = 6,
    PLAYER_ID_7 = 7,
    PLAYER_ID_8 = 8,
    PLAYER_ID_9 = 9,
    PLAYER_ID_10 = 0xa,
    PLAYER_ID_11 = 0xb,
    PLAYER_ID_12 = 0xc,
    PLAYER_ID_13 = 0xd,
    PLAYER_ID_14 = 0xe,
    PLAYER_ID_HOSTILE = 0xf,
    PLAYER_ID_NONE = 0x10,
};
```
<!-- /generated: enum:MapInfoPlayerId -->

Values of `player_id`, the player number of a slot. 0 is the neutral player and 15 the hostile one (`EDSTR_PLAYERNAME_NEUTRAL`, `EDSTR_PLAYERNAME_HOSTILE`); 16 is the default of an entry that was never read, not a human player. The kind of player (user, computer, ...) is `control_type`, not this byte.

<!-- generated: enum:MapInfoControlType -->
```c
enum MapInfoControlType : uint32_t {
    CTRL_TYPE_NONE = 0,
    CTRL_TYPE_USER = 1,
    CTRL_TYPE_COMPUTER = 2,
    CTRL_TYPE_NEUTRAL = 3,
    CTRL_TYPE_HOSTILE = 4,
};
```
<!-- /generated: enum:MapInfoControlType -->

Values of `control_type`, checked on read: 0 is an empty slot, 1 a human player, 2 a computer opponent (not allowed in a melee map), 3 and 4 are neutral and hostile players that nobody plays. The labels are `EDSTR_PLAYERTYPE_NONE`, `_USER`, `_COMPUTER`, `_NEUTRAL` and `_HOSTILE`; the Editor's control is `ControlMenu` (`EDSTR_PLAYERPROPS_CONTROL`). Entries that were never read hold -1.

- The Editor and the game client use the same meaning. It is not a race index, although some community parsers read it as one (0 = random, 1 = Terran, 2 = Zerg, 3 = Protoss, 4 = neutral); the races are the string `races`.
- It differs from the controller type of the game lobby (`EDSTR_CONTROLLER_OPEN`, `CLOSED`, `USER`, `COMPUTER`), which is a game attribute and no MapInfo field.
- Before version 13, slots of type 3 and 4 that store no color get color 0 instead of -1.

<!-- generated: enum:MapInfoCameraType -->
```c
enum MapInfoCameraType : uint32_t {
    CAMERA_UNSET = 0,
    CAMERA_DEGENERATE = 1,
    CAMERA_VALID = 2,
};
```
<!-- /generated: enum:MapInfoCameraType -->

Values of `camera_type`; larger values are a read error. 0 can occur only from version 34 on, where the value is stored for every lighting type. In version 33 the client derives it: 2 for a valid rectangle (left < right and bottom < top), else 1.

### SSOPath288 Layout

In-memory type for file paths, <!-- generated: size:SSOPath288 -->288<!-- /generated: size:SSOPath288 --> bytes. **On disk**: a plain null-terminated string (same as SSOString). The length and the three cached offsets behind the string are computed in memory, not read from the stream.

<!-- generated: struct:SSOPath288 -->
```c
struct SSOPath288 {                     // 288 bytes (0x120)
    /* +0x000 */ SSOString260     str;         // the path itself, at most 259 characters
    /* +0x110 */ uint32_t         byte_len;    // cached byte length of the path
    /* +0x114 */ int32_t          root_end;    // cached offset of the end of the drive or network-share prefix (0 = none); -1 = not computed yet
    /* +0x118 */ int32_t          file_start;  // cached offset of the file name; -1 = not computed yet
    /* +0x11C */ int32_t          ext_start;   // cached offset of the last '.' of the file name, or the path length if there is none; -1 = not computed yet
};
```
<!-- /generated: struct:SSOPath288 -->

### TagEntry Layout

In-memory form of one map tag. The Editor's tag tab edits a name, difficulties, "load only one" and a load chance; which of them is `field_58` or `field_60` is not proven.

<!-- generated: struct:MapInfoTagEntry -->
```c
struct MapInfoTagEntry {                // 104 bytes (0x68)
    /* +0x00 */ SSOString80      name;      // tag name; the Editor finds an entry by comparing it, at most 79 characters
    /* +0x58 */ uint32_t         field_58;  // read for every entry (the array exists from version 26); default 0
    /* +0x5C */ uint32_t         flags;     // read from version 27, default 0; the Editor sets and clears bit 0 of a single entry
    /* +0x60 */ uint32_t         field_60;  // read from version 36; default 100
    /* +0x64 */ uint8_t          _pad[4];   // alignment only, not stored in the file
};
```
<!-- /generated: struct:MapInfoTagEntry -->

Earlier versions of this page called the type `AuthorEntry`; nothing in the file refers to authors.

## Player Entries

In memory, each player slot is a <!-- generated: size:MapInfoPlayerEntry -->432<!-- /generated: size:MapInfoPlayerEntry -->-byte struct. Max 16 players. `player_count` is a 4-byte int32 in the stream (NOT uint8 as some community tools claim).

<!-- generated: struct:MapInfoPlayerEntry -->
```c
struct MapInfoPlayerEntry {             // 432 bytes (0x1B0)
    /* +0x000 */ uint8_t          player_id;      // player number 0..15; 16 in entries that were never read
    /* +0x001 */ uint8_t          _pad_1[3];
    /* +0x004 */ int32_t          control_type;   // 0 none, 1 user, 2 computer, 3 neutral, 4 hostile; larger values are an error; -1 in entries that were never read
    /* +0x008 */ SSOString80      name;           // stored in the file only before version 17; later it comes from the map's localized strings
    /* +0x060 */ int32_t          color_index;    // player color; -1 = any. Versions 10 to 12 store a one-bit mask, older ones 4 unused bytes
    /* +0x064 */ uint8_t          _pad_64[4];
    /* +0x068 */ SSOString256     races;          // allowed race IDs, separated by commas; empty = any. Version 1 and older store one FourCC
    /* +0x170 */ int32_t          field_170;      // read in every version, default 0; no use found (unverified)
    /* +0x174 */ int32_t          start_loc;      // ID of the assigned start location, 0 = none; stored from version 6
    /* +0x178 */ uint32_t         ai_difficulty;  // computer difficulty ID, 0 = any; stored from version 15
    /* +0x17C */ uint8_t          _pad_17C[4];
    /* +0x180 */ SSOString40      decal;          // player decal ID, empty = default; stored from version 16
};
```
<!-- /generated: struct:MapInfoPlayerEntry -->

- `start_loc` matches an entry of `start_loc_ids` in the team block. When a start location is deleted, the Editor clears the field of every player that refers to it. It is not a handicap: no handicap field exists in the entry. The Editor shows 0 as "random" (`EDSTR_PLAYERPROPS_STARTLOCRANDOM`).
- `decal` is a `CDecal` ID of the game data, for example `War3_Orc`; the Editor's control is `DecalMenu`.
- `races` is what the Editor's `RaceMenu` shows.

The three `SSOStringN` fields follow the engine's standard SSOString layout: `size_x4` (length×4) + `cap_flags` (capacity×4 | alloc_bits) + inline data buffer (capacity bytes). Heap-allocated when `cap_flags & 2`; freed when `cap_flags & 3 == 3`. Poison sentinel values (`cap_flags=10`, `size_x4=4`, ptr=`2989`) are written on clear/free when an entry is cleared.

### Player Entry — Defaults and Clearing

Entries are cleared by resetting the three string fields to a poison state (freeing heap buffers if allocated), in reverse declaration order (decal, races, name); the numeric fields are left untouched. The poison state is `cap_flags=10`, `size_x4=4`, data pointer `2989`. The player array uses a hardcoded stride of 432.

Zero-init defaults per new entry:
- `+0x00` `player_id` = `0x10`
- `+0x04` `control_type` = `-1`
- `+0x08` `name` = empty string (cap=80)
- `+0x60` `color_index` = `-1`
- `+0x68` `races` = empty string (cap=256)
- `+0x170` `field_170` = 0 / `+0x174` `start_loc` = 0
- `+0x178` `ai_difficulty` = `0`
- `+0x180` `decal` = empty string (cap=40)

## Variant/Team Block (v>=7)

In memory the block is at MapInfo+0x860.

<!-- generated: struct:MapInfo_VariantBlock -->
```c
struct MapInfo_VariantBlock {           // 152 bytes (0x98)
    /* +0x00 */ VarArray32       start_loc_ids;   // IDs of the map's start locations, at most 256; a player entry refers to one of them
    /* +0x18 */ VarBitSet        alliance_flags;  // one bit per pair of start locations; indexes are positions in start_loc_ids
    /* +0x40 */ VarArray32       team_slot_ids;   // start location IDs used by the teams, at most 256; bit i of a team's mask refers to entry i
    /* +0x58 */ uint32_t         team_count;      // at most 255
    /* +0x5C */ uint32_t         _pad;
    /* +0x60 */ uint32_t         team_capacity;
    /* +0x64 */ uint32_t         team_grow;       // minimum number of entries added when the array grows; default 8
    /* +0x68 */ MapInfoTeamEntry * teams;         // team_count entries
    /* +0x70 */ VarBitSet        enemy_flags;     // one bit per pair of teams; the Editor clears it when the two teams no longer have the same number of start locations
};
```
<!-- /generated: struct:MapInfo_VariantBlock -->

- When the Editor deletes a start location, it removes the entry from both ID arrays, shifts the later ones down, and shifts the bits of every `member_mask` and the rows of `alliance_flags` in the same way.
- The Editor derives `enemy_flags` from the team members: it clears the bit of two teams that have different numbers of start locations.

**Community name mapping:** Some community parsers call these fields `start_locations`, `alliance_flags`, `advanced_start_locations`, and `enemy_flags`. The community also claims a `start_location_used` uint32 exists between `start_loc_ids` and `alliance_flags` — this is **incorrect**; the Editor serializer reads `start_loc_ids` then `alliance_flags` with no intervening field.

**Bit sets in the file** (`PairBits` in the read order): a size n, a bit count, then ceil(bit count / 8) bytes. If the bit count is 0, the bytes for n*(n+1)/2 bits follow anyway.

### Team/Variant Entry — 96-byte struct

In memory, the entries of the block are <!-- generated: size:MapInfoTeamEntry -->96<!-- /generated: size:MapInfoTeamEntry -->-byte structs. The name synchronization pass accesses these same entries via the `"MapInfo/Team%02d/Name"` key, confirming they represent team definitions.

**Note:** The VarArray32/VarBitSet fields in the VariantBlock (above) are **block-level** data. They are NOT per-entry fields. Each entry contains only a name and a mask of its start locations:

<!-- generated: struct:MapInfoTeamEntry -->
```c
struct MapInfoTeamEntry {               // 96 bytes (0x60)
    /* +0x00 */ SSOString80      name;         // stored in the file only before version 17; later it comes from the map's localized strings
    /* +0x58 */ uint32_t         member_mask;  // bit i = the start location in entry i of team_slot_ids belongs to the team
    /* +0x5C */ uint8_t          _pad[4];
};
```
<!-- /generated: struct:MapInfoTeamEntry -->

The team array resizer operates at stride 96 with the same SSOString poison sentinel pattern as PlayerEntry (cap_flags=10, size_x4=4, ptr=2989).

### VarArray32 Layout

<!-- generated: struct:VarArray32 -->
```c
struct VarArray32 {                     // 24 bytes (0x18)
    /* +0x00 */ uint32_t         count;     // number of elements in use; in a file it precedes the elements
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ uint32_t         capacity;  // number of elements the buffer can hold
    /* +0x0C */ int32_t          grow;      // low 31 bits: minimum number of elements added when the buffer grows; bit 31: always use the general heap
    /* +0x10 */ uint32_t *       data;      // null until the first growth
};
```
<!-- /generated: struct:VarArray32 -->

Default growth: 64 for `start_loc_ids` and `team_slot_ids`. The growth step is added to the old capacity and has no effect when the array shrinks. With bit 31 clear, blocks of up to 256 bytes may come from a pool.

### VarBitSet Layout

<!-- generated: struct:VarBitSet -->
```c
struct VarBitSet {                      // 40 bytes (0x28)
    /* +0x00 */ uint32_t         size;        // number of elements n; the set holds one bit per unordered pair, n*(n+1)/2 in total
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ uint32_t         byte_count;  // bytes in use, (bit_count + 7) / 8
    /* +0x0C */ uint32_t         _pad_C;
    /* +0x10 */ uint32_t         byte_cap;    // number of bytes the buffer can hold
    /* +0x14 */ int32_t          grow;        // low 31 bits: minimum number of bytes added when the buffer grows (default 4); bit 31: always use the general heap
    /* +0x18 */ uint8_t *        data;        // null until the first growth
    /* +0x20 */ uint32_t         bit_count;   // number of bits, n*(n+1)/2; stored in files after the element count
    /* +0x24 */ uint32_t         _pad_24;
};
```
<!-- /generated: struct:VarBitSet -->

`bit_count` read from a file may not exceed 65536 (256²). The default of `grow` is `0x80000004`; all other members start at 0.

### Parent MapInfo — Player/Team/Variant Array Fields

<!-- generated: struct:MapInfoObject -->
```c
struct MapInfoObject {                  // 2344 bytes (0x928)
    /* +0x000 */ uint32_t         version;          // file format version 0..39
    /* +0x004 */ uint32_t         _pad_4;
    /* +0x008 */ MapInfoCoreFields core;
    /* +0x848 */ uint32_t         player_count;     // at most 16
    /* +0x84C */ uint32_t         _pad_84C;
    /* +0x850 */ uint32_t         player_capacity;  // number of entries the array can hold; default 0
    /* +0x854 */ uint32_t         player_grow;      // minimum number of entries added when the array grows; 0 = the capacity is fixed; default 8
    /* +0x858 */ MapInfoPlayerEntry * players;      // null until entries are added
    /* +0x860 */ VarArray32       start_loc_ids;
    /* +0x878 */ VarBitSet        alliance_flags;
    /* +0x8A0 */ VarArray32       team_slot_ids;
    /* +0x8B8 */ uint32_t         team_count;       // at most 255
    /* +0x8BC */ uint32_t         _pad_8BC;
    /* +0x8C0 */ uint32_t         team_capacity;
    /* +0x8C4 */ uint32_t         team_grow;
    /* +0x8C8 */ MapInfoTeamEntry * teams;          // team_count entries
    /* +0x8D0 */ VarBitSet        enemy_flags;
    /* +0x8F8 */ MapInfo_LightingCamera lighting;
    /* +0x924 */ uint32_t         _pad_924;
};
```
<!-- /generated: struct:MapInfoObject -->

The members from `start_loc_ids` to `enemy_flags` are the team block at +0x860, `lighting` is the block at +0x8F8.

## Lighting/Camera Block (v>=33)

Read at MapInfo+0x8F8. The names in this block are guesses: no code that uses the values was found. The Editor's map symmetry settings consist of the same set of controls (a type with 4 values, two lists of 3, one of 4, one of 2, a number, a list of 3 and four numbers), so the block may hold these settings.

<!-- generated: struct:MapInfo_LightingCamera -->
```c
struct MapInfo_LightingCamera {         // 44 bytes (0x2C)
    /* +0x00 */ uint32_t         lighting_type;    // 0..3; decides which of the next members are stored: 1 the two params, 2 the preset, 3 mode and value
    /* +0x04 */ int32_t          lighting_param1;  // 0..2; stored only for type 1
    /* +0x08 */ int32_t          lighting_param2;  // 0..2; stored only for type 1
    /* +0x0C */ uint32_t         lighting_preset;  // 0..3; stored only for type 2; default -1
    /* +0x10 */ uint32_t         lighting_mode;    // 0..1; stored only for type 3; default -1
    /* +0x14 */ uint32_t         lighting_value;   // 0..8; stored only for type 3
    /* +0x18 */ uint32_t         camera_type;      // 0..2, stored from version 34 for every type; version 33 derives 2 for a non-empty rectangle and 1 otherwise
    /* +0x1C */ int32_t          camera_left;      // -512..512
    /* +0x20 */ int32_t          camera_bottom;    // -512..512
    /* +0x24 */ int32_t          camera_right;     // -512..512
    /* +0x28 */ int32_t          camera_top;       // -512..512
};
```
<!-- /generated: struct:MapInfo_LightingCamera -->

**lighting_param1/param2 correction:** The Editor serializer validates both against an exclusive range (-1, 3), so accepted values are 0, 1, 2 only (earlier community documentation treated them as unbounded signed ints). Both fields share the same 0..2 bound.

All members start at 0, except `lighting_preset` and `lighting_mode`: they start at -1 ("not set"), and stay so when the type does not store them.

**camera_type derivation for v<34:** When version < 0x22 (34), camera_type is not read from the stream — it is computed after reading the 4-rect coords: `camera_type = 1` if `camera_left >= camera_right` OR `camera_bottom >= camera_top`; otherwise `camera_type = 2`. A zero/degenerate rect collapses to type 1; a valid rect yields type 2.

## Name Sync — Post-Read

The name synchronization routine runs after all data is deserialized. It iterates player and team entries using format strings `"MapInfo/Player%02d/Name"` and `"MapInfo/Team%02d/Name"`:

1. Builds a key string like `"MapInfo/Player00/Name"`.
2. Looks the key up in the localized strings of the map.
3. Copies the text into `players[i].name` or `teams[i].name`; a name without an entry becomes empty.

This is how display names are localized from version 17 on, where the file itself no longer stores them.

## External Community Struct Verification

An external community-sourced `MapInfo` struct (from sc2reader/s2protocol-era tools) was verified against the binary parser. The external struct most closely matches version **~0x15 (21)** with `small_preview_type != 2`. Field-by-field mapping:

| External Field | Actual Field | Correct? | Notes |
|----------------|-------------|----------|-------|
| `DWORD magic` | magic | ✓ | 0x4D617049 |
| `u32 fileVersion` | version | ✓ | 0–39 |
| `u32 width` | map_width | ✓ | 1..256 |
| `u32 height` | map_height | ✓ | 1..256 |
| `u32 unknown2` | small_preview_type | ✓ | 0..2 |
| `u32 unknown3` | user_difficulty | ✓ | 0..2 (v≥0x0B) |
| `char theme[]` | fog_mask_style | **Misnamed** | SSOString "None"/"Dark"/"Black"; fog mask, not theme |
| `char planet[]` | tile_set | ✓ | SSOString; ID of the terrain tile set in the game data (default "Aiur"); the community name "tileset" is right |
| `u32 boundary×4` | playable_bounds | ✓ | 4× int32 (left, bottom, right, top) |
| `u32 unknown4` | base_height | **Misidentified** | int32 fixed-point (float × 4096), not raw uint32 |
| `u32 unknown5` | loading_screen_type | ✓ | 0=Melee, 1=Custom (v≥0x0E) |
| `char loaderImagePath[]` | loading_image_path | **Misnamed** | path, null-terminated; loading background image |
| `u32 loaderImageFormat` | loading_image_scale | **Misnamed** | 0=Normal, 1=AspectScaled, 2=Stretched (v≥0x14) |
| `u32 unknown6 (-1)` | loading_text_anchor | **Misidentified** | 0–8 anchor position, not player_slots |
| `u32 unknown7` | loading_text_offset_x | **Misidentified** | int32 text X offset, not camera_limits[0] |
| `u32 unknown8` | loading_text_offset_y | **Misidentified** | int32 text Y offset, not camera_limits[1] |
| `u32 unknownWidth` | loading_text_size_x | **Misidentified** | int32 text block width, not camera_limits[2] |
| `u32 unknownHeight` | loading_text_size_y | **Misidentified** | int32 text block height, not camera_limits[3] |
| `u32 unknown9` | game_options_flags | ✓ | uint32 bitmask (v≥0x12) |
| `u32 unknown10` | field_80C | ✓ | -1..1 (v≥0x15) |
| `u8 playerCount` | player_count | **Wrong size** | Actually 4B int32, not uint8 |

### External Preview Fields — Correction

Some community parsers describe two preview type+path pairs (`small_preview_type`/`small_preview_path` and `large_preview_type`/`large_preview_path`). They are right: the first pair is at core+0x008 (all versions ≥ 1), the second is `preview_image_type`/`preview_image_path` at core+0x130 (v≥0x16). Both paths are stored only when their type is 2. `minimap_image_path` (v≥0x1C) and `hover_image_path` (v≥0x25) are unconditional strings without a type.

### External Variant Block Fields — Correction

Some community parsers claim a `start_location_used` uint32 exists between the first DwordArray (start locations) and the first BitSet (alliance flags). The Editor serializer reads `start_loc_ids` then `alliance_flags` consecutively with no intervening field. The community field is absent from the binary.

### External Player Struct — Errors

The external player struct is fundamentally incorrect in several ways:

1. **The race string is not next to the control type** — the 4 bytes after `player_id` are `control_type` (0–4). The races are a separate string (`races`) behind `color_index`, so `char playerRace[]` is the right type at the wrong place.
2. **No stream padding** — the external struct's byte-by-byte layout incorrectly treats the 4-byte `control_type` DWORD as individual bytes. On disk: `[1B player_id][4B control_type][4B color_index][...]`, not `[1B][1B][1B][1B][1B][1B][...]`.
3. **`owner` enum values (0–6)** do not match the binary's `player_id` byte (a player number, 16 = none). The enum appears to be from the Galaxy Editor trigger system, not the binary format.
4. **Field order is wrong** — the player color (`color_index`) does not immediately follow `owner`; `control_type` and, before version 17, the name stand between them.
5. **`start_point` field location** — some parsers list `start_point: uint32 (0=random)` at an incorrect position. The actual start location field is at PlayerEntry+0x174 (`start_loc`, DWORD, v≥6). This field is a location point index, not a handicap percentage. No handicap field exists anywhere in the 432-byte PlayerEntry struct. The field was previously mislabeled `handicap` in some community tools.

## Read and Write Order

The reader checks the magic, reads the version, reads the core fields (version 0 skips them and goes straight to `player_count`), then `player_count` player entries, then the variant block (v>=7) and the lighting/camera block (v>=33). Finally a name-synchronization pass runs (see above).

The SC2 Editor additionally writes MapInfo. The serialize routines are bidirectional: bit 0 of the stream's flags is set while reading, and each routine checks it to decide direction. The writer always outputs version **39** (0x27), in the same order as the reader.

Editor tools also read MapInfo to validate an archive, to extract the width/height multiplied by 0x1000 as world-space dimensions, and to compare/merge maps (three MapInfos compared, optionally written back).

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. The `Serialize` functions read or write, depending on the stream. The stream type and the general read functions are described in [archive-system.md](archive-system.md#stream-functions).

<!-- generated: functions:mapinfo -->
| Prototype | Purpose |
|---|---|
| `uint32_t MapInfo_Read(MapInfoObject * info, const PathView * path, ReaderSlot * archive)` | Reads a whole MapInfo file and then the localized names; returns 0 or an error code. |
| `bool MapInfo_ReadFromMap(const SSOPath288 * map_path, MapInfoObject * info)` | Opens the map archive at a path and reads its MapInfo; true on success. |
| `bool MapInfo_SerializeCoreFields(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfoCoreFields * core)` | Reads or writes the core fields for a file version and checks the integrity value; false on a bad value or a short file. `info` is not used. |
| `bool MapInfo_SerializePlayerEntry(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfoPlayerEntry * player)` | Reads or writes one player entry for a file version. `info` is not used. |
| `bool MapInfo_SerializeVariantBlock(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfo_VariantBlock * block)` | Reads or writes the start locations, alliances and teams (version 7 and later). `info` is not used. |
| `bool MapInfo_SerializeLightingCamera(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfo_LightingCamera * block)` | Reads or writes the lighting mode and the camera rectangle (version 33 and later). `info` is not used. |
| `uint64_t MapInfo_ComputeIntegrity(const MapInfoCoreFields * core)` | Computes the integrity value (32-bit arithmetic, stored as 8 bytes). |
| `void MapInfo_SyncNames(MapInfoObject * info)` | Fills player and team names from the map's localized strings. |
| `MapInfoObject * MapInfo_Init(MapInfoObject * info)` | Sets the default of every member before a read; returns info. |
| `MapInfoCoreFields * MapInfoCoreFields_Init(MapInfoCoreFields * core)` | Sets the defaults of the core fields, which are the values of fields that an older file does not store; returns core. |
| `void MapInfo_GetPlayableRect(void * unused, const MapInfoCoreFields * core, int32_t * rect)` | Returns the playable rectangle as left, bottom, right, top: the whole map when it is empty, else clamped to the map. |
| `void StreamReader_SerializeBounded(StreamContext * stream, int32_t * value, int32_t lower, int32_t upper)` | Reads or writes one 32-bit value; when reading, a value outside `lower < value < upper` makes the stream fail. Both limits are exclusive. |
| `void StreamReader_SerializeDwordArray(StreamContext * stream, VarArray32 * array, uint32_t max_count)` | Reads or writes a count and that many 32-bit values; a count above max_count makes the stream fail. |
| `void StreamReader_SerializeBitSet(StreamContext * stream, VarBitSet * set, uint32_t max_size)` | Reads or writes the element count, the bit count and the bytes; fails above max_size elements or max_size squared bits. |
| `uint32_t MapInfo_Write(MapInfoObject * info, const PathView * path)` | Editor: Writes a MapInfo file, always as version 39 (it also sets the version in `info`); returns 0 or an error code. |
| `uint32_t MapInfo_IsNonMelee(void * component, void * reasons)` | Editor: Returns 1 if a melee check fails. `reasons` may be null, else it receives one string ID per failed check. `component` is the Editor's MapInfo component, which holds a MapInfoObject at `+0xA8`. |
<!-- /generated: functions:mapinfo -->

## Melee Qualification Check

The Editor's non-melee conditions check returns 1 if the map fails at least one melee qualification check; 0 if fully melee-qualified. Appends localized reason strings (`EDSTR_MAPTYPE_REASON_MAPPROPS_*`, `EDSTR_MAPTYPE_REASON_PLAYER*`) to a caller-supplied list when requested. Conditions are checked in order; multiple can fire.

Map-level checks (7 total):

1. `publish_mode` (core+0x810) != 0 → MELEEFIXED (==1) or ARCADE (==2)
2. `small_preview_type` (core+0x008) != 1 → PREVIEW
3. `user_difficulty` (core+0x49C) != 0 → USERDIFF
4. `fog_mask_style` (core+0x4F8) != default "Dark" → FOW (via memcmp against default-initialized core)
5. `game_options_flags` (core+0x808) & 0x01 → REPLAYDISABLED
6. `game_options_flags` (core+0x808) & 0x10 → HORIZFOV
7. `loading_screen_type` (core+0x568) != 0 → CUSTOMLOADING

Per-player checks (player loop, stride 432):

8. `control_type` (+0x004) == 2 (COMPUTER) → PLAYERTYPE + type name
9. `races.size_x4` (+0x068) & ~3 != 0 (non-empty race list) → PLAYERRACE + player ID
10. `start_loc` (+0x174) != 0 → PLAYERSTARTLOC + player ID

## Init Defaults

The core-field initializer sets defaults for the core fields at MapInfo+0x08. Notable defaults:

- `small_preview_type` = 1
- `tile_set` = `"Aiur"`
- `fog_mask_style` = `"Dark"`
- `loading_text_offset_x/y/size_x/y` = [0, 0, 800, 600]
- `field_80C` = 1
- `publish_mode` = 2 (Arcade)
- `light_scale` = 0x2000 (2.0)
- `field_818` = 0
- `field_81C` = 0
- `default_observed_player` = 16 (none)
- All SSOPath288 fields: length 0, the three cached offsets -1
- Small SSOStrings (cap=8): `loading_bar_name`, `custom_layout_locale_key`, `loading_music_path`, `str_27`

Array resizer defaults:
- Tag array resize (stride 104): `name` → SSOString(cap=80), `field_58=0`, `flags=0`, `field_60=100`
- Team array resize (stride 96): `name` → SSOString(cap=80), `member_mask=0`

## Relationship to Other Systems

- **DocumentHeader** ([document-header.md](document-header.md)): Both are files within SC2 archives, read during map loading. DocumentHeader handles dependency chains; MapInfo handles map-specific metadata.
