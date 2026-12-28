# t3Terrain.xml — File Format Specification

XML file inside SC2 map/mod archives. Defines the terrain descriptor used to reconstruct the in-memory `t3Terrain` struct.

The terrain struct lives at offset `+296` (0x128) within the `t3Terrain` pointer, referred to as `t3HeightMapDesc`. The outer context carries a `t3Terrain` pointer with `+288` being the terrain `version` field and `+296` the embedded `t3HeightMapDesc`.

---

## Parsing Notes

- Element names are matched exactly, upper and lower case included. Numeric attributes are parsed with `sscanf`-style float / uint32 conversion; `rot` is a signed decimal integer (white space around it is allowed) and becomes 0 when it cannot be read.
- Tile sets are serialized as `u(%e,%e) r(%e,%e) c=(%e,%e) w=%e h=%e` (a 32-byte tile-set struct).
- The cliff cell array is allocated as `width=(dim_x-1)/2`, `height=(dim_y-1)/2`, 12 B/cell.
- The blockTextureSet array is allocated as `width=(dim_x-1)/8`, `height=(dim_y-1)/8`, 4 B/entry.
- Resetting a `t3Terrain` restores defaults (version=115) and re-initializes `t3HeightMapDesc`; re-entering the `heightMap` element resets only `t3HeightMapDesc`.
- A ramp is valid when `dir < 8 && hi < 16 && lo < 16`.

---

## String Fields

Names are small-string objects that share one header and differ in the size of their inline buffer: 16 bytes (data, mask and cell-flag names), 48 bytes (texture slots), 88 bytes (`tileSet` and `textureSet` slots) and 272 bytes. See [sso-string.md](sso-string.md). The 16-byte form:

<!-- generated: struct:SSOString16 -->
```c
struct SSOString16 {                    // 16 bytes (0x10)
    /* +0x00 */ uint32_t         size_x4;
    /* +0x04 */ uint32_t         cap_flags;
    /* +0x08 */ uint64_t         inline_or_heap;
};
```
<!-- /generated: struct:SSOString16 -->

`size_x4` is the character count × 4. `cap_flags` is the capacity × 4 plus flags: bit 1 set means the last field is a heap pointer, otherwise the characters are stored inline; bit 0 marks an owned buffer.

The heap buffer is freed on release when `(cap_flags & 3) == 3`.

---

## XML Schema → t3HeightMapDesc Struct Layout

`v14` = `(t3HeightMapDesc *)(*(terrain_ctx+8) + 296)` = pointer base for all offsets below.

### `<terrain>` root element

```c
// version attribute stored in t3Terrain, not t3HeightMapDesc:
*(_DWORD *)(*(terrain_ctx+8) + 288) = version_uint;   // uint32
```

| XML attribute | Stored at | Type | Notes |
|---------------|-----------|------|-------|
| `version` | `terrain+288` | `uint32` | Reset sets 115; the `<terrain>` element then stores the attribute value, 0 if absent |

The `t3Terrain` reset routine runs before parsing; it sets version=115 and resets `t3HeightMapDesc`.

---

### `<heightMap>` element

Triggers the `t3HeightMapDesc` reset routine on entry. All attributes write into `v14` (== `t3HeightMapDesc *`).

