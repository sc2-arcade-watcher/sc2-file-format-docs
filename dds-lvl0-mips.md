# DDS textures, mip chains, and the `.lvl<N>` streamed-level siblings

> Observed on S2C 5.0.15.96921.

## 1. What `.lvl<N>` is

`.lvl<N>` is **not** a distinct file format and **not** an asset type. It is a *sibling naming
convention*: a texture's mip data may live in a file whose extension has been replaced with
`.lvl` + a level number.

The engine's extension-to-asset-type classifier has no `.lvl` case at all:

| Code | Extensions |
|---|---|
| 1 (texture) | `.dds` `.tga` `.jpg` `.png` `.bmp` |
| 2 (model) | `.m3` `.m3a` |
| 3 (audio) | `.wav` `.mp3` `.ogg` |
| 4 (video) | `.ogv` |
| 5 (shader) | `.fxe` |
| 0 | unmatched, **including `.lvl0`** |

The one place the literal string `".lvl0"` is used is a file-change notification handler where `.dds`
and `.lvl0` share a single branch, which indicates the engine treats a `.lvl0` as a peer of its
`.dds` rather than as its own kind of asset.

### 1.1 Path construction

The sibling path is built by **extension replacement**, not suffixing: `.lvl` plus the decimal level
number replaces everything from the extension separator to the end of the path.

```
Assets/Textures/CleanBeam.dds   ->   Assets/Textures/CleanBeam.lvl0
```

Two code paths build such a path: the streaming mip reader always asks for level `0`; a second helper
accepts any `N`, probes whether `<base>.lvl<N>` resolves in the virtual file system and falls back to
the base path if it does not.

## 2. Where mip bytes come from

The streaming mip reader selects between two sources with a single residency test on the **base** path:

- **Source A: the base file is resident locally.** Mips are read straight out of the `.dds`. The seek
  offset of each level comes from the texture database's per-level table (16 bytes per level).
- **Source B: the base file is not resident.** The reader switches to `<base>.lvl0` and seeks from a
  fixed base of **128**, not from a database offset.

In both cases it then opens the file, seeks, and reads one block per kept mip level.

### 2.1 The `128` constant

In the `.lvl0` branch the read offset is `128 + sum(sizes of skipped levels)`; the per-level sizes
are accumulated from the texture database table. The base-file branch instead takes an absolute offset
directly from that table.

`128` is the standard DDS header size (4-byte `"DDS "` magic + 124-byte `DDS_HEADER`). Together with the
fact that skipped-level sizes are accumulated *within the file*, this means a `.lvl0` is **a complete,
standalone DDS-format container holding a mip chain**, not a single loose mip level. The same reading
is confirmed independently by the texture file-header reader, which reads exactly 128 bytes from the
start of a texture file, hands them to the header parser, and logs `"WARNING: Corrupt texture "` if
the read fails or `"WARNING: Texture DB does not match file info or file is corrupt for "` if the parse
fails.

### 2.2 What a `.lvl0` contains (verified against extracted CASC files)

Confirmed byte-exactly against `.dds`/`.lvl0` pairs extracted from SC2 and Heroes of the Storm CASC:

| File | `.dds` | `.lvl0` |
|---|---|---|
| `cleanbeam` | 128x128 DXT1, 8 mips, 11,064 B | **64x64** DXT1, 7 mips, 2,872 B |
| `cleanbeam_b` / `_c` / `_c_edge` / `cleanbeambias` | 128x128 DXT1, 8 mips, 11,064 B | **64x64** DXT1, 7 mips, 2,872 B |
| `storm_rockdebrissculptchar_diffuse` | 256x256 DXT5, 9 mips, 87,536 B | **64x64** DXT5, 7 mips, 5,616 B |
| `storm_rockdebrissculpt_normal` | 256x256 DXT5, 9 mips, 87,540 B | **64x64** DXT5, 7 mips, 5,616 B |

Every size matches the closed form `sum(ceil(w/4)*ceil(h/4)*bytes_per_block over the full chain) + 128`:

```
128x128 DXT1 full chain + 128 hdr = 11064   (matches)
 64x64  DXT1 full chain + 128 hdr =  2872   (matches)
256x256 DXT5 full chain + 128 hdr = 87536   (matches)
 64x64  DXT5 full chain + 128 hdr =  5616   (matches)
```

So a `.lvl0` is **a self-contained, downscaled DDS**: its own `DDS ` magic, its own 128-byte header and
its own complete mip chain, capped at **64x64 regardless of the source resolution** (both 128x128 and
256x256 sources produce 64x64 `.lvl0` files). It is the low-detail streaming stand-in served while the
full-resolution `.dds` is not locally resident. That is why the reader seeks to a literal `128` in
the `.lvl0` branch: it is skipping the sibling file's own DDS header.

> `storm_rockdebrissculpt_normal.dds` is 87,540 B, 4 bytes over the closed form; the diffuse of the
> same dimensions is exact. The trailing bytes are unexplained.

