# MapInfo — Map Metadata File Format

Binary file stored as `MapInfo` inside SC2Map archives. Contains map metadata: dimensions, playable bounds, camera limits, player slot configuration, team layout, variant data, lighting, and localized strings. Read during map loading and session setup.

Build: S2C 96921 (imagebase `0x140000000`).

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

Read by `MapInfo__ReadCoreFields` (`0x140995080`) into the struct starting at MapInfo+0x08. Fields are version-gated — each field is only present in the stream when the version is at or above the listed threshold.

### Field Map

```
Base: MapInfo + 0x008

Offset  Size  Field                Ver    Notes
───────────────────────────────────────────────────────────────
+0x000  4     map_width            ≥4     Map width in cells; validated 1 ≤ val ≤ 256
+0x004  4     map_height           ≥4     Map height in cells; validated 1 ≤ val ≤ 256
+0x008  4     locale_mode          all    Bounded 0..2; 2 = has locale text
+0x010  288   locale_text          all    StringWithMeta; only when locale_mode == 2
+0x130  4     tileset_type         ≥0x16  Bounded 0..2; 2 = has tileset locale
+0x138  288   tileset_name         ≥0x16  StringWithMeta; only when tileset_type == 2
+0x258  288   locale_str2          ≥0x1C  StringWithMeta
+0x378  288   locale_str3          ≥0x25  StringWithMeta
+0x498  4     lobby_config         ≥0x1D  Bounded 1..4
+0x49C  4     difficulty_level     ≥0x0B  Bounded 0..2
+0x4A0  88    map_description      all    SSOString80 (cap=80); default "Aiur"
+0x4F8  88    map_name             ≥0x03  SSOString80 (cap=80); default "Dark"
+0x550  16    playable_bounds      ≥0x0C  4× int32 (left, bottom, right, top); val ≤ 256 (unsigned check)
+0x560  4     map_extra_dim        ≥0x13  uint32
+0x568  4     fog_locked           ≥0x0E  Bounded 0..1
+0x570  288   fog_string           ≥0x0E  StringWithMeta
+0x690  4     publish_mode         ≥0x14  Bounded 0..2
+0x694  4     player_slots         ≥0x14  Bounded -1..8
+0x698  16    camera_limits        ≥0x14  4× int32; left/bottom: ±1600/±1200; right/top: 0..1600/0..1200
+0x6A8  16    author_name          ≥0x17  SSOString (cap=8, 16B inline)
+0x6B8  288   str_23               ≥0x23  StringWithMeta
+0x7D8  16    str_23b              ≥0x23  SSOString (cap=8, 16B inline)
+0x7E8  16    str_26               ≥0x26  SSOString (cap=8, 16B inline)
+0x7F8  16    str_27               ≥0x27  SSOString (cap=8, 16B inline; max version)
+0x808  4     game_options_flags   ≥0x12  uint32; bitmask; popcount subtracted in integrity hash;
                                          zeroed (not copied) in copy constructor — session-scoped
+0x80C  4     speed_mode           ≥0x15  int32; bounded -1..1; default 1; "speed mode selector":
                                          v<0x1E: used to derive sim_frame_mode as (speed_mode!=0)+1
+0x810  4     sim_frame_mode       ≥0x1E  int32; bounded 0..2; default 2; simulation speed band:
                                          frame-rate threshold = 8 × sim_frame_mode Hz;
                                          v<0x1E: derived from speed_mode — (speed_mode!=0)+1
+0x814  4     sim_max_steps        ≥0x20  uint32; default 0x2000 (8192); upper bound for step-size
                                          search in sim scheduler — largest i searched ≤ sim_max_steps
+0x818  4     sim_step_size        ≥0x19  uint32; default 0; runtime-computed by sim scheduler:
                                          largest i ≤ sim_max_steps where sub_141972680(i,hz)≤32;
                                          overwritten at runtime — stored value is initial/serialized only
+0x81C  4     sim_param_519        ≥0x19  uint32; default 0; serialized and preserved in copy;
                                          no runtime updater found — purpose undetermined
+0x820  1     speed_below_mode     ≥0x1F  uint8; default 16 (0x10 sentinel); runtime-computed bool:
                                          set to 1 when speed_hz < 8×sim_frame_mode, else 0;
                                          0x10 default = uninitialized sentinel (not a mode flag)
+0x821  7     _pad_821                    alignment padding
+0x828  4     author_count         ≥0x1A  uint32; max 999
+0x82C  4     _pad_82C                    
+0x830  4     author_capacity      ≥0x1A  uint32; allocated capacity
+0x834  4     author_min_cap       ≥0x1A  uint32; min capacity; init=8
+0x838  8     author_entries_ptr   ≥0x1A  AuthorEntry*; heap array (stride 104)
```

### StringWithMeta Layout

288-byte in-memory composite type used for localizable strings. **On disk**: serialized as a plain null-terminated string (same as SSOString). The `str_len`, `hash1`, and `hash2` fields are computed/initialized during deserialization, not read from the stream. Read by `StreamReader__ReadStringWithMeta` (`0x140154F20`).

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
| 3 | map_name |
| 4 | map_width, map_height (1..256) |
| 6 | PlayerEntry.handicap |
| 7 | Variant/team block (`MapInfo__ReadVariantBlock`) |
| 9–0x0D | PlayerEntry.team (evolving decode formats) |
| 0x0B (11) | difficulty_level |
| 0x0C (12) | playable_bounds (4× int32 rect) |
| 0x0E (14) | fog_locked, fog_string |
| 0x0F (15) | PlayerEntry.resource_flags |
| 0x10 (16) | PlayerEntry.ai_personality |
| 0x11 (17) | PlayerEntry.name skipped (moved to signal-slot sync) |
| 0x12 (18) | game_options_flags |
| 0x13 (19) | map_extra_dim |
| 0x14 (20) | publish_mode, player_slots, camera_limits |
| 0x15 (21) | speed_mode |
| 0x16 (22) | tileset_type (+tileset_name) |
| 0x17 (23) | author_name |
| 0x18 (24) | Integrity hash: 8B QWORD prepended in stream, validated after read |
| 0x19 (25) | sim_step_size, sim_param_519 |
| 0x1A (26) | author_entries array |
| 0x1B (27) | AuthorEntry.extra1 |
| 0x1C (28) | locale_str2 |
| 0x1D (29) | lobby_config |
| 0x1E (30) | sim_frame_mode (replaces speed_mode derivation; v<0x1E: derived as (speed_mode!=0)+1) |
| 0x1F (31) | speed_below_mode (uint8; default 0x10 sentinel; runtime bool) |
| 0x20 (32) | sim_max_steps (default 0x2000) |
| 0x21 (33) | Lighting/camera block (`MapInfo__ReadLightingCamera`) |
| 0x22 (34) | camera_type field (explicit; v<34 derives from rect validity) |
| 0x23 (35) | str_23 (StringWithMeta), str_23b (SSOString) |
| 0x24 (36) | AuthorEntry.extra2 |
| 0x25 (37) | locale_str3 |
| 0x26 (38) | str_26 |
| 0x27 (39) | str_27 — maximum version |

