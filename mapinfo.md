# MapInfo — Map Metadata File Format

Binary file stored as `MapInfo` inside SC2Map archives. Contains map metadata: dimensions, playable bounds, camera limits, player slot configuration, team layout, variant data, lighting, and localized strings. Read during map loading and session setup.

## Binary Format

Sequential binary layout, little-endian. Current max version is **39** (0x27).

### On-Disk Layout (Top-Level)

```
Offset  Size  Field            Notes
──────────────────────────────────────────────────
0x00    4     magic            0x4D617049 ("MapI")
0x04    4     version          Format version (0–39)
---     var   core_fields      MapInfo__ReadCoreFields (version-gated, see below)
---     4     player_count     Max 16
---     var   players[]        player_count × PlayerEntry (432 B each)
---     var   variant_block    Version >= 7: teams, slot arrays, bitsets
---     var   lighting_camera  Version >= 33: lighting type + camera rect
```

### Error Codes

| Code | Hex | Condition |
|------|-----|-----------|
| `536936462` | `0x2001000E` | Magic mismatch (not `0x4D617049`) or parse failure |
| `536936463` | `0x2001000F` | Version > 39 — unsupported format version |

## Core Fields (MapInfo__ReadCoreFields)

Read by `MapInfo__ReadCoreFields` into the struct starting at MapInfo+0x08. Fields are version-gated — each field is only present in the stream when the version is at or above the listed threshold.

### Field Map

```
Base: MapInfo + 0x008

Offset  Size  Field                Ver    Notes
───────────────────────────────────────────────────────────────
+0x000  4     map_width            ≥4     Map width in cells; validated 1 ≤ val ≤ 256
+0x004  4     map_height           ≥4     Map height in cells; validated 1 ≤ val ≤ 256
+0x008  4     locale_mode          all    Bounded 0..2; 0=All (no locale filter),
                                          1=Specific (selected locale active), 2=Inline
                                          (locale text stored inline in locale_text field);
                                          default=1; Editor: MapPropsPaneInfo locale dropdown;
                                          CheckNonMeleeConditions tests != 1 →
                                          EDSTR_MAPTYPE_REASON_MAPPROPS_PREVIEW;
                                          melee maps use LOCALE_SPECIFIC (1)
+0x010  288   locale_text          all    StringWithMeta; only when locale_mode == 2
+0x130  4     preview_image_type   ≥0x16  uint32; 0=Hidden, 1=UseMapPreview, 2=Custom; default=1;
                                          Editor: MapPropsPaneInfo "ImageLargeMenu" dropdown
+0x138  288   preview_image_path   ≥0x16  StringWithMeta; custom arcade/lobby preview image path;
                                          only shown when preview_image_type == 2;
                                          Editor: MapPropsPaneInfo "ImageLargeFile" control
+0x258  288   minimap_image_path   ≥0x1C  StringWithMeta; custom minimap image path (arcade/lobby);
                                          hidden when empty (ImageMinimapMenu checkbox controls visibility);
                                          Editor: MapPropsPaneInfo "ImageMinimapFile" control
+0x378  288   hover_image_path     ≥0x25  StringWithMeta; custom hover/highlight image path (arcade);
                                          hidden when empty (ImageHoverMenu checkbox controls visibility);
                                          Editor: MapPropsPaneInfo "ImageHoverFile" control
+0x498  4     minimap_res          ≥0x1D  uint32; minimap render resolution; values: 1=Normal, 2=High, 4=Ultra;
                                          serializer accepts 1–4 ((val-1) > 3 → error); value 3 is
                                          valid per the parser but has no Editor label; default=1;
                                          Editor: MapPropsPaneInfo "MinimapResMenu" dropdown
+0x49C  4     difficulty_level     ≥0x0B  Bounded 0..2; serialized by EDSTR_GAMEATT_DIFFICULTY;
                                          0=None/Easy (melee default), 1=Normal, 2=Hard;
                                          CheckNonMeleeConditions tests != 0 →
                                          EDSTR_MAPTYPE_REASON_MAPPROPS_USERDIFF;
                                          0 = melee-qualified (no difficulty restriction)
+0x4A0  88    map_description      all    SSOString80 (cap=80); default "Aiur";
                                          char count feeds integrity hash;
                                          default "Aiur" = planet name placeholder from default
                                          Protoss tileset; melee maps retain planet name,
                                          campaign/custom may override; community calls this "planet"
+0x4F8  88    fog_mask_style       ≥0x03  SSOString80 (cap=80); string enum: "None"=Visible,
                                          "Dark"=Partially Visible (default), "Black"=Hidden;
                                          Editor: MapPropsPaneOptions "MaskStyleMenu" dropdown
+0x550  16    playable_bounds      ≥0x0C  4× int32 (left, bottom, right, top); val ≤ 256 (unsigned check)
+0x560  4     base_height          ≥0x13  int32; fixed-point terrain base height;
                                          stored = (float_height - tileset_base) × 4096; default 0;
                                          Editor: MapPropsPaneOptions "BaseHeightEdit" control
+0x568  4     loading_screen_type  ≥0x0E  uint32; 0=Melee (standard), 1=Custom;
                                          Editor: MapPropsPaneLoading "TypeMelee"/"TypeCustom" radio buttons
+0x570  288   loading_image_path   ≥0x0E  StringWithMeta; loading screen background image file path;
                                          used when loading_screen_type == 1;
                                          Editor: MapPropsPaneLoading "ImagePath" control
+0x690  4     loading_image_scale  ≥0x14  uint32; 0=Normal, 1=AspectScaled, 2=Stretched;
                                          Editor: MapPropsPaneLoading "ImageScaleMenu" dropdown
+0x694  4     loading_text_anchor  ≥0x14  int32; -1=unset (default), 0-8 = anchor position
                                          (TopLeft..BottomRight); bounded -1..8 in serializer;
                                          Editor: MapPropsPaneLoading "TextAnchorMenu" dropdown
+0x698  4     loading_text_offset_x ≥0x14 int32; loading screen text block X offset; default=0;
                                          validated: range [-1600, 1600];
                                          Editor: MapPropsPaneLoading "TextOffsetX"
+0x69C  4     loading_text_offset_y ≥0x14 int32; loading screen text block Y offset; default=0;
                                          validated: range [-1200, 1200];
                                          Editor: MapPropsPaneLoading "TextOffsetY"
+0x6A0  4     loading_text_size_x  ≥0x14  int32; loading screen text block width; default=800;
                                          validated: range [0, 1600];
                                          Editor: MapPropsPaneLoading "TextSizeX"
+0x6A4  4     loading_text_size_y  ≥0x14  int32; loading screen text block height; default=600;
                                          validated: range [0, 1200];
                                          Editor: MapPropsPaneLoading "TextSizeY"
+0x6A8  16    loading_bar_name     ≥0x17  SSOString (cap=8, 16B inline); loading bar preset name;
                                          populated from resource catalog (EDSTR_MAPPROPS_LOADING_BAR_DEFAULT);
                                          Editor: MapPropsPaneLoading "BarMenu" dropdown
+0x6B8  288   custom_layout_path   ≥0x23  StringWithMeta; SC2Layout file path for custom loading screen;
                                          Editor: MapPropsPaneLoading "CustomLayoutPath" control (primary)
+0x7D8  16    custom_layout_locale_key ≥0x23 SSOString (cap=8, 16B inline); locale key paired with
                                          custom_layout_path; Editor: "CustomLayoutPath" secondary field
+0x7E8  16    loading_music_path   ≥0x26  SSOString (cap=8, 16B inline); loading screen music file path;
                                          Editor: MapPropsPaneLoading "LoadingMusicPath" control
+0x7F8  16    str_27               ≥0x27  SSOString (cap=8, 16B inline; max version); serialized but has
                                          NO Editor UI binding — likely reserved
+0x808  4     game_options_flags   ≥0x12  uint32; bitmask (see MapInfo__GameOptionsFlags enum below);
                                          popcount subtracted in integrity hash;
                                          set by Options tab (12 checkboxes) and Loading tab (WaitForKey checkbox)
+0x80C  4     speed_mode           ≥0x15  int32; bounded -1..1; default 1; "speed mode selector":
                                          v<0x1E: used to derive sim_frame_mode as (speed_mode!=0)+1
+0x810  4     sim_frame_mode       ≥0x1E  int32; bounded 0..2; default 2; DUAL-USE field:
                                          Game client: sim speed band = 8 × val Hz (2→16 Hz);
                                          Editor: publish_mode — 0=Melee+Expansion, 1=Melee, 2=Arcade;
                                          v<0x1E: derived from speed_mode — (speed_mode!=0)+1;
                                          Editor: MapPropsPaneOptions Publish radio buttons
+0x814  4     sim_max_steps        ≥0x20  uint32; default 0x2000 (8192); DUAL-USE field:
                                          Game client: upper bound for step-size search in sim scheduler;
                                          Editor: light_scale — static shadow intensity as fixed-point;
                                          stored = float × 4096 (default 2.0 → 8192 = 0x2000);
                                          Editor: MapPropsPaneOptions "LightScaleEdit" control
+0x818  4     sim_step_size        ≥0x19  uint32; default 0; initial serialized value;
                                          scheduler copies and recomputes at runtime
+0x81C  4     sim_param_519        ≥0x19  uint32; default 0; serialized as raw DWORD (no bounds
                                          check); no caller ever sets it to non-zero —
                                          confirmed reserved/deprecated sim scheduler parameter
+0x820  1     speed_below_mode     ≥0x1F  uint8; default 16 (0x10 sentinel); DUAL-USE field:
                                          Game client: initial sim scheduler value; scheduler
                                          copies and recomputes at runtime;
                                          0x10 = uninitialized sentinel (valid values: 0 or 1);
                                          Editor: DefaultObservedPlayerId — 0-indexed player
                                          (0=Player1..0xF=Player16, 0x10=None);
                                          Editor UI: PlayerPaneGeneral "DefaultObservedMenu" control
+0x821  7     _pad_821                    alignment padding
+0x828  4     author_count         ≥0x1A  uint32; max 999
+0x82C  4     _pad_82C                    
+0x830  4     author_capacity      ≥0x1A  uint32; allocated capacity
+0x834  4     author_min_cap       ≥0x1A  uint32; min capacity; init=8
+0x838  8     author_entries_ptr   ≥0x1A  AuthorEntry*; heap array (stride 104)
```