<!-- generated: struct:t3HeightMapDesc -->
```c
struct t3HeightMapDesc {                // 4208 bytes (0x1070)
    /* +0x0000 */ uint32_t         dim_x;               // grid width; set from the first value of <heightMap dim>
    /* +0x0004 */ uint32_t         dim_y;               // grid height; set from the second value of <heightMap dim>
    /* +0x0008 */ t3HeightMapCell * cells;              // height cells (6 bytes each), allocated when t3HeightMap is read
    /* +0x0010 */ float            quantizeBias;        // <vertData quantizeBias>; 0.0 after reset and when the attribute does not parse
    /* +0x0014 */ float            quantizeScale;       // <vertData quantizeScale>; 0.0 after reset, 0.1 when the attribute is present but does not parse
    /* +0x0018 */ float            standardHeight;      // <vertData standardHeight>; 0.0 after reset, 8.0 when the attribute is present but does not parse
    /* +0x001C */ float            offset_x;            // world origin X; first value of <heightMap offset>
    /* +0x0020 */ float            offset_y;            // world origin Y; second value of <heightMap offset>
    /* +0x0024 */ float            offset_z;            // world height origin; third value of <heightMap offset>
    /* +0x0028 */ float            scale_x;             // world size of a grid step in X (<heightMap scale>); default 1.0
    /* +0x002C */ float            scale_y;             // world size of a grid step in Y (<heightMap scale>); default 1.0
    /* +0x0030 */ float            scale_z;             // height multiplier (<heightMap scale>); default 1.0
    /* +0x0034 */ float            uvtiling_0;          // first value of <heightMap uvtiling>; default 1.0
    /* +0x0038 */ float            uvtiling_1;          // second value of <heightMap uvtiling>; default 1.0
    /* +0x003C */ float            uvtiling_2;          // third value of <heightMap uvtiling>; default 0.0
    /* +0x0040 */ float            uvtiling_3;          // fourth value of <heightMap uvtiling>; default 0.0
    /* +0x0044 */ uint8_t          _pad[4];
    /* +0x0048 */ SSOString8       vertData_name;       // <vertData name>; default "t3HeightMap"
    /* +0x0058 */ SSOString80      tileSet_name;        // cliff tile set name (<heightMap tileSet>)
    /* +0x00B0 */ SSOString80      textureSet_slot[8];  // texture set names, 8 slots selected by <textureSet i>
    /* +0x0370 */ SSOString40      texture_slot[64];    // texture names, 64 slots selected by <texture i> (from version 114)
    /* +0x0F70 */ uint32_t         blockTexSet_w;       // block grid width, (dim_x-1)/8
    /* +0x0F74 */ uint32_t         blockTexSet_h;       // block grid height, (dim_y-1)/8
    /* +0x0F78 */ uint32_t *       blockTexSet_data;    // one uint32 tile set index per block; allocation zeroes only the first width*height bytes
    /* +0x0F80 */ DynArray         cliffSets;           // array of 56-byte cliff set entries (<cliffSetList>)
    /* +0x0F98 */ DynArray         ramps;               // array of 240-byte ramp entries (<rampList>)
    /* +0x0FB0 */ DynArray         cliffDoodads;        // array of 416-byte cliff doodad entries (<cliffDoodadList>)
    /* +0x0FC8 */ Grid2D           cell_flags;
    /* +0x0FF0 */ SSOString8       cellflags_name;
    /* +0x1000 */ uint32_t         cliffCell_w;         // cliff cell grid width, (dim_x-1)/2
    /* +0x1004 */ uint32_t         cliffCell_h;         // cliff cell grid height, (dim_y-1)/2
    /* +0x1008 */ t3CliffCell *    cliffCell_data;      // cliff cells, 12 bytes each, zeroed on allocation
    /* +0x1010 */ SSOString8       masks_name;          // texture mask name (<masks name>); default "t3TextureMasks"
    /* +0x1020 */ uint32_t         texmask_unk_10;
    /* +0x1024 */ uint32_t         texmask_version;
    /* +0x1028 */ uint32_t         texmask_width;
    /* +0x102C */ uint32_t         texmask_height;
    /* +0x1030 */ void *           texmask_buffer;
    /* +0x1038 */ void *           tex_surface[2];
    /* +0x1048 */ DynArray         vertcol;
    /* +0x1060 */ SSOString8       vertcol_name;
};
```
<!-- /generated: struct:t3HeightMapDesc -->

| XML attribute | Stored at (from v14) | Type | Notes |
|---------------|----------------------|------|-------|
| `tileSet` | `desc+0x58` | SSOString80 (88 B) | Cliff tile set name |
| `uvtiling` | `desc+0x34`, `desc+0x38`, `desc+0x3C`, `desc+0x40` (+0x34..+0x40) | 4× float | Default: 1.0, 1.0, 0.0, 0.0 |
| `offset` | `desc+0x1C`, `desc+0x20`, `desc+0x24` (+0x1C..+0x24) | 3× float | Default: 0.0, 0.0, 0.0 |
| `scale` | `desc+0x28`, `desc+0x2C`, `desc+0x30` (+0x28..+0x30) | 3× float | Default: 1.0, 1.0, 1.0 |
| `dim` | `desc+0x0`, `desc+0x4` (+0x00..+0x04) | 2× int32 | Grid points per direction: map size in cells + 1 |

Note: `uvtiling`, `offset`, `scale`, and `dim` all use a `sscanf`-style parser. For `uvtiling` the code explicitly pre-sets `desc+0x34=1.0f`, `desc+0x38=1.0f`, and `desc+0x3C=0`, `desc+0x40=0`.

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

The cliff set, ramp and cliff doodad arrays of the descriptor (at +0xF80, +0xF98 and +0xFB0) share one 24-byte array header:

