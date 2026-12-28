# Shader cache binary format (`baselineCache.bin` / `deltaCache.bin` / `userCache.bin`)

> Observed on S2C 5.0.15.96921.
>
> **Verified.** Every structural claim below was reproduced against a real 994,008-byte
> `userCache.bin` by [`scripts/sc2_shader_cache_parse.py`](scripts/sc2_shader_cache_parse.py): 2,253 index
> records, index consumed to the exact byte, **0/2253 tail-CRC and 0/2253 blob-CRC mismatches**, and all
> six header invariants satisfied.

## 1. On-disk location

The client composes three cache paths:

| Cache | Path |
|---|---|
| user | `Versions/Shaders<ver>[/<Api>]/userCache.bin` |
| delta | `Versions/Shaders<ver>[/<Api>]/deltaCache.bin` |
| baseline | `Versions/Shaders<ver>[/<Api>]/baselineCache.bin` |

The prefix is `"Shaders"` + the shader-format version in decimal + `'/'`, then an optional
API subdirectory. The render-API enum (also the value of the `GraphicsApi` CVar):

| Index | Name |
|---|---|
| `0` | **`Direct3D9`** |
| `1` | `Direct3D11` |
| `2` | `OpenGL2` |
| `3` | `OpenGL3` |
| `4` | `Metal` |
| `5` | `Stub` |
| `6` | `GLSimple` |
| other | `Unknown` |

Path rule: **index `0` (Direct3D9) appends nothing**; it owns the bare `Versions/Shaders41359/` root.
Index `6` (`GLSimple`) appends the *literal* `"OpenGL2/"` rather than its own name. Every other non-zero
index appends its name from the table above. That D3D9 is the index with no subdirectory is consistent
with it being the baseline API (a stock install reports `GraphicsApi=Direct3D9` in `Variables.txt`).

`0xA18F` = **41359** is a hardcoded constant for this build. The directory suffix is the
**shader-format version (41359)**, *not* the client build (96921). The same constant is re-validated
inside every cache file at `+0x34`; the code constant, the directory name and the file header agree.

When the builder is called without the versioned prefix, the baseline path becomes `"./"` instead of
the `Versions/` prefix. A `"MacShaders"` prefix string also exists but is not used by this builder
(presumably a Mac-build prefix).

Observed on disk (Windows):
`%ProgramData%\Blizzard Entertainment\StarCraft II\Versions\Shaders41359\userCache.bin`, 994,008 B.
`baselineCache.bin` and `deltaCache.bin` are **not** loose files; they ship inside CASC and are opened
through the virtual file system.

## 2. File layout

```
+0x0000                 header            160 bytes  (GFX_ShaderCacheHeader)
+sec1_offset  (160)     section 1         sec1_size bytes
+blob_offset            shader blobs      blob_total_size bytes
+index_offset           index records     index_size bytes   -> EOF
```

with these invariants, all confirmed on the sample:

| Invariant | Sample |
|---|---|
| `blob_offset == sec1_offset + sec1_size` | `687 == 160 + 527` |
| `index_offset == blob_offset + blob_total_size` | `843502 == 687 + 842815` |
| `index_offset + index_size == filesize` | `843502 + 150506 == 994008` |
| `sizeof(header) == sec1_offset` | `160 == 160` |

### 2.1 Header

<!-- generated: struct:GFX_ShaderCacheHeader -->
```c
struct GFX_ShaderCacheHeader {          // 160 bytes (0xA0)
    /* +0x00 */ uint8_t          reserved[16];     // zero; the writer stores 16 zero bytes
    /* +0x10 */ uint32_t         magic;            // bytes 'MSER' on disk (0x5245534D); the loader rejects any other value
    /* +0x14 */ uint32_t         format_version;   // must be 8
    /* +0x18 */ uint32_t         sec1_offset;      // file offset of section 1. The writer produces 160, or 0 (with size 0) when it writes no section 1
    /* +0x1C */ uint32_t         sec1_size;        // byte size of section 1; 0 if absent
    /* +0x20 */ uint32_t         blob_offset;      // file offset of the first shader blob; blob cursor starts here
    /* +0x24 */ uint32_t         blob_total_size;  // byte size of the blob region. Written by the client, not read by the loader
    /* +0x28 */ uint32_t         index_offset;     // file offset of the index records
    /* +0x2C */ uint32_t         index_size;       // byte size of the index records
    /* +0x30 */ uint32_t         profile_count;    // must be 25; compared together with cache_version
    /* +0x34 */ uint32_t         cache_version;    // shader-format version, 41359 in build 96921; a mismatch rejects the whole file
    /* +0x38 */ uint32_t         stamp;            // value copied from a client global by the writer; the loader does not check it
    /* +0x3C */ uint32_t         profile_sig[25];  // one signature per shader profile; a mismatch drops only that profile's entries
};
```
<!-- /generated: struct:GFX_ShaderCacheHeader -->

