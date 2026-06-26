# SC2 MapInfo Binary Format Specification

This document describes the binary format of `MapInfo` files found inside StarCraft 2 map (`.SC2Map`) and mod (`.SC2Mod`) archives. The format stores map metadata: dimensions, playable bounds, player slot configuration, camera/lighting settings, and loading screen references.

All multi-byte integer values are **little-endian**. Strings use two serialization methods: **null-terminated** (for early fields) and **u16-length-prefixed** (for later versioned fields, no null terminator).

## Status

This spec is based on empirical analysis of 188 sample files across 6 format versions (v23–v39), cross-referenced with IDA reverse-engineering documentation of SC2 build 96921. The format is version-gated — fields are conditionally present based on the format version.

**Confirmed**: Core fields through camera_limits, player entry structure, variant/lighting block layout.
**Partially confirmed**: String serialization for post-camera fields (u16-prefixed), field ordering for dword/flag fields.
**Unresolved**: Exact meaning of some unnamed fields, integrity hash computation, trailing bytes in some files.

## Overview

```
┌──────────────────────────────────┐
│  Magic (4 bytes)                 │  "IpaM" (= "MapI" little-endian FourCC)
│  Version (u32)                   │  Format version (0–39)
├──────────────────────────────────┤
│  Integrity Hash (8 bytes)        │  v >= 24 only
│  Map Dimensions (8 bytes)        │  width, height (u32 × 2)
├──────────────────────────────────┤
│  Core Fields (variable)          │  Version-gated, sequential
├──────────────────────────────────┤
│  Player Count (u32)              │
│  Player Entries (variable)       │  count × player entry
├──────────────────────────────────┤
│  Variant/Team Block (variable)   │  v >= 7
├──────────────────────────────────┤
│  Lighting/Camera Block (variable)│  v >= 33
└──────────────────────────────────┘
```

## FourCC Convention

The 4-byte magic is stored little-endian, following standard Blizzard convention:

| Bytes (hex)   | Stored as | Logical | Meaning  |
|---------------|-----------|---------|----------|
| `49 70 61 4D` | `IpaM`    | `MapI`  | MapInfo  |

## Fixed Header (8 bytes)

| Offset | Size | Type   | Field     | Description |
|--------|------|--------|-----------|-------------|
| 0x00   | 4    | char[4]| `magic`   | Always `IpaM`. |
| 0x04   | 4    | u32    | `version` | Format version. Observed: 23 (0x17) through 39 (0x27). |

### Version Distribution (188-file corpus)

| Version | Hex  | Count | Notes |
|---------|------|-------|-------|
| 23      | 0x17 | 1     | Oldest observed |
| 24      | 0x18 | 1     | Introduces integrity hash validation |
| 32      | 0x20 | 2     | |
| 34      | 0x22 | 15    | |
| 38      | 0x26 | 19    | |
| 39      | 0x27 | 150   | Current/dominant format |

## Integrity Hash and Dimensions

For **v >= 24** (0x18):

| Offset | Size | Type | Field | Description |
|--------|------|------|-------|-------------|
| 0x08   | 4    | u32  | `hash_dword0` | Integrity checksum word 0 |
| 0x0C   | 4    | u32  | `hash_dword1` | Integrity checksum word 1 (often 0) |
| 0x10   | 4    | u32  | `width` | Map width in cells (always multiple of 8) |
| 0x14   | 4    | u32  | `height` | Map height in cells |

For **v < 24** (no integrity hash):

| Offset | Size | Type | Field | Description |
|--------|------|------|-------|-------------|
| 0x08   | 4    | u32  | `width` | Map width in cells |
| 0x0C   | 4    | u32  | `height` | Map height in cells |

Common dimensions: 32×32, 64×64, 96×96, 128×128, 160×160, 184×184, 256×256.

## Core Fields

Read sequentially after width/height. Each field is present only when the format version meets its threshold. Fields use **null-terminated strings** unless otherwise noted.

### Core Fields Table (stream order)