### Enumerations

```cpp
// game_options_flags @ MapInfo core +0x808
// Descriptor table (12 entries × 32 bytes):
//   +0x00 QWORD mask           — single-bit flag mask
//   +0x08 QWORD edstr_key_ptr  — EDSTR_MAPPROPS_* checkbox label string
//   +0x10 QWORD label_ptr      — secondary label (unused, all empty)
//   +0x18 QWORD invert         — 1=checkbox polarity inverted (only entry [6] bit 12)
// Set by Options tab (MapPropsPaneOptions__DialogToCore)
// and Loading tab (MapPropsPaneLoading__DialogToCore)
enum __bitmask MapInfo__GameOptionsFlags : unsigned __int32 {
    GAMEOPTS_DISABLE_REPLAY            = 0x00001,  // bit  0 — Disable Replay Recording
    GAMEOPTS_WAIT_FOR_KEY              = 0x00002,  // bit  1 — Wait For Key (Loading tab)
    GAMEOPTS_DISABLE_TRIGGER_PRELOAD   = 0x00004,  // bit  2 — Disable Trigger Preloading
    GAMEOPTS_CAMERA_HORIZ_FOV          = 0x00010,  // bit  4 — Use Horizontal Field Of View
    GAMEOPTS_HIDE_ERRORS_TEST_DOC      = 0x00020,  // bit  5 — Hide Errors During Test Document
    GAMEOPTS_DISABLE_OBSERVERS         = 0x00040,  // bit  6 — Disable Observers
    GAMEOPTS_STAGGER_EVENTS            = 0x00200,  // bit  9 — Stagger Periodic Trigger Events
    GAMEOPTS_SHOW_ERRORS_ONLINE        = 0x01000,  // bit 12 — INVERTED: bit SET = errors shown
    GAMEOPTS_SHOW_GAME_COUNTDOWN       = 0x02000,  // bit 13 — Show Game Start Countdown
    GAMEOPTS_ALL_UNITS_USE_BASE_HEIGHT = 0x04000,  // bit 14 — All Units Use Base Height
    GAMEOPTS_DISABLE_VIEW_EVERYONE     = 0x08000,  // bit 15 — Disable View Everyone
    GAMEOPTS_DISABLE_TAKE_COMMAND      = 0x10000,  // bit 16 — Disable Take Command
    GAMEOPTS_DISABLE_RECOVER_GAME      = 0x20000,  // bit 17 — Disable Recover Game
};
// Bits 3, 7–8, 10–11, 18–31: UNREFERENCED.
//   Exhaustive search confirmed:
//   — No descriptor table entry (exactly 12 entries for the Options tab checkboxes;
//     bit 1 is set separately by Loading tab)
//   — No EDSTR_MAPPROPS_* label string for any missing bit (69 strings checked)
//   — Only bits 0 and 4 tested by MapInfo__CheckNonMeleeConditions:
//       bit 0 (DISABLE_REPLAY) → EDSTR_MAPTYPE_REASON_MAPPROPS_REPLAYDISABLED
//       bit 4 (CAMERA_HORIZ_FOV) → EDSTR_MAPTYPE_REASON_MAPPROPS_HORIZFOV
//   — MapPropsPaneOptions__DialogToCore loops exactly 12 entries
//   — MapPropsPaneLoading__DialogToCore only toggles bit 1 (0x02)
//   — The raw DWORD is preserved verbatim through serialization (no masking),
//     so any externally-set bits survive round-trip
//   Possible explanations: reserved for future use, set only by the game client
//   during session creation, or deprecated from older SC2 builds.
//
// Bit 3 (0x08): some community parsers label this "story mode".
//   NOT confirmed — "StoryMode" strings in the binary relate to the Editor's
//   model Previewer (PreviewerToggleStoryMode), not to MapInfo flags.
//
// Bit 12 polarity: checkbox "Hide Errors Online" INVERTED — checked = bit CLEAR
```

```cpp
// preview_image_type @ MapInfo core +0x130
enum MapInfo__PreviewImageType : unsigned __int32 {
    PREVIEW_HIDDEN          = 0,  // no preview image
    PREVIEW_USE_MAP_IMAGE   = 1,  // use generated map preview
    PREVIEW_CUSTOM          = 2,  // use custom image from preview_image_path
};
```

```cpp
// loading_screen_type @ MapInfo core +0x568
enum MapInfo__LoadingScreenType : unsigned __int32 {
    LOADING_MELEE   = 0,  // standard melee loading screen (players + minimap)
    LOADING_CUSTOM  = 1,  // custom loading screen with text overlays
};
```

```cpp
// loading_image_scale @ MapInfo core +0x690
enum MapInfo__LoadingImageScale : unsigned __int32 {
    IMGSCALE_NORMAL   = 0,  // native resolution
    IMGSCALE_ASPECT   = 1,  // aspect-ratio-preserving scale
    IMGSCALE_STRETCH  = 2,  // stretch to fill screen
};
```

```cpp
// loading_text_anchor @ MapInfo core +0x694
enum MapInfo__LoadingTextAnchor : unsigned __int32 {
    ANCHOR_TOP_LEFT      = 0,
    ANCHOR_TOP           = 1,
    ANCHOR_TOP_RIGHT     = 2,
    ANCHOR_LEFT          = 3,
    ANCHOR_CENTER        = 4,
    ANCHOR_RIGHT         = 5,
    ANCHOR_BOTTOM_LEFT   = 6,
    ANCHOR_BOTTOM        = 7,
    ANCHOR_BOTTOM_RIGHT  = 8,
};
```

```cpp
// fog_mask_style @ MapInfo core +0x4F8
// Stored as SSOString80 string enum — serialized as null-terminated string on disk.
// Values resolve to CFoW game data catalog entries at runtime.
// Editor: MapPropsPaneOptions "MaskStyleMenu" dropdown (3 items only).
// The "Modify" button modifies CFoW catalog properties (color RGBA), not this field.
// "None"  → Visible           (EDSTR_MAPPROPS_MASKSTYLENONE; CFoW default id=1)
// "Dark"  → Partially Visible (EDSTR_MAPPROPS_MASKSTYLEDARK; CFoW id="Dark") — melee default
// "Black" → Hidden            (EDSTR_MAPPROPS_MASKSTYLEBLACK; CFoW id="Black")
// Note: CFoW catalog also has "BlackNoUnhide" but it is NOT in the Editor binary
// (0 string matches) — unreachable from Map Options; game-data-only extension.
// CheckNonMeleeConditions compares via memcmp against default "Dark".
// "Grey Mask" in the melee checker reason text = "Partially Visible" = "Dark".
```