<!-- generated: bytes:GFX_ShaderCacheHeader -->
<img src="img/bytes/GFX_ShaderCacheHeader.svg" alt="Byte map of GFX_ShaderCacheHeader">

<!-- /generated: bytes:GFX_ShaderCacheHeader -->

In the sample the `reserved` bytes are all zero.

The loader reads the first 60 bytes (`0x00`-`0x3B`), then a second 100-byte block at `0x3C`; together
exactly 160, which is why `sec1_offset` is 160.

`blob_total_size` at `+0x24` is **not read by the loader** (it accumulates blob sizes from the index
instead). It is nevertheless exact: the sum of all 2,253 blob sizes is 842,815.

### 2.2 The version gate

The loader does not compare `profile_count` and `cache_version` separately; it issues **one 64-bit
compare** of the qword at `+0x30`:

```c
if ( format_version != 8 || *(uint64_t *)&hdr.profile_count != 0xA18F00000019LL )
    status = 1;     /* "shader version mismatch" */
```

`0xA18F00000019` decomposes as `profile_count == 25` **and** `cache_version == 41359`. A cache built by
a client with a different profile count or shader version is rejected wholesale.

Load status codes (recorded only while loading the baseline cache):

| Value | Meaning |
|---|---|
| `1` | version mismatch (magic ok, but format/profile/version gate failed) |
| `2` | corrupt: bad magic, short read, or a record CRC failure |
| `3` | profile-signature mismatch (see section 2.3) |

### 2.3 Per-profile signatures: invalidation is granular

The 100-byte block at `+0x3C` is 25 `uint32` signatures. Each is compared elementwise against the
signature of the corresponding shader profile built into the client:

```c
validity[i] = (profile[i].sig == hdr.profile_sig[i]);   /* 25 bytes */
```

The result is a **25-byte per-profile validity array**. Each index record declares a profile index and
is accepted only if that profile is still valid:

```c
profileIdx = profile_of(rec);
if ( profileIdx < 25 && validity[profileIdx] ) { /* use the entry */ }
/* else: skip, advancing the blob cursor past it */
```

So a cache is **not** all-or-nothing. If the GPU/driver changes one profile's signature, only that
profile's entries are dropped; the rest of the file stays usable. When no graphics device is available,
all entries are accepted.

### 2.4 Index records

Variable length, packed back-to-back at `index_offset`:

<!-- generated: struct:GFX_ShaderCacheIndexRec -->
```c
struct GFX_ShaderCacheIndexRec {        // 16 bytes (0x10)
    /* +0x00 */ uint32_t         tail_len_and_blob_size;  // low 8 bits: tail length (key_len + 12). High 24 bits: blob byte size
    /* +0x04 */ uint32_t         crc_tail;                // CRC-32 (zlib) of the tail bytes that start at +0x0C
    /* +0x08 */ uint32_t         crc_blob;                // CRC-32 (zlib) of the blob bytes
    /* +0x0C */ uint32_t         key_len;                 // byte length of the key that follows; two u32 (list selector, stage mask) come after the key
};
```
<!-- /generated: struct:GFX_ShaderCacheIndexRec -->

<!-- generated: bytes:GFX_ShaderCacheIndexRec -->
<img src="img/bytes/GFX_ShaderCacheIndexRec.svg" alt="Byte map of GFX_ShaderCacheIndexRec">

<!-- /generated: bytes:GFX_ShaderCacheIndexRec -->

`tail_len` is a single byte, so `key_len <= 243` (`tail_len == key_len + 12`).

- **`list_sel`** picks one of two destination lists in the cache object. Sample distribution:
  `0` -> 480 entries, `1` -> 1,773 entries.
- **`stage_mask`** is a bitfield filtered against the loader's stage filter argument
  (an entry is taken if the cache being loaded is the user cache, or if `stage_mask & filter` is non-zero), so a load pass can select a subset of shaders.
  Sample values include `0x00010000`, `0x00011000`, `0x04000001`, `0x04000101`.

### 2.5 Blob addressing: order matters

Blobs carry **no offsets**. The reader keeps a running cursor initialised to `blob_offset` and advances
it by each record's `blob_size` *in index order*, including for records it skips:

```c
cursor = hdr.blob_offset;
for (rec in index) {
    if (accepted(rec)) { seek(cursor); read(blob, rec.blob_size); }
    cursor += rec.blob_size;
}
```

