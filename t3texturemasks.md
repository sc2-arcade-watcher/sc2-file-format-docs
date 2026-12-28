# t3TextureMasks File Format

Binary terrain texture blend mask file stored inside SC2Map/SC2Mod archives. Contains per-texel blend weights (8 x 8 texels per terrain cell) for up to 8 terrain texture layers, packed across 2 GPU textures with 4 channels each (alpha-splatting).

## On-Disk Format

### Header (64 bytes)

<!-- generated: struct:t3TextureMasksHeader -->
```c
struct t3TextureMasksHeader {           // 64 bytes (0x40)
    /* +0x00 */ uint32_t         magic;        // 'MASK' (0x4B53414D)
    /* +0x04 */ uint32_t         version;      // at most 102; 102 = tiled 4-bit layers, lower = two raw 16-bit planes
    /* +0x08 */ uint32_t         reserved;     // must be 0
    /* +0x0C */ uint32_t         width;        // mask width in texels (a terrain cell spans 8); at most 2048, multiple of 64
    /* +0x10 */ uint32_t         height;       // mask height in texels (a terrain cell spans 8); at most 2048, multiple of 64
    /* +0x14 */ uint8_t          padding[44];  // read with the header, not used; written as zeros
};
```
<!-- /generated: struct:t3TextureMasksHeader -->

<!-- generated: bytes:t3TextureMasksHeader -->
<img src="img/bytes/t3TextureMasksHeader.svg" alt="Byte map of t3TextureMasksHeader">

<!-- /generated: bytes:t3TextureMasksHeader -->

### Validation Rules

The readers enforce:

1. `magic == 0x4B53414D` ("MASK" in ASCII, little-endian)
2. `reserved == 0`
3. `version <= 102`
4. `width <= 2048` and `width % 64 == 0`
5. `height <= 2048` and `height % 64 == 0`

### Data Section

Format depends on `version`:

#### Version >= 102 — Tiled Nibble Format

Data is **8 contiguous layers**, each stored in **64×64 texel tiles** with no gaps or padding between layers:

```
For each layer (0..7):
  For each tile_row (0 .. ceil(height/64) - 1):
    For each tile_col (0 .. ceil(width/64) - 1):
      2048 bytes: 64×64 texels, nibble-packed
```

Layers 0–3 are loaded into GPU texture 0; layers 4–7 into GPU texture 1. The engine's reader uses a `2 × 4` nested loop (2 textures × 4 layers), but the file layout is 8 flat sequential layers.

**Tile encoding**: each tile is 2048 bytes = 64 rows × 32 bytes/row. Each byte packs two horizontally adjacent cells:

```
byte = (cell_even << 4) | cell_odd
```

where `cell_even` and `cell_odd` are 4-bit blend weights (0–15). High nibble = even column, low nibble = odd column.

**Tile dimensions**:
```c
num_tiles_x = (width  + 63) / 64;   // ceil(width / 64)
num_tiles_y = (height + 63) / 64;   // ceil(height / 64)
```

**Total data size** (v >= 102):
```
8 layers × num_tiles_x × num_tiles_y × 2048 bytes
```

**Nibble expansion on load**: each 4-bit value N (0–15) is expanded to 8-bit by duplicating the nibble:
```
expanded = (N << 4) | N    // equivalently: N * 17
```
This maps 0→0, 1→17, ..., 15→255 — a linear scale to full 8-bit range. The expansion is used in 32-bit texture mode (8 bits per channel); in 16-bit mode (4 bits per channel), the original nibble is used directly.

**Row order within tiles**: rows are stored in ascending Y order (Y=0 first). The GPU reader writes them bottom-to-top into the texture surface (GPU textures use a bottom-left origin).

#### Version < 102 — Raw Pixel Format

Data is stored as raw pixel rows for 2 textures, read directly into the texture surface:

```
For each texture (0..1):
  height rows × (2 × width) bytes, ascending Y order
```

Each pixel is 2 bytes (16-bit), containing 4 channels of 4 bits each — the same channel layout as the in-memory 16-bit texture format. The GPU reader fills the texture bottom-to-top (Y-flip for bottom-left origin).

**Total data size** (v < 102):
```
2 textures × height × 2 × width bytes = 4 × width × height bytes
```

An alternate reader (the `t3TextureMasks` CPU-path reader) reads the old format as a flat `4 × width × height` byte block (both textures combined).

### Read Order

Every read in file order, as the header `include/sc2/format/t3_texture_masks.hpp` does it. Checked on real files: version 102; other versions follow the client's reader.

