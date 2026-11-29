# t3Terrain.xml — File Format Specification

XML file inside SC2 map/mod archives. Defines the terrain descriptor used to reconstruct the in-memory `t3Terrain` struct.

The terrain struct lives at offset `+296` (0x128) within the `t3Terrain` pointer, referred to as `t3HeightMapDesc`. The outer context carries a `t3Terrain` pointer with `+288` being the terrain `version` field and `+296` the embedded `t3HeightMapDesc`.

---

## Parsing Notes

- Element names are matched case-insensitively. Numeric attributes are parsed with `sscanf`-style float / uint32 conversion; `rot` uses an alternate uint32 parser.
- Tile sets are serialized as `u(%e,%e) r(%e,%e) c=(%e,%e) w=%e h=%e` (a 32-byte tile-set struct).
- The cliff cell array is allocated as `width=(dim_x-1)/2`, `height=(dim_y-1)/2`, 12 B/cell.
- The blockTextureSet array is allocated as `width=(dim_x-1)/8`, `height=(dim_y-1)/8`, 4 B/entry.
- Resetting a `t3Terrain` restores defaults (version=115) and re-initializes `t3HeightMapDesc`; re-entering the `heightMap` element resets only `t3HeightMapDesc`.
- A ramp is valid when `dir != 0 && hi < 8 && lo < 16`.

---

## SSO String Layout (inline)

The string object used throughout is a 16-byte structure:

```c
struct SSOString16 {               // 16 bytes — the object itself
    /* +0x00 */ uint32_t  length_x4;   // char count × 4 (e.g. 4 = 1-char string)
    /* +0x04 */ uint32_t  cap_flags;   // capacity × 4 | flags; bit1=heap-ptr, bit0=refcounted
    /* +0x08 */ union {
                    char  inline_buf[8];   // SSO inline storage when cap_flags & 2 == 0
                    char *heap_ptr;        // pointer to heap allocation when cap_flags & 2 != 0
                };
};
```

String assignment touches only these 16 bytes per target. The per-slot stride (48 B for `texture`, 88 B for `textureSet`, 56 B for `cliffSet`) is larger than the 16-byte string descriptor because each slot contains additional fields after the name.

The heap buffer is freed on release when `(cap_flags & 3) == 3`.

---

## XML Schema → t3HeightMapDesc Struct Layout

`v14` = `(t3HeightMapDesc *)(*(terrain_ctx+8) + 296)` = pointer base for all offsets below.

### `<terrain>` root element

```c
// version attribute stored in t3Terrain, not t3HeightMapDesc:
*(_DWORD *)(*(terrain_ctx+8) + 288) = version_uint;   // uint32
// called: the `t3Terrain` reset routine(*terrain) then terrain_save copied over
```

| XML attribute | Stored at | Type | Notes |
|---------------|-----------|------|-------|
| `version` | `terrain+288` | `uint32` | Default 115 (set by the `t3Terrain` reset routine) |

the `t3Terrain` reset routine is called first, initializing version=115 and zeroing `t3HeightMapDesc`.

---

### `<heightMap>` element

Triggers the `t3HeightMapDesc` reset routine on entry. All attributes write into `v14` (== `t3HeightMapDesc *`).

