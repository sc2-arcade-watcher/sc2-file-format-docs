# MNDX root (SC2 / HotS CASC root manifest)

The build-config `root` blob of StarCraft II maps **(package, file path) → content key** with three MAR tries and a flat record table.
It lives inside NGDP / CASC (see [ngdp-casc.md](ngdp-casc.md)), not in game archives. Observed on the StarCraft II client 5.0.15.96921 (parser behaviour, marked C) and
the data build 98745 root (CKey `7360f2797c4a59583c27507dfccc48c6`, marked D). The MAR trie format is in [mar-database.md](mar-database.md); evidence and the
checks behind the claims below: [mndx-evidence.md](mndx-evidence.md).
C = seen in the client's code, I = inferred, D = seen in data.

## Layout

Little-endian.

<!-- generated: struct:MndxHeader -->
```c
struct MndxHeader {                     // 48 bytes (0x30)
    /* +0x00 */ char             magic[4];             // "MNDX"; anything else fails with 0x2001002C
    /* +0x04 */ uint32_t         header_version;       // 0..2; 0 and 1 mean a 40-byte header without the two build ids
    /* +0x08 */ uint32_t         format_version;       // must not be 0; no upper limit
    /* +0x0C */ uint32_t         build_id;             // present only when header_version is 2, otherwise taken as 0
    /* +0x10 */ uint32_t         build_id2;            // data build number the client reports; present only when header_version is 2, otherwise 0
    /* +0x14 */ uint32_t         mar_table_offset;     // absolute offset of the MAR table in the root blob
    /* +0x18 */ uint32_t         mar_count;            // at most 3; all three kinds must be present, so 3 in a valid file
    /* +0x1C */ uint32_t         mar_entry_size;       // must be 20
    /* +0x20 */ uint32_t         record_table_offset;  // absolute offset of the records in the root blob
    /* +0x24 */ uint32_t         record_count;
    /* +0x28 */ uint32_t         group_count;          // must equal the item count of the file-path MAR (kind 1)
    /* +0x2C */ uint32_t         record_size;          // must be 24
};
```
<!-- /generated: struct:MndxHeader -->

<!-- generated: bytes:MndxHeader -->
<img src="img/bytes/MndxHeader.svg" alt="Byte map of MndxHeader">

<!-- /generated: bytes:MndxHeader -->

The parser stores both build ids without comparing them (C). In 98745 both are the data build number and `format_version` is 2 (D).

A header with `header_version` 0 or 1 has no build ids and is <!-- generated: size:MndxHeaderV1 -->40<!-- /generated: size:MndxHeaderV1 --> bytes long:

<!-- generated: struct:MndxHeaderV1 -->
```c
struct MndxHeaderV1 {                   // 40 bytes (0x28)
    /* +0x00 */ char             magic[4];
    /* +0x04 */ uint32_t         header_version;
    /* +0x08 */ uint32_t         format_version;
    /* +0x0C */ uint32_t         mar_table_offset;
    /* +0x10 */ uint32_t         mar_count;
    /* +0x14 */ uint32_t         mar_entry_size;
    /* +0x18 */ uint32_t         record_table_offset;
    /* +0x1C */ uint32_t         record_count;
    /* +0x20 */ uint32_t         group_count;
    /* +0x24 */ uint32_t         record_size;
};
```
<!-- /generated: struct:MndxHeaderV1 -->

<!-- generated: bytes:MndxHeaderV1 -->
<img src="img/bytes/MndxHeaderV1.svg" alt="Byte map of MndxHeaderV1">

<!-- /generated: bytes:MndxHeaderV1 -->

<!-- generated: struct:MndxMarEntry -->
```c
struct MndxMarEntry {                   // 20 bytes (0x14)
    /* +0x00 */ uint32_t         kind;    // 0 packages, 1 file paths, 2 full names; any other value fails
    /* +0x04 */ uint64_t         size;    // bytes of the MAR, which is read whole
    /* +0x0C */ uint64_t         offset;  // absolute offset of the MAR in the root blob
};
```
<!-- /generated: struct:MndxMarEntry -->

<!-- generated: bytes:MndxMarEntry -->
<img src="img/bytes/MndxMarEntry.svg" alt="Byte map of MndxMarEntry">

<!-- /generated: bytes:MndxMarEntry -->