<!-- generated: struct:DynArray -->
```c
struct DynArray {                       // 24 bytes (0x18)
    /* +0x00 */ uint32_t         count;        // number of elements
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ uint32_t         capacity;     // allocated element capacity
    /* +0x0C */ uint32_t         grow_factor;  // minimum growth step when the array is enlarged
    /* +0x10 */ void *           data;         // element buffer
};
```
<!-- /generated: struct:DynArray -->

| XML attribute | Effect |
|---------------|--------|
| `num` | Resizes cliff-set array: grows or shrinks (resets excess entries to empty SSO string); sets count |

### `<cliffSet>` element

Each cliff set entry is 56 bytes.

<!-- generated: struct:t3CliffSet -->
```c
struct t3CliffSet {                     // 56 bytes (0x38)
    /* +0x00 */ SSOString8       name;         // cliff set asset name
    /* +0x10 */ uint8_t          _pad_10[32];  // contents not established (unverified)
    /* +0x30 */ uint32_t         index;        // value of <cliffSet i>, the entry's own index
    /* +0x34 */ uint8_t          _pad_34[4];
};
```
<!-- /generated: struct:t3CliffSet -->

| XML attribute | Stored at (within cliff set entry) | Type |
|---------------|-------------------------------------|------|
| `i` | used as array index | uint32 |
| `name` | `cliffSet[i] + 0` | 16 B string |

Index `i` also written to `cliffSet[i] + 48` as a uint32.

---

### `<rampList>` element

Sets the capacity of the ramp array.

The array uses the header shown under `<cliffSetList>`.

| XML attribute | Effect |
|---------------|--------|
| `num` | Grows ramp array if needed |

### `<ramp>` element

Each ramp is 240 bytes (0xF0). Constructed in a local buffer then copied into the array if the ramp is valid.

<!-- generated: struct:t3Ramp -->
```c
struct t3Ramp {                         // 240 bytes (0xF0)
    /* +0x00 */ (object header, 8 bytes)      // runtime object header; not serialised
    /* +0x08 */ uint8_t          valid;       // validity flag, set to 1 on construction; a ramp with 0 is not stored. Not an XML attribute
    /* +0x09 */ uint8_t          _pad_9[3];
    /* +0x0C */ int32_t          dir;         // ramp direction (<ramp dir>), must be below 8
    /* +0x10 */ int32_t          hi;          // high height index (<ramp hi>), must be below 16
    /* +0x14 */ int32_t          lo;          // low height index (<ramp lo>), must be below 16
    /* +0x18 */ t3TerrainTileSet leftLo_ts;   // tile set rectangle from <ramp leftLo>
    /* +0x38 */ t3TerrainTileSet rightLo_ts;  // tile set rectangle from <ramp rightLo>
    /* +0x58 */ t3TerrainTileSet leftHi_ts;   // tile set rectangle from <ramp leftHi>
    /* +0x78 */ t3TerrainTileSet rightHi_ts;  // tile set rectangle from <ramp rightHi>
    /* +0x98 */ t3TerrainTileSet base_ts;     // tile set rectangle from <ramp base>
    /* +0xB8 */ t3TerrainTileSet mid_ts;      // tile set rectangle from <ramp mid>
    /* +0xD8 */ uint32_t         cid;         // cliff ID (<ramp cid>)
    /* +0xDC */ uint32_t         leftLoVar;   // variant number from <ramp leftLoVar>
    /* +0xE0 */ uint32_t         rightLoVar;  // variant number from <ramp rightLoVar>
    /* +0xE4 */ uint32_t         leftHiVar;   // variant number from <ramp leftHiVar>
    /* +0xE8 */ uint32_t         rightHiVar;  // variant number from <ramp rightHiVar>
    /* +0xEC */ uint8_t          _pad_EC[4];
};
```
<!-- /generated: struct:t3Ramp -->

The TileSet struct (32 B) parsed by the `t3TileSet` string parser uses format:
`u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`

| XML attribute | Stored at in t3Ramp | Type |
|---------------|---------------------|------|
| `dir` | `+12` | `uint32_t` |
| `hi` | `+16` | `uint32_t` |
| `lo` | `+20` | `uint32_t` |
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
| `rampHardTileHandles` | string | value is not used; tile UV directions are then normalised from dir for every ramp |

Validity check: a ramp is stored only if the flag at +0x08 is set and `dir < 8 && hi < 16 && lo < 16`.

---

### `<cliffDoodadList>` element

Sets capacity of the cliff-doodad array.

The array uses the header shown under `<cliffSetList>`.

| XML attribute | Effect |
|---------------|--------|
| `num` | Grows doodad array if needed |

### `<cliffDoodad>` element

