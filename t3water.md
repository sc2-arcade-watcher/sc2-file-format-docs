# t3Water File Format

Binary terrain water definition file stored inside SC2Map/SC2Mod archives. Contains water body definitions with per-body wave records and a global wave entry table. The most version-rich terrain format, spanning 7 versions (104–110). Loaded as step 7 (final) of the terrain pipeline by `t3Water__Read`.

## On-Disk Format

### Header (32 bytes)

```c
struct t3Water__Header {                // 32 bytes
    /* +0x00 */ uint32  magic;          // 'WATR' (0x52544157 LE)
    /* +0x04 */ uint32  version;        // 104–110
    /* +0x08 */ uint32  wave_entry_count; // global wave entries (section 2)
    /* +0x0C */ uint32  body_count;     // water body count (section 1)
    /* +0x10 */ uint8   padding[16];    // zeros
};
```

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
│   │   ├── 40-byte name string #2 (texture/material)
│   │   ├── [v107-109] 2 × 40-byte extra strings
│   │   ├── 1 byte flag (body_flag_a)
│   │   ├── [v105+] 1 byte flag (body_flag_b)
│   │   ├── [v109] uint32 extra_string_count + N × 40-byte strings
│   │   ├── uint32 wave_count
│   │   ├── WaveRecord[wave_count]  (variable per version)
│   │   ├── Body-level wave params (same field layout as WaveRecord)
│   │   └── 3 × int32 footer fields
│   └── Body N ...
└── Section 2: Wave Entries (wave_entry_count × 56 B)
    ├── WaveEntry 0: 40-byte name + 16-byte data
    └── WaveEntry N ...
```

## Water Body (368 bytes in memory)

Each body occupies 368 bytes. The body DynArray descriptor is at `CTerrain3 + 4584` (`+0x11E8`); the data pointer at `+4600` dereferences to the body array base. Key fields mapped from the reader:

```c
// Body at base = *(CTerrain3 + 4600) + 368 * body_index
// +0x08  (8):   SSOString name_1 (40-byte read via SSOString__Assign)
// +0x60  (96):  SSOString name_2 (40-byte read via SSOString__Assign)
// +0xB8  (184): uint8 body_flag_a (all versions)
// +0xB9  (185): uint8 body_flag_b (v105+ only)
// +0xD0  (208): uint32 wave_count (per-body, max 1000)
// +0xE0  (224): t3Water__WaveRecord *wave_records (116 B stride)
// +0xE8  (232): body-level wave params (same layout as WaveRecord, inline 124 B)
//               32B base + subsequent fields matching WaveRecord offsets
// +0x15C (348): int32 footer_field_1
// +0x160 (352): int32 footer_field_2
// +0x164 (356): int32 footer_field_3
```

## Wave Record (116 bytes)

Per-body wave records at `body + 224`, stride 116 bytes. Fields are read sequentially by `StreamReader__Read`:

```c
struct t3Water__WaveRecord {            // 116 bytes
    /* +0x00 */ char    base_data[32];  // 8 × float (position/direction/extent)
    /* +0x20 */ int32   field_20;       // 4 B
    /* +0x24 */ char    field_24[16];   // 4 × float (RGBA or bounds)
    /* +0x34 */ int32   field_34;       // 4 B
    /* +0x38 */ int32   field_38;       // v108+: read from stream; v<108: 0
    /* +0x3C */ int32   field_3C;       // 4 B
    /* +0x40 */ int32   field_40;       // 4 B
    /* +0x44 */ char    field_44[16];   // 4 × float
    /* +0x54 */ int32   field_54;       // 4 B
    /* +0x58 */ float   uv_scale_u;    // default 1.0f; see version notes
    /* +0x5C */ float   uv_scale_v;    // default 1.0f; see version notes
    /* +0x60 */ int32   field_60;       // 4 B
    /* +0x64 */ int32   field_64;       // 4 B
    /* +0x68 */ int32   field_68;       // 4 B
    /* +0x6C */ int32   field_6C;       // 4 B
    /* +0x70 */ int32   field_70;       // 4 B
};
```

### UV Scale Version History

| Version | uv_scale_u (+0x58) | uv_scale_v (+0x5C) |
|---------|-------------------|-------------------|
| 104–105 | default 1.0f | default 1.0f |
| 106–109 | read 4B → set **both** u and v to same value | (same as u) |
| 110+ | read 4B → u only | read separate 4B → v |

The defaults `uv_scale_u = uv_scale_v = 1.0f` (`0x3F800000`) are set before the version-conditional reads override them.

### field_38 Version History

| Version | field_38 (+0x38) |
|---------|-----------------|
| < 108 | Set to 0 (not read from stream) |
| ≥ 108 | Read 4 bytes from stream |

## Wave Entry (112 bytes in memory)

Global wave entries stored in a DynArray at `CTerrain3 + 4608` (`+0x1200`); the data pointer at `+4624` dereferences to the entry array base. Stride 112 bytes. Each entry has a vtable pointer at +0 and consists of:

| Offset | Size | Field |
|--------|------|-------|
| +0x00 | 8 | vtable pointer |
| +0x08 | 88 | SSOString80 (wave name, 40-byte read) |
| +0x60 | 16 | data (4 × float, read as 16 bytes) |

## Version Matrix

| Feature | v104 | v105 | v106 | v107 | v108 | v109 | v110 |
|---------|------|------|------|------|------|------|------|
| Base format | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| body_flag_b | — | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Combined UV scale | — | — | ✓ | ✓ | ✓ | ✓ | — |
| 2 extra body strings | — | — | — | ✓ | ✓ | ✓ | — |
| field_38 in WaveRecord | — | — | — | — | ✓ | ✓ | ✓ |
| Variable string array | — | — | — | — | — | ✓ | — |
| Split UV scale (u/v) | — | — | — | — | — | — | ✓ |

Version gates in the reader code:
- `version >= 0x69` (105): body_flag_b
- `(version - 0x6A) <= 3` (106–109): combined UV scale
- `(version - 0x6B) <= 2` (107–109): 2 extra body strings
- `version >= 0x6C` (108): field_38 in wave records
- `version == 0x6D` (109): variable string array per body
- `version >= 0x6E` (110): separate uv_scale_u / uv_scale_v

## Terrain Loading Context

Loaded as **step 7** (final) of the terrain pipeline by `CTerrain3__LoadTerrainData`. The body DynArray is at `CTerrain3 + 4584` (`+0x11E8`, data ptr at `+4600`); the wave entry DynArray is at `CTerrain3 + 4608` (`+0x1200`, data ptr at `+4624`). The explicit `"t3Water"` string is used for VFS path construction.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
