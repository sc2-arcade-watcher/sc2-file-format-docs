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

```c
struct GFX_ShaderCacheHeader {      // 160 bytes
/* +0x00 */ uint8_t  reserved[16];       // all zero in the sample
/* +0x10 */ uint32_t magic;              // 'MSER' = 0x5245534D  (required)
/* +0x14 */ uint32_t format_version;     // must be 8           (required)
/* +0x18 */ uint32_t sec1_offset;        // 160
/* +0x1C */ uint32_t sec1_size;          // 527
/* +0x20 */ uint32_t blob_offset;        // 687
/* +0x24 */ uint32_t blob_total_size;    // 842815
/* +0x28 */ uint32_t index_offset;       // 843502
/* +0x2C */ uint32_t index_size;         // 150506
/* +0x30 */ uint32_t profile_count;      // 25  \  checked together as one
/* +0x34 */ uint32_t cache_version;      // 41359 /  64-bit compare, see below
/* +0x38 */ uint32_t stamp;              // 0x548836CB
/* +0x3C */ uint32_t profile_sig[25];    // 100 bytes, read as a second block
};
```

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

Load status codes:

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

```c
struct GFX_ShaderCacheIndexRec {    // header; total record length = tail_len + 12
/* +0x00 */ uint32_t tail_len_and_blob_size;  // low 8 bits = tail_len,
                                                      // high 24 bits = blob_size
/* +0x04 */ uint32_t crc_tail;                // ~CRC32 over tail_len bytes at +0x0C
/* +0x08 */ uint32_t crc_blob;                // ~CRC32 over the blob
/* +0x0C */ uint32_t key_len;
/* +0x10 */ /* uint8_t key[key_len];       */
/* +0x10 + key_len */ /* uint32_t list_sel;  */
/* +0x14 + key_len */ /* uint32_t stage_mask;*/
};
```

`tail_len` is a single byte, so `key_len <= 243` (`tail_len == key_len + 12`).

- **`list_sel`** picks one of two destination lists in the cache object. Sample distribution:
  `0` -> 480 entries, `1` -> 1,773 entries.
- **`stage_mask`** is a bitfield filtered against the loader's stage filter argument
  (`if (filter == 8 || (stage_mask & filter) != 0)`), so a load pass can select a subset of shaders.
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
rejects `[6..13]`; stage 2 or higher accepts anything.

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

## 5. Open questions

- **Section 1** (at `sec1_offset`, 527 bytes in the sample) is consumed into the cache object; its
  contents are unidentified.
- **The writer** (the serializer of these files) was not identified.
- **The blob payload format.** Blobs are decompressed on load; the compression algorithm and the
  compiled-shader container inside were not analysed. Two blob kinds exist (inlined into an arena vs.
  heap-copied).
- **The profile table** layout (where the signatures originate) was not decoded.
- **`.fxe`** is asset-type code 5, the shipped compiled-effect file extension (see
  [dds-lvl0-mips.md](dds-lvl0-mips.md) for the classifier). Its relationship to these caches is untraced.