| Field | Type | Version | Bounds | Description |
|-------|------|---------|--------|-------------|
| `locale_mode` | u32 | all | 0–2 | If 2: `locale_text` follows |
| `locale_text` | cstring | all | — | Only when `locale_mode == 2`. Loading screen image path. |
| `tileset_type` | u32 | ≥ 22 | 0–2 | If 2: `tileset_name` follows |
| `tileset_name` | cstring | ≥ 22 | — | Only when `tileset_type == 2`. Preview image path. |
| `locale_str2` | cstring | ≥ 28 | — | Additional image path (e.g. "CustomMiniMap.dds") |
| `locale_str3` | cstring | ≥ 37 | — | Additional image path (e.g. "CustomMiniMap_Hover.dds") |
| `lobby_config` | u32 | ≥ 29 | 1–4 | Lobby configuration mode |
| `difficulty_level` | u32 | ≥ 11 | 0–2 | Difficulty setting |
| `map_description` | cstring | all | — | Tileset/theme name (e.g. "Dark", "Black", "BlackNoUnhide") |
| `map_name` | cstring | ≥ 3 | — | Internal map name (e.g. "BelShir", "StormKingsCrestGardens") |
| `bounds_left` | i32 | ≥ 12 | |val| ≤ 256 | Playable area left edge |
| `bounds_bottom` | i32 | ≥ 12 | |val| ≤ 256 | Playable area bottom edge |
| `bounds_right` | i32 | ≥ 12 | |val| ≤ 256 | Playable area right edge |
| `bounds_top` | i32 | ≥ 12 | |val| ≤ 256 | Playable area top edge |
| `map_extra_dim` | u32 | ≥ 19 | — | Additional dimension/hash value |
| `fog_locked` | u32 | ≥ 14 | 0–1 | Fog of war lock |
| `fog_string` | cstring | ≥ 14 | — | Loading screen image path |
| (2-byte gap) | u16 | ≥ 20 | — | Always 0 in observed files |
| `publish_mode` | u32 | ≥ 20 | 0–2 | Map publish mode |
| `player_slots` | i32 | ≥ 20 | -1–8 | Player slot count (-1 = unset) |
| `camera_left` | i32 | ≥ 20 | ≤ ±1600 | Camera limit left |
| `camera_bottom` | i32 | ≥ 20 | ≤ ±1200 | Camera limit bottom |
| `camera_right` | i32 | ≥ 20 | ≤ ±1600 | Camera limit right (often 800) |
| `camera_top` | i32 | ≥ 20 | ≤ ±1200 | Camera limit top (often 600) |
| `author_name` | cstring | ≥ 23 | — | Author/creator name or layout path |
| `str_23` | u16-string | ≥ 35 | — | Loading screen layout element path |
| `str_23b` | u16-string | ≥ 35 | — | Map variant name (e.g. "CursedHollow") |
| `flags_12` | u32 | ≥ 18 | — | Flags bitfield |
| `mode_flag_15` | i32 | ≥ 21 | — | Mode flag (observed: 0, 1) |
| `mode_flag_1E` | u32 | ≥ 30 | 0–2 | Mode flag |
| `dword_20` | u32 | ≥ 32 | — | Unknown |
| `dword_518` | u32 | ≥ 25 | — | Hash/checksum value |
| `dword_519` | u32 | ≥ 25 | — | Hash/checksum value |
| `flag_1F` | u8 | ≥ 31 | — | Flag (observed: 0, 0x10) |
| `author_count` | u32 | ≥ 26 | 0–999 | Number of author entries |
| `author_entries[]` | array | ≥ 26 | — | See Author Entry format below |
| `str_26` | u16-string | ≥ 38 | — | Loading music reference (e.g. "LoadingMusic_CursedHollow") |
| `str_27` | u16-string | ≥ 39 | — | Additional string data |

### String Serialization

Two formats are used:

**Null-terminated (cstring)**: Used for `locale_text`, `tileset_name`, `locale_str2`, `locale_str3`, `map_description`, `map_name`, `fog_string`, `author_name`. The string is UTF-8 encoded bytes terminated by a `\0` byte. An empty string is a single `\0` (1 byte).

