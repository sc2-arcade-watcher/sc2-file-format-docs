# t3Water File Format

Binary terrain water definition file stored inside SC2Map/SC2Mod archives. Contains water body definitions with per-body water state records and a global entry table (a "wave record" is one water state: the same values as a water state in the game data). The most version-rich terrain format, spanning 7 versions (104–110). Loaded as step 7 (final) of the terrain pipeline by the `t3Water` reader.

## On-Disk Format

### Header (32 bytes)

<!-- generated: struct:t3WaterHeader -->
```c
struct t3WaterHeader {                  // 32 bytes (0x20)
    /* +0x00 */ uint32_t         magic;             // 'WATR' (0x52544157)
    /* +0x04 */ uint32_t         version;           // 104 to 110
    /* +0x08 */ uint32_t         wave_entry_count;  // number of 56-byte entries stored after the water bodies
    /* +0x0C */ uint32_t         body_count;        // number of water bodies
    /* +0x10 */ char             _pad[16];          // read with the header, not used
};
```
<!-- /generated: struct:t3WaterHeader -->

<!-- generated: bytes:t3WaterHeader -->
<img src="img/bytes/t3WaterHeader.svg" alt="Byte map of t3WaterHeader">

<!-- /generated: bytes:t3WaterHeader -->

### Validation Rules

1. `magic == 0x52544157` ("WATR" in little-endian)
2. `(version - 104) <= 6` — accepts 104 through 110
3. Per-body `wave_count <= 1000` — rejects if exceeded (safety cap)

### File Layout

```
Header (32 B)
├── Section 1: Water Bodies (body_count × variable)
│   ├── Body 0
│   │   ├── 40-byte name string #1
│   │   ├── 40-byte name string #2 (the name the body is looked up by)
│   │   ├── [v107-109] 2 × 40-byte extra strings
│   │   ├── 1 byte flag (receive_shadows)
│   │   ├── [v105+] 1 byte flag (is_lava)
│   │   ├── [v109] uint32 extra_string_count + N × 40-byte strings
│   │   ├── uint32 wave_count
│   │   ├── WaveRecord[wave_count]  (variable per version)
│   │   ├── Body state record (same fields as WaveRecord)
│   │   └── 3 × int32 footer fields
│   └── Body N ...
└── Section 2: Wave Entries (wave_entry_count × 56 B)
    ├── WaveEntry 0: 40-byte name + 16-byte data
    └── WaveEntry N ...
```

### Read Order

Every read in file order, as the header `include/sc2/format/t3_water.hpp` does it. Checked on real files: version 110; other versions follow the client's reader.