## Player Entries

Each player slot is a 432-byte (`0x1B0`) struct. Max 16 players. `player_count` is a 4-byte int32 in the stream (NOT uint8 as some community tools claim).

```c
struct MapInfo__PlayerEntry {           // 432 (0x1B0) bytes total
    /* +0x000 */ uint8_t    controller;         // "player type" — 0x10=Human, read unconditionally
                                                //   init default: 0x10
    /* +0x001 */ uint8_t    _pad001[3];
    /* +0x004 */ int32_t    race;               // race enum — bounded 0..4 on read
                                                //   0=Random, 1=Terran, 2=Zerg, 3=Protoss, 4=Neutral
                                                //   init default: -1 (Random/unset)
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
                                                //                       (sub_140154E10 / ResourceDesc__Init)
    /* +0x170 */ int32_t    color_index;        // dword[92] — player color slot; read unconditionally
                                                //   after version-gated ai_name block
    /* +0x174 */ int32_t    handicap;           // dword[93]; version gate: version >= 6
    /* +0x178 */ uint32_t   resource_flags;     // 1 dword via ReadDwords; version gate: version >= 0x0F
    /* +0x17C */ uint8_t    _pad17C[4];
    /* +0x180 */ SSOStringN ai_personality;     // AI personality string — cap=40, total 48 bytes
    //            +0x180  size_x4   (uint32)
    //            +0x184  cap_flags (uint32)    //   (40 << 2) | alloc_flags
    //            +0x188  data[40]  (char[40])  //   inline buf or heap ptr
                                                //   version gate: version >= 0x10
    /* +0x1B0 */ // end — 432 bytes
};
```

The three `SSOStringN` fields follow the engine's standard SSOString layout (see [sso-string.md](../sso-string.md)): `size_x4` (length×4) + `cap_flags` (capacity×4 | alloc_bits) + inline data buffer (capacity bytes). Heap-allocated when `cap_flags & 2`; freed when `cap_flags & 3 == 3`. Poison sentinel values (`cap_flags=10`, `size_x4=4`, ptr=`2989`) are written on clear/free by `MapInfo__PlayerEntry__Clear` (`0x1409944A0`).

### Player Entry — Version Gate Summary

| Field | Min Version | Notes |
|-------|-------------|-------|
| `controller` | 0 (always) | |
| `race` | 0 (always) | |
| `name` | 0 | skipped if version >= 0x11 |
| `team` (v >= 0x0D) | 0 | decode method varies per era |
| `ai_name` | 2 | v < 2: ResourceDesc path |
| `color_index` | 0 (always) | |
| `handicap` | 6 | |
| `resource_flags` | 0x0F (15) | |
| `ai_personality` | 0x10 (16) | |

### Player Entry — Init / Clear / Array Functions

`MapInfo__PlayerEntry__Clear` (`0x1409944A0`) resets the three SSOString fields to their poison sentinel state (freeing heap buffers if allocated). Does **not** touch `controller`, `race`, `team`, `color_index`, `handicap`, or `resource_flags`.

```c
// MapInfo__PlayerEntry__Clear @ 0x1409944A0
void __fastcall MapInfo__PlayerEntry__Clear(MapInfo__PlayerEntry *entry) {
    // Free + poison ai_personality (+0x180)
    if ((entry->ai_personality.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x188));
    entry->ai_personality.cap_flags = 10;   // poison
    entry->ai_personality.size_x4   = 4;
    *(uint64_t*)(entry + 0x188)     = 2989;

    // Free + poison ai_name (+0x068)
    if ((entry->ai_name.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x070));
    entry->ai_name.cap_flags = 10;
    entry->ai_name.size_x4   = 4;
    *(uint64_t*)(entry + 0x070) = 2989;

    // Free + poison name (+0x008)
    if ((entry->name.cap_flags & 3) == 3)
        SSOString__HeapFree(*(void**)(entry + 0x010));
    entry->name.cap_flags = 10;
    entry->name.size_x4   = 4;
    *(uint64_t*)(entry + 0x010) = 2989;
}
```

`MapInfo__PlayerArray__Resize` (`0x1409969A0`) is a generic array insert/resize operating on a control block. Stride is hardcoded as 432. Supports three fill modes: copy from template pointer, copy from source array, or zero-initialize defaults.

Zero-init defaults per entry:
- `+0x00` `controller` = `0x10`
- `+0x04` `race` = `-1`
- `+0x08` `name` → `SSOString__InitWithSize(cap=80, case=0)`
- `+0x60` `team` = `-1`
- `+0x68` `ai_name` → `SSOString__InitWithSize(cap=256, case=0)`
- `+0x170`/`+0x174` zeroed (qword)
- `+0x178` `resource_flags` = `0`
- `+0x180` `ai_personality` → `SSOString__InitWithSize(cap=40, case=0)`

## Variant/Team Block (v>=7)

Read by `MapInfo__ReadVariantBlock` (`0x1409964A0`) at MapInfo+0x860.

