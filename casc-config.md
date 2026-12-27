# CASC config files (build config, CDN config, patch config)

Plain-text files named by their MD5, stored at `config/xx/yy/<hash>` on the CDN and in the local store. The `.build.info`
row names a build config and a CDN config ([ngdp-casc.md](ngdp-casc.md) holds the `.build.info` columns). The build config
names the root ([mndx-root.md](mndx-root.md)), the [ENCODING table](encoding-table.md) and the other manifests. The CDN config lists the data
archives and their indexes. Observed on the StarCraft II client 5.0.15.96921. C = seen in the client's code, I = inferred,
D = seen in data.

Two readers in the client parse these files with the same tokenizer:
- **TACT library.** It reads every key it knows.
- **Game NGDP code.** It reads only 5 build-config fields (the root, install and build hashes) into an 80-byte record.

## Grammar (C)

One shared lookup routine implements it.
- **Lines.** Split on `\n`. Whitespace is space and bytes 9-13, so `\r` is trimmed, at both ends of each line. Empty lines
  and lines whose first non-space byte is `#` are skipped.
- **Line form.** `key` + optional whitespace + `=` + optional whitespace + value.
  - The key is a run of `[A-Za-z0-9._-]`.
  - Any other byte after the key, or an empty key, is a syntax error. The whitespace skips are bounded by the buffer, not
    the line.
  - The value runs to the trimmed line end.
- **Lookup.** Keys are matched by exact length and case-sensitive bytes, and the first occurrence wins. A lookup returns -1
  (syntax error), 0 (absent) or 1 (found). Unknown keys are ignored.
- **Validation.** Validation is a lookup with no key, so it syntax-checks every line. An empty buffer passes; the buffer need
  not be NUL-terminated.
- **Values.**
  - A value is split on whitespace into tokens. Extra tokens are ignored; too few is an error.
  - **Hash token:** a non-empty, even run of hex digits (either case), at most 46 digits. It is stored as `{u8 len; u8 data[23]}`.
    Non-hex bytes after the digits are ignored.
  - **Size token:** unsigned decimal digits. Bytes after the digits are ignored.

## Build config keys (C)

The parsed result is a 488-byte object. `[0]` / `[1]` are the first and second token; for the two-hash keys they are the
content key and the encoded key. Keys are checked in table order.

| Key | Field | Rule |
|---|---|---|
| `root` | `root` (+0x018) | required: `missing 'root' key in build configuration '%s'` |
| `patch` | `patch[2]` (+0x030) | optional; needs `patch-size` with the same count |
| `patch-size` | `patch_size[2]` (+0x190) | `missing 'patch-size' ...` / `invalid combination with 'patch' and 'patch-size' ...` |
| `patch-config` | `patch_config` (+0x060) | read only when `patch` is present |
| `download`, `download-size` | +0x078, +0x1A0 | optional; equal counts |
| `size`, `size-size` | +0x0A8, +0x1B0 | optional; equal counts (the error text says 'download', a copy-paste slip) |
| `partial-priority` | +0x0D8 | optional; absent logs `No partial-priority manifest key found in build config.` |
| `install`, `install-size` | +0x0F0, +0x1C0 | optional; equal counts |
| `encoding` | `encoding[2]` (+0x120) | absent: *plain-data mode* (`+0x1E0` = 1, the encoding and vfs checks are skipped); present: exactly 2 hashes |
| `encoding-size` | `encoding_size[2]` (+0x180) | required with `encoding`, same count, exactly 2 values |
| `vfs-root`, `vfs-root-size` | +0x150, +0x1D0 | optional; a single hash is invalid; 2 hashes need the size pair |

The config's own key is copied to `self_key` (+0x000) only on success. A syntax error logs
`invalid build configuration '%s'`. After parsing, if there is no patch, the handler clears the CDN config's patch-archive
arrays.

## CDN config keys (C)

The parsed result is a 200-byte object. Loading validates the file first (`invalid CDN configuration '%s'`, error 16), then
reports each archive and patch archive to a listener. The NGDP-side CDN config object is a different object: a cache of the
active `.build.info` row, written when the client reads `.build.info`. Its layout and column identities are in
[ngdp-casc.md](ngdp-casc.md). Neither text-config parser writes that cache.