```c
struct t3HeightMapDesc {    // partial layout from all offsets observed
    /* +0x00 */ uint32_t  dim_x;               // map width  (tiles) — from <heightMap dim>
    /* +0x04 */ uint32_t  dim_y;               // map height (tiles)
    /* +0x08 */ uint32_t  unknown_08;          // computed during binary load
    /* +0x0C */ uint32_t  unknown_0C;
    /* +0x10 */ float     quantizeBias;        // <vertData quantizeBias>; default 0.0f
    /* +0x14 */ float     quantizeScale;       // <vertData quantizeScale>; default ~0.1f
    /* +0x18 */ float     standardHeight;      // <vertData standardHeight>; default 8.0f
    /* +0x1C */ float     offset_x;            // from <heightMap offset="x y z">
    /* +0x20 */ float     offset_y;
    /* +0x24 */ float     offset_z;
    /* +0x28 */ float     scale_x;             // default 1.0f — from <heightMap scale="x y z">
    /* +0x2C */ float     scale_y;             // default 1.0f
    /* +0x30 */ float     scale_z;             // default 1.0f
    /* +0x34 */ float     uvtiling_0;          // default 1.0f — from <heightMap uvtiling="a b c d">
    /* +0x38 */ float     uvtiling_1;          // default 1.0f
    /* +0x3C */ float     uvtiling_2;          // default 0.0f
    /* +0x40 */ float     uvtiling_3;          // default 0.0f
    /* +0x44 */ char      _pad_44[4];
    /* +0x48 */ SSOString16 vertData_name;     // +72  — "t3HeightMap" default (16B SSO obj)
    /* +0x58 */ SSOString80 tileSet_name;      // +88  — cliff tileset name (88B SSO obj)
    /* +0xB0 */ SSOString80 textureSet_slot[8]; // +176..+879 (88B each, textureSet[0..7])
    /* +0x370 */ SSOString40 texture_slot[64]; // +880..+3951 (48B each, texture[0..63])
    /* +0xF70 */ uint32_t  blockTexSet_w;      // +3952
    /* +0xF74 */ uint32_t  blockTexSet_h;      // +3956
    /* +0xF78 */ uint32_t *blockTexSet_data;   // +3960 — heap ptr to uint32 array
    /* +0xF80 */ t3CliffSetArray  cliffSets;   // +3968 — 56B/entry
    /* +0xF98 */ t3RampArray      ramps;       // +3992 — 240B/entry
    /* +0xFB0 */ t3CliffDoodadArray cliffDoodads; // +4016 — 416B/entry
    /* +0x1000 */ uint32_t  cliffCell_w;       // +4096 = (dim_x-1)>>1
    /* +0x1004 */ uint32_t  cliffCell_h;       // +4100 = (dim_y-1)>>1
    /* +0x1008 */ t3CliffCell *cliffCell_data; // +4104 — 12B/cell
    /* +0x1010 */ SSOString16 masks_name;      // +4112 — "t3TextureMasks" layer name
};
```

| XML attribute | Stored at (from v14) | Type | Notes |
|---------------|----------------------|------|-------|
| `tileSet` | `desc+0x58` (+0x58) | SSOString80 (88 B) | Cliff tile set name |
| `uvtiling` | `desc+0x34`, `desc+0x38`, `desc+0x3C`, `desc+0x40` (+0x34..+0x40) | 4× float | Default: 1.0, 1.0, 0.0, 0.0 |
| `offset` | `desc+0x1C`, `desc+0x20`, `desc+0x24` (+0x1C..+0x24) | 3× float | Default: 0.0, 0.0, 0.0 |
| `scale` | `desc+0x28`, `desc+0x2C`, `desc+0x30` (+0x28..+0x30) | 3× float | Default: 1.0, 1.0, 1.0 |
| `dim` | `desc+0x0`, `desc+0x4` (+0x00..+0x04) | 2× int32 | Map tile dimensions |

Note: `uvtiling`, `offset`, `scale`, and `dim` all use a `sscanf`-style parser. For `uvtiling` the code explicitly pre-sets `desc+0x34=1.0f`, `desc+0x38=1.0f`, and `desc+0x40=0`.

---

### `<vertData>` element

| XML attribute | Stored at (from v14) | Type | Default |
|---------------|----------------------|------|---------|
| `name` | `desc+0x48` | SSO string | `"t3HeightMap"` |
| `quantizeBias` | `desc+0x10` | `float` | 0.0 on parse fail |
| `quantizeScale` | `desc+0x14` | `float` | ~0.1f on parse fail |
| `standardHeight` | `desc+0x18` | `float` | 8.0f on parse fail |