**u16-length-prefixed (u16-string)**: Used for `str_23`, `str_23b`, `str_26`, `str_27`. Format: `u16 length` followed by `length` bytes of UTF-8 string data. **No null terminator.** An empty string is `u16(0)` (2 bytes, no data follows).

### Author Entry

Each author entry (v ≥ 26):

| Size | Type | Version | Description |
|------|------|---------|-------------|
| var  | cstring | ≥ 26 | Author name |
| 4    | u32 | ≥ 26 | Role identifier |
| 4    | u32 | ≥ 27 | Extra field 1 |
| 4    | u32 | ≥ 36 | Extra field 2 |

## Player Entries

After the core fields, the map stores player slot data.

### Player Count

| Size | Type | Description |
|------|------|-------------|
| 4    | u32  | Number of player entries (max 16) |

### Player Entry (per-player, on-disk format)

Each player slot is serialized as:

| Size | Type | Description |
|------|------|-------------|
| 1 | u8 | `is_unused` — Slot active flag |
| 1 | u8 | Unknown (always 0 in observed files) |
| 1 | u8 | Unknown |
| 1 | u8 | `index` — Player slot index (0-based) |
| 1 | u8 | `owner` — Player type enum (see below) |
| 1 | u8 | Unknown |
| 1 | u8 | Unknown |
| 1 | u8 | Unknown |
| 4 | i32 | `color` — Player color index (-1 = default) |
| var | cstring | `race` — Race string (e.g. "Terr", "Prot", "Zerg"). Empty = Random. |
| 10 | u8[10] | Trailing fields (may include team, handicap, resource flags) |

### Player Type Enum (owner field)

| Value | Name |
|-------|------|
| 0 | None |
| 1 | User (Human) |
| 2 | Computer |
| 3 | Neutral |
| 4 | Hostile |
| 5 | Referee |
| 6 | Spectator |

## Variant/Team Block (v ≥ 7)

Contains team assignments and variant data. Read after all player entries.

| Component | Type | Description |
|-----------|------|-------------|
| `arr_00` | VarArray32 | Slot index array (see below) |
| `bits_18` | VarBitSet | Slot membership bitset |
| `arr_40` | VarArray32 | Secondary slot array |
| `variant_count` | u32 | Number of variant/team entries (max 255) |
| `variants[]` | array | Per entry: `type` (u32). For v < 17: preceded by `name` (cstring). |
| `bits_70` | VarBitSet | Additional bitset |

### VarArray32 (on-disk)

| Size | Type | Description |
|------|------|-------------|
| 4 | u32 | Element count |
| 4×N | u32[N] | Array elements |

### VarBitSet (on-disk)

| Size | Type | Description |
|------|------|-------------|
| 4 | u32 | Bit count (N) |
| ⌈N/8⌉ | bytes | Packed bit data |

## Lighting/Camera Block (v ≥ 33)

Read after the variant block.

| Size | Type | Version | Description |
|------|------|---------|-------------|
| 4 | u32 | ≥ 33 | `lighting_type` (0=none, 1=custom, 2=preset, 3=scripted) |
| 4+4 | i32×2 | type==1 | `lighting_param1`, `lighting_param2` |
| 4 | u32 | type==2 | `lighting_preset` (0–3) |
| 4+4 | u32×2 | type==3 | `lighting_mode` (0–1), `lighting_value` (≤ 8) |
| 4 | u32 | ≥ 34 | `camera_type` (0–2) |
| 16 | i32×4 | ≥ 33 | `camera_rect` (left, bottom, right, top) |

## Integrity Hash (v ≥ 24)

The 8-byte integrity hash at the start of the file is computed from map metadata:

```
hash = base + 7×dword1 + 2×(dx² + dy²) + 3×dword0 - lookup(flags_12) - 17
```

Where `dx`/`dy` are playable bounds dimensions and `base` is derived from the description field. The hash is stored as two u32 values and re-validated after all core fields are read.

## Version Gate Summary