```cpp
// sim_frame_mode / publish_mode @ MapInfo core +0x810 (DUAL-USE)
// Game client: simulation speed band (frame-rate threshold = 8 × val Hz)
// Editor: publishing category
enum MapInfo__PublishMode : unsigned __int32 {
    PUBLISH_MELEE_EXPANSION = 0,  // Melee/Custom + Allow Expansion  | sim: 0 Hz threshold
    PUBLISH_MELEE_STRICT    = 1,  // Melee/Custom strict             | sim: 8 Hz threshold
    PUBLISH_ARCADE          = 2,  // Arcade Map (default)            | sim: 16 Hz threshold
};
```

```cpp
// locale_mode @ MapInfo core +0x008
// Default=1; gating enum for locale_text field
enum MapInfo__LocaleMode : unsigned __int32 {
    LOCALE_ALL      = 0,  // no locale filtering; text applies to all locales
    LOCALE_SPECIFIC = 1,  // locale is selected; locale_text field not stored in stream
    LOCALE_INLINE   = 2,  // inline locale text present; locale_text serialized after this field
};
// Note: locale_mode != locale_id — the mode governs whether locale_text is in the stream.
// When mode==2, locale_text is read immediately after locale_mode.
// MapInfo__SerializeCoreFields: bounds check via sub(stream, &mode, -1, 3)
```

```cpp
// difficulty_level @ MapInfo core +0x49C  (version >= 0x0B)
// No Editor UI pane binds this field to a labeled control.
// CheckNonMeleeConditions tests != 0 for USERDIFF reason:
//   0 = melee default (no difficulty restriction); 1 or 2 = non-melee.
// Values inferred from SC2 convention — 3-tier difficulty attribute:
enum MapInfo__DifficultyLevel : unsigned __int32 {
    DIFFICULTY_NONE   = 0,  // melee maps — no user difficulty restriction (default)
    DIFFICULTY_NORMAL = 1,
    DIFFICULTY_HARD   = 2,
};
// MapInfo__SerializeCoreFields: v24 > 2 → parse error; valid [0, 2].
```

```cpp
// PlayerEntry.controller @ PlayerEntry +0x000
// 1-byte player slot identifier. No bounds check on read.
// Values assigned by Editor init loop and MapInfo__InitCoreFields.
enum MapInfo__PlayerController : uint8_t {
    CTRL_NEUTRAL  = 0x00,  // slot 0 — neutral/NPC environment player (name: EDSTR_PLAYERNAME_NEUTRAL)
    CTRL_PLAYER1  = 0x01,  // slot 1
    CTRL_PLAYER2  = 0x02,  // slot 2
    CTRL_PLAYER3  = 0x03,  // slot 3
    CTRL_PLAYER4  = 0x04,  // slot 4
    CTRL_PLAYER5  = 0x05,  // slot 5
    CTRL_PLAYER6  = 0x06,  // slot 6
    CTRL_PLAYER7  = 0x07,  // slot 7
    CTRL_PLAYER8  = 0x08,  // slot 8
    CTRL_PLAYER9  = 0x09,  // slot 9
    CTRL_PLAYER10 = 0x0A,  // slot 10
    CTRL_PLAYER11 = 0x0B,  // slot 11
    CTRL_PLAYER12 = 0x0C,  // slot 12
    CTRL_PLAYER13 = 0x0D,  // slot 13
    CTRL_PLAYER14 = 0x0E,  // slot 14
    CTRL_HOSTILE  = 0x0F,  // slot 15 — hostile NPC player (name: EDSTR_PLAYERNAME_HOSTILE)
    CTRL_HUMAN    = 0x10,  // active human player (init default for all slots)
};
// Note: CTRL_HUMAN (0x10) is distinct from the lobby controller-type enum
// (EDSTR_CONTROLLER_OPEN/CLOSED/USER/COMPUTER — game attribute, not MapInfo field).
```

```cpp
// PlayerEntry.control_type @ PlayerEntry +0x004
// DUAL-USE field. Bounded 0..4 on read by serializer.
// Values 3 and 4 are non-playable (team=-1 in MapInfo__SerializePlayerEntry).
//
// Editor interpretation (CONFIRMED via PlayerPaneGeneral__UpdateControls):
//   Binds to "ControlMenu" dropdown (EDSTR_PLAYERPROPS_CONTROL).
//   CheckNonMeleeConditions checks == 2 for PLAYERTYPE_COMPUTER.
enum MapInfo__ControlType : int32_t {
    CTRL_TYPE_NONE     = 0,  // EDSTR_PLAYERTYPE_NONE     — inactive/empty slot
    CTRL_TYPE_USER     = 1,  // EDSTR_PLAYERTYPE_USER     — human player
    CTRL_TYPE_COMPUTER = 2,  // EDSTR_PLAYERTYPE_COMPUTER — AI opponent (non-melee)
    CTRL_TYPE_NEUTRAL  = 3,  // EDSTR_PLAYERTYPE_NEUTRAL  — neutral NPC (non-playable)
    CTRL_TYPE_HOSTILE  = 4,  // EDSTR_PLAYERTYPE_HOSTILE   — hostile NPC (non-playable)
};
// Check (val - 3) > 1 (unsigned) → non-playable flag (values 3 and 4).
//
// Game-client interpretation (community name "race"):
//   Historically labeled as CRace catalog index (0=Random, 1=Terran, 2=Zerg,
//   3=Protoss, 4=Neutral) by community parsers.
//   The serializer treats it as a bounded int32 without semantic interpretation.
//   The Editor does NOT use this field for the "RaceMenu" dropdown — race is
//   derived from ai_name (+0x068) via the AI-name lookup function.
```

```cpp
// LightingCamera.camera_type @ LightingCamera +0x018
// Only serialized explicitly when version >= 34 (0x22) AND lighting_type == 3 (scripted).
// For version < 34: derived from camera rect validity post-read.
enum MapInfo__CameraType : unsigned __int32 {
    CAMERA_UNSET    = 0,  // v>=34 only; unset/default (no explicit camera override)
    CAMERA_DEGENERATE = 1, // degenerate rect: camera_left >= camera_right
                           //                  OR camera_bottom >= camera_top;
                           //                  computed for v<34 from invalid/zero rect
    CAMERA_VALID    = 2,  // valid rect: camera_left < camera_right
                          //             AND camera_bottom < camera_top;
                          //             computed for v<34 from well-formed rect
};
// v>=0x22: v18 > 2 → parse error; valid [0, 2]
// v<0x22:  camera_type = (left >= right || bottom >= top) ? 1 : 2
```

### StringWithMeta Layout

288-byte in-memory composite type used for localizable strings. **On disk**: serialized as a plain null-terminated string (same as SSOString). The `str_len`, `hash1`, and `hash2` fields are computed/initialized during deserialization, not read from the stream.

```c
struct StringWithMeta {                     // 288 bytes (0x120)
    /* +0x000 */ SSOString260  str;          // the string data (272 bytes)
    /* +0x110 */ unsigned int  str_len;      // char count (= str.size_x4 >> 2), computed
    /* +0x114 */ __int64       hash1;        // initialized to 0xFFFFFFFFFFFFFFFF
    /* +0x11C */ int           hash2;        // initialized to 0xFFFFFFFF
};
```

### AuthorEntry Layout

```c
struct AuthorEntry {                        // 104 bytes (0x68)
    /* +0x000 */ SSOString80   name;         // author name (cap=80, 88 bytes)
    /* +0x058 */ unsigned int  role;         // all versions (≥0x1A)
    /* +0x05C */ unsigned int  extra1;       // version ≥ 0x1B; default 0
    /* +0x060 */ unsigned int  extra2;       // version ≥ 0x24; default 100
    /* +0x064 */ uint8_t       _pad[4];      // alignment to 104 bytes
};
```

### Version Gate Summary