Each cliff doodad entry is 416 bytes (0x1A0). Constructed in a local buffer then copied in.

<!-- generated: struct:t3CliffDoodad -->
```c
struct t3CliffDoodad {                  // 416 bytes (0x1A0)
    /* +0x000 */ (object header, 8 bytes)      // runtime object header; not serialised
    /* +0x008 */ float            pos[3];      // world position (<cliffDoodad pos>)
    /* +0x014 */ float            pos_copy[3];
    /* +0x020 */ SSOString40      name;        // doodad asset name
    /* +0x050 */ int32_t          rot;         // rotation in quarter turns, 0..3 (<cliffDoodad rot>)
    /* +0x054 */ uint8_t          _pad_54;
    /* +0x055 */ uint8_t          _pad_55[3];
    /* +0x058 */ SSOString260     name_260;    // string of 260-character capacity; use not established
    /* +0x168 */ int32_t          _pad_168;    // zeroed on construction; meaning not established
    /* +0x16C */ int32_t          _pad_16C;    // set to -1 on construction; meaning not established
    /* +0x170 */ int32_t          _pad_170;
    /* +0x174 */ int32_t          _pad_174;
    /* +0x178 */ Grid2D           cell_flags;  // flag grid that is rotated together with rot
};
```
<!-- /generated: struct:t3CliffDoodad -->

| XML attribute | Role |
|---------------|------|
| `name` | Doodad asset name |
| `pos` | 3D position (`sscanf("%f %f %f")`) |
| `rot` | Rotation index (int32) |

---

### `<textureSetList>` / `<textureList>` elements

Both elements share the same handler:

| XML attribute | Effect |
|---------------|--------|
| `num` | Stores count (unverified); no array resize — the slot arrays are fixed |

### `<textureSet>` element

