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

The magic `0x73656463` is validated on read; a mismatch fails the read immediately. If the caller expects a specific type tag, a tag mismatch also fails.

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

Readers map the FourCC back to a ComponentType index (0-14) with the same 15-way switch used by ComponentList.

## Read order

<!-- generated: stream:version_file -->
**VersionFile**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `magic` | `u32` |  | all |  |
| `type_tag` | `u32` |  | all | FourCC of the component type |
| `format_version` | `u32` |  | all |  |
| `build_number` | `u32` |  | all |  |
| `major_version` | `u32` |  | all |  |
| `minor_version` | `u32` |  | all |  |
| `patch_version` | `u32` |  | 1+ | otherwise `0` |
| `build_number_2` | `u32` |  | 2+ | otherwise `0` |
| `entry_count` | `u32` |  | all |  |
| `timestamp` | `u32` |  | all | Unix time |
| `terminal` | `u32` |  (at most 1000000) | all |  |
<!-- /generated: stream:version_file -->

Taken from the reader of the map editor; the reader of the game client was not found. Checked on real files: versions 0, 1 and 2.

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
| 0x18 | 4 | u32 | `entry_count` | Data entry count |
| 0x1C | 4 | u32 | `timestamp` | Unix timestamp (32-bit) |
| 0x20 | 4 | u32 | `terminal` | Validated in range [0, max]. Observed: `0`. |

Not present in v0: `patch_version`, `build_number_2`.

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
| 0x1C | 4 | u32 | `build_number_2` | Second build number (added in v2). Identical to `build_number` in 99.5% of samples; compared when the first numbers are equal. |
| 0x20 | 4 | u32 | `entry_count` | Data entry count |
| 0x24 | 4 | u32 | `timestamp` | Unix timestamp |
| 0x28 | 4 | u32 | `terminal` | Almost always `1` |

## Serialization Order

The format_version is written first, then the version fields in an order that differs from the in-memory layout. The format_version is consumed locally to gate subsequent fields and is not stored in the data struct:

```
Stream order:          format_version → build → major → minor → [patch if v≥1] → [build2 if v≥2]
In-memory struct:      [0]=entry_count  [1]=build  [2]=build2  [3]=major  [4]=minor  [5]=patch
```

After the version tuple come `entry_count`, then `timestamp`, then the `terminal` field. The terminal is validated against a range [min, max]; the archive reader uses [0, 1000000]. The writer emits format_version 2. A reader returns success on completion and records the terminal value.

## In-Memory Structure

<!-- generated: struct:VersionFileData -->
```c
struct VersionFileData {                // 32 bytes (0x20)
    /* +0x00 */ uint32_t         entry_count;     // number of data entries; the totals of all components are added up
    /* +0x04 */ uint32_t         build_number;    // first number after the format version; the main key when versions are compared
    /* +0x08 */ uint32_t         build_number_2;  // stored from format version 2; compared when the first build numbers are equal
    /* +0x0C */ uint32_t         major_version;   // follows the first build number in the file
    /* +0x10 */ uint32_t         minor_version;   // follows the major version in the file
    /* +0x14 */ uint32_t         patch_version;   // stored from format version 1
    /* +0x18 */ uint32_t         terminal;        // last value of the file; must lie in the range that the reading component accepts
    /* +0x1C */ uint32_t         timestamp;       // readers of several components keep the largest value
};
```
<!-- /generated: struct:VersionFileData -->

The record has <!-- generated: size:VersionFileData -->32<!-- /generated: size:VersionFileData --> bytes. `build_number_2` and `patch_version` are 0 when the file does not store them. The `terminal` value is validated, kept on the stream object (at stream offset +80) and copied to +0x18. The `format_version` field is not stored: it is consumed locally to gate the v1/v2 fields.

## Consumers

- **Maximum timestamp**: iterates a 3-entry table of component type indices `{10 (Objects, `plob`), 11 (Regions, `regi`), 12 (Triggers)}`, builds `<name>.version` for each, reads it, and accumulates the maximum timestamp.
- **Three-way consolidation**: reads three version files, checks that all have matching type tags, and writes a combined record: the maximum of entry count, terminal value and timestamp, each on its own, and the version tuple of the file with the highest build numbers.
- **Totals**: reads the files of all 15 component types, skips missing ones, and combines them: the sum of the entry counts, the version tuple of the file with the highest build numbers, and the highest timestamp.

## Functions

Editor functions, build 5.0.15.96921. No reader of these files was found in the game client. The stream type is described in [archive-system.md](archive-system.md#stream-functions).

<!-- generated: functions:version-file -->
| Prototype | Purpose |
|---|---|
| `bool VersionFile_Serialize(StreamContext * stream, int32_t type_tag, VersionFileData * data, uint32_t terminal_max, uint32_t terminal_min, uint32_t * out_tag)` | Editor: Reads or writes a whole .version file. A `type_tag` of -1 accepts every tag; `out_tag` may be null; a writer stores `terminal_max` as the terminal. |
| `void VersionFile_SerializeVersion(StreamContext * stream, uint32_t * build_number)` | Editor: Reads or writes the format version and the version numbers; writes format 2. `build_number` points at that member of VersionFileData, and the function uses the five members from there on. |
| `bool VersionFile_SerializeTerminal(StreamContext * stream, uint32_t max, uint32_t min)` | Editor: Reads or writes the last value; true if it lies between `min` and `max`, both included. The value is kept in the stream object of .version files. |
| `bool VersionFile_SerializeForType(StreamContext * stream, ComponentType type, const VersionFileData * data)` | Editor: Writes a .version file for a component type from a copy of `data`, with 0 as the terminal. |
| `uint32_t VersionFile_Read(const PathView * path, VersionFileData * data, ReaderSlot * archive, int32_t * out_type)` | Editor: Reads a .version file with any type tag; the terminal must be 0 to 1000000. `out_type` may be null and receives the ComponentType or -1. |
| `uint32_t VersionFile_ReadTotals(ReaderSlot * archive, uint32_t * totals)` | Editor: Reads the .version files of all 15 component types and skips missing ones. `totals` receives 7 values: the sum of the entry counts, the version numbers of the file with the highest build pair, and the highest timestamp. |
| `uint32_t ComponentType_ToFourCC(ComponentType type)` | Editor: Maps a component type to its FourCC; 0 for other values. |
<!-- /generated: functions:version-file -->

## Relationship to ComponentList

The `.version` file system and [ComponentList](component-list.md) share the same ComponentType FourCC codes and index-to-FourCC conversion (index 0-14 to a big-endian FourCC integer). For each `<DataComponent>` entry in the ComponentList, there may be a corresponding `<name>.version` file. The version file path is the component name (e.g. `"GameData"`) plus the `.version` extension (extension index 0x1D = 29 in the engine's path extension table).