```c
struct MapInfo_VariantBlock {               // base = MapInfo + 0x860, 152 bytes (0x98)
    /* +0x000 */ VarArray32   slot_ids;      // 24B; player slot indices, max 256; read by StreamReader__ReadDwordArray (0x140993FE0)
    /* +0x018 */ VarBitSet    slot_bits;     // 40B; one bit per player slot; read by StreamReader__ReadBitSet (0x140997970)
    /* +0x040 */ VarArray32   extra_ids;     // 24B; role/type array, max 256; read by StreamReader__ReadDwordArray
    /* +0x058 */ uint32_t     team_count;    // max 255 — same as team_count in parent
    /* +0x05C */ uint32_t     _pad;
    /* +0x060 */ uint32_t     team_capacity;
    /* +0x064 */ uint32_t     team_min_cap;  // init=8
    /* +0x068 */ MapInfo__TeamEntry *teams;   // -> TeamEntry[team_count], 96B each
    /* +0x070 */ VarBitSet    bits_70;       // 40B; max 256 bits; read after entries
    /* +0x098 */ // end — 152 bytes; next is LightingCamera at MapInfo+0x8F8
};
```

On-disk stream order for this block (`MapInfo__ReadVariantBlock`):
1. `slot_ids` — DwordArray (count + count×DWORD)
2. `slot_bits` — BitSet (count + ceil(count/8) bytes)
3. `extra_ids` — DwordArray (count + count×DWORD)
4. `team_count` — DWORD (max 255)
5. Per-entry loop (team_count×): `name` (SSOString, v<0x11 only) + `type` (DWORD)
6. `bits_70` — BitSet (count + ceil(count/8) bytes)

### Team/Variant Entry — 96-byte struct

The entries in the variant block are 96-byte structs iterated at stride 96 within `MapInfo__ReadVariantBlock` (`0x1409964A0`). `MapInfo__SyncNames` (`0x1409974A0`) accesses these same entries via the `"MapInfo/Team%02d/Name"` key, confirming they represent team definitions.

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
// Default init (MapInfo__TeamArray__Resize @ 0x1406D40A0, zero path):
//   name → SSOString__InitWithSize(cap=80, case=0)
//   type = 0, _pad = {0, 0, 0, 100} (extra2 default = 100 from adjacent field)
```

The array resizer `MapInfo__TeamArray__Resize` (`0x1406D40A0`) operates at stride 96 with the same SSOString poison sentinel pattern as PlayerEntry (cap_flags=10, size_x4=4, ptr=2989).

### VarArray32 Layout

```c
struct VarArray32 {                     // 24 bytes
    /* +0x00 */ uint32_t  count;        // current element count (serialized first)
    /* +0x04 */ uint32_t  _pad;
    /* +0x08 */ uint32_t  capacity;     // allocated element capacity (used by resize helper)
    /* +0x0C */ uint32_t  _pad2;
    /* +0x10 */ uint32_t *data;         // heap pointer to dword array (8 bytes, qword ptr)
    /* +0x18 */ // end — 24 bytes
};
```

### VarBitSet Layout

```c
struct VarBitSet {                      // 40 bytes (0x28)
    /* +0x00 */ uint32_t  bit_count;    // total number of bits stored (serialized first)
    /* +0x04 */ uint32_t  _pad;
    /* +0x08 */ uint32_t  byte_cap;     // allocated byte count = ceil(bit_count / 8)
    /* +0x0C */ uint32_t  _pad2;
    /* +0x10 */ uint32_t  _unk10;       // not accessed by ReadBitSet
    /* +0x14 */ uint32_t  _pad3;
    /* +0x18 */ uint8_t  *data;         // heap pointer to packed bit array
    /* +0x20 */ uint32_t  inner_count;  // serialized second count (= bit_count for the inner array)
    /* +0x24 */ uint32_t  _pad4;
    /* +0x28 */ // end — 40 bytes
};
```

### Parent MapInfo — Player/Team/Variant Array Fields

Verified from `MapInfo__Read` (`0x1409970B0`), `MapInfo__SyncNames` (`0x1409974A0`), and `MapInfo__Init` (`0x1409940C0`):

```c
struct MapInfo__Object {                // (large, only control block fields shown)
    /* +0x000 */ uint32_t   version;            // format version 0..39
    /* +0x008 */ ...                             // core fields (see Field Map above)
    // ...
    /* +0x848 */ uint32_t   player_count;       // a1[530]; init=0
    /* +0x84C */ uint32_t   _pad_84C;
    /* +0x850 */ uint32_t   player_max;         // a1[532]; init=0
    /* +0x854 */ uint32_t   player_flags;       // a1[533]; init=8 (nonzero = limit bypass)
    /* +0x858 */ MapInfo__PlayerEntry *players;  // *((_QWORD*)a1+267); init=null
    /* +0x860 */ ...                             // VariantBlock (arr_00, bits_18, arr_40, entries)
    /* +0x8B8 */ uint32_t   team_count;         // *(_DWORD*)(a1+2232) = VariantBlock+0x58
    // ...
    /* +0x8C8 */ MapInfo__TeamEntry  *teams;    // *(_QWORD*)(a1+2248) = VariantBlock+0x68
    /* +0x8D0 */ ...                             // VariantBlock bits_70 (VarBitSet)
    /* +0x8F8 */ ...                             // LightingCamera block
};
```

| Byte Offset | Index | Field | Evidence |
|-------------|-------|-------|----------|
| `0x848` | DWORD[530] | `player_count` | `a1[530]` in reader loop; `MapInfo__Init` writes 0 |
| `0x850` | DWORD[532] | `player_max` | `a1[532]` — bound check |
| `0x854` | DWORD[533] | `player_flags` | `a1[533]` — bypass flag; init=8 |
| `0x858` | QWORD[267] | `players` ptr | `*((_QWORD*)a1+267)` = `267*8=0x858` |
| `0x860` | DWORD[536] | variant block | `MapInfo__ReadVariantBlock(a1, ..., a1+536)` |
| `0x8B8` | byte 2232 | `team_count` | `*(_DWORD*)(a1+2232)` = variant_count |
| `0x8C8` | byte 2248 | `teams` ptr | `*(_QWORD*)(a1+2248)` = variants ptr |
| `0x8F8` | DWORD[574] | lighting block | `MapInfo__ReadLightingCamera(a1, ..., a1+574)` |

## Lighting/Camera Block (v>=33)

Read by `MapInfo__ReadLightingCamera` (`0x140995EB0`) at MapInfo+0x8F8.

```c
struct MapInfo_LightingCamera {             // base = MapInfo + 0x8F8
    /* +0x000 */ unsigned int lighting_type;  // 0=none, 1=custom, 2=preset, 3=scripted
    /* +0x004 */ int          lighting_param1; // type==1: unbounded signed
    /* +0x008 */ int          lighting_param2; // type==1: unbounded signed
    /* +0x00C */ unsigned int lighting_preset; // type==2: bounded 0..3
    /* +0x010 */ unsigned int lighting_mode;   // type==3: bounded 0..1
    /* +0x014 */ unsigned int lighting_value;  // type==3: validated ≤ 8
    /* +0x018 */ unsigned int camera_type;     // v>=34: bounded 0..2; v<34: derived
    /* +0x01C */ int          camera_left;     // 4× int32 camera rect; each validated [-512, 512]
    /* +0x020 */ int          camera_bottom;   // check: (unsigned)(val+512) > 0x400 → error
    /* +0x024 */ int          camera_right;
    /* +0x028 */ int          camera_top;      // v<34: camera_type derived from rect geometry
};
```

## Name Sync — Post-Read Signal-Slot Binding

`MapInfo__SyncNames` (`0x1409974A0`) runs after all data is deserialized. It iterates player and team entries using format strings `"MapInfo/Player%02d/Name"` (`0x142AE9978`) and `"MapInfo/Team%02d/Name"` (`0x142AE9990`):

1. Builds a key string like `"MapInfo/Player00/Name"` using `SSOString__AppendRange` + `%02d` formatting.
2. Looks up a signal-slot value from the global registry (`0x143EF2288`) via `sub_14018AB30` / `sub_14018B680` / `sub_14018C3E0`.
3. If found, calls `SSOString__Assign` to push the registry value back into `players[i].name` (offset `+0x08` in each player entry) or `teams[i].name`.

This is the engine's UI/trigger variable binding — display names can be overridden at runtime, and this walker re-syncs after deserialization.

## Integrity Hash

`MapInfo__ComputeIntegrityHash` (`0x1409947E0`) computes a hash from map dimensions and metadata:
```
hash = desc_char_count + 7*map_height + 2*(dx² + dy²) + 3*map_width - popcount(game_options_flags) - 17
```
Where:
- `desc_char_count` = `map_description.size_x4 >> 2` (character count of map description)
- `dx` = `playable_bounds.right - playable_bounds.left`
- `dy` = `playable_bounds.top - playable_bounds.bottom`
- `popcount` = `popcount32` (`0x1401CC410`), standard Hamming weight (NOT ctz/BSF)

The hash is **not stored in the in-memory struct**. On disk (version >= 0x18 only), it is serialized as an 8-byte QWORD immediately before map_width/map_height. During deserialization it is read into a local variable, all core fields are parsed, the hash is recomputed from the loaded fields, and the two values are compared. A mismatch causes a parse failure.

## Simulation Speed Fields

Five fields in the MapInfo struct (`speed_mode`, `sim_frame_mode`, `sim_max_steps`, `sim_step_size`, `speed_below_mode`) form a tightly coupled group that controls simulation scheduling. Two of them (`sim_step_size`, `speed_below_mode`) are **runtime-computed** — their values are overwritten each time the game's simulation speed changes, making the stored values in the file only an initial snapshot.

### Field Relationships

```
speed_mode (+0x80C)         → [v<0x1E only] used to derive sim_frame_mode:
                                sim_frame_mode = (speed_mode != 0) + 1
                                  speed_mode=0  → sim_frame_mode=1
                                  speed_mode≠0  → sim_frame_mode=2