<!-- generated: stream:t3_water -->
**T3Water**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3WaterHeader` |  | all |  |
| `bodies` | `T3WaterFileBody` | header.body_count | all |  |
| `entries` | `T3WaterFileEntry` | header.wave_entry_count | all |  |

**T3WaterFileState**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `name` | `char[32]` |  | all |  |
| `height` | `f32` |  | all |  |
| `color` | `f32` | 4 | all |  |
| `color_falloff` | `f32` |  | all |  |
| `specularity` | `f32` |  | all |  |
| `specular_scaler` | `f32` |  | all |  |
| `uv_rate` | `f32` | 4 | all |  |
| `uv_rotate` | `f32` |  | all |  |
| `reflection_distortion` | `f32` |  | all |  |
| `refraction_distortion` | `f32` |  | all |  |
| `shadow_distortion` | `f32` |  | all |  |
| `min_reflection` | `f32` |  | all |  |
| `reflectivity_power` | `f32` |  | all |  |
| `mesh_roughness` | `f32` |  | 106–109 | otherwise `1.0`; also sets `texture_roughness` |
| `mesh_roughness` | `f32` |  | 110+ |  |
| `texture_roughness` | `f32` |  | 110+ |  |
| `caustics_falloff` | `f32` |  | 108+ | otherwise `0.0` |

**T3WaterFileBody**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `name` | `char[40]` |  | all |  |
| `lookup_name` | `char[40]` |  | all |  |
|  | `bytes[40]` | 2 | 107–109 | read and ignored |
| `receive_shadows` | `u8` |  | all |  |
| `is_lava` | `u8` |  | 105+ | otherwise `0` |
| `extra_name_count` | `u32` |  | 109 | otherwise `0` |
|  | `bytes[40]` | extra_name_count | 109 | read and ignored |
| `wave_count` | `u32` |  (at most 1000) | all |  |
| `waves` | `T3WaterFileState` | wave_count | all |  |
| `state` | `T3WaterFileState` |  | all |  |
| `footer` | `i32` | 3 | all |  |

**T3WaterFileEntry**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `name` | `char[40]` |  | all |  |
| `data` | `bytes[16]` |  | all |  |
<!-- /generated: stream:t3_water -->

## Water Body (368 bytes in memory)

Each body occupies 368 bytes. Key fields mapped from the reader:

```c
// Body i starts at body_array + 368 * i
// +0x08  (8):   SSOString name_1 (40-byte read)
// +0x60  (96):  SSOString name_2 (40-byte read)
// +0xB8  (184): uint8 receive_shadows (all versions)
// +0xB9  (185): uint8 is_lava (v105+ only)
// +0xD0  (208): uint32 wave_count (per-body, max 1000)
// +0xE0  (224): t3WaterWaveRecord *wave_records (116 B stride)
// +0xE8  (232): body-level state record (same layout and size as WaveRecord, inline 116 B)
//               32-byte name + the fields at the WaveRecord offsets
// +0x15C (348): int32 footer_field_1
// +0x160 (352): int32 footer_field_2
// +0x164 (356): int32 footer_field_3
```

## Wave Record (116 bytes)

Per-body wave records at `body + 224`, stride 116 bytes. The struct below is the memory layout. The file order differs: offsets 0x00-0x34, then 0x3C-0x54, then 0x60-0x70, then 0x58/0x5C (none below v106, one float for both in v106-109, two floats in v110), then 0x38 (v108+). A record is 104 (v104-105), 108 (v106-107), 112 (v108-109) or 116 (v110) bytes in the file. Fields are read sequentially from the stream:

<!-- generated: struct:t3WaterWaveRecord -->
```c
struct t3WaterWaveRecord {              // 116 bytes (0x74)
    /* +0x00 */ char             name[32];           // water state name, 32 bytes, null-terminated
    /* +0x20 */ float            height;             // water state height
    /* +0x24 */ float            color[4];           // water state color, 4 floats
    /* +0x34 */ float            color_falloff;
    /* +0x38 */ float            caustics_falloff;   // caustics falloff; stored from version 108, 0 for older files
    /* +0x3C */ float            specularity;
    /* +0x40 */ float            specular_scaler;
    /* +0x44 */ float            uv_rate[4];         // UV rate, 4 floats
    /* +0x54 */ float            uv_rotate;          // UV rotation
    /* +0x58 */ float            mesh_roughness;     // mesh roughness; 1.0 below version 106; versions 106-109 store one value for mesh and texture roughness
    /* +0x5C */ float            texture_roughness;  // texture roughness; 1.0 below version 106; its own stored value from version 110
    /* +0x60 */ float            reflection_distortion;
    /* +0x64 */ float            refraction_distortion;
    /* +0x68 */ float            shadow_distortion;
    /* +0x6C */ float            min_reflection;     // minimum reflection
    /* +0x70 */ float            reflectivity_power;
};
```
<!-- /generated: struct:t3WaterWaveRecord -->

### Roughness Version History (mesh_roughness at +0x58, texture_roughness at +0x5C; earlier called UV scale)

| Version | mesh_roughness (+0x58) | texture_roughness (+0x5C) |
|---------|-------------------|-------------------|
| 104–105 | default 1.0f | default 1.0f |
| 106–109 | read 4B → set **both** to the same value | (same value) |
| 110+ | read 4B → mesh only | read separate 4B → texture |

The defaults `mesh_roughness = texture_roughness = 1.0f` (`0x3F800000`) are set before the version-conditional reads override them.

### caustics_falloff Version History (+0x38)

| Version | caustics_falloff (+0x38) |
|---------|-----------------|
| < 108 | Set to 0 (not read from stream) |
| ≥ 108 | Read 4 bytes from stream |

## Wave Entry (112 bytes in memory)

Global wave entries are stored in a dynamic array. Stride 112 bytes. Each entry consists of:

| Offset | Size | Field |
|--------|------|-------|
| +0x00 | 8 | (runtime object header; not part of the file) |
| +0x08 | 88 | SSOString80 (wave name, 40-byte read) |
| +0x60 | 16 | data (4 × float, read as 16 bytes) |

## Version Matrix

| Feature | v104 | v105 | v106 | v107 | v108 | v109 | v110 |
|---------|------|------|------|------|------|------|------|
| Base format | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| is_lava | — | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| One roughness value for both | — | — | ✓ | ✓ | ✓ | ✓ | — |
| 2 extra body strings | — | — | — | ✓ | ✓ | ✓ | — |
| caustics_falloff in WaveRecord | — | — | — | — | ✓ | ✓ | ✓ |
| Variable string array | — | — | — | — | — | ✓ | — |
| Two roughness values | — | — | — | — | — | — | ✓ |

Version gates in the reader code:
- `version >= 0x69` (105): is_lava
- `(version - 0x6A) <= 3` (106–109): one roughness value for both
- `(version - 0x6B) <= 2` (107–109): 2 extra body strings
- `version >= 0x6C` (108): caustics_falloff in wave records
- `version == 0x6D` (109): variable string array per body
- `version >= 0x6E` (110): separate mesh_roughness / texture_roughness

## Functions

Client functions, build 5.0.15.96921. The first parameter of the reader is the whole load-time container.

<!-- generated: functions:t3water -->
| Prototype | Purpose |
|---|---|
| `bool t3Water_Read(CTerrain3 * terrain, const PathView * base_path)` | Reads the water bodies, their wave records and the wave entries; false for a missing file, a bad header or more than 1000 wave records in a body. |
| `t3WaterWaveRecord * t3WaterWaveRecord_InitDefault(t3WaterWaveRecord * self, const char * name, float height)` | Fills a wave record with the client's default state (color, falloffs, roughness, distortions). |
<!-- /generated: functions:t3water -->

## Terrain Loading Context

Loaded as **step 7** (final) of the terrain pipeline by the terrain data loader. The explicit `"t3Water"` string is used for VFS path construction.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