These three floats match the dequantization parameters documented in [t3heightmap.md](t3heightmap.md).

---

### `<masks>` element

| XML attribute | Stored at (from v14) | Type |
|---------------|----------------------|------|
| `name` | `desc+0x1010` | SSOString16 (16 B obj) |

The `name` value names the t3TextureMasks layer set used by this terrain.

---

### `<cliffSetList>` element

Sets the capacity of the cliff-set array.

```c
// Array header at desc+0xF80 (t3CliffSetArray):
struct t3CliffSetArray {          // base: desc+0xF80 (0xF80)
    /* +0x00 */ uint32_t  count;         // +3968
    /* +0x04 */ ...
    /* +0x10 */ uint64_t  ptr;           // +3984 — heap ptr to t3CliffSet[56B each]
};
```

| XML attribute | Effect |
|---------------|--------|
| `num` | Resizes cliff-set array: grows or shrinks (resets excess entries to empty SSO string); sets count |

### `<cliffSet>` element

Each cliff set entry is 56 bytes.

```c
struct t3CliffSet {               // 56 bytes each
    /* +0x00 */ SSOString16 name; // 16 B SSO — cliff set asset name
    /* +0x10 */ uint8_t     pad[32]; // unknown fields
    /* +0x30 */ uint32_t    index;   // == i (self-index)
    /* +0x34 */ uint8_t     pad2[4];
};
```

| XML attribute | Stored at (within cliff set entry) | Type |
|---------------|-------------------------------------|------|
| `i` | used as array index | uint32 |
| `name` | `cliffSet[i] + 0` (SSOString16) | SSOString16 (16 B) |

Index `i` also written to `cliffSet[i] + 48` as a uint32.

---

### `<rampList>` element

Sets the capacity of the ramp array.

```c
// Array header at desc+0xF98 (t3RampArray):
struct t3RampArray {              // base: desc+0xF98 (0xF98)
    /* +0x00 */ uint32_t  count;  // +3992
    /* +0x04 */ ...
    /* +0x08 */ uint32_t  capacity; // +4000
    /* +0x0C */ uint32_t  cap_incr; // +4004
    /* +0x10 */ uint64_t  ptr;      // +4008 — heap ptr to t3Ramp[240B each]
};
```

| XML attribute | Effect |
|---------------|--------|
| `num` | Grows ramp array if needed |

### `<ramp>` element

Each ramp is 240 bytes (0xF0). Constructed in a local buffer then copied into the array if the ramp is valid.

```c
struct t3Ramp {                      // 240 bytes (0xF0)
    /* +0x00 */ uint64_t _obj_header;   // runtime object header, not serialized
    /* +0x08 */ uint8_t  dir;        // direction (0=invalid sentinel)
    /* +0x0C */ uint32_t hi;         // high height index (< 8)
    /* +0x10 */ uint32_t lo;         // low height index (< 16)
    /* +0x14 */ uint32_t leftLo;     // (implicit from leftLo TileSet parse)
    /* +0x18 */ TileSet  leftLo_ts;  // +24  — 32 B tile-set struct (u,r,c,w,h floats)
    /* +0x38 */ TileSet  rightLo_ts; // +56
    /* +0x58 */ TileSet  leftHi_ts;  // +88
    /* +0x78 */ TileSet  rightHi_ts; // +120
    /* +0x98 */ TileSet  base_ts;    // +152
    /* +0xB8 */ TileSet  mid_ts;     // +184
    /* +0xD8 */ uint32_t cid;        // +216 — cliff ID
    /* +0xDC */ uint32_t leftLoVar;  // +220
    /* +0xE0 */ uint32_t rightLoVar; // +224
    /* +0xE4 */ uint32_t leftHiVar;  // +228
    /* +0xE8 */ uint32_t rightHiVar; // +232
    /* +0xEC-0xEF */ ... padding
};
```

The TileSet struct (32 B) parsed by the `t3TileSet` string parser uses format:
`u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`