| Key | Field | Rule |
|---|---|---|
| `archives`, `archives-index-size` | array + sizes + count (+0x18 / +0x20 / +0x28) | `archives` required (`no archives in CDN configuration '%s'`); sizes optional, same count |
| `patch-archives`, `patch-archives-index-size` | +0x30 / +0x38 / +0x40 | optional; same count |
| `archive-group`, `archive-group-index-size` | +0x48, +0x78 | one hash; first size token |
| `patch-archive-group`, `...-index-size` | +0x60, +0x80 | read only with patch archives |
| `file-index`, `file-index-size` | +0x88, +0xA0 | the size is required with the key |
| `patch-file-index`, `...-size` | +0xA8, +0xC0 | absent ends the parse successfully |

The arrays hold 24-byte hashes and 8-byte sizes. The routine that sets them takes a last argument that picks the set:
`false` = archives (+0x18), `true` = patch archives (+0x30); a count of 0 frees and clears the set.

## Patch config keys (C)

The patch-config parser fills a 40-byte `PatchConfig`. Its caller fetches the file named by the build config's `patch-config`
key, which is also the `%s` in every error. It validates the text first (`invalid patch configuration '%s'`).

| Key | Output | Rule |
|---|---|---|
| `patch` | `patch` (+0x00, `Key24`) | at most one (`multiple 'patch' keys ...`); one hash (`bad 'patch' key ...`) |
| `patch-entry` | `entries` (+0x18), `entry_count` (+0x20) | repeated, one line per entry; token count `n >= 10` and `n % 4 == 2` |

Each `patch-entry` line becomes a `PatchConfigEntry` (104 B). The parser walks the repeated lines with the next-line-after-key
helper, builds a list of entries, then moves them into a heap array allocated with array-new (the list is freed by the
clear-entry-list helper).

| Token | Field | Error |
|---|---|---|
| 0 | `type_name` (+0x00, char[16], truncated to 15) | - |
| 1 | `target_ckey` (+0x10, `Key24`) | `invalid target C-key ...` |
| 2 | `target_csize` (+0x28) | `invalid target C-size ...` |
| 3 | `target_ekey` (+0x30, `Key24`) | `invalid target E-key ...` |
| 4 | `target_esize` (+0x48) | `invalid target E-size ...` |
| 5 | `name` (+0x50, heap copy) | - |
| 6 + 4i ... 9 + 4i | `records[i]` (+0x58, count +0x60): `PatchConfigRecord` (64 B) `base_ekey`, `base_size`, `patch_ekey`, `patch_size` | `invalid base file E-key / base file size / patch key / patch size ... record %d` |

The real files have 10-22 tokens per line (1-4 records).

## Functions (5.0.15.96921)

Prototypes of the config readers. Lookups return -1 (syntax error), 0 (absent) or 1 (found).