sim_frame_mode (+0x810)     → threshold_hz = 8 × sim_frame_mode
                              default 2 → threshold = 16 Hz

sim_max_steps (+0x814)      → upper bound for step-size loop
                              default 0x2000 (8192)

[runtime: current speed_hz] → [computed at each speed change by sim scheduler]
                              ↓
sim_step_size (+0x818)      = max i ≤ sim_max_steps : sub_141972680(i, speed_hz) ≤ 32
speed_below_mode (+0x820)   = (speed_hz < threshold_hz) ? 1 : 0
```

### Runtime Updater — MapInfo__SimParams__Update

`sub_1419AF070` (`0x1419AF070`): reads `sim_frame_mode` and `sim_max_steps`, then writes `sim_step_size` and `speed_below_mode`. Called through the simulation scheduler vtable (`sub_1419AF8E0` @ `0x1419AF8E0`), which caches the last speed parameters and only calls the updater when they change.

```c
// sub_1419AF070 @ 0x1419AF070
// a1 = MapInfo pointer; a2 = speed_hz (current simulation Hz); a3 = extra_speed_param
__int64 __fastcall sub_1419AF070(__int64 a1, unsigned int a2, int a3)
{
    // speed_below_mode = (speed_hz < 8 × sim_frame_mode)
    int threshold_hz = *(_DWORD *)(a1 + 0x810) * 8;  // sim_frame_mode × 8
    *(_BYTE *)(a1 + 0x820) = (a2 < (unsigned)threshold_hz);  // speed_below_mode

    // sim_step_size = largest i ≤ sim_max_steps where sub_141972680(i, speed_hz) ≤ 32
    int i = *(_DWORD *)(a1 + 0x814);  // start from sim_max_steps
    for (; i > 0; --i) {
        if (sub_141972680((unsigned int)i, a2) <= 32) break;
    }
    *(_DWORD *)(a1 + 0x818) = i;  // sim_step_size
}
```

The updater is called from `sub_1419AF8E0` (`0x1419AF8E0`), which is installed at vtable slot `+0x98` of a simulation scheduler object (initialized by `sub_1419AD910` @ `0x1419AD910`). That scheduler object holds the MapInfo fields at offset `+0x1A0` from its own base (MapInfo pointer is passed as `a1 + 104` in `_DWORD *` terms).

### Copy Constructor Behavior

`sub_141BAE300` (MapInfo copy constructor, confirmed) treats `game_options_flags` differently from the sim speed fields:

```c
// Copy constructor behavior for the 7 target fields:
*(_WORD *)(dst + 0x808) = 0;                              // game_options_flags ZEROED (not copied)
*(_DWORD *)(dst + 0x80C) = *(_DWORD *)(src + 0x80C);     // speed_mode copied
*(_DWORD *)(dst + 0x810) = *(_DWORD *)(src + 0x810);     // sim_frame_mode copied
*(_OWORD *)(dst + 0x814) = *(_OWORD *)(src + 0x814);     // sim_max_steps + sim_step_size +
                                                           //   sim_param_519 + speed_below_mode copied