| XML attribute | Stored at in t3Ramp | Type |
|---------------|---------------------|------|
| `dir` | `+8` (byte) | `uint8_t` |
| `hi` | `+12` | `uint32_t` |
| `lo` | `+16` | `uint32_t` |
| `leftLo` | `+24` (32 B) | `TileSet` |
| `leftHi` | `+88` (32 B) | `TileSet` |
| `rightLo` | `+56` (32 B) | `TileSet` |
| `rightHi` | `+120` (32 B) | `TileSet` |
| `base` | `+152` (32 B) | `TileSet` |
| `mid` | `+184` (32 B) | `TileSet` |
| `cid` | `+216` | `uint32_t` |
| `leftLoVar` | `+220` | `uint32_t` |
| `rightLoVar` | `+224` | `uint32_t` |
| `leftHiVar` | `+228` | `uint32_t` |
| `rightHiVar` | `+232` | `uint32_t` |
| `rampHardTileHandles` | string | parsed by normalizer; normalizes tile UV directions based on dir |

Validity check (the `t3Ramp` validity check): ramp is only pushed onto the array if `dir != 0 && hi < 8 && lo < 16`.

---

### `<cliffDoodadList>` element

Sets capacity of the cliff-doodad array.

```c
// Array header at desc+0xFB0:
struct t3CliffDoodadArray {      // base: desc+0xFB0 (0xFB0)
    /* +0x00 */ uint32_t  count;    // +4016
    /* +0x08 */ uint32_t  capacity; // +4024
    /* +0x0C */ uint32_t  cap_incr; // +4028
    /* +0x10 */ uint64_t  ptr;      // +4032 — heap ptr to t3CliffDoodad[416B each]
};
```

| XML attribute | Effect |
|---------------|--------|
| `num` | Grows doodad array if needed |

### `<cliffDoodad>` element

Each cliff doodad entry is 416 bytes (0x1A0). Constructed in a local buffer then copied in.

```c
struct t3CliffDoodad {            // 416 bytes (partial layout from ctor)
    /* +0x00 */ uint64_t _obj_header;   // runtime object header, not serialized
    /* +0x08 */ ...
    /* +0x20 */ SSOString name;   // +32 — 40 B
    /* +0x58 */ SSOString ...;    // +88 — 260 B region
    /* +0x168 */ uint32_t rotation; // +360
    /* +0x16C */ uint64_t unknown; // +364 = -1
    ...
};
```

| XML attribute | Role |
|---------------|------|
| `name` | Doodad asset name |
| `pos` | 3D position (`sscanf("%f %f %f")`) |
| `rot` | Rotation index (uint32) |

---

### `<textureSetList>` / `<textureList>` elements

Both elements share the same handler:

| XML attribute | Effect |
|---------------|--------|
| `num` | Stores count (no array resize — array is static 8-slot) |

### `<textureSet>` element

```c
// textureSet entries at desc+0x58*(i+2), for i in [0,7]:
//   i=0 → desc+0xB0, i=1 → desc+0x108, ..., i=7 → desc+0x318
// Each slot is 88 bytes wide; the SSO string name is written at the start (+0 of slot).
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects slot index `i` (0-based); gate: `i >= 8` → skip | int32 |
| `name` | `desc+0x58*(i+2)` = SSOString16 at head of 88B slot | SSOString16 (16 B) |

### `<texture>` element (version gated)

**Version gate**: only parsed if `version >= 114` (0x72).

When `version >= 114`:
```c
// texture slot at desc+0x30*i + 880, for i in [0,7]
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects slot 0-7; gate: `i >= 8` → skip | int32 |
| `name` | `desc+0x370 + 48*i` = SSOString16 at head of 48B slot | SSOString16 (16 B) |

When `version < 114` (legacy path):
- Copies the 8-slot texture name array from `[+104..+175]` to `[+192..+263]` (88 bytes)
- Copies tileSet string (`desc+0x58`) into `desc+0xB0`
- Both paths write `name` to `desc+0x370 + 48*i` (the `texture_slot_new` array)