| Version | Fields Introduced |
|---------|-------------------|
| 0 | locale_mode (+locale_text), map_description |
| 2 | map_description (full read path) |
| 3 | fog_mask_style (string enum: "None"/"Dark"/"Black") |
| 4 | map_width, map_height (1..256) |
| 6 | PlayerEntry.start_loc |
| 7 | Variant/team block (`MapInfo__ReadVariantBlock`) |
| 9–0x0D | PlayerEntry.team (evolving decode formats) |
| 0x0B (11) | difficulty_level |
| 0x0C (12) | playable_bounds (4× int32 rect) |
| 0x0E (14) | loading_screen_type, loading_image_path |
| 0x0F (15) | PlayerEntry.resource_flags |
| 0x10 (16) | PlayerEntry.ai_personality |
| 0x11 (17) | PlayerEntry.name skipped (moved to post-read name sync) |
| 0x12 (18) | game_options_flags (bitmask: wait_for_key, disable replay, etc.) |
| 0x13 (19) | base_height (fixed-point: float × 4096) |
| 0x14 (20) | loading_image_scale, loading_text_anchor, loading_text_offset_x/y, loading_text_size_x/y |
| 0x15 (21) | speed_mode |
| 0x16 (22) | preview_image_type (+preview_image_path) |
| 0x17 (23) | loading_bar_name |
| 0x18 (24) | Integrity hash: 8B QWORD prepended in stream, validated after read |
| 0x19 (25) | sim_step_size, sim_param_519 |
| 0x1A (26) | author_entries array |
| 0x1B (27) | AuthorEntry.extra1 |
| 0x1C (28) | minimap_image_path |
| 0x1D (29) | minimap_res |
| 0x1E (30) | sim_frame_mode (replaces speed_mode derivation; v<0x1E: derived as (speed_mode!=0)+1) |
| 0x1F (31) | speed_below_mode (uint8; default 0x10 sentinel; runtime bool) |
| 0x20 (32) | sim_max_steps (default 0x2000) |
| 0x21 (33) | Lighting/camera block (`MapInfo__ReadLightingCamera`) |
| 0x22 (34) | camera_type field (explicit; v<34 derives from rect validity) |
| 0x23 (35) | custom_layout_path (StringWithMeta) + custom_layout_locale_key (SSOString) |
| 0x24 (36) | AuthorEntry.extra2 |
| 0x25 (37) | hover_image_path |
| 0x26 (38) | loading_music_path |
| 0x27 (39) | str_27 — maximum version |

## Player Entries

Each player slot is a 432-byte (`0x1B0`) struct. Max 16 players. `player_count` is a 4-byte int32 in the stream (NOT uint8 as some community tools claim).

```c
struct MapInfo__PlayerEntry {           // 432 (0x1B0) bytes total
    /* +0x000 */ uint8_t    controller;         // player slot identifier — see enum below
                                                //   0x00=Neutral (slot 0, env/NPC),
                                                //   0x01..0x0E=Player1-14 (lobby player slots),
                                                //   0x0F=Hostile (slot 15, enemy NPC),
                                                //   0x10=Human (active human player);
                                                //   no bounds check on read; init default: 0x10
    /* +0x001 */ uint8_t    _pad001[3];
    /* +0x004 */ int32_t    control_type;       // DUAL-USE — bounded 0..4 on read;
                                                //   Game client: treated as race catalog index
                                                //     (community name; serializer bounds-checks 0..4);
                                                //   Editor: player control type (EDSTR_PLAYERTYPE_*):
                                                //     0=None, 1=User, 2=Computer, 3=Neutral, 4=Hostile;
                                                //   CONFIRMED: PlayerPaneGeneral__UpdateControls
                                                //   binds +0x004 to the "ControlMenu" dropdown,
                                                //   NOT the "RaceMenu";
                                                //   CheckNonMeleeConditions reads +0x004 as
                                                //   player_type and checks == 2 (COMPUTER);
                                                //   values 3 and 4 treated as non-playable
                                                //   ((val-3) > 1 → non-playable);
                                                //   init default: 0 (None); slot 1: 1 (User)
                                                //   Race is NOT stored here — Editor derives race
                                                //   from ai_name (+0x068)
    /* +0x008 */ SSOStringN name;               // player display name — cap=80, total 88 bytes
    //            +0x008  size_x4   (uint32)    //   (char_count << 2) | flags
    //            +0x00C  cap_flags (uint32)    //   (80 << 2) | alloc_flags
    //            +0x010  data[80]  (char[80])  //   inline buf or heap ptr
                                                //   version gate: read if version < 0x11
    /* +0x060 */ int32_t    team;               // 0-based team index (derived, see note)
                                                //   init default: -1 (or 0 when race in {3,4})
                                                //   version-gated decode:
                                                //     version >= 0x0D: read direct int32
                                                //     version >= 0x0A: read power-of-two mask,
                                                //                       popcount(mask-1) stored (= ctz for pow2)
                                                //     version >= 0x09: read & discard 4 bytes,
                                                //                       derive from race
                                                //     version < 0x09:  read via bitpack helper,
                                                //                       derive from race field
    /* +0x064 */ uint8_t    _pad064[4];
    /* +0x068 */ SSOStringN ai_name;            // AI personality/build name — cap=256, total 264 bytes
    //            +0x068  size_x4   (uint32)
    //            +0x06C  cap_flags (uint32)    //   (256 << 2) | alloc_flags
    //            +0x070  data[256] (char[256]) //   inline buf or heap ptr
                                                //   version gate:
                                                //     version >= 0x02: read directly (SSOString)
                                                //     version < 0x02:  read via ResourceDesc path
    /* +0x170 */ int32_t    color_index;        // player color slot; read unconditionally
                                                //   after version-gated ai_name block
    /* +0x174 */ int32_t    start_loc;          // version gate: version >= 6;
                                                //   start location point index for this player slot;
                                                //   0 = random/unassigned (EDSTR_PLAYERPROPS_STARTLOCRANDOM);
                                                //   matches an entry in VariantBlock.start_loc_ids;
                                                //   MapInfo__RemoveStartLocation scans
                                                //   player[i]+0x174 and clears it when the matching
                                                //   start_loc_id is removed — confirmed as location index,
                                                //   NOT a handicap percentage;
                                                //   previously mislabeled "handicap" — no handicap
                                                //   field exists anywhere in PlayerEntry
    /* +0x178 */ uint32_t   resource_flags;     // 1 dword via ReadDwords; version gate: version >= 0x0F
    /* +0x17C */ uint8_t    _pad17C[4];
    /* +0x180 */ SSOStringN ai_personality;     // AI personality string — cap=40, total 48 bytes;
    //            +0x180  size_x4   (uint32)   //   DUAL-USE field:
    //            +0x184  cap_flags (uint32)    //   (40 << 2) | alloc_flags
    //            +0x188  data[40]  (char[40])  //   inline buf or heap ptr
                                                //   Game client: AI personality tag (e.g. "AttackMove");
                                                //   Editor: CDecal catalog key string (e.g. "War3_Orc",
                                                //   "" = default decal); PlayerPaneGeneral "DecalMenu"
                                                //   control reads/writes this field;
                                                //   version gate: version >= 0x10
    /* +0x1B0 */ // end — 432 bytes
};
```

The three `SSOStringN` fields follow the engine's standard SSOString layout: `size_x4` (length×4) + `cap_flags` (capacity×4 | alloc_bits) + inline data buffer (capacity bytes). Heap-allocated when `cap_flags & 2`; freed when `cap_flags & 3 == 3`. Poison sentinel values (`cap_flags=10`, `size_x4=4`, ptr=`2989`) are written on clear/free by `MapInfo__PlayerEntry__Clear`.

### Player Entry — Version Gate Summary

| Field | Min Version | Notes |
|-------|-------------|-------|
| `controller` | 0 (always) | |
| `control_type` | 0 (always) | community name "race"; Editor uses as control type |
| `name` | 0 | skipped if version >= 0x11 |
| `team` (v >= 0x0D) | 0 | decode method varies per era |
| `ai_name` | 2 | v < 2: ResourceDesc path |
| `color_index` | 0 (always) | |
| `start_loc` | 6 | start location index (0=random); not handicap |
| `resource_flags` | 0x0F (15) | |
| `ai_personality` | 0x10 (16) | |

### Player Entry — Init / Clear / Array Functions

`MapInfo__PlayerEntry__Clear` resets the three SSOString fields to their poison sentinel state (freeing heap buffers if allocated). Does **not** touch `controller`, `control_type`, `team`, `color_index`, `start_loc`, or `resource_flags`. Clears in reverse-declaration order: ai_personality first, then ai_name, then name.

```c
void __fastcall MapInfo__PlayerEntry__Clear(MapInfo__PlayerEntry *entry) {
    // Free + poison ai_personality (+0x180): cap_flags at +0x184, ptr at +0x188
    if ((entry->ai_personality.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x188));
    entry->ai_personality.cap_flags = 10;   // poison
    entry->ai_personality.size_x4   = 4;
    *(uint64_t*)(entry + 0x188)     = 2989;

    // Free + poison ai_name (+0x068): cap_flags at +0x06C, ptr at +0x070
    if ((entry->ai_name.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x070));
    entry->ai_name.cap_flags = 10;
    entry->ai_name.size_x4   = 4;
    *(uint64_t*)(entry + 0x070) = 2989;

    // Free + poison name (+0x008): cap_flags at +0x00C, ptr at +0x010
    if ((entry->name.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x010));
    entry->name.cap_flags = 10;
    entry->name.size_x4   = 4;
    *(uint64_t*)(entry + 0x010) = 2989;
}
```