```

`game_options_flags` is zeroed because it tracks session-specific state (lobby options set at runtime) that should not carry over when a MapInfo struct is cloned for a new session.

## On-Disk Stream Format

The in-memory field map (above) shows where fields land in the struct. The **on-disk stream** has a different order — fields are serialized sequentially and strings are variable-length. All strings on disk are **null-terminated bytes with no length prefix** (MapInfo uses `SSOString__InitWithSize(buf, cap, 0)` which sets `cap_flags` lower bits to 0, selecting the null-terminated read path in `StreamReader__ReadString`).

StringWithMeta fields are serialized identically to plain SSOStrings on disk — the `str_len`, `hash1`, `hash2` metadata fields are computed during deserialization, not stored.

### Stream Layout — Core Fields (version 39)

Read by `MapInfo__ReadCoreFields` (`0x140995080`). Items marked `(cond)` are only present when the condition is true.

```
#    Size  Field                Gate         Notes
─────────────────────────────────────────────────────────────────
 1   8B    integrity_hash       v≥0x18       QWORD; not stored in struct — validated at end
 2   4B    map_width            v≥4          1..256
 3   4B    map_height           v≥4          1..256
 4   4B    locale_mode          all          0..2
 5   var   locale_text          (mode==2)    null-terminated string
 6   4B    tileset_type         v≥0x16       0..2
 7   var   tileset_name         (type==2)    null-terminated string
 8   var   locale_str2          v≥0x1C       null-terminated string
 9   var   locale_str3          v≥0x25       null-terminated string
10   4B    lobby_config         v≥0x1D       1..4
11   4B    difficulty_level     v≥0x0B       0..2
12   var   map_name             v≥3          null-terminated string
13   var   map_description      all          null-terminated string
     var   (throwaway string)   v<5          SSOString80, read and discarded
14   16B   playable_bounds      v≥0x0C       4× int32; each val ≤ 256 (unsigned check)
     16B   (bounds v5-v11)      8≤v<0x0C     4× int32, processed with "Dflt" tileset lookup
15   4B    map_extra_dim        v≥0x13       uint32
16   4B    fog_locked           v≥0x0E       0..1
17   var   fog_string           v≥0x0E       null-terminated string (StringWithMeta)
18   var   author_name          v≥0x17       null-terminated string
19   4B    publish_mode         v≥0x14       0..2
20   4B    player_slots         v≥0x14       -1..8
21   16B   camera_limits        v≥0x14       4× int32; left/bottom ±1600/±1200; right/top 0..1600/0..1200
     var   (3× throwaway strs)  v<0x11       3× SSOString80, read and discarded
22   var   str_23               v≥0x23       null-terminated string (StringWithMeta)
23   var   str_23b              v≥0x23       null-terminated string
24   var   str_27               v≥0x27       null-terminated string
25   4B    game_options_flags   v≥0x12       uint32 (bitmask; popcount input for integrity hash)
26   4B    speed_mode           v≥0x15       -1..1 (derives sim_frame_mode for v<0x1E files)
27   4B    sim_frame_mode       v≥0x1E       0..2 (frame-rate threshold = 8×val Hz)
28   4B    sim_max_steps        v≥0x20       uint32 (default 0x2000; step-size search upper bound)
29   4B    sim_step_size        v≥0x19       uint32 (initial stored value; overwritten at runtime)
30   4B    sim_param_519        v≥0x19       uint32 (purpose undetermined)
31   1B    speed_below_mode     v≥0x1F       uint8 (0x10 sentinel; bool set at runtime)
32   4B    author_count         v≥0x1A       max 999
33   var   author_entries[]     v≥0x1A       author_count × AuthorEntry (see below)
34   var   str_26               v≥0x26       null-terminated string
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

Read by `MapInfo__ReadPlayerEntry` (`0x140996180`). No padding between fields in the stream (the 3-byte gap between controller and race in the in-memory struct is alignment padding, not serialized).

```
#    Size  Field           Gate      Notes
───────────────────────────────────────────────────────
 1   1B    controller      all       uint8 (0x10=Human)
 2   4B    race            all       int32; 0=Random, 1=Terran, 2=Zerg, 3=Protoss, 4=Neutral
 3   var   name            v<0x11    null-terminated string (skipped at v≥0x11)
 4   4B    team            varies    int32 at v≥0x0D; bitmask at v≥0x0A; bitpack at v<0x09
 5   var   ai_name         v≥2       null-terminated string (v<2: ResourceDesc path)
 6   4B    color_index     all       int32
 7   4B    handicap        v≥6       int32
 8   4B    resource_flags  v≥0x0F    uint32
 9   var   ai_personality  v≥0x10    null-terminated string
```

### Stream Layout — Top-Level

Read by `MapInfo__Read` (`0x1409970B0`).