---

### `<blockTextureSetList>` element

Calls the `t3HeightMapDesc` texture-set allocator:

```c
// Computes: w = (dim_x - 1) >> 3, h = (dim_y - 1) >> 3
// Stores: desc+0xF70 = w, desc+0xF74 = h
// Allocates: desc+0xF78 = malloc(w * h * 4)  (uint32 per cell)
// Zeroes the buffer
```

No attributes parsed from XML; the array size derives from `dim`.

### `<blockTextureSet>` element

```c
struct BlockTextureSetsEntry {   // 4 bytes each
    uint32_t  tileSet_index;     // index into tileSet array
};
```

| XML attribute | Condition | Effect |
|---------------|-----------|--------|
| `i` | always | selects entry index |
| `tileSet` | only if parse success | writes `*(ptr + 4*i) = tileSet_index` |

---

### `<cliffCellList>` element

Calls the `t3HeightMapDesc` cliff-cell allocator:

```c
// Computes: w = (dim_x - 1) >> 1, h = (dim_y - 1) >> 1
// Stores: desc+0x1000 = w, desc+0x1004 = h
// Allocates: desc+0x1008 = malloc(w * h * 12)  (12 B per cliff cell)
// Initializes each cell: {.a=0, .b=0, .c=0}
```

| XML attribute | Effect |
|---------------|--------|
| `num` | passed to allocator (sub uses dim, not num directly) |

### `<cc>` cliff cell element

Each cliff cell is 12 bytes:

```c
struct t3CliffCell {             // 12 bytes
    /* +0x00 */ uint32_t  index;   // i (self-index stored here)
    /* +0x04 */ uint32_t  f;       // flags field
    /* +0x08 */ uint16_t  cid;     // cliff ID
    /* +0x0A */ uint16_t  cvar;    // cliff variant
};
```

| XML attribute | Stored at | Type | Notes |
|---------------|-----------|------|-------|
| `i` | selects cell; gate: `i >= w*h` → skip | uint32 | |
| `f` | `cliffCell[i].f` | int32 | Default 1 if parse fails; version gate: if `version <= 112`, clears bit2 (`&= ~4`) |
| `cid` | `cliffCell[i].cid` | uint16_t | Default 0 |
| `cvar` | `cliffCell[i].cvar` | uint16_t | Default 0 |

Version gate on `f` field: `if (version <= 112) cell.f &= ~4u` — clears a "hard cliff" flag for older terrain versions.

---

## t3HeightMapDesc — Authoritative Layout

Derived from `*(terrain_ctx+8) + 296` (offset 0x128 into `t3Terrain`). See the `<heightMap>` element section above for the struct with offset/scale/uvtiling fields at +0x1C..+0x40.

---

## Version Gates Summary

| Version | Condition | Effect |
|---------|-----------|--------|
| `< 114` (0x72) | `version < 0x72` | `texture` element uses legacy path: copies texture names, writes to `desc+0x370+48*i` |
| `>= 114` (0x72) | `version >= 0x72` | `texture` element uses new path: writes directly to `desc+0x370+48*i` |
| `<= 112` (0x70) | `version <= 0x70` on `<cc f=...>` | Clears bit2 of `f` field (`&= ~4`) |
| Default (init) | always | the `t3Terrain` reset routine sets version=115 before reading |

---

## XML Parse Dispatch Pattern

The function uses a flat if-else chain of case-insensitive tag comparisons:

```c
// Dispatch order:
if tag == "terrain"         → read version attr, push XML stack entry
if tag == "heightMap"       → reset hmd, read tileSet/uvtiling/offset/scale/dim attrs
if tag == "cliffSetList"    → read num attr, resize cliffSet array
if tag == "cliffSet"        → read i + name attrs, write cliff set entry
if tag == "rampList"        → read num attr, grow ramp array
if tag == "ramp"            → read 15 attrs, validate, append to ramp array
if tag == "cliffDoodadList" → read num attr, grow doodad array
if tag == "cliffDoodad"     → read name/pos/rot attrs, append doodad
if tag == "vertData"        → read name/quantizeBias/quantizeScale/standardHeight
if tag == "masks"           → read name attr
if tag == "textureSetList"  → read num attr (shared path)
if tag == "textureSet"      → read i + name attrs, write textureSet slot
if tag == "textureList"     → read num attr (shared path)
if tag == "texture"         → read i + name attrs (version-gated >=114 vs <114)
if tag == "blockTextureSetList" → allocate blockTextureSet array from dim
if tag == "blockTextureSet" → read i + tileSet attrs
if tag == "cliffCellList"   → allocate cliff cell array from dim
if tag == "cc"              → read i/f/cid/cvar attrs, write cliff cell
// else: no match — fall through
```

---

## Writer

### Writer Notes

Floats are written with `"%f"`; tile sets with `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`. The binary chunks written alongside the XML carry the magics `HMAP` (`0x50414D48`), `VTCL` (`0x4C544356`) and `LFCT` (`0x4C464354`).

### XML Write Order and Struct Field Mapping

#### `<terrain version="...">`

| Attribute | Type | Format |
|-----------|------|--------|
| `version` | `uint32_t` | unsigned decimal |

#### `<heightMap tileSet="..." uvtiling="..." dim="..." offset="..." scale="...">`

| Attribute | Type | Format |
|-----------|------|--------|
| `tileSet` | SSO string | verbatim |
| `uvtiling` | `float[4]` | 4x `"%f"` space-joined |
| `dim` | `uint32_t[2]` | unsigned decimal, space-joined |
| `offset` | `float[3]` | 3x `"%f"` space-joined |
| `scale` | `float[3]` | `"%e %e %e "` (single sprintf) |

#### `<cliffSetList num="...">` / `<cliffSet i="..." name="..."/>`

Written only when cliff-set count is non-zero.

```c
struct t3CliffSet {          // 56 bytes
    /* +0x00 */ SSOString16 name;   // cliff-set asset name
    /* +0x30 */ uint32_t    index;  // i attr
};
```

| Attribute | Type |
|-----------|------|
| `num` | `uint32_t` unsigned decimal |
| `i` | `uint32_t` unsigned decimal |
| `name` | verbatim |

#### `<rampList num="...">` / `<ramp ...>`

Written when ramp count is non-zero. Entry stride: 240 bytes.

| Attribute | `t3Ramp` offset | Type | Format |
|-----------|-----------------|------|--------|
| `dir` | `+0x0C` | `uint32_t` | unsigned decimal |
| `hi` | `+0x10` | `uint32_t` | unsigned decimal |
| `lo` | `+0x14` | `uint32_t` | unsigned decimal |
| `leftLo` | `+0x18..+0x37` (8 floats, 32 B) | `TileSet` | `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e` |
| `rightLo` | `+0x38..+0x57` (8 floats, 32 B) | `TileSet` | same |
| `leftHi` | `+0x58..+0x77` (8 floats, 32 B) | `TileSet` | same |
| `rightHi` | `+0x78..+0x97` (8 floats, 32 B) | `TileSet` | same |
| `base` | `+0x98..+0xB7` (8 floats, 32 B) | `TileSet` | same |
| `mid` | `+0xB8..+0xD7` (8 floats, 32 B) | `TileSet` | same |
| `cid` | `+0xD8` | `uint32_t` | unsigned decimal |
| `leftLoVar` | `+0xDC` | `uint32_t` | unsigned decimal |
| `rightLoVar` | `+0xE0` | `uint32_t` | unsigned decimal |
| `leftHiVar` | `+0xE4` | `uint32_t` | unsigned decimal |
| `rightHiVar` | `+0xE8` | `uint32_t` | unsigned decimal |

#### `<cliffDoodadList num="...">` / `<cliffDoodad name="..." pos="..." rot="..."/>`

