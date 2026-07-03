# t3VertCol File Format

Binary terrain vertex color file stored inside SC2Map/SC2Mod archives. Contains per-entry vertex color data with variable-length sub-data buffers, loaded as step 2 of the terrain pipeline by `t3VertCol__Read`.

## On-Disk Format

### Header (32 bytes)

```c
struct t3VertCol__Header {              // 32 bytes
    /* +0x00 */ uint32  magic;          // 'VTCL' (0x4C435456 LE)
    /* +0x04 */ uint32  version;        // 103 or 104
    /* +0x08 */ uint32  entry_count;    // number of vertex color entries
    /* +0x0C */ uint8   padding[20];    // zeros
};
```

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
| 1 | int32 | texture_index | Index into texture set |
| 2 | int32 | layer_index | Terrain blend layer |
| 3–6 | int32[4] | color_data | 4-component color/weight (16 bytes) |

**Version 104** — adds 2 fields before sub-data:

| Order | Type | Field | Notes |
|-------|------|-------|-------|
| 1 | int32 | texture_index | |
| 2 | int32 | layer_index | |
| 3–6 | int32[4] | color_data | |
| 7 | int32 | enabled_raw | Stored as `(value != 0)` → boolean byte |
| 8 | int32 | blend_mode | |

**Sub-data (both versions):**

After the fixed fields, each entry reads:
1. `uint32 sub_data_size` — byte count for the variable sub-data buffer
2. If `sub_data_size > 0`: bulk read of `sub_data_size` bytes into a heap buffer

The sub-data buffer is resized dynamically — if the new size differs from the existing capacity, the buffer is reallocated via `DynBuffer__InsertBytes`.

### On-Disk Entry Size

- **v103:** `(6 × 4) + 4 + sub_data_size` = 28 + sub_data_size bytes
- **v104:** `(8 × 4) + 4 + sub_data_size` = 36 + sub_data_size bytes

Total file size is not fixed due to variable sub-data per entry.

## In-Memory Structs

### t3VertCol__Entry (56 bytes)

```c
struct t3VertCol__Entry {               // 56 bytes
    /* +0x00 */ uint8   enabled;        // v104: (file_field_7 != 0); v103: 0
    /* +0x01 */ uint8   _pad_01[3];
    /* +0x04 */ int32   texture_index;  // first int32 from file
    /* +0x08 */ int32   layer_index;    // second int32 from file
    /* +0x0C */ int32   color_data[4];  // 4 × int32 color/weight components
    /* +0x1C */ int32   blend_mode;     // v104: file_field_8; v103: 0
    /* +0x20 */ DynBuffer sub_data;     // 24-byte dynamic buffer (see below)
};
```

Note: file order differs from memory layout — `enabled` is read 7th from disk (v104) but stored at +0x00.

### DynBuffer (24 bytes)

Reusable dynamic byte buffer used by sub-data fields across terrain formats.

```c
struct DynBuffer {                      // 24 bytes
    /* +0x00 */ uint32  count;          // current byte count
    /* +0x04 */ uint8   _pad_04[4];
    /* +0x08 */ uint32  capacity;       // allocated capacity
    /* +0x0C */ int32   flags;          // bit 31: allocator selector; bits 0-30: grow hint
    /* +0x10 */ void   *data;           // heap-allocated byte buffer
};
// Default init: count=0, capacity=0, flags=256 (grow hint), data=NULL
```

### t3VertCol__Array (24 bytes)

Array descriptor embedded in the `CTerrain3` struct.

```c
struct t3VertCol__Array {               // 24 bytes
    /* +0x00 */ uint32             count;
    /* +0x04 */ uint8              _pad_04[4];
    /* +0x08 */ uint32             capacity;
    /* +0x0C */ uint32             grow_factor;
    /* +0x10 */ t3VertCol__Entry  *entries;     // heap array, 56 bytes per entry
};
```

## Version Differences

| Aspect | v103 | v104 (0x68+) |
|--------|------|------|
| Fields per entry | 6 int32 | 8 int32 |
| `enabled` byte | Always 0 | `(file_field_7 != 0)` |
| `blend_mode` field | Always 0 | Read from file_field_8 |
| On-disk fixed size | 24 bytes/entry | 32 bytes/entry |

The version gate is `version >= 0x68` (104 decimal), enabling the two extra fields.

## Terrain Loading Context

Loaded as **step 2** of the terrain pipeline by `CTerrain3__LoadTerrainData`. The `t3VertCol__Array` is embedded within the `CTerrain3` struct.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