| Version | Fields Introduced |
|---------|-------------------|
| 0 | locale_mode, locale_text, map_description |
| 3 | map_name |
| 7 | Variant/team block |
| 11 | difficulty_level |
| 12 | playable_bounds |
| 14 | fog_locked, fog_string |
| 18 | flags_12 |
| 19 | map_extra_dim |
| 20 | publish_mode, player_slots, camera_limits |
| 21 | mode_flag_15 |
| 22 | tileset_type, tileset_name |
| 23 | author_name |
| 24 | integrity_hash validation |
| 25 | dword_518, dword_519 |
| 26 | author_entries, str_26 |
| 28 | locale_str2 |
| 29 | lobby_config |
| 30 | mode_flag_1E |
| 31 | flag_1F |
| 32 | dword_20 |
| 33 | Lighting/camera block |
| 34 | camera_type explicit field |
| 35 | str_23, str_23b |
| 37 | locale_str3 |
| 38 | str_26 (also introduced at 26?) |
| 39 | str_27 |

## Worked Example: v39 Minimal File (260 bytes)

A 32×32 map with no custom content (all defaults):

```
Offset  Hex                          Field
──────  ───────────────────────────  ────────────────────
0x000   49 70 61 4D                  magic = "IpaM"
0x004   27 00 00 00                  version = 39
0x008   2E 11 00 00                  hash_dword0 = 0x112E
0x00C   00 00 00 00                  hash_dword1 = 0
0x010   20 00 00 00                  width = 32
0x014   20 00 00 00                  height = 32
0x018   01 00 00 00                  locale_mode = 1 (no locale_text)
0x01C   01 00 00 00                  tileset_type = 1 (no tileset_name)
0x020   00                           locale_str2 = "" (empty)
0x021   00                           locale_str3 = "" (empty)
0x022   01 00 00 00                  lobby_config = 1
0x026   00 00 00 00                  difficulty_level = 0
0x02A   44 61 72 6B 00               map_description = "Dark"
0x02F   00                           map_name = "" (empty)
0x030   00 00 00 00                  bounds_left = 0
0x034   00 00 00 00                  bounds_bottom = 0
0x038   20 00 00 00                  bounds_right = 32
0x03C   20 00 00 00                  bounds_top = 32
0x040   00 F8 FF FF                  map_extra_dim = 0xFFFFF800
0x044   00 00 00 00                  fog_locked = 0
0x048   00                           fog_string = "" (empty)
0x049   00 00                        (2-byte gap)
0x04B   00 00 00 00                  publish_mode = 0
0x04F   FF FF FF FF                  player_slots = -1
0x053   00 00 00 00                  camera_left = 0
0x057   00 00 00 00                  camera_bottom = 0
0x05B   20 03 00 00                  camera_right = 800
0x05F   58 02 00 00                  camera_top = 600
0x063   00                           author_name = ""
0x064   00 00                        str_23 = "" (u16-prefixed, len=0)
0x066   00 00                        str_23b = "" (u16-prefixed, len=0)
0x068   00 40 00 00                  flags_12 = 0x4000
0x06C   01 00 00 00                  mode_flag_15 = 1
0x070   02 00 00 00                  mode_flag_1E = 2
0x074   00 20 00 00                  dword_20 = 0x2000
0x078   00 00 00 00                  dword_518 = 0
0x07C   00 00 00 00                  dword_519 = 0
0x080   10                           flag_1F = 0x10
0x081   00 00 00 00                  author_count = 0
0x085   00 00                        str_26 = "" (u16-prefixed)
0x087   00 00                        str_27 = "" (u16-prefixed)
0x089   03 00 00 00                  player_count = 3
0x08D   [69 bytes]                   3 × player entries (23 bytes each)
0x0D2   [20 bytes]                   variant block (all empty)
0x0E6   [24 bytes]                   lighting/camera block
0x0FE   [6 bytes trailing zeros]
```

**Note**: The exact byte positions in this example are approximate for the section after `flag_1F`. Some fields may be offset by a few bytes due to unresolved alignment questions. The overall structure and field ordering is confirmed.
