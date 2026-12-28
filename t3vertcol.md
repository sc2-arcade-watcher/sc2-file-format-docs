# t3VertCol File Format

Binary terrain vertex color file stored inside SC2Map/SC2Mod archives. Contains per-entry vertex color data with variable-length sub-data buffers, loaded as step 2 of the terrain pipeline by the `t3VertCol` reader.

## On-Disk Format

### Header (32 bytes)

<!-- generated: struct:t3VertColHeader -->
```c
struct t3VertColHeader {                // 32 bytes (0x20)
    /* +0x00 */ uint32_t         magic;        // 'VTCL' (0x4C435456)
    /* +0x04 */ uint32_t         version;      // 103 or 104
    /* +0x08 */ uint32_t         entry_count;  // number of entries that follow
    /* +0x0C */ char             _pad[20];     // read with the header, not used; written as zeros
};
```
<!-- /generated: struct:t3VertColHeader -->

<!-- generated: bytes:t3VertColHeader -->
<img src="img/bytes/t3VertColHeader.svg" alt="Byte map of t3VertColHeader">

<!-- /generated: bytes:t3VertColHeader -->

### Validation Rules

The reader enforces:

1. `magic == 0x4C435456` ("VTCL" in ASCII, little-endian)
2. `(version - 103) <= 1` — accepts exactly 103 or 104

No dimension validation — entry count is taken directly from the header.

### Per-Entry Data (variable size per version)

Immediately follows the header. `entry_count` entries read sequentially from the stream. Fields are read as individual int32 values (not as a bulk struct read).

**Version 103** — 6 fixed fields + sub-data:

| Order | Type | Field | Notes |
|-------|------|-------|-------|
| 1 | int32 | texture_index | Number that the terrain patch reports itself; 0 for patches of the height grid |
| 2 | int32 | layer_index | Kind of the patch, one bit: 1 = patch of the height grid |
| 3–6 | float[4] | color_data | Rectangle of the patch in world units: left, bottom, right, top (16 bytes) |

**Version 104** — adds 2 fields before sub-data:

| Order | Type | Field | Notes |
|-------|------|-------|-------|
| 1 | int32 | texture_index | |
| 2 | int32 | layer_index | |
| 3–6 | float[4] | color_data | |
| 7 | int32 | enabled_raw | Stored as `(value != 0)` → boolean byte |
| 8 | int32 | blend_mode | |

**Sub-data (both versions):**

After the fixed fields, each entry reads:
1. `uint32 sub_data_size` — byte count for the variable sub-data buffer
2. If `sub_data_size > 0`: bulk read of `sub_data_size` bytes into a heap buffer

The sub-data buffer is resized to the new size; memory is reallocated only when the new size exceeds the capacity.

### What an entry means

The names of the fields are older than their meaning. An entry stores one byte per vertex for one terrain patch:

- **Finding the patch.** For an entry whose 7th value is 0, the client looks for patches inside the rectangle, with a margin of 0.01. A patch
  belongs to the entry when it fills the same rectangle and `layer_index` has the bit of its kind.
- **Taking the values.** Its number must equal `texture_index` and its vertex count must equal `sub_data_size`. Then each byte is copied
  to its vertex, in order. If one patch does not match, the client drops the stored values and computes the terrain's vertex data again.
- **7th value not 0:** the entry is not matched with a patch; its bytes, `blend_mode` and `texture_index` go into a separate list. No
  local file has such an entry.

Seen in 12 real maps (version 104, 49 529 entries):

| `layer_index` | Entries | Rectangle | Bytes | `texture_index` |
|---|---|---|---|---|
| 1 | 31 044 | always 4 × 4 | always 25, so 5 × 5 vertices | always 0 |
| 2 | 18 383 | mostly 2 × 2 | varies | never 0 |
| 4 | 99 | 6 × 6 to 10 × 10 for most | varies | never 0 |
| 8 | 3 | 6 × 6 to 23.5 × 23.5 | varies | never 0 |

### On-Disk Entry Size

- **v103:** `(6 × 4) + 4 + sub_data_size` = 28 + sub_data_size bytes
- **v104:** `(8 × 4) + 4 + sub_data_size` = 36 + sub_data_size bytes

Total file size is not fixed due to variable sub-data per entry.

### Read Order

Every read in file order, as the header `include/sc2/format/t3_vert_col.hpp` does it. Checked on real files: version 104; other versions follow the client's reader.