The client uses `size` as a 64-bit read length and allocation size (C).

<!-- generated: struct:MndxRecord -->
```c
struct MndxRecord {                     // 24 bytes (0x18)
    /* +0x00 */ uint32_t         package_index : 24;  // item id of the package in the packages MAR (kind 0)
    /* +0x03 */ uint32_t         tier : 6;            // one value, 0..63; the download pass queues files whose tier is below its threshold
    /* +0x03 */ uint32_t         unused : 1;          // not part of the tier (mask 0x3F) or of the group-end test (sign bit)
    /* +0x03 */ uint32_t         last_in_group : 1;   // set on the last record of a group
    /* +0x04 */ uint8_t          ckey[16];
    /* +0x14 */ uint32_t         content_size;        // decoded file size in bytes; reads of the opened file end there
};
```
<!-- /generated: struct:MndxRecord -->

<!-- generated: bytes:MndxRecord -->
<img src="img/bytes/MndxRecord.svg" alt="Byte map of MndxRecord">

<!-- /generated: bytes:MndxRecord -->

The first dword holds four bit fields, counted from the lowest bit: `package_index` in bits 0–23, `tier` in bits 24–29, `unused` in
bit 30 and `last_in_group` in bit 31. In real data bit 30 is never set and `content_size` is never 0 (D).

**Header versions (C).** The client reads the header in three pieces: 12 bytes (magic, `header_version`, `format_version`),
then 8 bytes of build ids **only when `header_version` >= 2**, then 28 bytes (the seven dwords from `mar_table_offset` to
`record_size`). `header_version` 0, 1 and 2 are accepted (an unsigned `<= 2` test), and 0 is handled exactly like 1.
`format_version` is checked on its own: any non-zero value passes. A failure of either check returns `0x2001000F`. So a
version 0 / 1 header is 40 B with no build ids, and every later field moves up 8 bytes: `mar_table_offset` +0x0C, `mar_count`
+0x10, `mar_entry_size` +0x14, `record_table_offset` +0x18, `record_count` +0x1C, `group_count` +0x20, `record_size` +0x24.
The MAR table and the record table are then read at their absolute offsets, so header size does not move them.
- **Live-confirmed (2026-12-07 and 2026-12-10, D):** the 96921 client **parses** a v1 root (40-byte header) written with
  WhiteoutLib — MAR table read from the v1 offset, same lookups as the v2 original; header version 0 is accepted and treated as
  1; version 3 and `format_version` 0 are rejected with `0x2001000F`; a root whose MARs are not 8-aligned in the file parses
  unchanged. It does **not boot** on a v1 root: a v1 header has no build ids, so the in-memory data build is 0, and in stock
  `-listen` build-equality mode the client's startup build-parity check rejects it (`e_errorIdDamagedRepairable`, data build 0
  vs the exe build). An earlier reading of this as a successful v1 boot was over-read from a load-time snapshot.