| Public name | Internal name | Prototype |
|---|---|---|
| `Config_FindValue` | `tact__Config__FindValue` | `int32_t Config_FindValue(const char * buf, size_t size, const char * key, const char ** out_value, size_t * out_len);` |
| `Config_CountTokens` | `tact__Config__CountTokens` | `size_t Config_CountTokens(const char * buf, size_t size, const char * key);` — 0 when absent or on error |
| `Config_SplitTokens` | `tact__Config__SplitTokens` | `int32_t Config_SplitTokens(const char * buf, size_t size, const char * key, char ** out_tokens, size_t max_tokens, char * scratch, size_t scratch_size);` |
| `Config_DecodeHashToken` | `tact__Config__DecodeHashToken` | `size_t Config_DecodeHashToken(Key24 * out, const char * text, size_t len);` — digits consumed, 0 on failure |
| `Config_ParseHashTokens` | `tact__Config__ParseHashTokens` | `int32_t Config_ParseHashTokens(const char * buf, size_t size, const char * key, Key24 * out, size_t count);` |
| `Config_ParseHash1` | `tact__Config__ParseHash1` | `int32_t Config_ParseHash1(const char * buf, size_t size, const char * key, Key24 * out);` — the multi-hash parser with count 1 |
| `Config_ParseHashList` | `tact__Config__ParseHashList` | `bool Config_ParseHashList(const char * buf, size_t size, const char * key, Key24Vec * out_hashes);` |
| `Config_ParseSizeList` | `tact__Config__ParseSizeList` | `bool Config_ParseSizeList(const char * buf, size_t size, const char * key, U64Vec * out_sizes);` |
| `Config_NextLineAfterKey` | `tact__Config__NextLineAfterKey` | `const char * Config_NextLineAfterKey(const char * buf, size_t size, const char * key, size_t * out_remaining);` |
| `Config_Validate` | `tact__Config__Validate` | `bool Config_Validate(const char * buf, size_t size);` |
| `BuildConfig_Init` | `tact__BuildConfig__Init` | `BuildConfig * BuildConfig_Init(BuildConfig * cfg);` |
| `BuildConfig_Parse` | `tact__BuildConfig__Parse` | `bool BuildConfig_Parse(BuildConfig * out, const char * buf, size_t size, const Key24 * key);` |
| `CdnConfig_Parse` | `tact__CdnConfig__Parse` | `bool CdnConfig_Parse(CdnConfig * cfg, const char * buf, size_t size);` |
| `CdnConfig_SetArchives` | `tact__CdnConfig__SetArchives` | `void CdnConfig_SetArchives(CdnConfig * cfg, const Key24 * hashes, const uint64_t * sizes, size_t count, bool patch);` |
| `PatchConfig_Parse` | `tact__PatchConfig__Parse` | `bool PatchConfig_Parse(PatchConfig * out, const char * buf, size_t size, const Key24 * config_key);` |
| `Key24_CopyFrom` | `tact__Key24__CopyFrom` | `Key24 * Key24_CopyFrom(Key24 * dst, const ByteSlice * src);` |
| `Key24_FromSlice` | `tact__Key24__FromSlice` | `Key24 * Key24_FromSlice(Key24 * out, const ByteSlice * slice);` |
| `PatchConfig_ClearEntryList` | `tact__PatchConfig__ClearEntryList` | `void PatchConfig_ClearEntryList(PatchConfigEntryList * list);` |
| `PatchConfigEntry_Init` | `tact__PatchEntry__Ctor` | `void PatchConfigEntry_Init(PatchConfigEntry * entry);` |
| `PatchConfigEntry_Assign` | `tact__PatchEntry__Assign` | `PatchConfigEntry * PatchConfigEntry_Assign(PatchConfigEntry * dst, const PatchConfigEntry * src);` |
| `ArmadilloKey_FromHex` | `tact__ArmadilloKey__FromHex` | `ArmadilloKey * ArmadilloKey_FromHex(ArmadilloKey * out, const char * hex);` — 32 or 64 hex digits |
| `ArmadilloKey_Load` | `tact__ArmadilloKey__Load` | `int32_t ArmadilloKey_Load(TactString * name, TactString * dir, ArmadilloKey * out);` — returns 0, or 19 (`E_INVALID_ARMADILLOKEY`) |
| `TactLog_AppendErrorName` | `tact__Log__AppendErrorName` | `TactFormatContext * TactLog_AppendErrorName(TactFormatContext * msg, int32_t error);` |
| `TactLog_AppendKey24Hex` | `tact__Log__AppendKey24Hex` | `TactFormatContext * TactLog_AppendKey24Hex(TactFormatContext * msg, const Key24 * key);` |
| `TactLog_AppendKey24HexFromSlice` | `tact__Log__AppendKey24HexFromSlice` | `TactFormatContext * TactLog_AppendKey24HexFromSlice(TactFormatContext * msg, const ByteSlice * slice);` |
| `TactPath_Join` | `tact__PathOps__Join` | `char * TactPath_Join(char * out, const char * base, const char * rel);` |
| `TactPath_Normalize` | `tact__PathOps__Normalize` | `char * TactPath_Normalize(char * path, bool allow_leading_dotdot);` |
| `TactTime_IsLeapYear` | `tact__Time__IsLeapYear` | `bool TactTime_IsLeapYear(uint32_t year);` |
| `TactTime_FormatIso8601Utc` | `tact__Time__FormatIso8601Utc` | `char * TactTime_FormatIso8601Utc(char * out, time64_t t, bool compact);` |

The path-join / normalize and ISO-8601 UTC time helpers in the same code range are shared utilities. The Armadillo key reader loads
`<dir>/<name>.ak`: 20 or 36 bytes = a 16- or 32-byte key plus a 4-byte MD5 check. `Load` takes ownership of both strings
and frees each one whose buffer it owns.

## In-memory types (C)

Layouts as observed on 5.0.15.96921. `Key24` is the 24-byte key object (1-byte length, 23 data bytes) described in
[encoding-table.md](encoding-table.md).