`MapInfo__PlayerArray__Resize` is a generic array insert/resize operating on a control block. Stride is hardcoded as 432. Supports three fill modes: copy from template pointer, copy from source array, or zero-initialize defaults.

Zero-init defaults per entry:
- `+0x00` `controller` = `0x10`
- `+0x04` `control_type` = `-1`
- `+0x08` `name` → `SSOString__InitWithSize(cap=80, case=0)`
- `+0x60` `team` = `-1`
- `+0x68` `ai_name` → `SSOString__InitWithSize(cap=256, case=0)`
- `+0x170` `color_index` = 0 / `+0x174` `start_loc` = 0 (qword zero)
- `+0x178` `resource_flags` = `0`
- `+0x180` `ai_personality` → `SSOString__InitWithSize(cap=40, case=0)`

## Variant/Team Block (v>=7)

Read by `MapInfo__ReadVariantBlock` at MapInfo+0x860.

```c
struct MapInfo_VariantBlock {               // base = MapInfo + 0x860, 152 bytes (0x98)
    /* +0x000 */ VarArray32   start_loc_ids;   // 24B; start location point indices, max 256;
                                               //   each entry matches a player's start_loc field (+0x174);
                                               //   removal: MapInfo__RemoveStartLocation clears player start_loc
                                               //   when removing an index and shifts the array via memmove
    /* +0x018 */ VarBitSet    alliance_flags;   // 40B; pairwise alliance matrix — triangular bitset;
                                               //   inner_count = n*(n+1)/2 for n start locations;
                                               //   resized by VarBitSet__ResizeTriangular (triangular pattern);
                                               //   remapped when player set changes
    /* +0x040 */ VarArray32   team_slot_ids;    // 24B; team-to-slot assignment IDs, max 256;
                                               //   each entry maps to a bit position in TeamEntry.type
                                               //   bitmask; removal shifts team bitmasks accordingly
    /* +0x058 */ uint32_t     team_count;    // max 255 — same as team_count in parent
    /* +0x05C */ uint32_t     _pad;
    /* +0x060 */ uint32_t     team_capacity;
    /* +0x064 */ uint32_t     team_min_cap;  // init=8
    /* +0x068 */ MapInfo__TeamEntry *teams;   // -> TeamEntry[team_count], 96B each
    /* +0x070 */ VarBitSet    enemy_flags;      // 40B; pairwise enemy/hostility matrix — triangular bitset;
                                               //   same n*(n+1)/2 structure as alliance_flags;
                                               //   derived from team membership;
                                               //   max 256 bits; read after entries
    /* +0x098 */ // end — 152 bytes; next is LightingCamera at MapInfo+0x8F8
};
```

**Community name mapping:** Some community parsers call these fields `start_locations`, `alliance_flags`, `advanced_start_locations`, and `enemy_flags`. The community also claims a `start_location_used` uint32 exists between `start_loc_ids` and `alliance_flags` — this is **incorrect**; the Editor serializer (`MapInfo__SerializeVariantBlock`) reads `start_loc_ids` then `alliance_flags` with no intervening field.

On-disk stream order for this block (`MapInfo__SerializeVariantBlock`):
1. `start_loc_ids` — DwordArray (4B count + count×DWORD)
2. `alliance_flags` — BitSet (4B bit_count + 4B inner_count + ceil(inner_count/8) bytes)
3. `team_slot_ids` — DwordArray (4B count + count×DWORD)
4. `team_count` — DWORD (max 255)
5. Per-entry loop (team_count×): `name` (SSOString, v<0x11 only) + `type` (DWORD)
6. `enemy_flags` — BitSet (4B bit_count + 4B inner_count + ceil(inner_count/8) bytes)

### Team/Variant Entry — 96-byte struct

The entries in the variant block are 96-byte structs iterated at stride 96 within `MapInfo__ReadVariantBlock`. `MapInfo__SyncNames` accesses these same entries via the `"MapInfo/Team%02d/Name"` key, confirming they represent team definitions.

**Note:** The VarArray32/VarBitSet fields in the VariantBlock (above) are **block-level** data — they describe player-to-team assignments globally. They are NOT per-entry fields. Each entry contains only a name and a type:

```c
struct MapInfo__TeamEntry {             // 96 bytes (0x60)
    /* +0x00 */ SSOString80 name;       // team display name — 88 bytes (cap=80)
                                        //   read if version < 0x11 via StreamReader__ReadString
                                        //   synced post-read by MapInfo__SyncNames ("MapInfo/Team%02d/Name")
    /* +0x58 */ int32_t     type;       // read unconditionally as int32 via ReadBytes
                                        //   default (zero-init): 0; default (template-init): from source
    /* +0x5C */ uint8_t     _pad[4];
    /* +0x60 */ // end — 96 bytes
};
// Default init (MapInfo__TeamArray__Resize, zero path):
//   name → SSOString__InitWithSize(cap=80, case=0)
//   type = 0
```

The array resizer `MapInfo__TeamArray__Resize` operates at stride 96 with the same SSOString poison sentinel pattern as PlayerEntry (cap_flags=10, size_x4=4, ptr=2989).

### VarArray32 Layout

```c
struct VarArray32 {                     // 24 bytes
    /* +0x00 */ uint32_t  count;        // current element count (serialized first)
    /* +0x04 */ uint32_t  _pad;
    /* +0x08 */ uint32_t  capacity;     // allocated element capacity (used by resize helper)
    /* +0x0C */ int32_t   min_capacity; // minimum capacity for resize; high bit (0x80000000) is
                                        //   allocator-type flag: 1=use fixed-block allocator,
                                        //   0=use heap realloc; low 31 bits = min
                                        //   threshold: resize never shrinks below this count;
                                        //   init: 64 for start_loc_ids/team_slot_ids, 8 for team/player arrays
    /* +0x10 */ uint32_t *data;         // heap pointer to dword array (8 bytes, qword ptr)
    /* +0x18 */ // end — 24 bytes
};
```

### VarBitSet Layout

```c
struct VarBitSet {                      // 40 bytes (0x28)
    /* +0x00 */ uint32_t  bit_count;    // total number of bits stored (serialized first);
                                        //   init=0
    /* +0x04 */ uint32_t  _pad;
    /* +0x08 */ uint32_t  byte_count;   // current used/allocated byte count = ceil(inner_count/8);
                                        //   grow/shrink managed by resize helper; init=0
    /* +0x0C */ uint32_t  _pad2;
    /* +0x10 */ uint32_t  byte_cap;     // allocated byte buffer capacity;
                                        //   updated by realloc path; init=0
    /* +0x14 */ int32_t   min_byte_cap; // minimum byte capacity; same encoding as VarArray32.min_capacity:
                                        //   high bit (0x80000000) = allocator-type flag:
                                        //     1 = use fixed-block allocator,
                                        //     0 = use heap realloc;
                                        //   low 31 bits = minimum byte threshold for resize;
                                        //   init: 0x80000004 = high-bit flag + min 4 bytes (= 32 bits min)
    /* +0x18 */ uint8_t  *data;         // heap pointer to packed bit array (QWORD); init=null
    /* +0x20 */ uint32_t  inner_count;  // serialized second count;
                                        //   meaning depends on usage mode:
                                        //   — triangular/pair mode (VarBitSet__ResizeTriangular):
                                        //       computed as bit_count*(bit_count+1)/2 on resize;
                                        //       drives byte_count = ceil(inner_count/8)
                                        //   — flat mode (MapInfo__SerializeVariantBlock):
                                        //       read from stream, validated <= max_bits² (max_bits=256 → max 65536);
                                        //       drives byte allocation: ceil(inner_count/8)
                                        //   init=0
    /* +0x24 */ uint32_t  _pad4;
    /* +0x28 */ // end — 40 bytes
};
// VarBitSet init: all zero except min_byte_cap=0x80000004.
```

### Parent MapInfo — Player/Team/Variant Array Fields

```c
struct MapInfo__Object {                // (large, only control block fields shown)
    /* +0x000 */ uint32_t   version;            // format version 0..39
    /* +0x008 */ ...                             // core fields (see Field Map above)
    // ...
    /* +0x848 */ uint32_t   player_count;       // init=0
    /* +0x84C */ uint32_t   _pad_84C;
    /* +0x850 */ uint32_t   player_max;         // init=0
    /* +0x854 */ uint32_t   player_flags;       // init=8 (nonzero = limit bypass)
    /* +0x858 */ MapInfo__PlayerEntry *players;  // init=null
    /* +0x860 */ ...                             // VariantBlock (start_loc_ids, alliance_flags, team_slot_ids, entries)
    /* +0x8B8 */ uint32_t   team_count;         // = VariantBlock+0x58
    // ...
    /* +0x8C8 */ MapInfo__TeamEntry  *teams;    // = VariantBlock+0x68
    /* +0x8D0 */ ...                             // VariantBlock enemy_flags (VarBitSet)
    /* +0x8F8 */ ...                             // LightingCamera block
};
```