Verified: replaying this over the sample lands the cursor on exactly `index_offset` (843,502). **The
index order therefore defines the blob layout**; records cannot be reordered independently of their
payloads.

### 2.6 CRC

The accumulator is pre-set to `-1` and the stored value is compared against `~crc`. It is the
**standard (zlib) CRC-32**, confirmed by reproducing all 2,253 tail CRCs and all 2,253 blob CRCs with
Python's `zlib.crc32`.

### 2.7 Section 1: code tables

Section 1 holds the Huffman tables for the blobs of the same file. It must be used up to its last byte, otherwise the file is refused:

```
6 x table with 16-bit symbols     pair count, entry count, entry words 0, 1, 2, entry word 3 with both arrays
u8 codec                          0 = none, 1 = Direct3D 9 bytecode, 2 = DXBC
codec data                        tables of the codec, only for 1 and 2; not described here
1 x table with 8-bit symbols      the bytes of a blob when codec is 0
```

A table is a `u16` count and then:

- count 0: nothing;
- count 1: the symbol alone (`u16` or `u8`), which stands for every value and takes no bits;
- otherwise count rows `{u8 length, symbol}`, strictly ascending by length, then symbol.

The codes are canonical: the first row has the code of all zeros; each next code is the previous one plus 1, filled up with zeros to its own
length. The bits of a stream are read from the lowest bit of each byte upwards, and the first bit read is the highest bit of the code.

If the delta or the user cache cannot be opened, its 8-bit table is copied from the baseline cache. In the sample all six 16-bit tables are empty, the codec is 0 and the last
table has 256 symbols.

### 2.8 Keys

From the third byte on, zero runs of a key are shortened: `FF n` stands for `n` zero bytes and `FF FF` for one byte `FF`. Byte 6 of the expanded
key is the profile index of section 2.3.

### 2.9 Blobs

The first byte of a blob gives its kind.

**Not 0: reference.** `u32` length, then the key of another entry in the same list. After the three files are loaded, the entry takes the shader of that key; if no such
entry exists it is dropped. In the sample 742 of 1,717 blobs are references, and 730 of their keys are in the same file.

**0: shader code**, in one of three forms:

- **Bytes** (tables in use, codec 0). One bit stream through the 8-bit table: 12 header bytes, padding to the next byte, then the data.
  Header: `u32` (meaning not known), `u32` code size, `u16` entry count, `u16` pair count.
- **Codec** (tables in use, codec 1 or 2). `u32` (the same unknown value), `u16` code size / 4, `u16` byte size of the arrays, the code as the codec wrote it, then a bit
  stream: entry count, pair count, four words per entry, and per pair one value of each array. From client code only, not checked on a file.
- **Raw** (no tables). `u32` code profile, `u16` entry count, `u16` pair count, `u32`, `u32` code size, `u32`, `u32`, `u32` n, 8 + n bytes to skip, then the
  data. From client code only, not checked on a file.

The data is the code, then the entries (four `u16` each; the second and third are an offset and a size), then two arrays of `u16` with one value per pair.
Code that starts with `DXBC` is a DXBC container, anything else is Direct3D 9 bytecode.

Checked with a separate reader written from this text on a 761,432-byte `userCache.bin` (1,717 entries): section 1 is used to the last byte, and all 975 code blobs decode to
exactly their size, start with a `vs_3_0` or `ps_3_0` version token and end with the end token `0x0000FFFF`.

### 2.10 Write order

The client's writer emits a header placeholder, the 25 profile signatures, the optional section 1, the blobs of
locally compiled (user cache) entries, the index, and finally the 60-byte header at offset 0.

### 2.11 C++ reader

[`include/sc2/format/shader_cache.hpp`](include/sc2/format/shader_cache.hpp) reads the header, section 1 (as raw bytes),
every index record and its blob, and checks both CRCs. It returns blobs undecoded and does not apply the
stage-mask or profile filters. Besides synthetic data it was tested on one real `userCache.bin` (1,717 entries).

## 3. Per-object load and error reporting

When a cached shader object is first needed it is materialised on demand. Its record holds the compiled
GPU shader, the cached blob and its size, LRU links and a flags word (bit 0 = alias, follow the
referenced blob recursively). Three errors can be logged, each with the shared tag `"corrupt cache"`
under the category `Shader`:

| Message | Cause |
|---|---|
| `missing shader object` | the record's blob pointer is NULL |
| `failed to decompress shader object` | blob decompression failed |
| `shader version mismatch` | decoded profile code outside the accepted range |

