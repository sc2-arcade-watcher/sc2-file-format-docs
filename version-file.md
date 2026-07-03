# Version File (.version)

Binary file stored as `<ComponentName>.version` (e.g. `GameData.version`, `MapInfo.version`) inside SC2 archives. Contains build metadata: SC2 build number, version tuple, data entry count, and timestamp. Each versioned component in a ComponentList has a companion `.version` file.

Format spec cross-validated against 1,952 deduplicated sample files across 11 asset types and 3 format versions.

## Binary Format

Sequential binary layout, little-endian. Fixed-size struct of `uint32` fields — no variable-length data.

File sizes: **v0 = 36 bytes**, **v1 = 40 bytes**, **v2 = 44 bytes**.

### Magic and Type Tag

| Offset | Size | Type | Field | Value |
|--------|------|------|-------|-------|
| 0x00 | 4 | char[4] | `magic` | Always `cdes` (bytes `63 64 65 73`, u32 `0x73656463`). |
| 0x04 | 4 | char[4] | `type_tag` | ComponentType FourCC, little-endian (same codes as ComponentList). |

The magic `0x73656463` is validated by `VersionFile__Serialize` — if the magic doesn't match on read, the function returns failure immediately.

### Type Tags

Uses the same 15 FourCC codes as ComponentList. The 11 types observed in `.version` files:

| Asset Name | FourCC | Bytes (hex) | ComponentType Index |
|------------|--------|-------------|---------------------|
| Attributes | `attr` | `72 74 74 61` | 3 |
| DescIndex | `uiui` | `69 75 69 75` | 5 |
| DocumentInfo | `info` | `6F 66 6E 69` | 0 |
| FontStyles | `font` | `74 6E 6F 66` | 7 |
| GameData | `gada` | `61 64 61 67` | 2 |
| GameText | `text` | `74 78 65 74` | 1 |
| Index (Cutscenes) | `cuts` | `73 74 75 63` | 6 |
| MapInfo | `mapi` | `69 70 61 6D` | 8 |
| Objects | `plob` | `62 6F 6C 70` | 10 |
| Regions | `regi` | `69 67 65 72` | 11 |
| t3Terrain | `terr` | `72 72 65 74` | 9 |

`VersionFile__ReadFromArchive` maps the FourCC back to a ComponentType index via the same 15-way switch used by ComponentList.

## Format Version 0 — 36 bytes

Oldest format. Only one known sample (GameData archive, dated 2010-01-24).

| Offset | Size | Type | Field | Description |
|--------|------|------|-------|-------------|
| 0x00 | 4 | char[4] | `magic` | `cdes` |
| 0x04 | 4 | char[4] | `type_tag` | FourCC |
| 0x08 | 4 | u32 | `format_version` | `0` |
| 0x0C | 4 | u32 | `build_number` | SC2 build number |
| 0x10 | 4 | u32 | `major_version` | Version major |
| 0x14 | 4 | u32 | `minor_version` | Version minor |
| 0x18 | 4 | u32 | `timestamp` | Unix timestamp (32-bit) |
| 0x1C | 4 | u32 | `terminal` | Validated in range [0, max]. Observed: `0`. |

Not present in v0: `patch_version`, `entry_count`, `build_number_2`.

## Format Version 1 — 40 bytes

Wings of Liberty / Heart of the Swarm era (builds 15348–36657).

| Offset | Size | Type | Field | Description |
|--------|------|------|-------|-------------|
| 0x00 | 4 | char[4] | `magic` | `cdes` |
| 0x04 | 4 | char[4] | `type_tag` | FourCC |
| 0x08 | 4 | u32 | `format_version` | `1` |
| 0x0C | 4 | u32 | `build_number` | SC2 build number |
| 0x10 | 4 | u32 | `major_version` | Version major |
| 0x14 | 4 | u32 | `minor_version` | Version minor |
| 0x18 | 4 | u32 | `patch_version` | Version patch (added in v1) |
| 0x1C | 4 | u32 | `entry_count` | Data entry count |
| 0x20 | 4 | u32 | `timestamp` | Unix timestamp |
| 0x24 | 4 | u32 | `terminal` | Almost always `1` |

Not present in v1: `build_number_2`.

## Format Version 2 — 44 bytes

Current format since Legacy of the Void (builds 38215+).

| Offset | Size | Type | Field | Description |
|--------|------|------|-------|-------------|
| 0x00 | 4 | char[4] | `magic` | `cdes` |
| 0x04 | 4 | char[4] | `type_tag` | FourCC |
| 0x08 | 4 | u32 | `format_version` | `2` |
| 0x0C | 4 | u32 | `build_number` | SC2 build number |
| 0x10 | 4 | u32 | `major_version` | Version major |
| 0x14 | 4 | u32 | `minor_version` | Version minor |
| 0x18 | 4 | u32 | `patch_version` | Version patch |
| 0x1C | 4 | u32 | `build_number_2` | Duplicate of `build_number` (added in v2). Identical in 99.5% of samples. |
| 0x20 | 4 | u32 | `entry_count` | Data entry count |
| 0x24 | 4 | u32 | `timestamp` | Unix timestamp |
| 0x28 | 4 | u32 | `terminal` | Almost always `1` |

## Serialization Order (Code)

`VersionFile__SerializeVersionTuple` writes the format_version then the version fields in a non-sequential order relative to the in-memory struct. The format_version is consumed locally to gate subsequent fields — it is NOT stored in the struct:

```
Stream order:          format_version → build → major → minor → [patch if v≥1] → [build2 if v≥2]
In-memory struct:      [0]=entry_count  [1]=build  [2]=build2  [3]=major  [4]=minor  [5]=patch
```