| Byte Offset | Field | Notes |
|-------------|-------|-------|
| `0x848` | `player_count` | reader loop; `MapInfo__Init` writes 0 |
| `0x850` | `player_max` | bound check |
| `0x854` | `player_flags` | bypass flag; init=8 |
| `0x858` | `players` ptr | QWORD pointer |
| `0x860` | variant block | `MapInfo__ReadVariantBlock(a1, ..., a1+536)` |
| `0x8B8` | `team_count` | `*(_DWORD*)(a1+2232)` = variant_count |
| `0x8C8` | `teams` ptr | `*(_QWORD*)(a1+2248)` = variants ptr |
| `0x8F8` | lighting block | `MapInfo__ReadLightingCamera(a1, ..., a1+574)` |

## Lighting/Camera Block (v>=33)

Read by `MapInfo__ReadLightingCamera` at MapInfo+0x8F8.

```c
struct MapInfo_LightingCamera {             // 44 bytes (0x2C); base = MapInfo + 0x8F8
    /* +0x000 */ unsigned int lighting_type;  // 0=none, 1=custom, 2=preset, 3=scripted;
                                              //   init=0; only type>0 triggers param serialization
    /* +0x004 */ unsigned int lighting_param1; // type==1: bounded 0..2 (serializer: range(-1,3));
                                              //   init=0; not serialized when type!=1
    /* +0x008 */ unsigned int lighting_param2; // type==1: bounded 0..2 (serializer: range(-1,3));
                                              //   init=0; not serialized when type!=1
    /* +0x00C */ unsigned int lighting_preset; // type==2: bounded 0..3;
                                              //   init=0xFFFFFFFF (-1 sentinel: "not set");
                                              //   MapInfo__Init writes QWORD -1 covering +0x00C..+0x013,
                                              //   so both lighting_preset and lighting_mode are
                                              //   initialized to 0xFFFFFFFF as "unset" sentinels —
                                              //   they are never serialized when type!=2 / type!=3
    /* +0x010 */ unsigned int lighting_mode;   // type==3: bounded 0..1;
                                              //   init=0xFFFFFFFF (-1 sentinel: "not set")
    /* +0x014 */ unsigned int lighting_value;  // type==3: validated ≤ 8; init=0
    /* +0x018 */ unsigned int camera_type;     // v>=34: bounded 0..2; v<34: derived (see note);
                                              //   init=0
    /* +0x01C */ int          camera_left;     // 4× int32 camera rect; each validated [-512, 512]
    /* +0x020 */ int          camera_bottom;   // check: (unsigned)(val+512) > 0x400 → error
    /* +0x024 */ int          camera_right;
    /* +0x028 */ int          camera_top;      // v<34: camera_type = 1 if (left>=right || bottom>=top), else 2
    /* +0x02C */ // end — 44 bytes
};
// MapInfo__Init zeroes the entire block:
//   lighting_type=0, lighting_param1=0, lighting_param2=0
//   lighting_preset=0xFFFFFFFF, lighting_mode=0xFFFFFFFF  (QWORD -1)
//   lighting_value=0, camera_type=0
//   camera_left=0, camera_bottom=0, camera_right=0, camera_top=0
```

**lighting_param1/param2 correction:** The game-client reader was documented as treating these as unbounded signed ints. The Editor serializer calls `sub(stream, &param, -1, 3)` for both — this helper validates the stored value as `> min_excl && < max_excl`, so accepted values are 0, 1, 2 only. Both fields share the same 0..2 bound.

**camera_type derivation for v<34:** When version < 0x22 (34), camera_type is not read from the stream — it is computed after reading the 4-rect coords: `camera_type = 1` if `camera_left >= camera_right` OR `camera_bottom >= camera_top`; otherwise `camera_type = 2`. A zero/degenerate rect collapses to type 1; a valid rect yields type 2.

## Name Sync — Post-Read

`MapInfo__SyncNames` runs after all data is deserialized. It iterates player and team entries using format strings `"MapInfo/Player%02d/Name"` and `"MapInfo/Team%02d/Name"`:

1. Builds a key string like `"MapInfo/Player00/Name"`.
2. Looks up a value from the global signal-slot registry.
3. If found, calls `SSOString__Assign` to push the registry value back into `players[i].name` or `teams[i].name`.

This is the engine's UI/trigger variable binding — display names can be overridden at runtime, and this walker re-syncs after deserialization.

## Integrity Hash

`MapInfo__ComputeIntegrityHash` computes a hash from map dimensions and metadata:
```
hash = desc_char_count + 7*map_height + 2*(dx² + dy²) + 3*map_width - popcount(game_options_flags) - 17
```
Where:
- `desc_char_count` = `map_description.size_x4 >> 2` (character count of map description)
- `dx` = `playable_bounds.right - playable_bounds.left`
- `dy` = `playable_bounds.top - playable_bounds.bottom`
- `popcount` = standard Hamming weight (NOT ctz/BSF)

The hash is **not stored in the in-memory struct**. On disk (version >= 0x18 only), it is serialized as an 8-byte QWORD immediately before map_width/map_height. During deserialization it is read into a local variable, all core fields are parsed, the hash is recomputed from the loaded fields, and the two values are compared. A mismatch causes a parse failure.

## Simulation Speed Fields

Five fields in the MapInfo struct (`speed_mode`, `sim_frame_mode`, `sim_max_steps`, `sim_step_size`, `speed_below_mode`) form a tightly coupled group related to simulation scheduling. The MapInfo struct stores the **initial serialized values** from the map file. At runtime, the simulation scheduler copies these values into its own internal struct and recomputes them — the MapInfo fields themselves are not modified post-read.

### Field Relationships

```
speed_mode (+0x80C)         → [v<0x1E only] used to derive sim_frame_mode:
                                sim_frame_mode = (speed_mode != 0) + 1
                                  speed_mode=0  → sim_frame_mode=1
                                  speed_mode≠0  → sim_frame_mode=2

sim_frame_mode (+0x810)     → determines frame-rate threshold = 8 × sim_frame_mode Hz
                              default 2 → threshold = 16 Hz
                              DUAL-USE: Editor reads as publish_mode
                                0=Melee+Expansion, 1=Melee strict, 2=Arcade

sim_max_steps (+0x814)      → upper bound for step-size search
                              default 0x2000 (8192)
                              DUAL-USE: Editor reads as light_scale (fixed-point)
                                stored = float × 4096 (default 2.0 → 8192)

sim_step_size (+0x818)      → initial step-size value from file
                              (scheduler recomputes its own copy at runtime)

speed_below_mode (+0x820)   → initial below-threshold flag from file
                              default 0x10 = uninitialized sentinel
                              (scheduler recomputes its own copy at runtime)
```

The sim scheduler reads `sim_frame_mode` and `sim_max_steps` from its internal copy and computes `sim_step_size` and `speed_below_mode` at runtime:
```
speed_below_mode = (speed_hz < 8 × sim_frame_mode)
sim_step_size = max i ≤ sim_max_steps : step_check(i, speed_hz) ≤ 32
```

## On-Disk Stream Format

The in-memory field map (above) shows where fields land in the struct. The **on-disk stream** has a different order — fields are serialized sequentially and strings are variable-length. Most strings are null-terminated; four small SSOString fields (cap=8) use a length-prefixed format. See String Serialization Modes below.

StringWithMeta fields are serialized identically to plain SSOStrings on disk — the `str_len`, `hash1`, `hash2` metadata fields are computed during deserialization, not stored.

### String Serialization Modes

`StreamReader__ReadString` dispatches on `cap_flags & 3` of the destination SSOString:

| `cap_flags & 3` | Mode | On-Disk Format | Used By |
|-----------------|------|----------------|---------|
| `0` | Null-terminated | `[chars...]\x00` | SSOString80 (cap=80), SSOString256 (cap=256), SSOString260 (cap=260), StringWithMeta fields |
| `1` or `3` | Length-prefixed | `[uint16 len][len bytes]`; len=0 → empty (2 bytes total); extended encoding for len > 65535 | SSOString8 (cap=8): `loading_bar_name`, `custom_layout_locale_key`, `loading_music_path`, `str_27` |