Written when cliff-doodad count is non-zero. Entry stride: 416 bytes.

| Attribute | `t3CliffDoodad` offset | Type | Format |
|-----------|------------------------|------|--------|
| `num` | count field | `uint32_t` | unsigned decimal |
| `name` | SSO @ `+0x20` | SSO string | verbatim |
| `pos` | floats @ `+0x08`, `+0x0C`, `+0x10` | `float[3]` | 3x `"%f"` space-joined |
| `rot` | `+0x50` | `uint32_t` | signed decimal |

#### `<vertData quantizeBias="..." quantizeScale="..." standardHeight="..." name="..."/>`

| Attribute | Type | Format |
|-----------|------|--------|
| `quantizeBias` | `float` | `"%e"` |
| `quantizeScale` | `float` | `"%e"` |
| `standardHeight` | `float` | `"%e"` |
| `name` | SSO string | verbatim |

#### `<masks name="..."/>`

| Attribute | Type |
|-----------|------|
| `name` | SSO string |

After closing this element, the `t3TextureMasks` writer is called with the t3TextureMasks object pointer.

#### `<textureSetList num="8">` / `<textureSet i="..." name="..."/>`

`num` is always 8; one `<textureSet>` per slot, `i` = 0–7.

| Attribute | Type |
|-----------|------|
| `num` | `uint32_t` unsigned decimal |
| `i` | `uint32_t` unsigned decimal |
| `name` | SSO string verbatim |

#### `<textureList num="64">` / `<texture i="..." name="..."/>`

`num` is always 64; written as a nested 8×8 loop, `i = outer*8 + inner`.

| Attribute | Type |
|-----------|------|
| `num` | `uint32_t` unsigned decimal |
| `i` | `uint32_t` unsigned decimal |
| `name` | SSO string verbatim |

#### `<blockTextureSetList num="...">` / `<blockTextureSet i="..." tileSet="..."/>`

`num` = grid width × height; one `<blockTextureSet>` per cell, `tileSet` = the cell's tile-set index.

| Attribute | Type | Format |
|-----------|------|--------|
| `num` | `uint32_t` | unsigned decimal |
| `i` | `uint32_t` | unsigned decimal |
| `tileSet` | `uint32_t` | unsigned decimal |

#### `<cliffCellList num="..." numOccupied="...">` / `<cc i="..." f="..." cid="..." cvar="..."/>`

`num` = (dim_x/2) × (dim_y/2) cliff cells; `numOccupied` counts the cells written (cells with `f == 0 && cid == 0` are skipped).

| Attribute | Type | Format |
|-----------|------|--------|
| `num` | `uint32_t` | unsigned decimal |
| `numOccupied` | `uint32_t` | unsigned decimal |
| `i` | `uint32_t` | unsigned decimal |
| `f` | `uint32_t` | unsigned decimal |
| `cid` | `uint16_t` | unsigned decimal |
| `cvar` | `uint16_t` | unsigned decimal |

Cells where `f == 0 && cid == 0` are skipped (no `<cc>` element written).

### Binary Chunks Written Alongside XML

| Chunk magic | Written by |
|-------------|----------|
| `HMAP` | the `t3HeightMap` writer |
| `VTCL` | the `t3VertexColor` writer |
| `LFCT` | the `t3LFCT` writer |
| (varies) | the `t3HardTile` writer |
| (varies) | the `t3FluffDoodad` writer |
| (varies) | the `t3TextureMasks` writer |

---

## Cross-References

- [t3heightmap.md](t3heightmap.md) — documents the binary `t3HeightMap` file format; uses `quantizeBias`, `quantizeScale`, and `standardHeight` read here to dequantize height values
- [t3texturemasks.md](t3texturemasks.md) — the `masks_name` field (at `+4112`) names the texture mask layer set
- [mapinfo.md](mapinfo.md) — `TextureSets` and `Textures` map props panes relate to the texture/textureSet arrays here