<!-- generated: stream:t3_texture_masks -->
**T3TextureMasks**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `magic` | `u32` |  | all |  |
| `version` | `u32` |  | all |  |
| `reserved` | `u32` |  | all | one of `[0]` |
| `width` | `u32` |  | all | one of `[0, 64, 128, 192, 256, 320, 384, 448, 512, 576, 640, 704, 768, 832, 896, 960, 1024, 1088, 1152, 1216, 1280, 1344, 1408, 1472, 1536, 1600, 1664, 1728, 1792, 1856, 1920, 1984, 2048]` |
| `height` | `u32` |  | all | one of `[0, 64, 128, 192, 256, 320, 384, 448, 512, 576, 640, 704, 768, 832, 896, 960, 1024, 1088, 1152, 1216, 1280, 1344, 1408, 1472, 1536, 1600, 1664, 1728, 1792, 1856, 1920, 1984, 2048]` |
|  | `bytes[44]` |  | all | read and ignored |
| `planes` | `raw` | 4 * width * height | up to 101 |  |
| `tiles` | `bytes[2048]` | 8 * ceil_div(width, 64) * ceil_div(height, 64) | 102+ |  |
<!-- /generated: stream:t3_texture_masks -->

## In-Memory Pixel Layout

Blend weights are packed into either 16-bit or 32-bit pixels, selected at runtime based on GPU capabilities:

### 16-bit Mode (4 bits per channel)

```
Bit 15       Bit 12  Bit 11       Bit 8   Bit 7        Bit 4   Bit 3        Bit 0
 ┌─────────────┬─────────────┬─────────────┬─────────────┐
 │   Layer 0   │   Layer 1   │   Layer 2   │   Layer 3   │
 │  (bits 12-15)│  (bits 8-11) │  (bits 4-7)  │  (bits 0-3)  │
 └─────────────┴─────────────┴─────────────┴─────────────┘
```

### 32-bit Mode (8 bits per channel)

```
Byte 3 (bits 24-31)   Byte 2 (bits 16-23)   Byte 1 (bits 8-15)   Byte 0 (bits 0-7)
 ┌────────────────┬────────────────┬────────────────┬────────────────┐
 │    Layer 0     │    Layer 1     │    Layer 2     │    Layer 3     │
 └────────────────┴────────────────┴────────────────┴────────────────┘
```

The format selection depends on a GPU capability flag at renderer_caps+48 bit 0:
- Bit clear → 32-bit mode (`DWORD` access)
- Bit set → 16-bit mode (`WORD` access)

## Blend Channel Semantics

Each texture holds 4 blend channels. With 2 textures, the system supports **8 terrain texture layers** total:

| Texture | Layer | Pixel Position (16-bit) | Terrain Texture Slot |
|---------|-------|------------------------|---------------------|
| 0 | 0 | bits 12–15 | Texture slot 0 |
| 0 | 1 | bits 8–11 | Texture slot 1 |
| 0 | 2 | bits 4–7 | Texture slot 2 |
| 0 | 3 | bits 0–3 | Texture slot 3 |
| 1 | 0 | bits 12–15 | Texture slot 4 |
| 1 | 1 | bits 8–11 | Texture slot 5 |
| 1 | 2 | bits 4–7 | Texture slot 6 |
| 1 | 3 | bits 0–3 | Texture slot 7 |

The terrain texture paths are the 8 `<textureSet>` names of the terrain XML (see [t3terrain-xml.md](t3terrain-xml.md)).

## Half-Resolution Loading

The GPU reader accepts a `half_res` flag (third parameter). When set:
- Output dimensions are halved: `width >>= 1`, `height >>= 1`
- For version >= 102: every other row is skipped, every other column is sampled
- For version < 102: rows are read in pairs, alternating pixels are taken

## In-Memory Descriptor

The t3TextureMasks descriptor is a 56-byte sub-struct within the terrain container:

<!-- generated: struct:t3TextureMasksDescriptor -->
```c
struct t3TextureMasksDescriptor {       // 56 bytes (0x38)
    /* +0x00 */ SSOString8       name;      // string holding the file type name "t3TextureMasks"
    /* +0x10 */ uint32_t         reserved;  // copy of the header reserved word; always 0 because other values are rejected
    /* +0x14 */ uint32_t         version;   // copy of the header version; 102 before a file is loaded
    /* +0x18 */ uint32_t         width;     // header width; halved by a half-resolution load
    /* +0x1C */ uint32_t         height;    // header height; halved by a half-resolution load
    /* +0x20 */ uint8_t *        pixels;    // CPU copy of the masks: two planes of 16-bit texels, 4 * width * height bytes
    /* +0x28 */ void *           texture0;  // GPU texture for layers 0-3
    /* +0x30 */ void *           texture1;  // GPU texture for layers 4-7
};
```
<!-- /generated: struct:t3TextureMasksDescriptor -->