Most MapInfo strings use null-terminated mode (`SSOString__InitWithSize(buf, cap, 0)` sets lower `cap_flags` bits to 0). The four small SSOStrings (cap=8) are initialized with `cap_flags = 33 = (8<<2)|1`, selecting length-prefixed mode. An empty length-prefixed string is `00 00` (2 bytes) versus `00` (1 byte) for null-terminated — this difference matters for correct stream offset calculation.

### Stream Layout — Core Fields (version 39)

Read by `MapInfo__ReadCoreFields`. Items marked `(cond)` are only present when the condition is true.

```
#    Size  Field                Gate         Notes
─────────────────────────────────────────────────────────────────
 1   8B    integrity_hash       v≥0x18       QWORD; not stored in struct — validated at end
 2   4B    map_width            v≥4          1..256
 3   4B    map_height           v≥4          1..256
 4   4B    locale_mode          all          0..2
 5   var   locale_text          (mode==2)    null-terminated string
 6   4B    preview_image_type   v≥0x16       0=Hidden, 1=UseMapPreview, 2=Custom
 7   var   preview_image_path   (type==2)    null-terminated string (arcade/lobby preview image)
 8   var   minimap_image_path   v≥0x1C       null-terminated string (custom minimap image)
 9   var   hover_image_path     v≥0x25       null-terminated string (custom hover/highlight image)
10   4B    minimap_res          v≥0x1D       1=Normal, 2=High, 4=Ultra
11   4B    difficulty_level     v≥0x0B       0..2
12   var   fog_mask_style       v≥3          null-terminated string; "None"/"Dark"/"Black"
13   var   map_description      all          null-terminated string
     var   (throwaway string)   v<5          SSOString80, read and discarded
14   16B   playable_bounds      v≥0x0C       4× int32; each val ≤ 256 (unsigned check)
     16B   (bounds v5-v11)      8≤v<0x0C     4× int32, processed with "Dflt" tileset lookup
15   4B    base_height          v≥0x13       int32; fixed-point (float × 4096)
16   4B    loading_screen_type  v≥0x0E       0=Melee, 1=Custom
17   var   loading_image_path   v≥0x0E       null-terminated string (loading screen background image)
18   var   loading_bar_name     v≥0x17       **length-prefixed** string (uint16 len + data; cap=8 SSOString)
19   4B    loading_image_scale  v≥0x14       0=Normal, 1=AspectScaled, 2=Stretched
20   4B    loading_text_anchor  v≥0x14       0-8 (9 anchor positions: TopLeft..BottomRight)
21   16B   loading_text_pos_size v≥0x14      4× int32: offset_x, offset_y, size_x, size_y
     var   (3× throwaway strs)  v<0x11       3× SSOString80, read and discarded
22   var   custom_layout_path   v≥0x23       null-terminated string (SC2Layout file path)
23   var   custom_layout_locale_key v≥0x23   **length-prefixed** string (uint16 len + data; cap=8 SSOString)
24   var   str_27               v≥0x27       **length-prefixed** string (uint16 len + data; cap=8 SSOString; reserved)
25   4B    game_options_flags   v≥0x12       uint32 (bitmask; bit1=wait_for_key; popcount input for integrity hash)
26   4B    speed_mode           v≥0x15       -1..1 (derives sim_frame_mode for v<0x1E files)
27   4B    sim_frame_mode       v≥0x1E       0..2 (frame-rate threshold = 8×val Hz)
28   4B    sim_max_steps        v≥0x20       uint32 (default 0x2000; step-size search upper bound)
29   4B    sim_step_size        v≥0x19       uint32 (initial value; scheduler recomputes its copy)
30   4B    sim_param_519        v≥0x19       uint32 (purpose undetermined)
31   1B    speed_below_mode     v≥0x1F       uint8 (0x10 sentinel; scheduler recomputes its copy)
32   4B    author_count         v≥0x1A       max 999
33   var   author_entries[]     v≥0x1A       author_count × AuthorEntry (see below)
34   var   loading_music_path   v≥0x26       **length-prefixed** string (uint16 len + data; cap=8 SSOString)
35   ---   hash validation      v≥0x18       recompute hash, compare with #1
```

### Stream Layout — Per-Author Entry (within #33)

```
#    Size  Field      Gate      Notes
──────────────────────────────────────────
 1   var   name       all       null-terminated string
 2   4B    role       all       uint32
 3   4B    extra1     v≥0x1B    uint32
 4   4B    extra2     v≥0x24    uint32
```

### Stream Layout — Player Entry (version 39)

Read by `MapInfo__ReadPlayerEntry`. No padding between fields in the stream (the 3-byte gap between controller and race in the in-memory struct is alignment padding, not serialized).

```
#    Size  Field           Gate      Notes
───────────────────────────────────────────────────────
 1   1B    controller      all       uint8; 0x00=Neutral, 0x01..0x0E=Player1-14,
                                          0x0F=Hostile, 0x10=Human; no bounds check
 2   4B    control_type    all       int32; bounded 0..4; DUAL-USE:
                                          Editor: 0=None, 1=User, 2=Computer, 3=Neutral, 4=Hostile;
                                          community (game client): "race" — 0=Random, 1=Terran, 2=Zerg,
                                          3=Protoss, 4=Neutral; values 3-4 = non-playable
 3   var   name            v<0x11    null-terminated string (skipped at v≥0x11)
 4   4B    team            varies    int32 at v≥0x0D; bitmask at v≥0x0A; bitpack at v<0x09
 5   var   ai_name         v≥2       null-terminated string (v<2: ResourceDesc path)
 6   4B    color_index     all       int32
 7   4B    start_loc       v≥6       int32; start location index (0=random/unassigned)
 8   4B    resource_flags  v≥0x0F    uint32
 9   var   ai_personality  v≥0x10    null-terminated string
```

### Stream Layout — Top-Level

Read by `MapInfo__Read`.

```
#    Size  Field            Notes
──────────────────────────────────────────────────
 1   4B    magic            0x4D617049 ("MapI"); checked, not stored
 2   4B    version          0..39; stored at MapInfo+0x00
 3   var   core_fields      MapInfo__ReadCoreFields (see above);
                              NOTE: version 0 skips ReadCoreFields entirely —
                              jumps directly to player_count
 4   4B    player_count     int32; max 16
 5   var   players[]        player_count × PlayerEntry (see above)
 6   var   variant_block    v≥7: MapInfo__ReadVariantBlock (see below)
 7   var   lighting_camera  v≥0x21: MapInfo__ReadLightingCamera (see below)
```

### Stream Layout — Variant Block (within #6)

Read by `MapInfo__ReadVariantBlock`, only when version >= 7.

```
#    Size  Field            Notes
──────────────────────────────────────────────────────────────
 1   var   start_loc_ids    DwordArray: 4B count + count×4B DWORDs (max 256)
 2   var   alliance_flags   BitSet: 4B bit_count + 4B inner_count + ceil(inner_count/8) bytes (max 256)
 3   var   team_slot_ids    DwordArray: 4B count + count×4B DWORDs (max 256)
 4   4B    team_count       uint32; max 255
 5   var   teams[]          team_count × TeamEntry:
                              name: null-terminated string (v<0x11 only)
                              type: 4B int32 (always)
 6   var   enemy_flags      BitSet: 4B bit_count + 4B inner_count + ceil(inner_count/8) bytes (max 256)
```

### Stream Layout — Lighting/Camera Block (within #7)

Read by `MapInfo__ReadLightingCamera`, only when version >= 0x21 (33).

```
#    Size  Field             Notes
──────────────────────────────────────────────────────────────
 1   4B    lighting_type     0..3 (always present when block is read, i.e. v≥33)
 2   var   lighting_params   type==1: 2×4B (param1 0..2, param2 0..2)
                              type==2: 4B (preset, 0..3)
                              type==3: 2×4B (mode 0..1, value ≤8)
 3   4B    camera_type       v≥34 only; 0..2
 4   16B   camera_rect       4× int32: left, bottom, right, top (each [-512,512])
                              v<34: camera_type not in stream; derived post-read:
                                1 if (left>=right || bottom>=top), else 2
```

## External Community Struct Verification

An external community-sourced `MapInfo` struct (from sc2reader/s2protocol-era tools) was verified against the binary parser. The external struct most closely matches version **~0x15 (21)** with `locale_mode != 2`. Field-by-field mapping:

