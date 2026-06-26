# SC2 Version Binary Format Specification

This document describes the binary format of `.version` files found inside StarCraft 2 map (`.SC2Map`) and mod (`.SC2Mod`) archives. Each versioned asset (GameData, GameText, MapInfo, etc.) has an accompanying `.version` file that stores version metadata: the SC2 build number, version tuple, creation timestamp, and an entry count.

All multi-byte integer values are **little-endian**. The format is a fixed-size struct of `uint32` fields — there is no variable-length data.

## Status

This spec is based on empirical analysis of 1,952 deduplicated sample files across 11 asset types and 3 format versions (v0–v2). All fields are confirmed through cross-validation with known SC2 build numbers, version tuples, and timestamps spanning SC2 Beta (2010) through patch 5.0.15 (2026).

**Confirmed**: All fields. The format is fully understood.
**Known anomalies**: 1 CRLF-corrupted file (45 bytes), 8 zero-build v2 files (transitional), 8 files with `terminal=0`.

## Overview

```
┌──────────────────────────────────┐
│  Magic (4 bytes)                 │  "cdes" (constant)
│  Type Tag (4 bytes)              │  Little-endian FourCC asset type
│  Format Version (u32)            │  0, 1, or 2
├──────────────────────────────────┤
│  Build Number (u32)              │
│  Major Version (u32)             │
│  Minor Version (u32)             │
│  Patch Version (u32)             │
├──────────────────────────────────┤
│  Build Number 2 (u32)            │  v2 only
├──────────────────────────────────┤
│  Entry Count (u32)               │  v1+ only
│  Timestamp (u32)                 │  Unix timestamp
│  Terminal (u32)                  │  Almost always 1
└──────────────────────────────────┘
```

File sizes: **v0 = 36 bytes**, **v1 = 40 bytes**, **v2 = 44 bytes**.

## FourCC Convention

The file uses Blizzard's standard **little-endian FourCC** encoding. The 4-byte magic is `cdes`, which reads as `sedc` reversed — the meaning is unclear but it is constant across all files and types. The type tag at offset +4 identifies the asset class using the same byte-reversal convention.

## Magic

| Bytes (hex)      | Stored as | Description           |
|------------------|-----------|-----------------------|
| `63 64 65 73`    | `cdes`    | Universal magic bytes |

## Type Tags

| Asset Type   | Bytes (hex)      | Stored as | Canonical (reversed) |
|--------------|------------------|-----------|----------------------|
| Attributes   | `72 74 74 61`    | `rtta`    | `attr`               |
| DescIndex    | `69 75 69 75`    | `iuiu`    | `uiui`               |
| DocumentInfo | `6F 66 6E 69`    | `ofni`    | `info`               |
| FontStyles   | `74 6E 6F 66`    | `tnof`    | `font`               |
| GameData     | `61 64 61 67`    | `adag`    | `gada`               |
| GameText     | `74 78 65 74`    | `txet`    | `text`               |
| Index        | `73 74 75 63`    | `stuc`    | `cuts`               |
| MapInfo      | `69 70 61 6D`    | `ipam`    | `mapi`               |
| Objects      | `62 6F 6C 70`    | `bolp`    | `plob`               |
| Regions      | `69 67 65 72`    | `iger`    | `regi`               |
| t3Terrain    | `72 72 65 74`    | `rret`    | `terr`               |

## Format Versions

The `format_version` field at offset +8 determines the file structure and size.

### Version Distribution (1,952-file corpus)

| Format Version | File Size | Count | SC2 Era               |
|----------------|-----------|-------|-----------------------|
| 0              | 36 bytes  | 1     | SC2 Beta (~2010)      |
| 1              | 40 bytes  | 227   | WoL/HotS (2010–2015)  |
| 2              | 44 bytes  | 1,723 | LotV+ (2015–present)  |

One additional file is 45 bytes due to CRLF corruption (see Anomalies).

## Format Version 0 — 36 bytes

The oldest observed format. Only one known sample (GameData, build 13636, dated 2010-01-24).

| Offset | Size | Type   | Field            | Description |
|--------|------|--------|------------------|-------------|
| 0x00   | 4    | char[4]| `magic`          | Always `cdes`. |
| 0x04   | 4    | char[4]| `type_tag`       | Asset type FourCC (see Type Tags table). |
| 0x08   | 4    | u32    | `format_version` | `0`. |
| 0x0C   | 4    | u32    | `build_number`   | SC2 internal build number. |
| 0x10   | 4    | u32    | `major_version`  | SC2 major version (observed: 0). |
| 0x14   | 4    | u32    | `minor_version`  | SC2 minor version (observed: 1). |
| 0x18   | 4    | u32    | `patch_version`  | SC2 patch version (observed: 4). |
| 0x1C   | 4    | u32    | `timestamp`      | Unix timestamp (32-bit). |
| 0x20   | 4    | u32    | `terminal`       | Observed: `0`. |

**Not present in v0**: `entry_count`, `build_number_2`.

## Format Version 1 — 40 bytes

Used during the Wings of Liberty and Heart of the Swarm eras (2010–2015). Build numbers range from 15348 to 36657.