## 3. Mip selection: the Texture Quality mechanism

A planning routine (the engine's own name for it is `GetMipsToKeepAndSkip`, from the log string
`"WARNING: GetMipsToKeepAndSkip() failed for "`) decides how many mip levels to keep and how many to
skip for a texture, given its texture-database record, a 4-entry per-quality keep table and the
Texture Quality index (an index of 4 or more, or a table entry of 0, keeps all levels).

### 3.1 Texture DB record fields used

| Field | Meaning |
|---|---|
| byte 0 | total mip levels the texture logically has |
| byte 1 | mip levels **resident locally** (streaming budget) |
| `uint32` at +0, mask `0xF000000` | format class |
| `uint32` at +4 | packed dimensions: low `u16` = width, high `u16` = height |

### 3.2 Normal path

1. `keep = keepTable[quality]`, clamped to the total level count.
2. **Streaming fallback.** If the render API is `GLSimple` (index 6), the resident count is non-zero and smaller
   than the total, an NGDP session is active and the file is not resident, `keep` drops to the
   resident count. On the default `Direct3D9` backend this clamp never fires; the `.lvl0` fallback of
   section 2 is not API-gated and still applies.
3. `skip = total - keep`.
4. **Maximum-dimension clamp.** While `(width >> skip)` or `(height >> skip)` exceeds the device's
   maximum texture dimension, increment `skip` and decrement `keep`. Fails if another step is needed while `keep` is already 1.
5. **Minimum-size clamp.** For block-compressed formats (format class `<= 0x3000000`) the floor is
   4 texels: each step sets `keep` to 1 and decrements `skip` until `(width >> skip) >= 4` and `(height >> skip) >= 4`.

Skipping drops the *largest* levels (dimensions are right-shifted by `skip`); that is what the
Texture Quality slider does.

### 3.3 The mipless early-out

The first test of the routine is whether the record has exactly one level (no mip chain):

```c
if ( *dbRecord == 1 )      /* texture has exactly one level: no mip chain */
{
    *outKeep = 1;
    *outSkip = 0;
    return 1;
}
```

A texture with no mip chain returns before every step of section 3.2: it never reads the keep table,
never consults the residency count and never reaches either clamp. Consequences:

- **Texture Quality is a no-op on such a texture.** The slider works by choosing `keep` from the keep
  table, and that lookup is skipped.
- **The device maximum-dimension clamp is also bypassed.** A mipless texture is uploaded at its
  authored size regardless of the device limit.

### 3.4 Use of `keep`/`skip`

Texture initialisation applies the plan right after the call:

```c
width  = (uint16)packedDims  >> skip;
height = (packedDims >> 16)  >> skip;
/* create the GPU texture with `keep` mip levels */
```

The allocation-size loop walks `keep` levels using a per-format bytes-per-unit table, rounding
block-compressed formats up to a multiple of 4 (with a `>> 4` divide for format classes 4 to 6).

The GPU texture creation returns status codes that texture initialisation branches on:

| Code | Hex | Meaning |
|---|---|---|
| 537264128 | `0x20060000` | success |
| 537264131 | `0x20060003` | retry/deferred: sets a pending flag, no log |
| 537264145 | `0x20060011` | `"WARNING: Ran out of cache space for texture "` |
| other | | `"WARNING: Texture failed Init() for texture "` |

### 3.5 Final plan

A wrapper produces the final plan:

```c
*outKeep          = min(total, requestedKeep);
*outKeepResident  = min(*outKeep, resident);   /* clamped to locally-present levels */
*outSkip          = total - *outKeepResident;
```

The difference between `outKeep` and `outKeepResident` is the streaming seam: exactly the set of
levels that must come from a `.lvl<N>` sibling rather than the base file.

## 4. Open questions

- What `N` indexes for `N > 0`. The streaming reader only ever asks for `0`; the helper that resolves
  the path accepts any `N`, but its callers were not traced.
- No `"DDS "` magic check was found on the streaming path: the per-level offset/size table appears to come
  from the texture database, not from parsing the file. A D3DX-based loader exists as a separate
  path; which assets take which path is not established.
- The texture database itself (an on-disk or in-archive database keyed by texture path) is unmapped.
- The per-format size table used by the allocation loop was not decoded.
- The origin of the 4-entry per-quality keep table (CVar `texturesQuality` or `TextureStreamMaxMips`;
  see [cvariable-list.md](cvariable-list.md)) was not traced.

## 5. Practical consequence for imported art

A texture authored or extracted **without a mip chain** takes the section 3.3 early-out. It is uploaded
at full authored resolution with a single level, and the engine's two safety mechanisms (quality-based
level skipping and the device maximum-dimension clamp) are both inert for it. For a world-space surface
viewed at a grazing angle the GPU then has no smaller level to filter toward, so minification quality
falls entirely to the driver's sampler configuration. Regenerating the mip chain restores both
mechanisms.