| External Field | Actual Field | Correct? | Notes |
|----------------|-------------|----------|-------|
| `DWORD magic` | magic | ✓ | 0x4D617049 |
| `u32 fileVersion` | version | ✓ | 0–39 |
| `u32 width` | map_width | ✓ | 1..256 |
| `u32 height` | map_height | ✓ | 1..256 |
| `u32 unknown2` | locale_mode | ✓ | 0..2 |
| `u32 unknown3` | difficulty_level | ✓ | 0..2 (v≥0x0B) |
| `char theme[]` | fog_mask_style | **Misnamed** | SSOString "None"/"Dark"/"Black"; fog mask, not theme |
| `char planet[]` | map_description | **Partially correct** | SSOString; community name "planet"/"tileset" matches typical content (default "Aiur" etc.) but Blizzard's NNet protocol calls this `m_description` — it is a free-form label string, NOT a CTerrain catalog key. The actual tileset is configured in t3Terrain.xml. "Aiur" is the hardcoded default from `MapInfo__InitCoreFields` matching the default Protoss tileset by naming convention, not catalog lookup |
| `u32 boundary×4` | playable_bounds | ✓ | 4× int32 (left, bottom, right, top) |
| `u32 unknown4` | base_height | **Misidentified** | int32 fixed-point (float × 4096), not raw uint32 |
| `u32 unknown5` | loading_screen_type | ✓ | 0=Melee, 1=Custom (v≥0x0E) |
| `char loaderImagePath[]` | loading_image_path | **Misnamed** | StringWithMeta, null-terminated; loading background image |
| `u32 loaderImageFormat` | loading_image_scale | **Misnamed** | 0=Normal, 1=AspectScaled, 2=Stretched (v≥0x14) |
| `u32 unknown6 (-1)` | loading_text_anchor | **Misidentified** | 0–8 anchor position, not player_slots |
| `u32 unknown7` | loading_text_offset_x | **Misidentified** | int32 text X offset, not camera_limits[0] |
| `u32 unknown8` | loading_text_offset_y | **Misidentified** | int32 text Y offset, not camera_limits[1] |
| `u32 unknownWidth` | loading_text_size_x | **Misidentified** | int32 text block width, not camera_limits[2] |
| `u32 unknownHeight` | loading_text_size_y | **Misidentified** | int32 text block height, not camera_limits[3] |
| `u32 unknown9` | game_options_flags | ✓ | uint32 bitmask (v≥0x12) |
| `u32 unknown10` | speed_mode | ✓ | -1..1 (v≥0x15) |
| `u8 playerCount` | player_count | **Wrong size** | Actually 4B int32, not uint8 |

### External Preview Fields — Correction

Some community parsers describe two preview type+path pairs (`small_preview_type`/`small_preview_path` and `large_preview_type`/`large_preview_path`). The binary has **only one** `preview_image_type` (core+0x130, v≥0x16) with a conditional path. `minimap_image_path` (v≥0x1C) and `hover_image_path` (v≥0x25) are unconditional strings with **no preceding type DWORD** — confirmed from `MapInfo__SerializeCoreFields`.

### External Variant Block Fields — Correction

Some community parsers claim a `start_location_used` uint32 exists between the first DwordArray (start locations) and the first BitSet (alliance flags). The Editor serializer reads `start_loc_ids` then `alliance_flags` consecutively with no intervening field. The community field is absent from the binary.

### External Player Struct — Errors

The external player struct is fundamentally incorrect in several ways:

1. **`race` is int32 (4 bytes), not a null-terminated string** — some parsers use `char playerRace[]` but the binary stores a numeric enum (0–4).
2. **No stream padding** — the external struct's byte-by-byte layout incorrectly treats the 4-byte `race` DWORD as individual bytes. On disk: `[1B controller][4B race][4B team][...]`, not `[1B][1B][1B][1B][1B][1B][...]`.
3. **`owner` enum values (0–6)** do not match the binary's `controller` byte (which uses 0x10 for Human). The enum appears to be from the Galaxy Editor trigger system, not the binary format.
4. **Field order is wrong** — `playerColor` (= `color_index`) does not immediately follow `owner`; variable-length strings (ai_name) intervene.
5. **`start_point` field location** — some parsers list `start_point: uint32 (0=random)` at an incorrect position. The actual start location field is at PlayerEntry+0x174 (`start_loc`, DWORD, v≥6). This field is a location point index, not a handicap percentage. No handicap field exists anywhere in the 432-byte PlayerEntry struct. The field was previously mislabeled `handicap` in some community tools.

## Read Pipeline

```
MapInfo__OpenAndRead
  ├─ MapInfo__SetupPath
  ├─ ModPath__OpenArchive
  └─ MapInfo__Read
       ├─ Read magic (0x4D617049) + version
       ├─ MapInfo__SerializeCoreFields
       ├─ Read player_count → for each:
       │    └─ MapInfo__SerializePlayerEntry
       ├─ MapInfo__SerializeVariantBlock — v>=7
       ├─ MapInfo__SerializeLightingCamera — v>=33
       └─ MapInfo__SyncNames
```

## Write Pipeline (Editor only)

The SC2 Editor includes a full write path that the game client lacks. The core serialize functions (`MapInfo__SerializeCoreFields`, `MapInfo__SerializePlayerEntry`, etc.) are **bidirectional** — the stream context carries a mode flag (0=read, 3=write) and each function checks the mode to decide direction. The writer always outputs version **39** (0x27).

```
MapInfo__OpenAndWrite (Editor only)
  └─ MapInfo__Write (Editor only)
       ├─ Write magic (0x4D617049) + version (39)
       ├─ MapInfo__SerializeCoreFields
       ├─ Write player_count → for each:
       │    └─ MapInfo__SerializePlayerEntry
       ├─ MapInfo__SerializeVariantBlock — v>=7
       └─ MapInfo__SerializeLightingCamera — v>=33
```

Additional Editor callers of `MapInfo__Read`:
- `MapInfo__TryReadFromArchive` — opens global archive, reads MapInfo to validate
- `MapInfo__ReadAndExtractDimensions` — reads MapInfo then extracts width/height × 0x1000 for world-space dimensions
- Document-open function — tries multiple archive paths
- `MapInfo__MergeThreeWay` — map comparison/merge (reads 3 MapInfos, compares, optionally writes back)

## CheckNonMeleeConditions

`MapInfo__CheckNonMeleeConditions` returns 1 if the map fails at least one melee qualification check; 0 if fully melee-qualified. Appends `EDSTR_MAPTYPE_REASON_MAPPROPS_*` and `EDSTR_MAPTYPE_REASON_PLAYER*` reason strings to a caller-supplied list when requested. Conditions are checked in order; multiple can fire.

Map-level checks (7 total):

1. `sim_frame_mode` (core+0x810) != 0 → MELEEFIXED (==1) or ARCADE (==2)
2. `locale_mode` (core+0x008) != 1 (LOCALE_SPECIFIC) → PREVIEW
3. `difficulty_level` (core+0x49C) != 0 → USERDIFF
4. `fog_mask_style` (core+0x4F8) != default "Dark" → FOW (via memcmp against default-initialized core)
5. `game_options_flags` (core+0x808) & 0x01 → REPLAYDISABLED
6. `game_options_flags` (core+0x808) & 0x10 → HORIZFOV
7. `loading_screen_type` (core+0x568) != 0 → CUSTOMLOADING

Per-player checks (player loop, stride 432):

8. `control_type` (+0x004) == 2 (COMPUTER) → PLAYERTYPE + type name
9. `ai_name.size_x4` (+0x068) & ~3 != 0 (non-empty AI name) → PLAYERRACE + player ID
10. `start_loc` (+0x174) != 0 → PLAYERSTARTLOC + player ID

## Init Defaults

`MapInfo__InitCoreFields` initializes core fields at MapInfo+0x08. Notable defaults:

- `locale_mode` = 1 (LOCALE_SPECIFIC)
- `map_description` = `"Aiur"`
- `fog_mask_style` = `"Dark"`
- `loading_text_offset_x/y/size_x/y` = [0, 0, 800, 600]
- `speed_mode` = 1
- `sim_frame_mode` = 2 (Arcade)
- `sim_max_steps` = 0x2000 (8192)
- `sim_step_size` = 0
- `sim_param_519` = 0
- `speed_below_mode` = 16 (0x10 sentinel)
- All StringWithMeta fields: `str_len=0`, `hash1=-1`, `hash2=-1`
- Small SSOStrings (cap=8): `loading_bar_name`, `custom_layout_locale_key`, `loading_music_path`, `str_27`

Array resizer defaults:
- `MapInfo__AuthorArray__Resize` (stride 104): `name` → SSOString(cap=80), `role=0`, `extra1=0`, `extra2=100`
- `MapInfo__TeamArray__Resize` (stride 96): `name` → SSOString(cap=80), `type=0`

## Relationship to Other Systems

- **DocumentHeader** ([document-header.md](document-header.md)): Both are files within SC2 archives, read during map loading. DocumentHeader handles dependency chains; MapInfo handles map-specific metadata.