After the version tuple, the serializer writes `entry_count` (struct[0]), then `timestamp` (struct[7]), then the `terminal` field via `VersionFile__SerializeTerminal`. The terminal is validated in range [min, max] (writer uses [0, 1000000]).

## In-Memory Structure

### VersionFileData (32 bytes)

```c
struct VersionFileData {              // 32 bytes
    /* +0x00 */ int  entry_count;      // number of data entries (type-specific)
    /* +0x04 */ int  build_number;     // SC2 build number
    /* +0x08 */ int  build_number_2;   // duplicate build (v2 only, else 0)
    /* +0x0C */ int  major_version;    // version major
    /* +0x10 */ int  minor_version;    // version minor
    /* +0x14 */ int  patch_version;    // version patch (v1+ only, else 0)
    /* +0x18 */ int  bytes_consumed;   // stream position after read (calculated, not from disk)
    /* +0x1C */ int  timestamp;        // Unix timestamp
};
```

The `terminal` field is NOT stored in this struct — it is validated and stored at stream object offset +80 by `VersionFile__SerializeTerminal`.

The `format_version` field is also NOT stored — it is consumed locally by `VersionFile__SerializeVersionTuple` to gate v1/v2 fields.

## Function Signatures

### Core Serialization

```c
char __fastcall VersionFile__Serialize(
    void *stream,           // bidirectional stream (bit 0 of stream[36] = read mode)
    int type_tag_fourcc,    // expected FourCC type tag (-1 = any)
    VersionFileData *data,  // in-memory version data (8 x int32)
    unsigned int max_range, // max value for terminal validation
    unsigned int min_range, // min value for terminal validation
    int *out_tag            // receives actual type_tag from disk (or NULL)
);
// Reads or writes: magic "cdes", type_tag, version tuple (via SerializeVersionTuple),
// entry_count, timestamp, terminal (via SerializeTerminal).
// Sets data->bytes_consumed from stream position after terminal.
// Returns 1 on success, 0 on magic mismatch or tag mismatch.
```

```c
void __fastcall VersionFile__SerializeVersionTuple(
    void *stream,
    int *data_plus_1        // pointer to data->build_number (data + 4)
);
// Serializes format_version (default=2, not stored), then build, major, minor.
// If format>=1: patch. If format>=2: build_number_2.
// Disk order: format_ver, build, major, minor, [patch], [build2].
```

```c
bool __fastcall VersionFile__SerializeTerminal(
    void *stream,
    unsigned int max_val,   // upper bound for validation
    unsigned int min_val    // lower bound for validation
);
// Reads/writes terminal u32, validates in [min_val, max_val].
// Stores value at stream+80. Writer uses max=1000000, min=0.
```

### File-Level Operations

```c
unsigned int __fastcall VersionFile__ReadFromArchive(
    void *path_sv,          // string-view to archive path (e.g. "GameData.version")
    VersionFileData *data,  // receives parsed version data
    void *archive,          // archive/stream context
    int *out_type_index     // receives ComponentType enum index (0-14), or NULL
);
// Full reader: opens file from archive, calls Serialize to read header,
// maps type_tag FourCC back to ComponentType index via 15-way switch.
// Returns 0 on success, error code on failure.
```

```c
unsigned int __fastcall VersionFile__WriteToStream(
    void *stream,
    void *path_sv           // string-view to output path
);
// Writes version data to stream.
```

```c
char __fastcall VersionFile__SerializeForComponent(
    void *component,        // component object (vtable-based)
    void *stream
);
// Wrapper: gets type tag from component vtable[11], range bounds from
// vtable[12]/vtable[1], calls Serialize with data at component+20.
```

```c
char __fastcall VersionFile__SerializeWithTag(
    void *stream,
    unsigned int type_tag,  // FourCC type tag
    VersionFileData *data
);
// Thin wrapper: converts type_tag to FourCC via ComponentType__ToFourCC,
// calls Serialize with range bounds (0, 0) and no output tag.
```

### Consumers

```c
unsigned int __fastcall VersionFile__GetMaxTimestamp(
    int archive_handle,
    unsigned int *out_max   // receives maximum timestamp
);
// Iterates Objects(10)/Regions(11)/Triggers(12) components.
// For each, builds path "<name>.version", reads the version file,
// and accumulates the maximum timestamp.
```

```c
unsigned int __fastcall VersionFile__ConsolidateThree(void *context);
// Reads 3 version files (from context offsets 600/8/304), validates
// all have matching type tags, picks the highest version by comparing
// build numbers and version tuples, writes the winner back to the
// output stream.
```

### Type Conversion

```c
int __fastcall ComponentType__ToFourCC(int type_index);
// Maps ComponentType enum index (0-14) to big-endian FourCC integer.
// Same 15-way switch as ComponentList and VersionFile readers/writers.
```

## Relationship to ComponentList

The `.version` file system and ComponentList share the same ComponentType FourCC codes and conversion functions. For each `<DataComponent>` entry in the ComponentList, there may be a corresponding `<name>.version` file. The version file path is constructed by:

1. `ComponentType__GetNameString(type_index)` → component name (e.g. `"GameData"`)
2. `SSOString__AppendExtension(name, 0x1D)` → appends `.version` extension (extension index 29)

## Data Table

```c
// Array of 3 ComponentType indices used by GetMaxTimestamp:
int g_VersionFile_TimestampTypes[3] = {
    10,  // COMP_PLOB (Objects)
    11,  // COMP_REGI (Regions)
    12   // COMP_TRIG (Triggers)
};
```