`"corrupt cache"` is **not** a fourth message; it is the shared tag passed alongside each of the three.

Accepted profile-code ranges depend on the shader stage argument: stage 0 accepts `[1..5]`; stage 1
accepts `[6..13]`; stage 2 or higher accepts anything. The code comes from the bytecode: 2 to 5 = vertex shader model 2 to 5, and 8, 11, 12, 13 = pixel
shader model 2 to 5. It is not the profile index of section 2.3.

Cache errors are **one-shot latched**: once any cache error has been logged, no further cache error is
logged for the life of the process. A log containing a single `missing shader object` line may be
hiding thousands.

## 4. Practical notes

- **Deleting `userCache.bin` does not clear the shipped permutations.** Only the locally compiled tier
  lives on disk; `baselineCache.bin` and `deltaCache.bin` are read from CASC and are unaffected.
- **A stale cache is not silently used.** Three independent gates protect it: the `format_version`
  check, the combined `profile_count`/`cache_version` 64-bit compare, and the per-profile signature
  array, plus a CRC on every record tail and every blob.
- The `stamp` at `+0x38` (`0x548836CB` in the sample) is not validated by the loader.

## 5. Functions

Client functions, build 5.0.15.96921.

<!-- generated: functions:shader-cache-bin -->
| Prototype | Purpose |
|---|---|
| `bool ShaderCache_BuildPaths(GFX_ShaderCache * self, const SSOString260 * shipped_dir, const SSOString260 * user_dir, bool versioned)` | Composes the paths of the three files: baseline and delta below the shipped folder, the user cache below the user folder. |
| `uint32_t ShaderCache_GetVersion()` | Returns the shader-format version, 41359. |
| `void ShaderCache_LoadAll(GFX_ShaderCache * self, uint32_t stage_filter)` | Loads the baseline, the delta and, if the graphics device allows it, the user cache, then resolves the references between entries. |
| `bool ShaderCache_Load(GFX_ShaderCache * self, const char * path, int32_t tier, uint32_t stage_filter, ShaderArenaBlock ** arena)` | Loads one file; tier 0 = baseline, 4 = delta, 8 = user. False if the file is missing or refused. |
| `bool ShaderCache_WriteUser(GFX_ShaderCache * self, const char * path)` | Writes the locally compiled entries to a file; a null path means the user cache. |
| `uint64_t ShaderCodeTables_Read(ShaderCodeTables * self, const uint8_t * data, uint64_t size)` | Reads section 1; returns the bytes used, 0 on an error. |
| `uint64_t ShaderCodeTables_Write(const ShaderCodeTables * self, uint8_t * out)` | Writes section 1; returns its size. |
| `uint64_t ShaderCodeTables_GetSize(const ShaderCodeTables * self)` | Returns the size that section 1 will have. |
| `uint64_t HuffmanTable16_Read(HuffmanTable * self, const uint8_t * data, uint64_t size, bool build_codes, bool build_tree)` | Reads a code table with 16-bit symbols; returns the bytes used, 0 on an error. |
| `uint64_t HuffmanTable8_Read(HuffmanTable * self, const uint8_t * data, uint64_t size, bool build_codes, bool build_tree)` | The same with 8-bit symbols. |
| `uint64_t HuffmanTable16_Write(const HuffmanTable * self, uint8_t * out)` | Writes a code table with 16-bit symbols, sorted by code length, then symbol. |
| `uint64_t HuffmanTable8_Write(const HuffmanTable * self, uint8_t * out)` | The same with 8-bit symbols. |
| `uint8_t ShaderCacheKey_GetProfile(const ShaderCacheKey * key)` | Expands the zero runs of a key and returns its byte 6, the index of the shader profile. |
| `bool ShaderBlob_IsReference(const uint8_t * blob)` | True if the blob holds the key of another entry. |
| `uint64_t ShaderBlob_Decode(const ShaderCodeTables * tables, const uint8_t * blob, ShaderCode * out, ShaderCacheKey * reference, bool * is_reference, uint64_t blob_size)` | Decodes a blob, or copies the key of a reference; 0 on an error. |
| `uint64_t ShaderBlob_Encode(const ShaderCodeTables * tables, const ShaderCode * code, uint8_t * out, const ShaderCacheKey * reference)` | Encodes shader code, or a reference if one is given; returns the blob size. |
| `void ShaderBlob_ReadRaw(ShaderCode * out, const uint8_t ** cursor)` | Reads the uncompressed form, used without valid code tables. |
| `void ShaderBlob_WriteRaw(const ShaderCode * code, uint8_t ** cursor)` | Writes the uncompressed form. |
| `uint64_t ShaderBlob_DecodeBytes(const ShaderCodeTables * tables, const uint8_t * data, ShaderCode * out)` | Decodes the form that passes every byte through the table with 8-bit symbols. |
| `uint64_t ShaderBlob_EncodeBytes(const ShaderCodeTables * tables, const ShaderCode * code, uint8_t * out)` | Writes that form; returns its size. |
<!-- /generated: functions:shader-cache-bin -->

