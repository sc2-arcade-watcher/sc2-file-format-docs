# t3Terrain.xml — File Format Specification

XML file inside SC2 map/mod archives. Defines the terrain descriptor used to reconstruct the in-memory `t3Terrain` struct.

The terrain struct lives at offset `+296` (0x128) within the `t3Terrain` pointer, referred to as `t3HeightMapDesc`. The outer context carries a `t3Terrain` pointer with `+288` being the terrain `version` field and `+296` the embedded `t3HeightMapDesc`.

---

## Function Signature

```c
void __fastcall t3Terrain__XmlRead(
    __int64 terrain_ctx,  // outer terrain context;
                          //   *(terrain_ctx+8) = t3Terrain*, version @ t3Terrain+288
    __int64 xml_ctx,      // XML document context (holds attribute table pointer at xml_ctx+8)
    __int64 attr_table,   // attribute name→value map
    __int64 xml_stack     // XML element stack, base at xml_stack+0x1D8 (472)
);
```

Key derived pointer:
```c
t3Terrain   *terrain = *(t3Terrain **)(terrain_ctx + 8);
t3HeightMapDesc *hmd = (t3HeightMapDesc *)(terrain + 0x128);  // = terrain_ctx+8 deref + 296
```

---

## Helper Functions

| Name | Role |
|------|------|
| `XML__TagCompare` | Case-insensitive `strnicmp` on current element name; returns 0 on match |
| `XML__AttrGet` | Walks attribute list; sets `out_str` to value span, returns 1 if found |
| `SSOString__Assign` | Copies string range into SSO string field |
| `XML__StackPush_Name` | Pushes element name onto XML parse stack |
| `SSOString__Release` | Frees heap allocation if SSO string is heap-allocated |
| `sscanf_wrapper` | `sscanf` over attribute string value; used for numeric attrs |
| `XML__ParseFloat` | Parses float from string span, returns success |
| `XML__ParseUint` | Parses uint32 from string span, returns success |
| `XML__ParseUintAlt` | Alternate uint32 parser (used for `rot`) |
| `t3TileSet__ParseFromString` | Parses `u(%e,%e) r(%e,%e) c=(%e,%e) w=%e h=%e` into a tile-set struct (32 B) |
| `t3HeightMapDesc__AllocCliffCells` | Allocates cliff cell array: `width=(dim_x-1)/2`, `height=(dim_y-1)/2`, 12 B/cell |
| `t3HeightMapDesc__AllocBlockTextureSets` | Allocates blockTextureSet array: `width=(dim_x-1)/8`, `height=(dim_y-1)/8`, 4 B/entry |
| `t3Terrain__Reset` | Resets `t3Terrain` to defaults; sets version=115, initializes `t3HeightMapDesc` |
| `t3HeightMapDesc__Reset` | Resets `t3HeightMapDesc` only (called on `heightMap` element re-entry) |
| `t3Ramp__IsValid` | Returns true if ramp dir!=0 && hi<8 && lo<16 && lo<16 |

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

`SSOString__Assign` accesses only these 16 bytes per target. The per-slot stride (48 B for `texture`, 88 B for `textureSet`, 56 B for `cliffSet`) is larger than the 16-byte string descriptor because each slot contains additional fields after the name.

`SSOString__Release`: frees the heap buffer when `(cap_flags & 3) == 3`.

---

## XML Schema → t3HeightMapDesc Struct Layout

`v14` = `(t3HeightMapDesc *)(*(terrain_ctx+8) + 296)` = pointer base for all offsets below.

### `<terrain>` root element

```c
// version attribute stored in t3Terrain, not t3HeightMapDesc:
*(_DWORD *)(*(terrain_ctx+8) + 288) = version_uint;   // uint32
// called: t3Terrain__Reset(*terrain) then terrain_save copied over
```

| XML attribute | Stored at | Type | Notes |
|---------------|-----------|------|-------|
| `version` | `terrain+288` | `uint32` | Default 115 (set by `t3Terrain__Reset`) |

`t3Terrain__Reset` is called first, initializing version=115 and zeroing `t3HeightMapDesc`.

---

### `<heightMap>` element

