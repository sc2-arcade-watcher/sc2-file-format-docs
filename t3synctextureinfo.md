# t3SyncTextureInfo File Format

Binary per-cell **terrain texture assignment** stored inside SC2Map archives. Third member of the
terrain-sync family (with [t3SyncHeightMap](t3syncheightmap.md) and [t3SyncCliffLevel](t3synccliff.md)):
it provides fixed-precision terrain-texture data that is bit-identical across all clients for
**deterministic multiplayer simulation**. It carries the deterministic copy of the texture-set / texture
name assignment (mirroring `t3Terrain.xml`'s `textureSetList`/`textureList`) plus a per-cell texture-index
grid.

## On-Disk Format

Read by the `t3SyncTextureInfo` reader from the map archive member named `"t3SyncTextureInfo"`.
Unlike the other sync files, grid dimensions come from the file header. All fields are read through the
buffered `StreamReader`.

### Header (4 or 5 × uint32)

```
uint32  magic       // 0x54585452 ("RTXT", little-endian bytes R,T,X,T) — validated; mismatch aborts
uint32  version     // < 101: 1 implicit texture-set, 4-byte cells; >= 101: set_count field + 8-byte cells
uint32  width       // grid width  (cells)
uint32  height      // grid height (cells)
uint32  set_count   // number of texture-sets — present only when version >= 101 (else implicitly 1)
```

### Texture-Set Name Table

For each of `set_count` texture-sets (the client has room for 8 and does not check the count, so a file must not hold more), **8** texture name strings are read via
string reads, giving up to **64** names total (`SSOString40`, one per texture layer). This
matches `t3Terrain.xml`'s "8 textureSets × 8 textures = 64 textures" layout.

```
for set in [0, set_count):        // must not be more than 8
    for tex in [0, 8):
        cstring  texture_name     // null-terminated, at most 39 bytes; read into texture_names[set*8 + tex]
```

### Cell Grid

`width × height` cells in row-major order. Each cell's on-disk size is version-dependent:

```
// version <  101:  uint32 texture_index                          (4 bytes/cell)
// version >= 101:  uint32 texture_index ; uint32 texture_set      (8 bytes/cell)
```

The two fields form an 8×8 index into the 64-entry name table: the selected texture name is
`texture_names[texture_set * 8 + texture_index]`, where both indices are **0–7**. Only the low byte of
`texture_index` is retained in memory. `texture_set` is read only for version ≥ 101 (0 otherwise — so
old maps implicitly use texture-set 0).

### Read order

<!-- generated: stream:t3_sync_texture_info -->
**T3SyncTextureInfo**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `magic` | `u32` |  | all |  |
| `version` | `u32` |  | all |  |
| `width` | `u32` |  | all |  |
| `height` | `u32` |  | all |  |
| `set_count` | `u32` |  | 101+ | otherwise `1`; number of texture sets |
| `texture_names` | `strz` | set_count * 8 | all | capped at `40`; 8 names per set: index = set * 8 + slot |
| `cells` | `T3SyncTextureInfoFileCell` | width * height | all | row by row: index = y * width + x |

**T3SyncTextureInfoFileCell**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `texture_index` | `u32` |  | all | only the low byte is kept |
| `texture_set` | `u32` |  | 101+ | otherwise `0` |
<!-- /generated: stream:t3_sync_texture_info -->

No real file of this kind was available to check the reader.

## In-Memory Layout

<!-- generated: struct:t3SyncTextureInfoCell -->
```c
struct t3SyncTextureInfoCell {          // 8 bytes (0x8)
    /* +0x00 */ uint32_t         texture_index;  // texture slot within the set; only the low byte of the file value is kept; lookup accepts 0-7
    /* +0x04 */ uint32_t         texture_set;    // texture set index; read from version 101 on, else 0; lookup accepts 0-7
};
```
<!-- /generated: struct:t3SyncTextureInfoCell -->

<!-- generated: struct:t3SyncTextureInfoState -->
```c
struct t3SyncTextureInfoState {         // 527376 bytes (0x80C10)
    /* +0x00000 */ int32_t          origin_x;           // width / 2 - 128 when the file width exceeds 256, else 0
    /* +0x00004 */ int32_t          origin_y;           // height / 2 - 128 when the file height exceeds 256, else 0
    /* +0x00008 */ int32_t          width;              // origin_x + 256 when the file width exceeds 256, else the file width
    /* +0x0000C */ int32_t          height;             // origin_y + 256 when the file height exceeds 256, else the file height
    /* +0x00010 */ t3SyncTextureInfoCell cells[65536];  // 256 x 256, row stride 256; zeroed before the file cells are read
    /* +0x80010 */ SSOString40      texture_names[64];  // 8 texture sets of 8 names; index = texture_set * 8 + texture_index
};
```
<!-- /generated: struct:t3SyncTextureInfoState -->

The cell grid is zeroed (`memset` `0x80000`) before the read loop, so absent cells default to
`texture_index 0`. Each cell is written as a QWORD `{texture_index, texture_set}` at
`cells[row * 256 + col]` — a fixed 256-cell row stride independent of the actual grid width.

The state is a single global instance, filled by the simulation-load step.

### Centering for Oversized Maps

Identical to the other sync grids: maximum dimension is **256** cells; for larger grids the header records
`origin = dim/2 - 128`, `effective = origin + 256`; cell data is still indexed from 0.

### No Fallback

Unlike `t3SyncCliffLevel` (which derives from the sync heightmap when its file is missing), a failed
stream open **or** a magic mismatch causes the reader to free its scratch strings and return without touching
the state. There is no reconstruction path.

### Cell Accessors

- **Lookup by position.** Positions are Q12 fixed-point world units `{x, y}`: `cell_x = x >> 12`,
  `cell_y = y >> 12`, bounds-checked against the effective grid extent. The cell is
  `cells[cell_x + cell_y * 256]`; it must have `texture_set < 8` and `texture_index < 8`. The result is
  `texture_names[texture_set * 8 + texture_index]`. Callers convert a float position with `pos * 4096.0` and map
  the returned texture name to a physics material.
- **Grid validity.** The grid is valid (file loaded) when `origin_x < width && origin_y < height`; callers check
  this before a position lookup.

## Functions

Client functions, build 5.0.15.96921. `out_texture` receives an 8-byte texture reference whose type is unknown.

<!-- generated: functions:t3synctextureinfo -->
| Prototype | Purpose |
|---|---|
| `void t3SyncTextureInfo_Read(t3SyncTextureInfoState * state)` | Loads the texture names and the cell grid; leaves the state untouched if the file is missing or the magic differs. |
| `bool t3SyncTextureInfo_IsGridValid(const t3SyncTextureInfoState * state)` | True when the grid has a non-empty extent, that is when a file was loaded. |
| `void t3SyncTextureInfo_LookupTextureAtPos(const t3SyncTextureInfoState * state, const int32_t * pos_q12, uint64_t * out_texture)` | Texture name of the cell at a Q12 fixed-point position; the output is not written outside the grid or for an index above 7. |
<!-- /generated: functions:t3synctextureinfo -->

## Related

- [t3syncheightmap.md](t3syncheightmap.md) — sync heightmap (per-cell heights) for deterministic simulation
- [t3synccliff.md](t3synccliff.md) — sync cliff levels (per-cell cliff levels) for deterministic simulation
- [t3terrain-xml.md](t3terrain-xml.md) — terrain descriptor XML; source of the 8 textureSets × 8 textures the name table mirrors
- [t3texturemasks.md](t3texturemasks.md) — rendering-side per-cell texture blend masks (separate from this sim-side assignment)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
