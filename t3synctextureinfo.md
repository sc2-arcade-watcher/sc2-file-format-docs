# t3SyncTextureInfo File Format

Binary per-cell **terrain texture assignment** stored inside SC2Map archives. Third member of the
terrain-sync family (with [t3SyncHeightMap](t3syncheightmap.md) and [t3SyncCliffLevel](t3synccliff.md)):
it provides fixed-precision terrain-texture data that is bit-identical across all clients for
**deterministic multiplayer simulation**. It carries the deterministic copy of the texture-set / texture
name assignment (mirroring `t3Terrain.xml`'s `textureSetList`/`textureList`) plus a per-cell texture-index
grid.

## On-Disk Format

Read by `t3SyncTextureInfo__Read` from the map archive member named `"t3SyncTextureInfo"`.
Like the other sync files, grid dimensions come from the file header. All fields are read through the
buffered `StreamReader`.

### Header (5 × uint32)

```
uint32  magic       // 0x54585452 ("RTXT", little-endian bytes R,T,X,T) — validated; mismatch aborts
uint32  version     // < 101: 1 implicit texture-set, 4-byte cells; >= 101: set_count field + 8-byte cells
uint32  width       // grid width  (cells)
uint32  height      // grid height (cells)
uint32  set_count   // number of texture-sets — present only when version >= 101 (else implicitly 1)
```

### Texture-Set Name Table

For each of `set_count` texture-sets (max 8), **8** texture name strings are read via
`StreamReader__ReadString`, giving up to **64** names total (`SSOString40`, one per texture layer). This
matches `t3Terrain.xml`'s "8 textureSets × 8 textures = 64 textures" layout.

```
for set in [0, set_count):        // set_count <= 8
    for tex in [0, 8):
        SSOString  texture_name   // variable-length, read into texture_names[set*8 + tex]
```

### Cell Grid

`width × height` cells in row-major order. Each cell's on-disk size is version-dependent:

```
// version <  101:  uint32 texture_index                       (4 bytes/cell)
// version >= 101:  uint32 texture_index ; uint32 field1        (8 bytes/cell)
```

Only the **low byte** of `texture_index` is retained in memory (values 0–255, indexing the name table).
`field1` is read only for version ≥ 101 (stored as 0 otherwise).

## In-Memory Layout

```c
struct t3SyncTextureInfo__Cell {       // 8 bytes
    /* +0x00 */ uint32  texture_index; // low byte of the disk dword — selects one of up to 64 texture names
    /* +0x04 */ uint32  field1;        // second disk dword (version >= 101; else 0)
};

struct t3SyncTextureInfo__State {      // 0x80C10 = 527,376 bytes
    /* +0x00000 */ int32   origin_x;               // centering offset for maps > 256 cells (else 0)
    /* +0x00004 */ int32   origin_y;
    /* +0x00008 */ int32   width;                  // effective width  = origin_x + 256 when centered
    /* +0x0000C */ int32   height;                 // effective height = origin_y + 256 when centered
    /* +0x00010 */ t3SyncTextureInfo__Cell cells[65536];  // 256 x 256, row stride 256 — 0x80000 bytes
    /* +0x80010 */ SSOString40 texture_names[64];  // up to 8 texture-sets x 8 names (stride 48)
};
```

The cell grid is zeroed (`memset` `0x80000`) before the read loop, so absent cells default to
`texture_index 0`. Each cell is written as a QWORD `{texture_index, field1}` at
`cells[row * 256 + col]` — a fixed 256-cell row stride independent of the actual grid width.

### Centering for Oversized Maps

Identical to the other sync grids: maximum dimension is **256** cells; larger maps are centered with
`origin = dim/2 - 128`, `effective = origin + 256`.

### No Fallback

Unlike `t3SyncCliffLevel` (which derives from the sync heightmap when its file is missing), a failed
stream open **or** a magic mismatch causes the reader to free its scratch strings and return, leaving the
grid zeroed. There is no reconstruction path.

## Related

- [t3syncheightmap.md](t3syncheightmap.md) — sync heightmap (per-cell heights) for deterministic simulation
- [t3synccliff.md](t3synccliff.md) — sync cliff levels (per-cell cliff levels) for deterministic simulation
- [t3terrain-xml.md](t3terrain-xml.md) — terrain descriptor XML; source of the 8 textureSets × 8 textures the name table mirrors
- [t3texturemasks.md](t3texturemasks.md) — rendering-side per-cell texture blend masks (separate from this sim-side assignment)
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full terrain file loading sequence