<!-- generated: struct:BuildConfig -->
```c
struct BuildConfig {                    // 488 bytes (0x1E8)
    /* +0x000 */ Key24            self_key;
    /* +0x018 */ Key24            root;
    /* +0x030 */ Key24            patch[2];
    /* +0x060 */ Key24            patch_config;
    /* +0x078 */ Key24            download[2];
    /* +0x0A8 */ Key24            size[2];
    /* +0x0D8 */ Key24            partial_priority;
    /* +0x0F0 */ Key24            install[2];
    /* +0x120 */ Key24            encoding[2];
    /* +0x150 */ Key24            vfs_root[2];
    /* +0x180 */ uint64_t         encoding_size[2];
    /* +0x190 */ uint64_t         patch_size[2];
    /* +0x1A0 */ uint64_t         download_size[2];
    /* +0x1B0 */ uint64_t         size_size[2];
    /* +0x1C0 */ uint64_t         install_size[2];
    /* +0x1D0 */ uint64_t         vfs_root_size[2];
    /* +0x1E0 */ uint8_t          plain_data_mode;
    /* +0x1E1 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:BuildConfig -->

<!-- generated: struct:CdnConfig -->
```c
struct CdnConfig {                      // 200 bytes (0xC8)
    /* +0x00 */ Key24            self_key;
    /* +0x18 */ Key24 *          archives;
    /* +0x20 */ uint64_t *       archive_sizes;
    /* +0x28 */ uint64_t         archive_count;
    /* +0x30 */ Key24 *          patch_archives;
    /* +0x38 */ uint64_t *       patch_archive_sizes;
    /* +0x40 */ uint64_t         patch_archive_count;
    /* +0x48 */ Key24            archive_group;
    /* +0x60 */ Key24            patch_archive_group;
    /* +0x78 */ uint64_t         archive_group_index_size;
    /* +0x80 */ uint64_t         patch_archive_group_index_size;
    /* +0x88 */ Key24            file_index;
    /* +0xA0 */ uint64_t         file_index_size;
    /* +0xA8 */ Key24            patch_file_index;
    /* +0xC0 */ uint64_t         patch_file_index_size;
};
```
<!-- /generated: struct:CdnConfig -->

<!-- generated: struct:PatchConfig -->
```c
struct PatchConfig {                    // 40 bytes (0x28)
    /* +0x00 */ Key24            patch;
    /* +0x18 */ PatchConfigEntry * entries;
    /* +0x20 */ uint64_t         entry_count;
};
```
<!-- /generated: struct:PatchConfig -->

<!-- generated: struct:PatchConfigEntry -->
```c
struct PatchConfigEntry {               // 104 bytes (0x68)
    /* +0x00 */ char             type_name[16];
    /* +0x10 */ Key24            target_ckey;
    /* +0x28 */ uint64_t         target_csize;
    /* +0x30 */ Key24            target_ekey;
    /* +0x48 */ uint64_t         target_esize;
    /* +0x50 */ char *           name;
    /* +0x58 */ PatchConfigRecord * records;
    /* +0x60 */ uint64_t         record_count;
};
```
<!-- /generated: struct:PatchConfigEntry -->

<!-- generated: struct:PatchConfigRecord -->
```c
struct PatchConfigRecord {              // 64 bytes (0x40)
    /* +0x00 */ Key24            base_ekey;
    /* +0x18 */ uint64_t         base_size;
    /* +0x20 */ Key24            patch_ekey;
    /* +0x38 */ uint64_t         patch_size;
};
```
<!-- /generated: struct:PatchConfigRecord -->

<!-- generated: struct:PatchConfigEntryList -->
```c
struct PatchConfigEntryList {           // 24 bytes (0x18)
    /* +0x00 */ PatchConfigEntryNode * first;
    /* +0x08 */ PatchConfigEntryNode * last;
    /* +0x10 */ uint64_t         count;
};
```
<!-- /generated: struct:PatchConfigEntryList -->

<!-- generated: struct:PatchConfigEntryNode -->
```c
struct PatchConfigEntryNode {           // 120 bytes (0x78)
    /* +0x00 */ PatchConfigEntryNode * next;
    /* +0x08 */ PatchConfigEntryNode * prev;
    /* +0x10 */ PatchConfigEntry entry;
};
```
<!-- /generated: struct:PatchConfigEntryNode -->

`entries` is a heap array with its 8-byte element-count cookie at -8. The list head is the circular sentinel: an empty list
points both links at the head itself, and the head is only 24 bytes, so a link that equals the head must not be read as a
node (there is no `entry` behind it). New nodes are pushed at the front; the parser copies entries out from `last` through
`prev`, which is insertion order.

<!-- generated: struct:Key24Vec -->
```c
struct Key24Vec {                       // 24 bytes (0x18)
    /* +0x00 */ Key24 *          data;
    /* +0x08 */ uint64_t         count;
    /* +0x10 */ uint64_t         cap_flags;
};
```
<!-- /generated: struct:Key24Vec -->

<!-- generated: struct:U64Vec -->
```c
struct U64Vec {                         // 24 bytes (0x18)
    /* +0x00 */ uint64_t *       data;
    /* +0x08 */ uint64_t         count;
    /* +0x10 */ uint64_t         cap_flags;
};
```
<!-- /generated: struct:U64Vec -->

<!-- generated: struct:TactString -->
```c
struct TactString {                     // 24 bytes (0x18)
    /* +0x00 */ char *           data;
    /* +0x08 */ uint64_t         len;
    /* +0x10 */ uint64_t         cap_flags;
};
```
<!-- /generated: struct:TactString -->

<!-- generated: struct:ByteSlice -->
```c
struct ByteSlice {                      // 16 bytes (0x10)
    /* +0x00 */ const uint8_t *  data;
    /* +0x08 */ size_t           size;
};
```
<!-- /generated: struct:ByteSlice -->

<!-- generated: struct:ArmadilloKey -->
```c
struct ArmadilloKey {                   // 36 bytes (0x24)
    /* +0x00 */ uint8_t          key[32];
    /* +0x20 */ uint32_t         len;
};
```
<!-- /generated: struct:ArmadilloKey -->

<!-- generated: struct:TactFormatContext -->
```c
struct TactFormatContext {              // 40 bytes (0x28)
    /* +0x00 */ TactFormatContext * parent;
    /* +0x08 */ const char *     fmt;
    /* +0x10 */ char *           buf;
    /* +0x18 */ uint64_t         cap;
    /* +0x20 */ uint64_t         len;
};
```
<!-- /generated: struct:TactFormatContext -->

- **`cap_flags`** (vectors and `TactString`): the low 63 bits are the capacity; bit 63 set means the buffer is not owned
  (inline or borrowed) and is never freed. Growing allocates `max(cap + cap/2, n)` and clears bit 63.
- **`TactString`** is the 24-byte header only. Callers often place a 16-byte inline buffer right after it on the stack
  (`cap_flags = 0x800000000000000F`); that tail belongs to the caller's object, not to the type. The data is NUL-terminated.
- **`TactFormatContext`** is the formatting header that the logging helpers append to. A log record (568 bytes) embeds one at
  +0, followed by `level` (+40), `category` (+48) and a 512-byte buffer (+56). Nested contexts (format `"|%s=%s"`) point
  `parent` at the enclosing header and write into its free space; finishing a context adds its length to the parent's.

## Real files (D)

A local CDN cache of 244 files, surveyed 2026-12-07. Every file's MD5 equals its name. There are 107 build configs, 86 CDN
configs, 50 patch configs, and one key-name table with no header comment (its values are not recorded).
- **Written form.** The first line is `# Build Configuration` / `# CDN Configuration` / `# Patch Configuration`. Every line
  uses exactly ` = `. There are no CR bytes, no trailing spaces, and no duplicate keys except `patch-entry`.
- **Pairs.** Every `X` / `X-size` pair, and `archives` / `archives-index-size`, has equal counts in every file.
- **Build configs.**
  - Keys in all 107: `root`, `install` / `install-size`, `download` / `download-size`, `encoding` / `encoding-size`, and the
    `build-*` keys.
  - Keys in some: `size` / `size-size` (106), `patch` / `patch-size` (104), `patch-config` (87), `patch-index` /
    `patch-index-size` (64), `feature-placeholder` (45).
  - Keys the TACT parser never reads: `patch-index`, `build-t1-manifest-version`, `build-uid`, `build-product`,
    `feature-placeholder`, and the `build-*` hashes (which the NGDP side reads).
  - No SC2 build config has `partial-priority` or `vfs-root`.
- **CDN configs.** 142-275 archives, 1-108 patch archives, and always one `archive-group`, `file-index` and
  `patch-file-index`.
- **Patch configs.** `patch`, `patch-size`, and 10-22-token `patch-entry` lines, one per manifest
  (encoding / download / install / size / patch-index).