- **Live-confirmed (2026-12-20, S2C 98370):** a header-v2 root rebuilt with WhiteoutLib `buildMndxRoot` (#11), with every
  original record plus a new mod package and the header version and build ids copied from the original, **boots** the pristine
  client offline: the build-parity check passes, the new package loads, and a game created through the local SC2 API uses its unit
  type. A v1 root still fails the check (above).
- **Live-confirmed (2026-12-29, S2C 98370 and Global 98745):** a root rebuilt the same way, with five files repointed to
  new content and three files added, boots the unmodified client, which uses the new content. In 98745 the added files were a new mod;
  in 98370 they were textures in the existing package `mods/core.sc2mod/base.sc2assets`, named by a changed layout and recorded only
  there, as Blizzard's own files are ([Nested packages](#measured-98745-d)).
- CascLib (`CascRootFile_MNDX.cpp`) never checks `header_version`. It requires `format_version` 1..2 and reads build ids only
  when `header_version` == 2. So it parses a header version of 3 or more as a 40-B header and rejects a `format_version` above
  2; the client does the reverse on both.

Parse errors (C): `0x20010017` read failed, `0x2001002B` short read, `0x20010015` bad format (counts, sizes, unknown `kind`,
MAR load failure, group mismatch), `0x2001000F` bad version, `0x2001002C` bad magic.

**MAR placement.** Each MAR is read whole (`size` bytes at `offset`) and used in place; the slot comes from `kind`, not from the
entry's position (C). A repeated `kind` overwrites the earlier slot (C), but with at most three entries and all three slots required (C), a repeated `kind` always leaves a slot empty, so such a root fails to parse; the overwrite is not observable from a valid file (checked offline on edited copies of the 98745 root: a reordered table parses identically, a missing or unknown `kind` fails). In 98745 the entries are
in kind order 0, 1, 2 and the high dwords are zero (D).

**Groups.** MAR1 item *i* owns group *i*: a run of consecutive records ending at the first one with bit 31 set. `groups[0]` is the
first record; the records must close at least `group_count` groups, and the client ignores any records after that (C). One record per package the file exists in.

## MAR (trie database)

Each MAR starts with `"MAR\0"` followed by a trie database; the byte-exact stream format, identification as a marisa-trie
serialization, and lookup / build rules are in [mar-database.md](mar-database.md). The client's reader follows the same design as
CascLib's (`CascRootFile_MNDX.cpp` is a port of it; CascLib calls the database `TFileNameDatabase`). Operations the client uses on a MAR:
loading from the root blob, exact lookup (name → item id), path-fragment comparison, enumeration and reverse lookup (item id → name),
and rank / select on bit vectors.

**Contents** (D, 98745). MAR0 = package paths, lowercase
(`mods/core.sc2mod/base.sc2data`; packages nest, e.g. `…/ttychus05.sc2map` and `…/ttychus05.sc2map/enus.sc2data`). MAR1 = file
paths relative to a package, lowercase, `/`. MAR2 = full names `<package path, lowercase>/<rest in original case>`; the client uses
MAR2 for folder enumeration (input: a MAR0 package; output: the files under `<package>/`, nested packages included, names relative to the package, in
marisa predictive-search order: on three folders of the 98745 root, 7 943 names, the 96921 client's iterator and stock marisa-trie gave the same sequence, D), CascLib for its file list. MAR2 is its own
namespace: a record maps to (package index, MAR1 item), not to a MAR2 item, and MAR2 has fewer names than there are records.

## Path normalization (client)

Package lookups (MAR0) and file lookups (MAR1) normalize the same way (C): copy at most 260 bytes
(longer paths are **silently truncated**), `A`–`Z` → lowercase, `\` → `/`, all other bytes unchanged (non-ASCII included), one
trailing `/` removed. Other readers differ: some trim every leading and trailing separator and apply no length cap; CascLib uses `MAX_PATH` buffers.

Order and bound (C, 2026-12-10): the copy is `min(len + 1, 0x105)` bytes into a 272-byte buffer, then byte 260 is zeroed, so a
260-byte query survives intact and the cap is 260, not 259. Truncation comes **first**; lowercasing, `\` → `/` and the
trailing-`/` drop run on the truncated copy. Stored names have no cap: reverse lookup (item id → name) rebuilds into a growable
buffer. A stored name longer than 260 bytes loads but no lookup can reach it.

**Checked against the game client (D):** 84 lookups, covering package lookup, file lookup and content-by-package, were compared with the game
client on the 98745 root. Every result matched an independent reader: package and file indexes, CKey, size, tier. Rules confirmed: lookups are
case-insensitive for packages and files; `\` equals `/`;
exactly one trailing separator is dropped (`x/`, `x\` hit; `x//` misses); a leading `/` or `./` is kept (miss); empty and `/` miss;
a file asked in a package that does not hold it fails with no fallback; each nested-package split resolves in its own package to
the same CKey; MAR0 accepts only package paths. No real path reaches 260 bytes (longest: 156 relative, 187 full), so the
truncation rule has no positive case on real data.

## Package selection and tiers (client)

Content depends on which package mounts the file (`mods/<mod>.sc2mod/base.sc2data`, `…/enus.sc2data`, …): the record whose low 24 bits equal
the reading archive's package index supplies CKey, size and tier; **locale is the package path, with no separate locale field** (C).

- **Package-list order (C).** When the client resolves a file against its mounted archives it walks the package list in mount order and the first
  package with a record in the file's group wins; no match means not found, with no further fallback. Observed on a stock S2C install (enUS, a campaign mod loaded): most-derived
  mod first, Core last (VoidMulti → Void → Swarm → Liberty → Core), and within a mod Teen assets → `<locale>` data → `<locale>` assets → base data → base assets;
  the list grew at runtime when another package was mounted.
- **How the list is built (C, checked D).** Each mounted mod gets a load slot (a map's dependencies deps-first, so Core lowest, the
  most-derived mod highest; extra / test mods after them). For each mod the client tries nine sub-archives (the mod itself three times,
  `Base.<product>Assets`, `Base.<product>Data`, `<locale>.<product>Assets`, `<locale>.<product>Data`, `Teen.<product>Assets`,
  `Team.<product>Assets`) and opens one for every package path present in MAR0. Readers are ordered by
  `priority = 100 × (slot + 1) + 10 × sub-archive type + layer`, highest first, which gives the order above: later mods first, and within a mod
  Team > Teen > `<locale>` data > `<locale>` assets > base data > base assets. Only *enabled* readers enter the list: Teen packages follow the
  client's parental-controls "Teen" setting (off by default, except for the Korean region when unset), and a Team package was opened but not
  enabled in either session observed, so when Team is used is not known. Check: from the root's MAR0, the mod order and the locale, this rule
  reproduces a live 18-entry list exactly (package indexes and order); a second live session with Teen off listed only base and locale packages.
- **Tier (C).** Bits 24–29 are one tier value (0..63), not independent flags. The one consumer compares it with a threshold, in
  one of two passes: the download pass queues a file whose tier is below the threshold and skips the others; the other pass only handles
  files at or above the threshold (remote-file path). The pass that lists `Versions.WinArchive` uses a threshold of −1 (every tier
  qualifies). The value is copied into the open file handle, but no reader of it was found (I). In
  98745 tiers 0–32 occur, 32 only on `Versions/` and macOS-only files (D), consistent with a download tier / priority (I).

## Functions (5.0.15.96921)

Prototypes of the functions in this domain; every row was checked against the client code and reviewed. Prototypes follow the client's type information for build 5.0.15.96921, and the public names are the ones the published headers use.

The version table keeps up to three parsed roots. `NGDPVersionHandle` is the reference-counted handle to one parsed root, and `MndxRoot_Unload` takes that handle, not the root. 16-byte keys are `uint8_t *`.

| Public name | Internal name | Prototype |
|---|---|---|
| `MndxPackageIterator_ctor` | `NGDP__MndxRoot__PackageIterator__ctor` | `MndxPackageIterator * MndxPackageIterator_ctor(MndxPackageIterator * self, NGDPVersionHandle ** handle, bool skip_nested);` |
| `MndxFolderIterator_ctor` | `NGDP__MndxRoot__FolderIterator__ctor` | `MndxFolderIterator * MndxFolderIterator_ctor(MndxFolderIterator * self, NGDPVersionHandle ** handle, const uint32_t * package_index, bool full_path);` |
| `NGDPVersionEntry_ctor` | `NGDP__VersionEntry__ctor` | `NGDPVersionEntry * NGDPVersionEntry_ctor(NGDPVersionEntry * self, const uint8_t * root_key);` |
| `MndxRoot_ReleaseSearcher` | `NGDP__MndxRoot__ReleaseSearcher` | `void MndxRoot_ReleaseSearcher(MndxSearcherLease * lease);` |
| `MndxPackageIterator_dtor` | `NGDP__MndxRoot__PackageIterator__dtor` | `void MndxPackageIterator_dtor(MndxPackageIterator * self);` |
| `MndxFolderIterator_dtor` | `NGDP__MndxRoot__FolderIterator__dtor` | `void MndxFolderIterator_dtor(MndxFolderIterator * self);` |
| `NGDPVersionHandle_dtor` | `NGDP__VersionHandle__dtor` | `NGDPVersionHandle * NGDPVersionHandle_dtor(NGDPVersionHandle * self, char flags);` |
| `NGDPVersionEntry_dtor` | `NGDP__VersionEntry__dtor` | `NGDPVersionEntry * NGDPVersionEntry_dtor(NGDPVersionEntry * self, char flags);` |
| `VfsNGDP_GetSession` | `VFS__NGDP__GetSession` | `NGDPVersionHandle ** VfsNGDP_GetSession(NGDPVersionHandle ** out_handle);` |
| `VfsNGDP_ActivateSession` | `VFS__NGDP__ActivateSession` | `int32_t VfsNGDP_ActivateSession();` |
| `MndxRoot_AcquireSearcher` | `NGDP__MndxRoot__AcquireSearcher` | `MarSearcher * MndxRoot_AcquireSearcher(MndxRoot * self);` |
| `MndxRoot_LoadByKey` | `NGDP__MndxRoot__LoadByKey` | `int32_t MndxRoot_LoadByKey(NGDPVersionHandle ** out_handle, const uint8_t * content_hash);` |
| `MndxPackageIterator_GetName` | `NGDP__MndxRoot__PackageIterator__GetName` | `const char * MndxPackageIterator_GetName(const MndxPackageIterator * self);` |
| `MndxFolderIterator_GetName` | `NGDP__MndxRoot__FolderIterator__GetName` | `const char * MndxFolderIterator_GetName(MndxFolderIterator * self);` |
| `MndxPackageIterator_IsEnd` | `NGDP__MndxRoot__PackageIterator__IsEnd` | `bool MndxPackageIterator_IsEnd(const MndxPackageIterator * self);` |
| `MndxFolderIterator_IsDone` | `NGDP__MndxRoot__FolderIterator__IsDone` | `bool MndxFolderIterator_IsDone(MndxFolderIterator * self);` |
| `MndxRoot_LookupPath` | `NGDP__MndxRoot__LookupPath` | `bool MndxRoot_LookupPath(NGDPVersionHandle * handle, uint32_t * out_package_index, const MndxPathRange * path);` |
| `MndxRoot_GetContentByPackage` | `NGDP__MndxRoot__GetContentByPackage` | `bool MndxRoot_GetContentByPackage(NGDPVersionHandle * handle, NGDPMndxContentRef * out, uint32_t file_index, const uint32_t * package_index);` |
| `MndxRoot_GetContentByPackageList` | `NGDP__MndxRoot__GetContentByPackageList` | `int32_t MndxRoot_GetContentByPackageList(NGDPVersionHandle * handle, NGDPMndxContentRef * out, uint32_t file_index, const uint32_t * package_list, uint32_t package_count);` |
| `VfsNGDP_FindFile` | `VFS__NGDP__FindFile` | `bool VfsNGDP_FindFile(NGDPVersionHandle * handle, uint32_t * out_file_index, const MndxPathRange * path);` |
| `NGDPVersionTable_AcquireByKey` | `NGDP__VersionTable__AcquireByKey` | `int32_t NGDPVersionTable_AcquireByKey(NGDPVersionHandle ** out_handle, const uint8_t * content_hash);` |
| `NGDPVersionHandle_GetBuildId` | `NGDP__VersionHandle__GetBuildId` | `uint32_t NGDPVersionHandle_GetBuildId(const NGDPVersionHandle * self);` |
| `NGDPVersionHandle_GetDataBuildId` | `NGDP__VersionHandle__GetDataBuildId` | `uint32_t NGDPVersionHandle_GetDataBuildId(const NGDPVersionHandle * self);` |
| `MndxRoot_Parse` | `NGDP__MndxRoot__Parse` | `int32_t MndxRoot_Parse(NGDPVersionHandle * handle, const uint8_t * content_hash);` |
| `NGDPVersionTable_SetActiveByKey` | `NGDP__VersionTable__SetActiveByKey` | `int32_t NGDPVersionTable_SetActiveByKey(const uint8_t * root_key, const uint8_t * content_hash);` |
| `NGDPVersionSlots_ReleaseAll` | `NGDP__VersionSlots__ReleaseAll` | `void NGDPVersionSlots_ReleaseAll();` |
| `NGDPBuildConfig_GetActiveKey` | `NGDP__BuildConfig__GetActiveKey` | `uint8_t * NGDPBuildConfig_GetActiveKey(uint8_t * out);` |
| `NGDP_GetActiveBuildNumber` | `NGDP__GetActiveBuildNumber` | `uint32_t NGDP_GetActiveBuildNumber();` |
| `NGDP_GetActiveVersionManifest` | `NGDP__GetActiveVersionManifest` | `NGDPVersionHandle ** NGDP_GetActiveVersionManifest(NGDPVersionHandle **);` |
| `NGDP_GetActiveContentHash` | `NGDP__GetActiveContentHash` | `uint8_t * NGDP_GetActiveContentHash(uint8_t * out);` |
| `NGDPVersionHandle_GetRootKey` | `NGDP__VersionHandle__GetRootKey` | `const uint8_t * NGDPVersionHandle_GetRootKey(const NGDPVersionHandle * self);` |
| `NGDPVersionTable_StagePendingByKey` | `NGDP__VersionTable__StagePendingByKey` | `int32_t NGDPVersionTable_StagePendingByKey(const uint8_t * content_hash);` |
| `MndxPackageIterator_Next` | `NGDP__MndxRoot__PackageIterator__Next` | `void MndxPackageIterator_Next(MndxPackageIterator * self);` |
| `MndxFolderIterator_Next` | `NGDP__MndxRoot__FolderIterator__Next` | `int32_t MndxFolderIterator_Next(MndxFolderIterator * self);` |
| `MndxRoot_Unload` | `NGDP__MndxRoot__Unload` | `void MndxRoot_Unload(NGDPVersionHandle * handle);` |
| `NGDPVersionSlots_ReleaseAll2` | `NGDP__VersionSlots__ReleaseAll_2` | `void NGDPVersionSlots_ReleaseAll2();` |

## In-memory types (5.0.15.96921)

- `MndxFolderIterator` enumerates the names under a prefix (`full_path` selects whether `MndxFolderIterator_GetName` returns the full path or the part after the prefix; every caller passes 0).
- `MndxSearcherLease` is the 16-byte `{root, searcher}` pair that `MndxRoot_LookupPath` and `VfsNGDP_FindFile` build on their stack and hand to `MndxRoot_ReleaseSearcher`.
- `MndxFolderIterator.prefix` is a path string plus 16 bytes of path metadata, which lie at `+0x120`..`+0x12F` of the iterator.
- `MndxPackageIterator`: 568 bytes is a reconstructed bound, not the original size. `name` and `lookahead` use 260 bytes each (at
  most 259 characters and a NUL); their last 4 bytes are padding.

<!-- generated: struct:MndxRoot -->
```c
struct MndxRoot {                       // 136 bytes (0x88)
    /* +0x00 */ uint8_t          loaded;
    /* +0x01 */ uint8_t          root_key[16];
    /* +0x11 */ uint8_t          _pad[3];
    /* +0x14 */ uint32_t         header_version;
    /* +0x18 */ uint32_t         format_version;
    /* +0x1C */ uint32_t         build_id;
    /* +0x20 */ uint32_t         build_id2;
    /* +0x24 */ uint32_t         mar_table_offset;
    /* +0x28 */ uint32_t         mar_count;
    /* +0x2C */ uint32_t         mar_entry_size;
    /* +0x30 */ uint32_t         record_table_offset;
    /* +0x34 */ uint32_t         record_count;
    /* +0x38 */ uint32_t         group_count;
    /* +0x3C */ uint32_t         record_size;
    /* +0x40 */ MndxMar *        mar_packages;
    /* +0x48 */ MndxMar *        mar_files;
    /* +0x50 */ MndxMar *        mar_full_names;
    /* +0x58 */ MndxRecord *     records;
    /* +0x60 */ MndxRecord **    groups;
    /* +0x68 */ MarSearcher *    searcher_pool[4];
};
```
<!-- /generated: struct:MndxRoot -->

<!-- generated: struct:MndxMar -->
```c
struct MndxMar {                        // 24 bytes (0x18)
    /* +0x00 */ MarDbPtr *       dbp;
    /* +0x08 */ uint8_t *        buffer;  // MAR image, 16-byte aligned; the database points into it, so it must outlive the database
    /* +0x10 */ uint64_t         size;
};
```
<!-- /generated: struct:MndxMar -->

<!-- generated: struct:MndxPathRange -->
```c
struct MndxPathRange {                  // 16 bytes (0x10)
    /* +0x00 */ const char *     data;
    /* +0x08 */ uint32_t         length;
    /* +0x0C */ uint32_t         _pad;
};
```
<!-- /generated: struct:MndxPathRange -->

<!-- generated: struct:MndxFolderIterator -->
```c
struct MndxFolderIterator {             // 576 bytes (0x240)
    /* +0x000 */ MarSearcher *    searcher;
    /* +0x008 */ NGDPVersionHandle * session;
    /* +0x010 */ PathStr288       prefix;  // path of the package being listed; the string is followed by 16 bytes of path metadata
    /* +0x130 */ uint8_t          done;
    /* +0x131 */ uint8_t          _pad[3];
    /* +0x134 */ uint32_t         prefix_len;
    /* +0x138 */ char             name_buf[264];
};
```
<!-- /generated: struct:MndxFolderIterator -->

<!-- generated: struct:MndxPackageIterator -->
```c
struct MndxPackageIterator {            // 568 bytes (0x238)
    /* +0x000 */ MarSearcher *    searcher;
    /* +0x008 */ NGDPVersionHandle * session;
    /* +0x010 */ bool             skip_nested;
    /* +0x011 */ bool             exhausted;
    /* +0x012 */ uint8_t          _pad[6];
    /* +0x018 */ uint64_t         prev_len;
    /* +0x020 */ char             name[264];       // current package path; longer names are cut to 259 bytes plus NUL
    /* +0x128 */ uint64_t         lookahead_len;
    /* +0x130 */ char             lookahead[264];  // next package path, copied to name on the next step; cut to 259 bytes plus NUL
};
```
<!-- /generated: struct:MndxPackageIterator -->

<!-- generated: struct:MndxSearcherLease -->
```c
struct MndxSearcherLease {              // 16 bytes (0x10)
    /* +0x00 */ MndxRoot *       root;
    /* +0x08 */ MarSearcher *    searcher;
};
```
<!-- /generated: struct:MndxSearcherLease -->

## Measured (98745, D)

| Item | Value |
|---|---|
| Root size | 21 111 016 B |
| Records / groups (= MAR1 items) | 676 007 / 199 767 |
| Package indexes used (max index) | 5 507 (5 560) |
| Distinct CKeys / CKeys in more than one record | 608 993 / 22 592 |
| Group sizes | 154 896 single-package files; 34 102 groups of 12 (one per locale package) |
| Tier values seen | 0–32 (29 distinct); 32 only on `Versions/` and macOS files (`.pak`, `.strings`, `.nib`, `.plist`) |
| MAR sizes, kinds 0 / 1 / 2 | 26 148 / 1 826 252 / 3 034 340 B |
| MAR item counts, kinds 0 / 1 / 2 | 5 561 / 199 767 / 666 850 (MAR2 names with uppercase: 666 847) |

Package names were joined from a third-party extractor's file listing by CKey: 99.63 % of records carry their index's winning package; 11 indexes tie.
**Nested packages (D, 98745).** Packages nest (a `.sc2map` package contains `enus.sc2data` packages, a campaign's `base.sc2maps`
contains maps). **Only map containers repeat the files of the packages inside them:** a file in a package below a `.sc2map` or
`.sc2maps` package is recorded in that package too, under the longer relative path (all files of all 3 057 such package pairs, 11 835
pairs of records). A file in a package below a `.sc2mod` or `.sc2campaign` has no second record there: `mods/core.sc2mod` holds no
record at all, and the files of `mods/core.sc2mod/base.sc2assets` are recorded only in that package. 98370 gives the same counts.
The 676 007 records of 98745 give 666 850 distinct case-insensitive full
names (`package/path`): 660 371 once, 3 801 twice, 2 678 three times (9 157 surplus records). Every repeated name has one CKey and
size, and its package paths are prefixes of each other. MAR2 holds exactly one original-case name per distinct full name, so a
reader attaches case by looking up the lowercased full name in MAR2; CascLib lists MAR2, which is why its listing has 666 850
lines. No record's package index lacks a MAR0 name. Source: a per-record dump from an independent reader checked against the raw
record table (0 mismatches in CKey, size, package, tier) and the extractor listing (equal name sets).

Tools: `scripts/mar_stream.py` (stream reader), `scripts/mar_index_check.py` (bit-vector index rebuild check), `scripts/mar_ref.py` (reference lookup),
`scripts/mar_marisa_check.py` (stock marisa-trie check), `scripts/mar_fixture_gen.py` (synthetic multi-level fixture generator),
`scripts/mndx_fixture_gen.py` (synthetic MNDX root in the layout above; its default root passes all four readers above).