| Offset | Size | Type   | Field            | Description |
|--------|------|--------|------------------|-------------|
| 0x00   | 4    | char[4]| `magic`          | Always `cdes`. |
| 0x04   | 4    | char[4]| `type_tag`       | Asset type FourCC (see Type Tags table). |
| 0x08   | 4    | u32    | `format_version` | `1`. |
| 0x0C   | 4    | u32    | `build_number`   | SC2 internal build number. |
| 0x10   | 4    | u32    | `major_version`  | SC2 major version (observed: 0, 1, 2). |
| 0x14   | 4    | u32    | `minor_version`  | SC2 minor version. |
| 0x18   | 4    | u32    | `patch_version`  | SC2 patch version. |
| 0x1C   | 4    | u32    | `entry_count`    | Number of data entries (type-specific). |
| 0x20   | 4    | u32    | `timestamp`      | Unix timestamp (32-bit). |
| 0x24   | 4    | u32    | `terminal`       | Almost always `1`. Two files have `0`. |

**Not present in v1**: `build_number_2`.

## Format Version 2 — 44 bytes

The current and dominant format, used since Legacy of the Void (2015). Build numbers range from 38215 to 96883.

| Offset | Size | Type   | Field            | Description |
|--------|------|--------|------------------|-------------|
| 0x00   | 4    | char[4]| `magic`          | Always `cdes`. |
| 0x04   | 4    | char[4]| `type_tag`       | Asset type FourCC (see Type Tags table). |
| 0x08   | 4    | u32    | `format_version` | `2`. |
| 0x0C   | 4    | u32    | `build_number`   | SC2 internal build number. |
| 0x10   | 4    | u32    | `major_version`  | SC2 major version (observed: 3, 4, 5). |
| 0x14   | 4    | u32    | `minor_version`  | SC2 minor version (observed: 0–98). |
| 0x18   | 4    | u32    | `patch_version`  | SC2 patch version (observed: 0–15). |
| 0x1C   | 4    | u32    | `build_number_2` | Duplicate of `build_number`. Identical in 99.5% of files. |
| 0x20   | 4    | u32    | `entry_count`    | Number of data entries (type-specific). |
| 0x24   | 4    | u32    | `timestamp`      | Unix timestamp (32-bit). |
| 0x28   | 4    | u32    | `terminal`       | Almost always `1`. Six files have `0`. |

### build_number vs build_number_2

In 1,715 of 1,723 v2 files, `build_number` (offset 0x0C) and `build_number_2` (offset 0x1C) are identical. In the remaining 8 files, `build_number` through `patch_version` (offsets 0x0C–0x18) are all zero, while `build_number_2` contains the actual non-zero build number. These 8 files date from mid-2016 and appear to be a transitional artifact.

## Field Semantics

### build_number

The SC2 internal build number. This is a monotonically increasing integer tied to SC2 client releases. Known landmarks:

| Build  | SC2 Version | Date       |
|--------|-------------|------------|
| 13636  | 0.1.4       | 2010-01    |
| 15348  | 0.20.0      | 2010-05    |
| 38215  | 3.0.0       | 2015-10    |
| 59587  | 4.0.0       | 2017-11    |
| 81009  | 5.0.0       | 2020-08    |
| 96883  | 5.0.15      | 2026-06    |

### major_version / minor_version / patch_version

These form the SC2 version tuple `{major}.{minor}.{patch}`. Examples: `2.0.11`, `3.19.1`, `4.12.0`, `5.0.13`.

### entry_count

A type-specific count of data records/entries in the associated asset file. Varies significantly by type:

| Type         | Observed range |
|--------------|----------------|
| Attributes   | 1–28           |
| DescIndex    | 1–408          |
| DocumentInfo | 1–59           |
| FontStyles   | 1–91           |
| GameData     | 1–5,007        |
| GameText     | 1–941          |
| Index        | 1–846          |
| MapInfo      | 1–495          |
| Objects      | 1–648          |
| Regions      | 1–132          |
| t3Terrain    | 1–557          |

### timestamp

32-bit Unix timestamp (seconds since 1970-01-01 UTC). Represents when the version snapshot was created. Range in corpus: 2010-01-24 to 2026-06-12.

### terminal

An end-of-record marker. Value `1` in the vast majority of files. Eight files across all format versions have value `0`; these appear in older builds and may represent incomplete or special-case version records.

## Implementation Notes

### Reading

1. Read 8 bytes: verify magic is `cdes`, extract `type_tag`.
2. Read `format_version` (u32 at offset +8).
3. Validate file size: v0=36, v1=40, v2=44.
4. Read remaining fields according to format version layout.
5. Reverse `type_tag` bytes to get canonical asset type name.
6. Convert `timestamp` from Unix epoch to datetime.

### Writing

1. Write `cdes` magic.
2. Write `type_tag` as reversed ASCII bytes of the canonical name.
3. Write `format_version` (recommend v2 for new files).
4. Write all fields in order per the format version table.
5. Set `build_number_2 = build_number` for v2.
6. Set `terminal = 1`.
