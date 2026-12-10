# MNDX root (SC2 / HotS CASC root manifest)

The build-config `root` blob of StarCraft II maps **(package, file path) → content key** with three MAR tries and a flat record table.
It lives inside NGDP / CASC (see [ngdp-casc.md](ngdp-casc.md)), not in game archives. Observed on the StarCraft II client 5.0.15.96921 (parser behaviour, marked C) and
the data build 98745 root (CKey `7360f2797c4a59583c27507dfccc48c6`, marked D). The MAR trie format is in [mar-database.md](mar-database.md); evidence and the
checks behind the claims below: [mndx-evidence.md](mndx-evidence.md).
C = seen in the client's code, I = inferred, D = seen in data.

## Layout

Little-endian.

```c
struct MndxHeader {                    /* 48 B for version 2, 40 B for version 1 */
  /* +0x00 */ char     magic[4];         /* "MNDX"; else error 0x2001002C (C) */
  /* +0x04 */ uint32_t header_version;   /* the client accepts <= 2, including 0 (C); CascLib does not check it */
  /* +0x08 */ uint32_t format_version;   /* the client requires != 0, no upper bound, no other use (C);
                                            CascLib requires 1..2; 2 in 98745 (D) */
  /* +0x0C */ uint32_t build_id;         /* version 2 only; the client zeroes both for version < 2 (C) */
  /* +0x10 */ uint32_t build_id2;        /* stored, not compared (C); both = data build, 98745 (D) */
  /* +0x14 */ uint32_t mar_table_offset;
  /* +0x18 */ uint32_t mar_count;        /* <= 3 (C) */
  /* +0x1C */ uint32_t mar_entry_size;   /* == 20 (C) */
  /* +0x20 */ uint32_t record_table_offset;
  /* +0x24 */ uint32_t record_count;
  /* +0x28 */ uint32_t group_count;      /* == MAR1 item count (C) */
  /* +0x2C */ uint32_t record_size;      /* == 24 (C) */
};

struct MndxMarEntry {                  /* 20 B, packed */
  /* +0x00 */ uint32_t kind;             /* slot: 0 packages, 1 file paths, 2 full names; other values fail (C) */
  /* +0x04 */ uint64_t size;             /* used as a 64-bit read length and allocation size (C) */
  /* +0x0C */ uint64_t offset;
};

struct MndxRecord {                    /* 24 B */
  /* +0x00 */ uint32_t package_flags;    /* bits 0-23 package index (MAR0 item), 24-29 tier (0..63),
                                            bit 30 unused (never set, D), bit 31 last record of the group */
  /* +0x04 */ uint8_t  ckey[16];
  /* +0x14 */ uint32_t content_size;     /* decoded size; never 0 (D) */
};
```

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
- CascLib (`CascRootFile_MNDX.cpp`) never checks `header_version`. It requires `format_version` 1..2 and reads build ids only
  when `header_version` == 2. So it parses a header version of 3 or more as a 40-B header and rejects a `format_version` above
  2; the client does the reverse on both.

Parse errors (C): `0x20010017` read failed, `0x2001002B` short read, `0x20010015` bad format (counts, sizes, unknown `kind`,
MAR load failure, group mismatch), `0x2001000F` bad version, `0x2001002C` bad magic.

**MAR placement.** Each MAR is read whole (`size` bytes at `offset`) and used in place; the slot comes from `kind`, not from the
entry's position (C). A repeated `kind` overwrites the earlier slot (C), but with at most three entries and all three slots required (C), a repeated `kind` always leaves a slot empty, so such a root fails to parse; the overwrite is not observable from a valid file (checked offline on edited copies of the 98745 root: a reordered table parses identically, a missing or unknown `kind` fails). In 98745 the entries are
in kind order 0, 1, 2 and the high dwords are zero (D).

**Groups.** MAR1 item *i* owns group *i*: a run of consecutive records ending at the first one with bit 31 set. `groups[0]` is the
first record; the group count must equal `group_count` (C). One record per package the file exists in.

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
- **Tier (C).** Bits 24–29 are one tier value (0..63), not independent flags. The one consumer compares it with a threshold: below the threshold
  the file is queued for download, at or above it the remote-file path runs. The pass that lists `Versions.WinArchive` uses a threshold of −1 (every tier
  qualifies). The value is copied into the open file handle, but no reader of it was found (I). In
  98745 tiers 0–32 occur, 32 only on `Versions/` and macOS-only files (D), consistent with a download tier / priority (I).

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
contains maps), and a file is recorded once per enclosing package: the 676 007 records give 666 850 distinct case-insensitive full
names (`package/path`): 660 371 once, 3 801 twice, 2 678 three times (9 157 surplus records). Every repeated name has one CKey and
size, and its package paths are prefixes of each other. MAR2 holds exactly one original-case name per distinct full name, so a
reader attaches case by looking up the lowercased full name in MAR2; CascLib lists MAR2, which is why its listing has 666 850
lines. No record's package index lacks a MAR0 name. Source: a per-record dump from an independent reader checked against the raw
record table (0 mismatches in CKey, size, package, tier) and the extractor listing (equal name sets).

Tools: `scripts/mar_stream.py` (stream reader), `scripts/mar_index_check.py` (bit-vector index rebuild check), `scripts/mar_ref.py` (reference lookup),
`scripts/mar_marisa_check.py` (stock marisa-trie check), `scripts/mar_fixture_gen.py` (synthetic multi-level fixture generator),
`scripts/mndx_fixture_gen.py` (synthetic MNDX root in the layout above; its default root passes all four readers above).