```
#    Size  Field            Notes
──────────────────────────────────────────────────
 1   4B    magic            0x4D617049 ("MapI"); checked, not stored
 2   4B    version          0..39; stored at MapInfo+0x00
 3   var   core_fields      MapInfo__ReadCoreFields (see above)
 4   4B    player_count     int32; max 16
 5   var   players[]        player_count × PlayerEntry (see above)
 6   var   variant_block    v≥7: MapInfo__ReadVariantBlock (see below)
 7   var   lighting_camera  v≥0x21: MapInfo__ReadLightingCamera (see below)
```

### Stream Layout — Variant Block (within #6)

Read by `MapInfo__ReadVariantBlock` (`0x1409964A0`), only when version >= 7.

```
#    Size  Field            Notes
──────────────────────────────────────────────────────────────
 1   var   slot_ids         DwordArray: 4B count + count×4B DWORDs (max 256)
 2   var   slot_bits        BitSet: 4B count + ceil(count/8) bytes (max 256)
 3   var   extra_ids        DwordArray: 4B count + count×4B DWORDs (max 256)
 4   4B    team_count       uint32; max 255
 5   var   teams[]          team_count × TeamEntry:
                              name: null-terminated string (v<0x11 only)
                              type: 4B int32 (always)
 6   var   bits_70          BitSet: 4B count + ceil(count/8) bytes (max 256)
```

### Stream Layout — Lighting/Camera Block (within #7)

Read by `MapInfo__ReadLightingCamera` (`0x140995EB0`), only when version >= 0x21 (33).

```
#    Size  Field             Notes
──────────────────────────────────────────────────────────────
 1   4B    lighting_type     0..3 (v≥34: read; v<34: skip to camera rect)
 2   var   lighting_params   type==1: 2×4B (param1, param2)
                              type==2: 4B (preset, 0..3)
                              type==3: 2×4B (mode 0..1, value ≤8)
 3   4B    camera_type       v≥34 only; 0..2
 4   16B   camera_rect       4× int32: left, bottom, right, top (each [-512,512])
                              v<34: camera_type derived from rect geometry
```

## External Community Struct — Verification

An external community-sourced `MapInfo` struct (likely from sc2reader/s2protocol-era tools) was verified against the binary parser. The external struct most closely matches version **~0x15 (21)** with `locale_mode != 2`. Field-by-field mapping:

| External Field | Actual Field | Correct? | Notes |
|----------------|-------------|----------|-------|
| `DWORD magic` | magic | ✓ | 0x4D617049 |
| `u32 fileVersion` | version | ✓ | 0–39 |
| `u32 width` | map_width | ✓ | 1..256 |
| `u32 height` | map_height | ✓ | 1..256 |
| `u32 unknown2` | locale_mode | ✓ | 0..2 |
| `u32 unknown3` | difficulty_level | ✓ | 0..2 (v≥0x0B) |
| `char theme[]` | map_name | **Misnamed** | SSOString, null-terminated; not a tileset theme |
| `char planet[]` | map_description | **Misnamed** | SSOString, null-terminated; not a planet name |
| `u32 boundary×4` | playable_bounds | ✓ | 4× int32 (left, bottom, right, top) |
| `u32 unknown4` | map_extra_dim | ✓ | uint32 (v≥0x13) |
| `u32 unknown5` | fog_locked | ✓ | 0..1 (not 0..2) |
| `char loaderImagePath[]` | fog_string | **Misnamed** | StringWithMeta, null-terminated |
| `u32 loaderImageFormat` | publish_mode | **Misnamed** | 0..2 (v≥0x14); not a stretch mode |
| `u32 unknown6 (-1)` | player_slots | ✓ | -1..8 (v≥0x14) |
| `u32 unknown7` | camera_limits[0] | ✓ | int32 |
| `u32 unknown8` | camera_limits[1] | ✓ | int32 |
| `u32 unknownWidth` | camera_limits[2] | ✓ | int32 |
| `u32 unknownHeight` | camera_limits[3] | ✓ | int32 |
| `u32 unknown9` | game_options_flags | ✓ | uint32 (v≥0x12) |
| `u32 unknown10` | speed_mode | ✓ | -1..1 (v≥0x15) |
| `u8 playerCount` | player_count | **Wrong size** | Actually 4B int32, not uint8 |

### External Player Struct — Errors

The external player struct is **fundamentally incorrect**. Key issues:

1. **`race` is int32 (4 bytes), not a null-terminated string** — the external struct uses `char playerRace[]` but the binary stores a numeric enum (0–4).
2. **No padding in the stream** — the external struct's byte-by-byte layout (`isUnused`, `pUnk1`..`pUnk5`, etc.) incorrectly treats the 4-byte `race` DWORD as individual bytes. On disk: `[1B controller][4B race][4B team][...]`, not `[1B][1B][1B][1B][1B][1B][1B][1B][4B]...`
3. **`owner` enum values (0–6)** do not match the binary's `controller` byte (which uses 0x10 for Human). The enum appears to be from the Galaxy Editor trigger system, not the binary format.
4. **Field order is wrong** — `playerColor` (= `color_index`) does not immediately follow `owner`; there are variable-length strings (ai_name) between race and color_index in the stream.

## Read Pipeline

```
MapInfo__OpenAndRead (0x140972C80)
  ├─ MapInfo__SetupPath (0x140975D30) — strip URL query, VFS existence check
  ├─ ModPath__OpenArchive (0x140B28590) — open archive
  └─ MapInfo__Read (0x1409970B0) — main reader
       ├─ Read magic (0x4D617049) + version
       ├─ MapInfo__ReadCoreFields (0x140995080) — header fields
       ├─ Read player_count → for each:
       │    └─ MapInfo__ReadPlayerEntry (0x140996180) — 432B per player
       ├─ MapInfo__ReadVariantBlock (0x1409964A0) — v>=7
       ├─ MapInfo__ReadLightingCamera (0x140995EB0) — v>=33
       └─ MapInfo__SyncNames (0x1409974A0) — signal-slot name binding
```

## Function Catalog

```c
// MapInfo__StaticInit @ 0x140019F30
void MapInfo__StaticInit();
// Registers "MapInfo" type name in serialization catalog.
```