The descriptor is at offset +4112 of the terrain container.

## Writer

The writer is present in the Editor binary only. It always writes **version 102** (tiled format). The writer reads from the 16-bit pixel array, extracts each layer's 4-bit channel, and packs pairs of cells into nibble bytes within 64×64 tiles.

The writer header output sequence:
1. `magic` = 0x4B53414D (4 bytes)
2. `version` = 102 (4 bytes)
3. `reserved` = 0 (4 bytes, from descriptor field)
4. `width` (4 bytes)
5. `height` (4 bytes)
6. 44 bytes of zero padding

Then 2 textures × 4 layers × tiles of 2048 bytes each.

## Reader and Writer Behaviour

- **GPU-path reader** (`t3TextureMasks`): Main reader: parses MASK header, decodes nibble data into GPU textures. Version >= 102 uses tiled 64x64 decode; version < 102 reads raw rows.
- **CPU-path reader** (`t3TextureMasks`): CPU reader: parses MASK header, decodes into CPU memory (the CPU pixel array). For v < 102, reads 4*w*h bytes flat. For v >= 102, decodes tiled data to 16-bit pixels.
- **Writer** (`t3TextureMasks`): Editor-only writer: always writes version 102 tiled format. Reads from the 16-bit pixel array, extracts per-layer nibbles.
- **Descriptor initializer** (`t3TextureMasks`): Sets name = "t3TextureMasks", version = 102, clears dimensions and texture pointers.
- **Terrain copy routine** (`t3TextureMasks`): Copies width, height, and GPU texture references from terrain container to standalone descriptor.

## Functions

Client functions, build 5.0.15.96921; writers exist only in the Editor and are marked. The GPU reader always opens the name `t3TextureMasks`, the CPU reader the name in the descriptor.

<!-- generated: functions:t3texturemasks -->
| Prototype | Purpose |
|---|---|
| `t3TextureMasksDescriptor * t3TextureMasksDescriptor_Init(t3TextureMasksDescriptor * self)` | Sets the file name and version 102, clears sizes, buffer and textures. |
| `bool t3TextureMasks_ReadCPU(t3TextureMasksDescriptor * self, const PathView * base_path, uint32_t target_width, uint32_t target_height)` | Decodes the masks into the 16-bit pixel buffer and resamples it to the target size; a target of 0 keeps the file size. |
| `bool t3TextureMasks_ReadGPU(t3TextureMasksDescriptor * self, const PathView * base_path, bool half_res)` | Decodes the masks straight into two GPU textures, optionally at half size. |
| `void t3TextureMasks_Resample(t3TextureMasksDescriptor * self, uint32_t width, uint32_t height)` | Nearest-neighbour resampling of both 16-bit planes to a new size. |
| `bool t3TextureMasks_Write(const t3TextureMasksDescriptor * self, const PathView * base_path)` | Editor: Writes version 102 tiles from the 16-bit pixel buffer. |
<!-- /generated: functions:t3texturemasks -->

## Community Implementation Cross-Reference

[`sc2-texture-scanner/scanner.py`](https://github.com/Talv/sc2-texture-scanner) provides an independent Python reader using the `construct` library. Cross-referencing confirms:

- **Header**: identical 64-byte layout (magic, version, "unknown" field, sizeX, sizeY, 44-byte padding)
- **Data layout**: reads 8 flat layers sequentially — matches this spec
- **Nibble extraction**: `byte >> 4` (even cell) / `byte & 0x0F` (odd cell) — matches
- **Tile iteration**: decomposes each 64×64 tile as `8 lines × 8 rows × 64 cols`, equivalent to a flat 64×64 grid with `offset = row * 32 + col / 2`

**Known bug in community code**: `blocksY` is computed from `sizeX` instead of `sizeY` — only produces correct results on square maps.

## Related Documentation

- [t3heightmap.md](t3heightmap.md) — companion terrain file
- [t3terrain-xml.md](t3terrain-xml.md) — the `masks_name` field links the XML descriptor to this format
- [terrain-loading-pipeline.md](terrain-loading-pipeline.md) — full 7-file load sequence, dispatcher, CPU/GPU paths