```c
// textureSet entries at desc+0x58*(i+2), for i in [0,7]:
//   i=0 → desc+0xB0, i=1 → desc+0x108, ..., i=7 → desc+0x318
// Each slot is an 88-byte string object.
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects slot index `i` (0-based); gate: `i >= 8` → skip | int32 |
| `name` | `desc+0x58*(i+2)` | 88 B string |

### `<texture>` element (version gated)

**Version gate**: always parsed; `version >= 114` (0x72) and older versions take different paths.

When `version >= 114`:
```c
// texture slot at desc+880 + 48*i, i = 0..63
```

| XML attribute | Stored at | Type |
|---------------|-----------|------|
| `i` | selects the slot: 0-63 from version 114; below 114, `i >= 8` is skipped | int32 |
| `name` | `desc+0x370 + 48*i` | 48 B string |

When `version < 114` (legacy path):
- Copies the tileSet name into textureSet slot 0 (`desc+0xB0`), including the rest of its inline buffer
- Both paths write `name` to `desc+0x370 + 48*i`

---

### `<blockTextureSetList>` element

Calls the `t3HeightMapDesc` texture-set allocator:

```c
// Computes: w = (dim_x - 1) >> 3, h = (dim_y - 1) >> 3
// Stores: desc+0xF70 = w, desc+0xF74 = h
// Allocates: desc+0xF78 = malloc(w * h * 4)  (uint32 per cell)
// Zeroes only the first w*h bytes of the buffer
```

No attributes parsed from XML; the array size derives from `dim`.

### `<blockTextureSet>` element

<!-- generated: struct:BlockTextureSetsEntry -->
```c
struct BlockTextureSetsEntry {          // 4 bytes (0x4)
    /* +0x00 */ uint32_t         tileSet_index;  // value of <blockTextureSet tileSet> for one 8x8 block
};
```
<!-- /generated: struct:BlockTextureSetsEntry -->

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
| `num` | parsed and ignored; the size comes from dim |

### `<cc>` cliff cell element

Each cliff cell is 12 bytes:

<!-- generated: struct:t3CliffCell -->
```c
struct t3CliffCell {                    // 12 bytes (0xC)
    /* +0x00 */ uint32_t         index;  // cell index (<cc i>)
    /* +0x04 */ uint32_t         f;      // flags (<cc f>), 1 if unparsed; bit 2 is cleared for version 112 and older
    /* +0x08 */ uint16_t         cid;    // cliff ID (<cc cid>), default 0
    /* +0x0A */ uint16_t         cvar;   // cliff variant (<cc cvar>), default 0
};
```
<!-- /generated: struct:t3CliffCell -->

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
| `< 114` (0x72) | `version < 0x72` | `texture` element copies the tileSet name to textureSet slot 0, then writes `desc+0x370+48*i` for `i < 8` |
| `>= 114` (0x72) | `version >= 0x72` | `texture` element uses new path: writes directly to `desc+0x370+48*i` |
| `<= 112` (0x70) | `version <= 0x70` on `<cc f=...>` | Clears bit2 of `f` field (`&= ~4`) |
| Default (init) | always | the `t3Terrain` reset routine sets version=115 before reading |

---

## XML Parse Dispatch Pattern

The function uses a flat if-else chain of case-sensitive tag comparisons:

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

Floats are written with `"%f"`; tile sets with `u(%e, %e) r(%e, %e) c=(%e, %e) w=%e h=%e`. The binary chunks written alongside the XML carry the magics `HMAP` (`0x50414D48`), `VTCL` (`0x4C435456`) and `LFCT` (`0x5443464C`).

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

Entries are 56 bytes: the name, and the index at +0x30 (see `<cliffSet>` above).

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
| `rot` | `+0x50` | `int32_t` | signed decimal |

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

`num` = ((dim_x−1)/2) × ((dim_y−1)/2) cliff cells; `numOccupied` counts the cells written (cells with `f == 0 && cid == 0` are skipped).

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
| `VTCL` | the `t3VertCol` writer |
| `LFCT` | the `t3CellFlags` writer |
| (varies) | the `t3HardTile` writer |
| (varies) | the `t3FluffDoodad` writer |
| (varies) | the `t3TextureMasks` writer |

---

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. `attributes` and `reader` of `t3Terrain_XmlRead` are objects of the XML parser; the third parameter of `t3CliffDoodad_SetPosition` is unknown, and the XML reader passes 0.

<!-- generated: functions:t3terrain-xml -->
| Prototype | Purpose |
|---|---|
| `void t3Terrain_XmlRead(t3TerrainXmlHandler * self, const char * element, void * attributes, void * reader)` | Start-element handler of t3Terrain.xml: compares the element name and stores its attributes in the terrain container. |
| `t3HeightMapDesc * t3HeightMapDesc_Init(t3HeightMapDesc * self)` | Constructor of the descriptor; source of the defaults (scale 1, uvtiling 1 1 0 0, member file names, masks version 102). |
| `void t3HeightMapDesc_Reset(t3HeightMapDesc * self)` | Frees and resets the descriptor; runs when the `<heightMap>` element is entered. |
| `float * t3HeightMapDesc_GetWorldBounds(const t3HeightMapDesc * self, float * out_bounds)` | World rectangle of the terrain as min x, min y, max x, max y: offset, and offset + (dim - 1) * scale. |
| `void t3HeightMapDesc_AllocBlockTextureSets(t3HeightMapDesc * self)` | Allocates one uint32 per 8 x 8 block; only the first width * height bytes are zeroed. |
| `void t3HeightMapDesc_AllocCliffCells(t3HeightMapDesc * self)` | Allocates and zeroes the cliff cells, 12 bytes per 2 x 2 grid cells. |
| `void t3Ramp_OrientAxes(t3Ramp * self)` | After the attributes are read, negates the r axis of leftLo, leftHi, mid and base where it points away from the side given by `dir`. |
| `bool t3Ramp_IsValid(const t3Ramp * self)` | A ramp is stored only if its flag is set, dir < 8, hi < 16 and lo < 16 (signed compares). |
| `void t3CliffDoodad_SetPosition(t3CliffDoodad * self, const float * pos, void * unknown_3)` | Stores the `pos` attribute in both position members. |
| `void t3CliffDoodad_SetRotation(t3CliffDoodad * self, int32_t rot)` | Reduces `rot` to 0..3 (negative values wrap) and turns the cell flag grid by the difference to the old rotation. |
| `bool t3Terrain_SaveToArchive(CTerrain3 * terrain, PathView * base_path)` | Editor: Writes t3Terrain.xml and, between its elements, the binary files; no water file is written. |
<!-- /generated: functions:t3terrain-xml -->

<!-- generated: struct:t3TerrainXmlHandler -->
```c
struct t3TerrainXmlHandler {            // 16 bytes (0x10)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ CTerrain3 *      terrain;
};
```
<!-- /generated: struct:t3TerrainXmlHandler -->

## Cross-References

- [t3heightmap.md](t3heightmap.md) — documents the binary `t3HeightMap` file format; uses `quantizeBias`, `quantizeScale`, and `standardHeight` read here to dequantize height values
- [t3texturemasks.md](t3texturemasks.md) — the `masks_name` field (at `+4112`) names the texture mask layer set
- [mapinfo.md](mapinfo.md) — `TextureSets` and `Textures` map props panes relate to the texture/textureSet arrays here