### Structures in memory

<!-- generated: struct:ShaderCodeTables -->
```c
struct ShaderCodeTables {               // 432 bytes (0x1B0)
    /* +0x000 */ HuffmanTable     pair_count;      // 16-bit symbols
    /* +0x038 */ HuffmanTable     entry_count;     // 16-bit symbols
    /* +0x070 */ HuffmanTable     entry_word0;     // first u16 of an entry
    /* +0x0A8 */ HuffmanTable     entry_word1;     // second u16 of an entry
    /* +0x0E0 */ HuffmanTable     entry_word2;     // third u16 of an entry
    /* +0x118 */ HuffmanTable     entry_word3;     // fourth u16 of an entry and both arrays of pairs
    /* +0x150 */ HuffmanTable     bytes;           // 8-bit symbols; the only table in use when there is no bytecode codec
    /* +0x188 */ uint8_t          _pad_188[24];
    /* +0x1A0 */ void *           bytecode_codec;  // object for Direct3D 9 (id 1) or DXBC (id 2) code; null = none
    /* +0x1A8 */ uint8_t          valid;           // 1 if section 1 was used to the last byte and the byte table has a tree
    /* +0x1A9 */ uint8_t          _pad_1A9[7];
};
```
<!-- /generated: struct:ShaderCodeTables -->

<!-- generated: struct:HuffmanTable -->
```c
struct HuffmanTable {                   // 56 bytes (0x38)
    /* +0x00 */ DynArray         codes;  // 8-byte rows {u16 symbol, u8 length, u32 code}, used for writing
    /* +0x18 */ DynArray         tree;   // 4-byte nodes {u16 child for bit 0, u16 child for bit 1}; the root is the last node; a leaf has 0 first and the symbol second
    /* +0x30 */ int64_t          _pad;
};
```
<!-- /generated: struct:HuffmanTable -->

<!-- generated: struct:ShaderCode -->
```c
struct ShaderCode {                     // 56 bytes (0x38)
    /* +0x00 */ uint16_t         entry_count;   // number of 8-byte entries
    /* +0x02 */ uint16_t         pair_count;    // number of elements of both u16 arrays
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ void *           entries;       // entries of four u16; the second and third are an offset and a size
    /* +0x10 */ uint16_t *       pairs_a;
    /* +0x18 */ uint16_t *       pairs_b;
    /* +0x20 */ uint32_t         code_profile;  // 1 to 5 vertex shader, 6 to 13 pixel shader; 3 = vs_3_0, 11 = ps_3_0
    /* +0x24 */ uint32_t         code_size;     // byte size of the bytecode
    /* +0x28 */ uint8_t *        code;          // bytecode; the arrays follow it in the same allocation
    /* +0x30 */ uint32_t         _pad_30;       // first value of an encoded blob; meaning not known
    /* +0x34 */ uint32_t         _pad_34;
};
```
<!-- /generated: struct:ShaderCode -->

<!-- generated: struct:ShaderCacheKey -->
```c
struct ShaderCacheKey {                 // 16 bytes (0x10)
    /* +0x00 */ uint8_t *        data;            // key with its zero runs shortened
    /* +0x08 */ uint32_t         size_and_owned;  // low 31 bits: byte length; bit 31: the buffer is freed with the key
    /* +0x0C */ uint32_t         _pad;
};
```
<!-- /generated: struct:ShaderCacheKey -->

<!-- generated: struct:ShaderArenaBlock -->
```c
struct ShaderArenaBlock {               // 16 bytes (0x10)
    /* +0x00 */ ShaderArenaBlock * next;  // next block, null at the end
    /* +0x08 */ uint8_t *        cursor;  // first free byte of this block
};
```
<!-- /generated: struct:ShaderArenaBlock -->

## 6. Open questions

- **The codec data** of section 1 and the code streams of codecs 1 and 2, and the first `u32` of a blob header.
- **The profile table** layout (where the signatures originate) was not decoded.
- **`.fxe`** is asset-type code 5, the shipped compiled-effect file extension (see
  [dds-lvl0-mips.md](dds-lvl0-mips.md) for the classifier). Its relationship to these caches is untraced.