Triggers `t3HeightMapDesc__Reset` on entry. All attributes write into `v14` (== `t3HeightMapDesc *`).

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
| `tileSet` | `v14 + 88` (+0x58) | SSOString80 (88 B) | Cliff tile set name |
| `uvtiling` | `v14+52`, `v14+56`, `v14+60`, `v14+64` (+0x34..+0x40) | 4× float | Default: 1.0, 1.0, 0.0, 0.0 |
| `offset` | `v14+28`, `v14+32`, `v14+36` (+0x1C..+0x24) | 3× float | Default: 0.0, 0.0, 0.0 |
| `scale` | `v14+40`, `v14+44`, `v14+48` (+0x28..+0x30) | 3× float | Default: 1.0, 1.0, 1.0 |
| `dim` | `v14+0`, `v14+4` (+0x00..+0x04) | 2× int32 | Map tile dimensions |

Note: `uvtiling`, `offset`, `scale`, and `dim` all use `sscanf_wrapper`. For `uvtiling` the code explicitly pre-sets `*(v14+52)=1.0f`, `*(v14+56)=1.0f`, and `*(v14+64)=0`.

---

### `<vertData>` element

| XML attribute | Stored at (from v14) | Type | Default |
|---------------|----------------------|------|---------|
| `name` | `v14 + 72` | SSO string | `"t3HeightMap"` |
| `quantizeBias` | `v14 + 16` | `float` | 0.0 on parse fail |
| `quantizeScale` | `v14 + 20` | `float` | ~0.1f on parse fail |
| `standardHeight` | `v14 + 24` | `float` | 8.0f on parse fail |

These three floats match the dequantization parameters documented in [t3heightmap.md](t3heightmap.md).

---

### `<masks>` element

| XML attribute | Stored at (from v14) | Type |
|---------------|----------------------|------|
| `name` | `v14 + 4112` | SSOString16 (16 B obj) |

The `name` value names the t3TextureMasks layer set used by this terrain.

---

### `<cliffSetList>` element

Sets the capacity of the cliff-set array.

