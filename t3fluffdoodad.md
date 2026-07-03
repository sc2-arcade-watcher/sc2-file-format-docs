# t3FluffDoodad File Format

Binary terrain decorative prop placement file stored inside SC2Map/SC2Mod archives. Contains cell positions for procedurally-placed "fluff" decorations (grass tufts, pebbles, debris). Loaded as step 5 of the terrain pipeline by `t3FluffDoodad__Read`.

## On-Disk Format

### Header (24 bytes)

```c
struct t3FluffDoodad__Header {          // 24 bytes
    /* +0x00 */ uint32  magic;          // 'DLFT' (0x54464C44 LE)
    /* +0x04 */ uint32  version;        // 101, 102, or 103
    /* +0x08 */ uint8   padding[16];    // zeros
};
```

### Validation Rules

The reader enforces:

1. `magic == 0x54464C44` ("DLFT" in little-endian byte order)
2. `version` must be exactly 101, 102, or 103 — each has a separate code path

### Version 101 — Legacy Group Format

The oldest format uses the shared group+tile hierarchy (same 120-byte `t3HardTile__Group` / 60-byte `t3HardTile__TileEntry` structs used by t3HardTile):

| Offset | Type | Field |
|--------|------|-------|
| 24 | uint32 | entry_count |
| 28+ | per-entry data (see below) |

Per entry (v101):

| Order | Type | Field |
|-------|------|-------|
| 1 | int32 | pos_x |
| 2 | int32 | pos_y |
| 3 | uint8 | flag (default 0) |
| 4 | string | entry name (SSOString80, via `SSOString__InitWithSize`) |
| 5 | uint32 | skip_count |
| 6–9 | string × 4 | texture/material names (via `StreamReader__ReadString`) |
| 10–13 | int32 × 4 | skipped fields |

After all entries, the group is finalized via `t3HardTile__AppendGroup`, which deep-copies the tile array and name into the 120-byte group struct.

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

## In-Memory Struct

### t3FluffDoodad__Entry (12 bytes)

Used by v102 and v103. Stored in a flat dynamic array with 12-byte stride.

```c
struct t3FluffDoodad__Entry {           // 12 bytes
    /* +0x00 */ int32   pos_x;          // cell X coordinate
    /* +0x04 */ int32   pos_y;          // cell Y coordinate
    /* +0x08 */ int32   flag;           // v103: uint8 flag stored as int32; v102: always 0
};
```

The v101 path uses the shared `t3HardTile__Group` (120 B) and `t3HardTile__TileEntry` (60 B) structs instead — entries are wrapped in a group hierarchy. This legacy path was abandoned in v102 which moved to flat 12-byte entries.

### Array Descriptor

The entry array uses the same `{count, pad, capacity, grow_factor, ptr}` 24-byte descriptor pattern as other terrain arrays. For v102/v103, managed via `DynArray12__InsertAt` and `DynArray12__TrimToCount`.

## Version Evolution

| Aspect | v101 | v102 | v103 |
|--------|------|------|------|
| Entry struct | 60 B (TileEntry) in 120 B groups | 12 B flat | 12 B flat |
| Per-entry names | Yes (SSOString80) | No | No |
| Texture strings | 4 × string per entry | None | None |
| Flag byte | Yes (uint8) | No (always 0) | Yes (uint8) |
| Skip fields | 4 × int32 | None | None |
| Array management | t3HardTile__AppendGroup | DynArray12 | DynArray12 |

The v101→v102 transition was a major simplification: dropping the group hierarchy, per-entry names, texture references, and extra fields. v103 then added back the per-entry flag byte.

## Terrain Loading Context

Loaded as **step 5** of the terrain pipeline by `CTerrain3__LoadTerrainData`. The entry array descriptor lives at offset +4544 (`0x11C0`) within `CTerrain3`.

See [terrain-loading-pipeline.md](terrain-loading-pipeline.md) for the full 7-file loading sequence.