<!-- generated: stream:t3_vert_col -->
**T3VertCol**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `header` | `T3VertColHeader` |  | all |  |
| `entries` | `T3VertColFileEntry` | header.entry_count | all |  |

**T3VertColFileEntry**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `texture_index` | `i32` |  | all | number that the terrain patch reports; 0 for patches of the height grid |
| `layer_index` | `i32` |  | all | kind of the patch, one bit; 1 = patch of the height grid |
| `color_data` | `f32` | 4 | all | left, bottom, right, top of the patch in world units |
| `enabled_raw` | `i32` |  | 104+ | otherwise `0` |
| `blend_mode` | `i32` |  | 104+ | otherwise `0` |
| `sub_data_size` | `u32` |  | all |  |
| `sub_data` | `raw` | sub_data_size | all | one byte per vertex of the patch |
<!-- /generated: stream:t3_vert_col -->

## In-Memory Structs

### t3VertColEntry (56 bytes)

<!-- generated: struct:t3VertColEntry -->
```c
struct t3VertColEntry {                 // 56 bytes (0x38)
    /* +0x00 */ uint8_t          enabled;        // true when the 7th stored value is not zero (version 104); false in version 103
    /* +0x01 */ char             _pad[3];
    /* +0x04 */ int32_t          texture_index;  // 1st stored value: must equal a number that the terrain patch reports; 0 for patches of the height grid
    /* +0x08 */ int32_t          layer_index;    // 2nd stored value: one bit for the kind of terrain patch; 1 = patch of the height grid, 2, 4 and 8 also occur
    /* +0x0C */ int32_t          color_data[4];  // 4 floats, kept here as raw 32-bit values: left, bottom, right, top of the patch in world units
    /* +0x1C */ int32_t          blend_mode;     // 8th stored value in version 104; 0 in version 103
    /* +0x20 */ DynBuffer        sub_data;       // one byte per vertex of the patch; in the file a 4-byte size, then that many bytes
};
```
<!-- /generated: struct:t3VertColEntry -->

Note: file order differs from memory layout — `enabled` is read 7th from disk (v104) but stored at +0x00.

### DynBuffer (24 bytes)

Reusable dynamic byte buffer used by sub-data fields across terrain formats.

<!-- generated: struct:DynBuffer -->
```c
struct DynBuffer {                      // 24 bytes (0x18)
    /* +0x00 */ uint32_t         count;     // current length in bytes
    /* +0x04 */ char             _pad[4];
    /* +0x08 */ uint32_t         capacity;  // allocated length in bytes
    /* +0x0C */ int32_t          flags;     // bit 31: which allocator to use; bits 0-30: minimum growth step in bytes
    /* +0x10 */ void *           data;      // heap byte buffer
};
```
<!-- /generated: struct:DynBuffer -->

Default initialization: count 0, capacity 0, flags 256 (the growth step), no data.

### t3VertColArray (24 bytes)

Array descriptor embedded in the terrain container.

<!-- generated: struct:t3VertColArray -->
```c
struct t3VertColArray {                 // 24 bytes (0x18)
    /* +0x00 */ uint32_t         count;
    /* +0x04 */ char             _pad[4];
    /* +0x08 */ uint32_t         capacity;
    /* +0x0C */ uint32_t         grow_factor;
    /* +0x10 */ t3VertColEntry * entries;  // heap array, 56 bytes per entry
};
```
<!-- /generated: struct:t3VertColArray -->

## Version Differences

| Aspect | v103 | v104 (0x68+) |
|--------|------|------|
| Fields per entry | 6 int32 | 8 int32 |
| `enabled` byte | Always 0 | `(file_field_7 != 0)` |
| `blend_mode` field | Always 0 | Read from file_field_8 |
| On-disk fixed size (with the 4-byte sub-data size) | 28 bytes/entry | 36 bytes/entry |

The version gate is `version >= 0x68` (104 decimal), enabling the two extra fields.

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. The entries land in the descriptor that `t3Terrain.xml` fills.

<!-- generated: functions:t3vertcol -->
| Prototype | Purpose |
|---|---|
| `bool t3VertCol_Read(t3HeightMapDesc * desc, const PathView * base_path)` | Reads the entries of version 103 and 104 into the descriptor's array; always returns true. |
| `bool t3VertCol_Write(const t3HeightMapDesc * desc, const PathView * base_path)` | Editor: Writes version 104 entries. |
<!-- /generated: functions:t3vertcol -->

## Terrain Loading Context

Loaded as **step 2** of the terrain pipeline by the terrain data loader.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