```c
// MapInfo__Read @ 0x1409970B0
unsigned int __fastcall MapInfo__Read(
    unsigned int  *mapinfo,   // output MapInfo struct (large, caller-allocated)
    __int64        file_ref,  // file reference for stream open
    int            flags      // read mode flags
);
// Main parser. Magic 0x4D617049, max version 39.
// Returns 0 on success, 0x2001000E on magic/parse error, 0x2001000F on version error.
```

```c
// MapInfo__ReadCoreFields @ 0x140995080
char __fastcall MapInfo__ReadCoreFields(
    unsigned int  *mapinfo,   // MapInfo struct
    __int64       *stream,    // stream context
    unsigned int   version,   // format version
    __int64       *fields     // output: mapinfo + 0x08
);
// Reads version-gated header fields in stream order: integrity hash (v>=0x18),
// map dimensions, locale strings, bounds, camera limits, fog, publish mode,
// player slots, author entries. See on-disk stream format and field map above.
```

```c
// MapInfo__ReadPlayerEntry @ 0x140996180
char __fastcall MapInfo__ReadPlayerEntry(
    unsigned int  *mapinfo,
    __int64       *stream,
    unsigned int   version,
    MapInfo__PlayerEntry *entry  // 432-byte output
);
// Reads one player slot: controller, race, name, team, ai_name,
// color_index, handicap, resource_flags, ai_personality.
```

```c
// MapInfo__ReadVariantBlock @ 0x1409964A0
char __fastcall MapInfo__ReadVariantBlock(
    unsigned int  *mapinfo,
    __int64       *stream,
    unsigned int   version,
    unsigned int  *block      // output: mapinfo + 0x860
);
// Reads team/variant data: DwordArrays, BitSets, variant entries (96B each).
```

```c
// MapInfo__ReadLightingCamera @ 0x140995EB0
char __fastcall MapInfo__ReadLightingCamera(
    unsigned int  *mapinfo,
    __int64       *stream,
    unsigned int   version,
    unsigned int  *block      // output: mapinfo + 0x8F8
);
// Reads lighting type (4 modes) and camera rect (v>=33).
```

```c
// MapInfo__SyncNames @ 0x1409974A0
void __fastcall MapInfo__SyncNames(unsigned int *mapinfo);
// Post-read: syncs player/team names from signal-slot registry.
// Keys: "MapInfo/Player%02d/Name", "MapInfo/Team%02d/Name".
```

```c
// MapInfo__OpenAndRead @ 0x140972C80
unsigned int __fastcall MapInfo__OpenAndRead(
    __int64  path_info,  // archive path + metadata
    __int64  mapinfo     // output MapInfo struct
);
// Opens archive, constructs "MapInfo" file path, calls MapInfo__Read.
```

```c
// MapInfo__SetupPath @ 0x140975D30
void __fastcall MapInfo__SetupPath(
    void  *path_field,    // SSOString path
    void  *session_state  // session context
);
// Strips URL query args, checks VFS existence, stores resolved path.
```

```c
// MapInfo__PlayerEntry__Clear @ 0x1409944A0
void __fastcall MapInfo__PlayerEntry__Clear(MapInfo__PlayerEntry *entry);
// Frees heap SSOStrings (name, ai_name, ai_personality), writes poison sentinels.
```

```c
// MapInfo__PlayerArray__Resize @ 0x1409969A0
void __fastcall MapInfo__PlayerArray__Resize(
    unsigned int *array_header,  // {count, ?, capacity, min_capacity}
    unsigned int  old_count,
    void         *template_or_null,
    void         *source_or_null,
    unsigned int  new_entries
);
// Resizes player array (stride 432). Zero-init defaults:
// controller=0x10, race=-1, team=-1, all strings empty.
```

```c
// MapInfo__ComputeIntegrityHash @ 0x1409947E0
__int64 __fastcall MapInfo__ComputeIntegrityHash(_DWORD *fields);
// fields = MapInfo + 0x08 (core fields base).
// Returns: desc_char_count + 7*height + 2*(dx² + dy²) + 3*width
//          - popcount(game_options_flags) - 17
// Used for stream integrity validation at v >= 0x18.
```

```c
// MapInfo__SimParams__Update @ 0x1419AF070
__int64 __fastcall sub_1419AF070(
    __int64      a1,    // MapInfo pointer (first param = rcx → r15 in prologue)
    unsigned int a2,    // speed_hz: current simulation tick rate in Hz
    int          a3     // extra speed param (passed through; affects sub_141972680 loop)
);
// Runtime updater for sim speed fields. Called by the simulation scheduler vtable
// (sub_1419AF8E0 @ 0x1419AF8E0) whenever simulation speed changes.
// Writes:
//   speed_below_mode (+0x820) = (a2 < 8 × sim_frame_mode) ? 1 : 0
//   sim_step_size    (+0x818) = max i ≤ sim_max_steps : sub_141972680(i, a2) ≤ 32
// Reads:
//   sim_frame_mode   (+0x810)
//   sim_max_steps    (+0x814)
// The scheduler (sub_1419AF8E0) caches the previous speed params at a1[51]/a1[102]/a1[103]
// and only calls this updater when they change.
```

```c
// StreamReader__ReadStringWithMeta @ 0x140154F20
void __fastcall StreamReader__ReadStringWithMeta(
    _DWORD  *stream,      // stream context
    __int64  str_with_meta // StringWithMeta output (288 bytes)
);
// Reads null-terminated string via StreamReader__ReadString, then:
//   str_len = size_x4 >> 2; hash1 = -1; hash2 = -1.
// On disk: identical to plain SSOString (null-terminated bytes).
```

```c
// StreamReader__ReadBoundedValue @ 0x140993EE0
void __fastcall StreamReader__ReadBoundedValue(
    __int64  stream,   // stream context
    int     *output,   // output DWORD pointer
    int      min_excl, // minimum (exclusive): value must be > min
    int      max_excl  // maximum (exclusive): value must be < max
);
// Reads 4B DWORD. Error if value ≤ min or value ≥ max.
```

