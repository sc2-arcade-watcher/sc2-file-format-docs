# t3FluffDoodad File Format

Binary terrain decorative prop placement file stored inside SC2Map/SC2Mod archives. Contains cell positions for procedurally-placed "fluff" decorations (grass tufts, pebbles, debris). Loaded as step 5 of the terrain pipeline by the `t3FluffDoodad` reader.

## On-Disk Format

### Header (24 bytes)

<!-- generated: struct:t3FluffDoodadHeader -->
```c
struct t3FluffDoodadHeader {            // 24 bytes (0x18)
    /* +0x00 */ uint32_t         magic;        // 'DLFT' (0x54464C44)
    /* +0x04 */ uint32_t         version;      // 101, 102 or 103; each has its own entry layout
    /* +0x08 */ uint8_t          padding[16];  // read with the header, not used; written as zeros
};
```
<!-- /generated: struct:t3FluffDoodadHeader -->

<!-- generated: bytes:t3FluffDoodadHeader -->
<img src="img/bytes/t3FluffDoodadHeader.svg" alt="Byte map of t3FluffDoodadHeader">

<!-- /generated: bytes:t3FluffDoodadHeader -->

### Validation Rules

The reader enforces:

1. `magic == 0x54464C44` ("DLFT" in little-endian byte order)
2. `version` must be exactly 101, 102, or 103 — each has a separate code path

### Version 101 — Legacy Group Format

Version 101 fills the same flat array of 12-byte entries as 102 and 103; no groups or tiles are built. Each entry stores names that are read and thrown away.

| Offset | Type | Field |
|--------|------|-------|
| 24 | uint32 | entry_count |
| 28+ | per-entry data (see below) |

Per entry (v101):

| Order | Type | Field |
|-------|------|-------|
| 1 | int32 | pos_x |
| 2 | int32 | pos_y |
| 3 | uint32 | skipped |
| 4-7 | string x 4 | read and discarded (null-terminated, at most 79 characters each) |
| 8-11 | int32 x 4 | skipped |

Version 101 stores no flag byte; the entry gets flag 0.

### Version 102 — Flat Position-Only Format

Simplified format dropping names, textures, and flags:

| Offset | Type | Field |
|--------|------|-------|
| 24 | uint32 | entry_count |
| 28+ | per-entry: 2 × int32 (8 bytes each) |

Per entry: reads `pos_x` (int32) and `pos_y` (int32). The `flag` field is set to 0.

On-disk entry size: 8 bytes.

### Version 103 — Flat Position + Flag Format

Adds a per-entry flag byte to the v102 layout:

| Offset | Type | Field |
|--------|------|-------|
| 24 | uint32 | entry_count |
| 28+ | per-entry: 2 × int32 + 1 × uint8 (9 bytes each) |

Per entry: reads `pos_x` (int32), `pos_y` (int32), and `flag` (uint8).

On-disk entry size: 9 bytes.

### Read Order

Every read in file order, as the header `include/sc2/format/t3_fluff_doodad.hpp` does it. Checked on real files: version 103; other versions follow the client's reader.

<!-- generated: stream:t3_fluff_doodad -->
**T3FluffDoodad**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3FluffDoodadHeader` |  | all |  |
| `entry_count` | `u32` |  | all |  |
| `entries` | `T3FluffDoodadFileEntry` | entry_count | all |  |

**T3FluffDoodadFileEntry**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `pos_x` | `i32` |  | all |  |
| `pos_y` | `i32` |  | all |  |
|  | `u32` |  | up to 101 | read and ignored |
|  | `strz` | 4 | up to 101 | capped at `80`; read and ignored |
|  | `u32` | 4 | up to 101 | read and ignored |
| `flag` | `u8` |  | 103+ | otherwise `0` |
<!-- /generated: stream:t3_fluff_doodad -->

## In-Memory Struct

### t3FluffDoodadEntry (12 bytes)

Used by all three versions. Stored in a flat dynamic array with 12-byte stride.

<!-- generated: struct:t3FluffDoodadEntry -->
```c
struct t3FluffDoodadEntry {             // 12 bytes (0xC)
    /* +0x00 */ int32_t          pos_x;  // cell X coordinate (unverified)
    /* +0x04 */ int32_t          pos_y;  // cell Y coordinate (unverified)
    /* +0x08 */ int32_t          flag;   // byte read from the file in version 103; 0 for versions 101 and 102
};
```
<!-- /generated: struct:t3FluffDoodadEntry -->

Version 101 uses the same 12-byte entry.

### Array Descriptor

The entry array uses the same `{count, pad, capacity, grow_factor, ptr}` 24-byte descriptor pattern as other terrain arrays. Entries are appended with a dynamic array insert and the array is trimmed to the final count.

## Version Evolution

| Aspect | v101 | v102 | v103 |
|--------|------|------|------|
| Entry struct | 12 B flat | 12 B flat | 12 B flat |
| Per-entry names | No | No | No |
| Texture strings | 4 per entry, discarded | None | None |
| Flag byte | No (always 0) | No (always 0) | Yes (uint8) |
| Skipped 4-byte values | 5 per entry | None | None |
| Array management | same flat array | same flat array | same flat array |

Version 102 dropped the 4 strings and the 5 unused integers of version 101; version 103 added the flag byte. No version used groups.

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. The array elements are `t3FluffDoodadEntry`; the file name is the string that follows the array in the container.

<!-- generated: functions:t3fluffdoodad -->
| Prototype | Purpose |
|---|---|
| `bool t3FluffDoodad_Read(DynArray * entries, const PathView * base_path)` | Reads versions 101, 102 and 103 into 12-byte entries; always returns true. |
| `bool t3FluffDoodad_Write(const DynArray * entries, const PathView * base_path)` | Editor: Writes version 103: count, then x, y and one flag byte per entry. |
<!-- /generated: functions:t3fluffdoodad -->

## Terrain Loading Context

Loaded as **step 5** of the terrain pipeline by the terrain data loader.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