```c
// Array header at v14 + 3968 (t3CliffSetArray):
struct t3CliffSetArray {          // base: v14 + 3968 (0xF80)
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
// Array header at v14 + 3992 (t3RampArray):
struct t3RampArray {              // base: v14 + 3992 (0xF98)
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

Each ramp is 240 bytes (0xF0). Constructed in a local buffer then copied into the array if `t3Ramp__IsValid` returns true.

```c
struct t3Ramp {                      // 240 bytes (0xF0)
    /* +0x00 */ void    *vtable;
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

The TileSet struct (32 B) parsed by `t3TileSet__ParseFromString` uses format:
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

Validity check (`t3Ramp__IsValid`): ramp is only pushed onto the array if `dir != 0 && hi < 8 && lo < 16`.

---

### `<cliffDoodadList>` element

Sets capacity of the cliff-doodad array.

```c
// Array header at v14 + 4016:
struct t3CliffDoodadArray {      // base: v14 + 4016 (0xFB0)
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
    /* +0x00 */ void    *vtable;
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
// textureSet entries at v14 + 88*(i+2), for i in [0,7]:
//   i=0 → v14+176, i=1 → v14+264, ..., i=7 → v14+792
// Each slot is 88 bytes wide; the SSO string name is written at the start (+0 of slot).
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects slot index `i` (0-based); gate: `i >= 8` → skip | int32 |
| `name` | `v14 + 88*(i+2)` = SSOString16 at head of 88B slot | SSOString16 (16 B) |

### `<texture>` element (version gated)

**Version gate**: only parsed if `version >= 114` (0x72).

When `version >= 114`:
```c
// texture slot at v14 + 48*i + 880, for i in [0,7]
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects slot 0-7; gate: `i >= 8` → skip | int32 |
| `name` | `v14 + 880 + 48*i` = SSOString16 at head of 48B slot | SSOString16 (16 B) |

When `version < 114` (legacy path):
- Copies the 8-slot texture name array from `[+104..+175]` to `[+192..+263]` (88 bytes)
- Copies tileSet string (`v14+88`) into `v14+176`
- Both paths write `name` to `v14 + 880 + 48*i` (the `texture_slot_new` array)

---

### `<blockTextureSetList>` element

Calls `t3HeightMapDesc__AllocBlockTextureSets`:

```c
// Computes: w = (dim_x - 1) >> 3, h = (dim_y - 1) >> 3
// Stores: *(v14+3952) = w, *(v14+3956) = h
// Allocates: *(v14+3960) = malloc(w * h * 4)  (uint32 per cell)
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

Calls `t3HeightMapDesc__AllocCliffCells`:

```c
// Computes: w = (dim_x - 1) >> 1, h = (dim_y - 1) >> 1
// Stores: *(v14+4096) = w, *(v14+4100) = h
// Allocates: *(v14+4104) = malloc(w * h * 12)  (12 B per cliff cell)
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
| `< 114` (0x72) | `version < 0x72` | `texture` element uses legacy path: copies texture names, writes to `v14+880+48*i` |
| `>= 114` (0x72) | `version >= 0x72` | `texture` element uses new path: writes directly to `v14+880+48*i` |
| `<= 112` (0x70) | `version <= 0x70` on `<cc f=...>` | Clears bit2 of `f` field (`&= ~4`) |
| Default (init) | always | `t3Terrain__Reset` sets version=115 before reading |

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

## Writer — `t3Terrain__SaveToArchive`

Signature: `(t3Terrain *a1, archive_ctx *a2)`.

Internal register mapping: `r13 = a1` (t3Terrain base), `r14 = a1 + 0x128` (= `a1+296` = `t3HeightMapDesc *`). All field offsets below are relative to either `a1` or `r14` as noted.

### Writer Helper Functions

| Name | Role |
|------|------|
| `XML__WriteElementOpen` | Writes opening XML tag |
| `XML__WriteElementClose` | Writes closing XML tag |
| `XML__WriteAttr` | Writes `name="value"` into current element |
| `SSOString__Assign` | Copies string span into SSO string builder |
| `UInt32ToString` | Converts `uint32` to unsigned decimal string |
| `Float32ToString_f` | Formats single `float` via `"%f"` |
| `StringBuilder__Format` | `sprintf`-style variadic format into string builder |
| `TileSet__Format` | Formats 8-float TileSet: `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e` |
| `Int32ToString` | Converts signed `int32` to decimal string |
| `t3HeightMap__WriteBinary` | Writes `HMAP` binary chunk; magic `0x50414D48` |
| `t3VertexColor__WriteBinary` | Writes `VTCL` binary chunk; magic `0x4C544356` |
| `t3LFCT__WriteBinary` | Writes `LFCT` binary chunk; magic `0x4C464354` |

### XML Write Order and Struct Field Mapping

#### `<terrain version="...">`

| Attribute | Source | Type | Format |
|-----------|--------|------|--------|
| `version` | `a1 + 288` | `uint32_t` | unsigned decimal |

#### `<heightMap tileSet="..." uvtiling="..." dim="..." offset="..." scale="...">`

| Attribute | `r14+offset` | Type | Format |
|-----------|--------------|------|--------|
| `tileSet` | SSO @ `+0x58` | SSO string | verbatim |
| `uvtiling` | floats @ `+0x34..+0x40` | `float[4]` | 4x `"%f"` space-joined |
| `dim` | uint32 @ `+0x00`, `+0x04` | `uint32_t[2]` | unsigned decimal, space-joined |
| `offset` | floats @ `+0x1C..+0x24` | `float[3]` | 3x `"%f"` space-joined |
| `scale` | floats @ `+0x28..+0x30` | `float[3]` | `"%e %e %e "` (single sprintf) |

#### `<cliffSetList num="...">` / `<cliffSet i="..." name="..."/>`

Written only when cliff-set count is non-zero.

```c
struct t3CliffSet {          // 56 bytes
    /* +0x00 */ SSOString16 name;   // cliff-set asset name
    /* +0x30 */ uint32_t    index;  // i attr
};
```

| Attribute | Source | Type |
|-----------|--------|------|
| `num` | count field | `uint32_t` unsigned decimal |
| `i` | `entry + 0x30` | `uint32_t` unsigned decimal |
| `name` | SSO @ `entry + 0x00` | verbatim |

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

| Attribute | `r14+offset` | Type | Format |
|-----------|--------------|------|--------|
| `quantizeBias` | `+0x10` | `float` | `"%e"` |
| `quantizeScale` | `+0x14` | `float` | `"%e"` |
| `standardHeight` | `+0x18` | `float` | `"%e"` |
| `name` | SSO `+0x48..+0x50` | SSO string | verbatim |

#### `<masks name="..."/>`

| Attribute | `r14+offset` | Type |
|-----------|--------------|------|
| `name` | SSO `+0x1010..+0x1018` | SSO string |

After closing this element, `t3TextureMasks__Write` is called with the t3TextureMasks object pointer.

#### `<textureSetList num="8">` / `<textureSet i="..." name="..."/>`

Hardcoded `num=8`. Base: `v14+176`. Entry stride: 88 bytes. Matches the reader's formula `v14+88*(i+2)` = `v14+176+88*i`.

| Attribute | Source | Type |
|-----------|--------|------|
| `num` | hardcoded `8` | `uint32_t` unsigned decimal |
| `i` | loop counter 0–7 | `uint32_t` unsigned decimal |
| `name` | SSO @ `v14+176 + 88*i` | SSO string verbatim |

#### `<textureList num="64">` / `<texture i="..." name="..."/>`

Hardcoded `num=64`. Base: `v14+880`. Entry stride: 48 bytes. Nested 8×8 loop.

| Attribute | Source | Type |
|-----------|--------|------|
| `num` | hardcoded `64` | `uint32_t` unsigned decimal |
| `i` | `outer*8 + inner` (0–63) | `uint32_t` unsigned decimal |
| `name` | SSO @ `v14+880 + 48*i` | SSO string verbatim |

#### `<blockTextureSetList num="...">` / `<blockTextureSet i="..." tileSet="..."/>`

```c
// width  @ r14+0xF70   (uint32)
// height @ r14+0xF74   (uint32)
// count  = width * height
// array ptr @ r14+0xF78  (uint64_t -> uint32[])
// entry stride: 4 bytes
```

| Attribute | Source | Type | Format |
|-----------|--------|------|--------|
| `num` | `width * height` | `uint32_t` | unsigned decimal |
| `i` | loop counter | `uint32_t` | unsigned decimal |
| `tileSet` | `*(uint32_t *)(array_ptr + 4*i)` | `uint32_t` | unsigned decimal |

#### `<cliffCellList num="..." numOccupied="...">` / `<cc i="..." f="..." cid="..." cvar="..."/>`

```c
// dim_x/2 @ r14+0x1000  (uint32)
// dim_y/2 @ r14+0x1004  (uint32)
// total cells = dim_x/2 * dim_y/2
// array ptr @ r14+0x1008  (uint64_t -> t3CliffCell[12B each])
// numOccupied: pre-counted — cells where f==0 && cid==0 are skipped
```

| Attribute | `t3CliffCell` offset | Type | Format |
|-----------|----------------------|------|--------|
| `num` | total cells | `uint32_t` | unsigned decimal |
| `numOccupied` | counted-loop result | `uint32_t` | unsigned decimal |
| `i` | `+0x00` | `uint32_t` | unsigned decimal |
| `f` | `+0x04` | `uint32_t` | unsigned decimal |
| `cid` | `+0x08` (uint16) | `uint16_t` | unsigned decimal |
| `cvar` | `+0x0A` (uint16) | `uint16_t` | unsigned decimal |

Cells where `f == 0 && cid == 0` are skipped (no `<cc>` element written).

### Binary Chunks Written Alongside XML

| Chunk magic | Function | Struct pointer |
|-------------|----------|----------------|
| `HMAP` | `t3HeightMap__WriteBinary` | `r14` = `a1+296` |
| `VTCL` | `t3VertexColor__WriteBinary` | `r14` = `a1+296` |
| `LFCT` | `t3LFCT__WriteBinary` | `r14+0xFC8` |
| (varies) | `t3HardTile__Write` | `a1+4504` |
| (varies) | `t3FluffDoodad__Write` | `a1+4544` |
| (varies) | `t3TextureMasks__Write` | `r14+0x1010` |

---

## Cross-References

- [t3heightmap.md](t3heightmap.md) — documents the binary `t3HeightMap` file format; uses `quantizeBias`, `quantizeScale`, and `standardHeight` read here to dequantize height values
- [t3texturemasks.md](t3texturemasks.md) — the `masks_name` field (at `+4112`) names the texture mask layer set
- [mapinfo.md](mapinfo.md) — `TextureSets` and `Textures` map props panes relate to the texture/textureSet arrays here