```c
// StreamReader__ReadDwordRaw @ 0x140993E90
void __fastcall StreamReader__ReadDwordRaw(__int64 stream, _DWORD *output);
// Reads 4B DWORD with no validation. Stores 0 on read failure.
```

```c
// popcount32 @ 0x1401CC410
unsigned int __fastcall popcount32(unsigned int value);
// Standard Hamming weight (population count / bit count).
// Uses 0x55555555/0x33333333/0x0F0F0F0F parallel reduction + 0x01010101 multiply.
// NOT ctz/BSF — returns identical results for power-of-two inputs only.
```

```c
// SSOString__Clear @ 0x140135BB0
void __fastcall SSOString__Clear(unsigned int *sso);
// Resets SSOString content to empty (length 0, NUL at data[0]).
// Does NOT modify cap_flags — preserves capacity and allocation state.
// Called by StreamReader__ReadString before reading new content.
```

```c
// MapInfo__Init @ 0x1409940C0
void __fastcall MapInfo__Init(__int64 mapinfo);
// Initializes the full MapInfo struct with default values.
// Calls MapInfo__InitCoreFields for core fields, then sets up
// player/team/variant/lighting control blocks (all counts=0, ptrs=null).
// Player control block: player_flags=8 (bypass), player_max=0.
```

```c
// MapInfo__InitCoreFields @ 0x1409941E0
void __fastcall MapInfo__InitCoreFields(__int64 core_base);
// Initializes core fields at MapInfo+0x08. Notable defaults:
//   locale_mode=1, map_description="Aiur", map_name="Dark",
//   camera_limits=[0,0,800,600], speed_mode=1, sim_frame_mode=2,
//   sim_max_steps=0x2000, sim_step_size=0, sim_param_519=0,
//   speed_below_mode=16 (0x10 sentinel — overwritten by sim scheduler at runtime).
// All StringWithMeta fields get str_len=0, hash1=-1, hash2=-1.
// Small SSOStrings (cap=8): author_name, str_23b, str_26, str_27.
```

```c
// MapInfo__AuthorArray__Resize @ 0x140996720
void __fastcall MapInfo__AuthorArray__Resize(
    unsigned int *array_header,  // {count, ?, capacity, min_capacity}
    unsigned int  old_count,
    __int64       template_or_null,
    _DWORD      **source_or_null,
    unsigned int  new_entries
);
// Resizes author entries array (stride 104). Zero-init defaults:
//   name → SSOString__InitWithSize(cap=80), role=0, extra1=0, extra2=100.
```

```c
// MapInfo__TeamArray__Resize @ 0x1406D40A0
void __fastcall MapInfo__TeamArray__Resize(
    unsigned int *array_header,
    unsigned int  old_count,
    __int64       template_or_null,
    _DWORD      **source_or_null,
    unsigned int  new_entries
);
// Resizes team/variant entries array (stride 96). Zero-init defaults:
//   name → SSOString__InitWithSize(cap=80), type=0.
```

```c
// StreamReader__ReadDwordArray @ 0x140993FE0
void __fastcall StreamReader__ReadDwordArray(
    __int64  stream,
    __int64  var_array,   // VarArray32 struct
    int      max_count    // max element count
);
// Reads count (DWORD, max max_count) + count×DWORD elements.
```

```c
// StreamReader__ReadBitSet @ 0x140997970
void __fastcall StreamReader__ReadBitSet(
    __int64  stream,
    __int64  var_bitset,  // VarBitSet struct
    int      max_bits     // max bit count
);
// Reads bit_count (DWORD, max max_bits) + ceil(bit_count/8) bytes.
```

```c
// MapInfo__FindPlayerByController @ 0x140994AC0
char __fastcall MapInfo__FindPlayerByController(
    __int64  mapinfo,      // MapInfo struct
    char     controller,   // controller byte to match (e.g. 0x10=Human)
    __int64  output_entry  // 432-byte output buffer
);
// Searches player array for first entry with matching controller byte.
// Returns 1 if found (entry copied to output), 0 if not found.
```

```c
// MapInfo__CountPlayers @ 0x140994FD0
unsigned int __fastcall MapInfo__CountPlayers(__int64 mapinfo, char count_all);
// If count_all=1: returns player_count.
// If count_all=0: returns count of active/valid players (filtered via sub_1408DA680).
```

```c
// MapInfo__GetPlayerEntry @ 0x140995050
void __fastcall MapInfo__GetPlayerEntry(__int64 mapinfo, int index, __int64 output);
// Copies player entry at given index to output buffer (432 bytes).
// Bounds-checked: index must be in [0, player_count).
```

```c
// StreamReader__ReadDword @ 0x1409947A0
__int64 __fastcall StreamReader__ReadDword(__int64 stream, _DWORD *output);
// Reads 4B DWORD from stream; only writes if ReadBytes succeeds.
```

```c
// MapInfo__StaticDtor @ 0x142A32200
void MapInfo__StaticDtor();
// Destroys the static "MapInfo" type name SSOString (g_MapInfo_TypeName).
```

## Globals

| Address | Name | Type | Purpose |
|---------|------|------|---------|
| `0x14436ADA0` | `g_MapInfo_TypeName` | `SSOString260` | Holds `"MapInfo"` for serialization catalog |
| `0x14436AEB0` | `g_MapInfo_TypeId` | `uint32` | Derived: `g_MapInfo_TypeName.size_x4 >> 2` |

## Relationship to Other Systems

- **DocumentHeader** ([document-header.md](document-header.md)): Both are files within SC2 archives, read during map loading. DocumentHeader handles dependency chains; MapInfo handles map-specific metadata.
- **PathRoot** ([../pathroot-system.md](../pathroot-system.md)): Campaign map tables (`PathRoot.campaign_map_table`) are used by `MapInfo__ResolveCampaignMap` to locate campaign maps.
- **SSOString** ([../sso-string.md](../sso-string.md)): Uses `SSOString80` (88B), `SSOString256` (264B), `SSOString40` (48B), and `SSOString260` (272B) containers.
