# MAR database (the trie inside an MNDX root)

The three name tables of an SC2 MNDX root (packages, package-relative files, full names) are each stored as a **MAR**: a
compressed trie database the client uses in place from the root blob. This document is the on-disk stream format as the client
reads it; the container (header, MAR table, records) is in [mndx-root.md](mndx-root.md), the surrounding archive system in
[ngdp-casc.md](ngdp-casc.md). Observed on StarCraft II data build 98745 (client 5.0.15.96921).

**Status: stream format complete and verified.** `scripts/mar_stream.py`, written from the rules below only,
consumes all three 98745 MARs byte-exact. Evidence: [mndx-evidence.md](mndx-evidence.md). C = seen in the client's code, D = seen in data, I = inferred.

## Identification: a marisa-trie 0.2 LOUDS trie

MAR streams are marisa-trie 0.2 `LoudsTrie` serializations with the 16-byte header `We love Marisa.\0` replaced by `MAR\0`. CascLib
reverse-engineered a working reader for this structure (`TFileNameDatabase`); we are not aware of an earlier public identification of the
format as marisa-trie. marisa-trie (`s-yata/marisa-trie`) is BSD-2-Clause or LGPL-2.1-or-later. This document uses marisa's names; the crosswalk
below gives CascLib's.

**Library check (D, 98745, stock marisa-trie 1.4.2, `scripts/mar_marisa_check.py`).** With the header swapped back,
stock marisa loads all three MARs; key ids and restored keys agree with this document's reader for all 872 178 keys; the byte
round trip (`tobytes()`) is identical. Building from the key lists alone with marisa's default settings (equal weights, `num_tries` from the
config word) reproduces MAR0 and MAR1 byte for byte, and MAR2 except 2 bytes that hold only unused (padding) bits past the last
packed entry of level 2's `extras_` (stored `0x68 0x0E`, built `0x08 0x00`: uninitialised padding in the writer). So the default build is
identical except 2 padding bits, and the MARs were written by marisa-trie with default settings. The reverse direction holds too: the
client's own MAR loader and exact lookup accept stock-marisa tries of 3 and 5 levels built from synthetic keys
(`scripts/mar_fixture_gen.py`); every key (1 500 each) returns marisa's key id and 42 / 42 non-keys miss (live, SC2 client 5.0.15.96921).
Tested on every root found (383: SC2 root builds 38215–98745, HotS 39153–89754): an independent reader passes all of them; on the 94
run through marisa it loads every MAR, and its default build matches 91 apart from unused bits. In the other three (HotS 88936, 89566,
89754), MAR2 has the same labels with siblings in a different order. See [mndx-evidence.md](mndx-evidence.md).

Points compared with upstream (`lib/marisa/grimoire/trie/louds-trie.cc`, `include/marisa/base.h`, `lib/marisa/grimoire/vector/rank-index.h`, master 2026-11-30) and the client:

| Point | marisa | Match |
|---|---|---|
| Stream order | `LoudsTrie::map_` / `read_`: `louds_`, `terminal_flags_`, `link_flags_`, `bases_`, `extras_`, `tail_`, `next_trie_` iff `link_flags_.num_1s() != 0 && tail_.empty()`, `cache_`, `num_l1_nodes_` (u32), config flags (u32) | identical |
| Bit vectors | `BitVector`: units, size, num_1s, ranks, select0s, select1s | identical |
| Tail | `tail_` = `buf_` + `end_flags_`; end flags empty in text-tail mode | identical |
| Cache | `Cache`: parent, child, link / weight; slot `(node ^ node << 5 ^ label) & mask` | identical |
| Child-trie walk | stops at `node_id <= num_l1_nodes_` | identical |
| Config word, defaults 3 / 512 / 4096 / 0x20000 | `MARISA_NUM_TRIES_MASK` 0x7F, cache 0xF80 (`NORMAL` 0x200), tail 0xF000 (`TEXT` 0x1000), order 0xF0000 (`WEIGHT` 0x20000); `num_tries = next_trie->num_tries() + 1` | identical (5, 4, 3, 2, 1 down the chain) |
| Rank base value (12 B) | `RankIndex`: `abs_` + `rel_lo_` / `rel_hi_` (rel1..rel7 = 7, 8, 8, 9, 9, 9, 9 bits) | identical |
| Single-character cache entry `0xFFFFFFxx` | `MARISA_INVALID_EXTRA` (`UINT32_MAX >> 8`) in the link's high 24 bits | identical |

Consequences: the lookup, enumeration and reverse-lookup algorithms are marisa's (`find_child`, `match_`, `restore_`,
`predictive_search`); next tries are marisa's reversed tries, walked from a leaf up to `num_l1_nodes_`.

### Name crosswalk

| marisa | CascLib | Meaning |
|---|---|---|
| `louds_` (`BitVector`) | `collision_table` (`TSparseArray`) | LOUDS bit sequence of the trie shape |
| `terminal_flags_` (`BitVector`) | `file_name_indexes` (`TSparseArray`) | node is the end of a key; `rank1` = the key's id (item id). Top-level databases only; empty in next tries |
| `link_flags_` (`BitVector`) | `collision_hibits_indexes` (`TSparseArray`) | node's label is a link (next-trie node or tail offset) instead of one byte |
| `bases_` (`Vector<UInt8>`) | `lobits_table` | per node: the label byte, or the low 8 bits of the link |
| `extras_` (`FlatVector`) | `hibits_table` | per link node (indexed by `rank1(link_flags_)`): high bits of the link (`bits_per_entry`, mask, count) |
| `tail_` (`buf_` + `end_flags_`) | `path_fragments` (fragment bytes + `path_marks`) | label strings of the last level |
| `next_trie_` | child database | trie holding the (reversed) link strings of this level |
| `cache_` (12-B `Cache` entries) | hash table (12-B entries, `hash_table_mask`) | direct-mapped edge cache |
| `num_l1_nodes_` | `field_214` | child count of the root; stop rule of every walk up to the root |
| config flags (u32) | `Struct10` (`TStruct10`) | `num_tries`, cache size, tail mode, node order |
| `RankIndex` (12 B) | base value | rank block: `abs_` + packed `rel_` |
| `BitVector` | `TSparseArray` | bits plus rank/select index |

### In-memory view (C, offsets of the client's loaded database)

<!-- generated: struct:MarDatabase -->
```c
struct MarDatabase {                    // 1144 bytes (0x478)
    /* +0x000 */ MarSparseArray   collision_table;           // trie shape as LOUDS bits: a node's children are the run of ones after its zero bit (louds_ in marisa-trie)
    /* +0x0D0 */ MarSparseArray   file_name_indexes;         // bit set = the node ends a name; ones before it = item id; valid_count = number of names (terminal_flags_ in marisa-trie)
    /* +0x1A0 */ MarSparseArray   collision_hibits_indexes;  // bit set = the node's label is a link, not a single byte (link_flags_ in marisa-trie)
    /* +0x270 */ MarByteArray     lobits_table;              // one byte per node: the label, or the low 8 bits of its link (bases_ in marisa-trie)
    /* +0x2A0 */ MarBitEntryArray hibits_table;              // per link node: the link's bits above the low 8, packed in entries of at most 32 bits (extras_ in marisa-trie)
    /* +0x2E8 */ MarPathFragTable path_fragments;            // label strings, each ended by a NUL or, when path_marks is not empty, by a set mark bit (tail_ in marisa-trie)
    /* +0x3E8 */ MarDatabase *    child_db;                  // next trie, which holds the link strings; read only when there are links and no fragments (next_trie_ in marisa-trie)
    /* +0x3F0 */ MarHashArray     hash_table;                // edge cache; slot = (node ^ node << 5 ^ char) & mask, in a next trie node & mask (cache_ in marisa-trie)
    /* +0x420 */ uint64_t         hash_table_mask;           // hash_table entry count - 1
    /* +0x428 */ uint64_t         num_l1_nodes;              // highest node id directly under the root; the walk from a node up to the root stops there
    /* +0x430 */ MarConfig        config;                    // decoded config word; defaults: 3 tries, cache 512, tail 4096, order 0x20000
    /* +0x448 */ MarMapView       map_view;                  // read position in the MAR image, taken over from the loader; filled only in the top-level database
};
```
<!-- /generated: struct:MarDatabase -->

The three bit vectors are `MarSparseArray` objects; that type and the other array types are under
[In-memory types](#in-memory-types-501596921).

Load checks (C): the cache byte count is a multiple of 12, 8-byte alignment padding is consumed; the config word must have
`mask & 0xFFF00000 == 0` and its fields in the allowed sets (`0xF80` ∈ {0, 128 … 2048}, `0xF000` ∈ {0, 4096, 8192},
`0xF0000` ∈ {0, 0x10000, 0x20000}), else error 5.

## Conventions

Little-endian. Every variable-length block is a `u64` byte count, the bytes, then zero padding to the next 8-byte boundary
(`(-n) & 7` bytes). **Padding values are never read (C, 2026-12-10):** the stream's skip routine only bounds-checks and advances
(`size > remaining` → error 9, so padding cut off by the buffer end fails the load); it is the only padding handler, and no hash or
compare covers the MAR buffer (the root parser checks the read length, the MAR loader the magic). Any padding byte value loads.
The client keeps every block as a **view** into the MAR buffer (the array's "borrowed" flag is set), so the buffer
must outlive the database.

**Alignment (C, 2026-12-07).** The padding is relative to the stream, not to the file:
- Every block starts at stream offset 4 mod 8, and so does its data. The 4-byte `MAR\0` magic comes first, and every run of
  scalars between blocks (see the grammar) is a multiple of 8 bytes.
- The loaders check only that the byte count is a multiple of the element size (a `u32` array: `count & 3` → error 10). They never
  check pointer alignment.
- The root parser reads each MAR from its own file offset into its own 16-byte-aligned buffer.

So the MAR's position in the root file does not matter to the client. A writer that places each MAR so its first block is
8-aligned in the file does no harm, but the client does not need it. The bit-vector and tail loaders use the same skip rule and
check only sizes and ranges (C).

```c
/* block<T>: an array of T on disk */
struct MarBlock {
  uint64_t byte_count;           /* must be a multiple of sizeof(T), else error 10 */
  uint8_t  data[byte_count];
  uint8_t  pad[(-byte_count) & 7];
};
```

## Grammar

CascLib names in parentheses.

```text
mar_file        := "MAR\0" trie
trie            := bit_vector     louds_                (collision_table)
                   bit_vector     terminal_flags_       (file_name_indexes)
                   bit_vector     link_flags_           (collision_hibits_indexes)
                   block<u8>      bases_                (lobits_table)
                   block<u32>     extras_.units         (hibits data)
                   u32            extras_.value_size    (bits per entry, <= 32, else error 10)
                   u32            extras_.mask
                   u64            extras_.size          (entry count)
                   tail
                   [trie          next_trie_]           iff link_flags_.num_1s != 0 and tail.buf is empty
                   block<cache_entry> cache_            (12-byte entries, else error 10; count <= 0x1555555555555555, else 7)
                   u32            num_l1_nodes_         (field_214)
                   u32            config_word           (Struct10)
tail            := block<u8>      buf_                  (path_fragments)
                   bit_vector     end_flags_            (path_marks)
bit_vector      := block<u32>     units                 (item bits)
                   u32            size                  (total_item_count)
                   u32            num_1s                (valid_item_count, <= size, else error 10)
                   block<rank_index> ranks              (12-byte entries, else error 10)
                   block<u32>     select0s
                   block<u32>     select1s
```

<!-- generated: struct:MarHashEntry -->
```c
struct MarHashEntry {                   // 12 bytes (0xC)
    /* +0x00 */ uint32_t         parent_node;
    /* +0x04 */ uint32_t         child_node;
    /* +0x08 */ uint32_t         link;  // 0xFFFFFFxx = the single character xx; otherwise a node id in the next trie, or an offset into the fragments when there is none
};
```
<!-- /generated: struct:MarHashEntry -->

<!-- generated: bytes:MarHashEntry -->
<img src="img/bytes/MarHashEntry.svg" alt="Byte map of MarHashEntry">

<!-- /generated: bytes:MarHashEntry -->

<!-- generated: struct:MarBaseValue -->
```c
struct MarBaseValue {                   // 12 bytes (0xC)
    /* +0x00 */ uint32_t         base;       // number of ones before this 512-bit block
    /* +0x04 */ uint32_t         packed[2];  // ones in the block before its 64-bit part k = 1..7: [0] bits 0-6, 7-14, 15-22, 23-31; [1] bits 0-8, 9-17, 18-26
};
```
<!-- /generated: struct:MarBaseValue -->

<!-- generated: bytes:MarBaseValue -->
<img src="img/bytes/MarBaseValue.svg" alt="Byte map of MarBaseValue">

<!-- /generated: bytes:MarBaseValue -->

`packed` holds seven running counts. With `p0 = packed[0]` and `p1 = packed[1]`, the ones before 64-bit part k of the block are:

| k | Count | k | Count |
|---|---|---|---|
| 1 | `p0 & 0x7F` | 5 | `p1 & 0x1FF` |
| 2 | `p0 >> 7 & 0xFF` | 6 | `p1 >> 9 & 0x1FF` |
| 3 | `p0 >> 15 & 0xFF` | 7 | `p1 >> 18 & 0x1FF` |
| 4 | `p0 >> 23` | | |

**Next tries.** When the label strings of a trie are themselves stored as a trie, its tail is empty and a
complete nested `trie` follows the tail (recursive; C). In 98745 the full-name MAR (kind 2) has a next trie that has a
next trie of its own (D).

**Config word.** The loader rejects bits `0xFFF00000` and checks the fields `0xF80` ∈ {0, 128, 256, 512, 1024, 2048},
`0xF000` ∈ {0, 4096, 8192} and `0xF0000` ∈ {0, 0x10000, 0x20000} (error 5); `0x7F` takes any value. A field of 0 means its default: 3 / 512 / 4096 / 0x20000. 98745 uses
`135169` (MAR0, MAR1), `135173` (MAR2) and `135172` (its first next trie) (D). The decoded form is marisa's `Config` (<!-- generated: size:MarConfig -->24<!-- /generated: size:MarConfig --> B, C):

<!-- generated: struct:MarConfig -->
```c
struct MarConfig {                      // 24 bytes (0x18)
    /* +0x00 */ uint64_t         num_tries;    // config word & 0x7F; 0 means 3
    /* +0x08 */ uint32_t         cache_level;  // config word & 0xF80: 128, 256, 512, 1024 or 2048; 0 means 512
    /* +0x0C */ uint32_t         tail_mode;    // config word & 0xF000: 0x1000 or 0x2000; 0 means 0x1000
    /* +0x10 */ uint32_t         node_order;   // config word & 0xF0000: 0x10000 or 0x20000; 0 means 0x20000
    /* +0x14 */ uint32_t         _pad;
};
```
<!-- /generated: struct:MarConfig -->

**Search state (C).** Enumeration is marisa's predictive search:
- The searcher (`MarSearcher`, <!-- generated: size:MarSearcher -->48<!-- /generated: size:MarSearcher --> B) is the `Agent`. It holds the result key and id.
- The search state (`MarSearchState`, <!-- generated: size:MarSearchState -->112<!-- /generated: size:MarSearchState --> B) is the `State`: `path` (key buffer, +0x00), `stops` (history, +0x30), `node_index` (+0x60),
  `path_length` (query position, +0x64), `stop_index` (history position, +0x68) and `phase` (+0x6C).
- `phase` (`MarSearchPhase`): 0 init (reset when a mask or index is set on the searcher), 2 running (resume the walk), 4 done (returns at once).
  Values 1 and 3 are not used.

<!-- generated: struct:MarSearchHistory -->
```c
struct MarSearchHistory {               // 20 bytes (0x14)
    /* +0x00 */ uint32_t         node_id;
    /* +0x04 */ uint32_t         louds_pos;
    /* +0x08 */ uint32_t         key_pos;
    /* +0x0C */ uint32_t         link_id;
    /* +0x10 */ uint32_t         key_id;
};
```
<!-- /generated: struct:MarSearchHistory -->

**Errors** (returned by the MAR loader, C): 1 no buffer, 2 null buffer with a non-zero size, 9 read past the end, 5 bad config word, 6 new next trie equals the old one, 7 table too large, 8 next-trie allocation
failed, 10 malformed (size not a multiple, count out of range, bad `MAR\0` signature).

## Lookup and next-trie matching (C)

Exact lookup, as the client runs it. Names are marisa's. `q` = the
normalized query, `pos` = bytes of `q` consumed, `link(id)` = `bases_[id] | (extras_[rank1(link_flags_, id)] & mask) << 8`
(`bits_per_entry` bits from the packed `u32` array, an entry may straddle two words).

```c
/* = LoudsTrie::lookup, the client's exact lookup */
bool lookup(db, q) {
  node = 0; pos = 0;
  while (pos < len(q))
    if (!find_child(db, &node, q, &pos)) return false;
  if (!terminal_flags_[node]) return false;
  item = rank1(terminal_flags_, node);           /* the name's id: MAR1 item = group index */
  return true;
}

/* = LoudsTrie::find_child (one edge) */
bool find_child(db, *node, q, *pos) {
  e = &cache_[(*node ^ *node << 5 ^ q[*pos]) & cache_mask];
  if (e->parent_node == *node) {                 /* cache hit */
    if ((e->link & 0xFFFFFF00) == 0xFFFFFF00) (*pos)++;   /* label not re-checked */
    else if (!match(db, e->link, q, pos)) return false;
    *node = e->child_node;
    return true;
  }
  lp = select0(louds_, *node) + 1;               /* first child's LOUDS bit */
  if (!louds_[lp]) return false;                 /* leaf */
  *node = lp - *node - 1;                        /* first child's node id */
  for (;; lp++, (*node)++) {                     /* siblings: louds_ bits stay 1 */
    if (link_flags_[*node]) {
      start = *pos;
      if (match(db, link(*node), q, pos)) return true;
      if (*pos != start) return false;           /* partial match: no other sibling can match */
    } else if (bases_[*node] == q[*pos]) { (*pos)++; return true; }
    if (!louds_[lp + 1]) return false;
  }
}

/* dispatch on the trie's mode */
bool match(db, link, q, pos) {
  return db->next_trie_ ? match_next(db->next_trie_, link, q, pos)
                        : tail_match(&db->tail_, link, q, pos);
}

/* = LoudsTrie::match_ on the next trie.
   The next trie stores fragments REVERSED: walking from `id` up to the root spells the fragment forwards. */
bool match_next(nt, id, q, pos) {
  for (;;) {
    e = &nt->cache_[id & nt->cache_mask];        /* keyed by node id alone */
    if (e->child_node == id) {
      if ((e->link & 0xFFFFFF00) == 0xFFFFFF00) { if ((uint8_t)e->link != q[*pos]) return false; (*pos)++; }
      else if (!match(nt, e->link, q, pos)) return false;
      id = e->parent_node;
      if (id == 0) return true;                  /* reached the root */
    } else {
      if (nt->link_flags_[id]) { if (!match(nt, link_of(nt, id), q, pos)) return false; }
      else { if (nt->bases_[id] != q[*pos]) return false; (*pos)++; }
      if (id <= nt->num_l1_nodes_) return true;  /* a child of the root, fragment complete */
      id = select1(nt->louds_, id) - id - 1;     /* parent */
      if (*pos >= len(q)) return false;
      continue;
    }
    if (*pos >= len(q)) return false;
  }
}

/* = Tail::match */
bool tail_match(t, off, q, pos) {
  if (t->buf_[off] != q[*pos]) return false;
  if (t->end_flags_.size == 0)                   /* text tail (98745): fragment ends at a NUL */
    for (;;) { (*pos)++; off++; if (!t->buf_[off]) return true;
               if (*pos >= len(q) || t->buf_[off] != q[*pos]) return false; }
  for (;;) {                                     /* binary tail: end_flags_ marks the last byte */
    (*pos)++; if (t->end_flags_[off++]) return true;
    if (*pos >= len(q) || t->buf_[off] != q[*pos]) return false;
  }
}
```

Rank and select (C). `rank1(bits, i)` = ones in bits `[0, i)`:

```c
r = ranks[i >> 9].base + rel[(i >> 6) & 7];                /* rel[0] = 0 */
if (i & 0x20) r += popcount32(units[(i >> 5) - 1]);        /* the 64-bit sub-block's first word */
r += popcount32(units[i >> 5] & ((1u << (i & 31)) - 1));
```

`select0` / `select1` return the position of the n-th 0 / 1 bit and use the stored select indexes only to speed up the search. They are
pure functions of `units`, so a reader may compute them any way (binary search over `rank1`) and ignore the select blocks; a writer must
emit them in marisa's layout for the client (the select-block layout is marisa's; not read from the client's code). `rank0(i) = i - rank1(i)`.

**Checked (D):** `scripts/mar_ref.py` implements this pseudocode as written and looks up every key of
the 98745 root (872 178 keys; MAR2 through all 5 levels, cache included): each returns its own item id.

Rules that a reader or writer must keep (C):

- **Reversed next tries.** A link into a next trie is a node id there, not a key id. Matching walks that node towards the
  root until `id <= num_l1_nodes_` (or a cache hit lands on parent 0); each step consumes the node's label or its own link,
  recursively. MAR2 is the only multi-level MAR in 98745. Exact lookup there is byte-exact on the stored form (package path
  lowercase, the rest in original case): all 666 850 names hit their own item id and round-trip (D, independent reader). A reader that
  stops before taking the parent step loses its place when the query ends inside a link chain.
- **Two cache keys.** `find_child` keys the cache by `(parent, label)`; `match_` keys it by the node id alone and compares
  `child_node`. The same 12-byte table serves both roles depending on the trie's level.
- **Single-character cache hits are not label-checked** in `find_child`. That is sound only when no two labels of one parent
  share a slot, which holds for a cache of at least 256 entries (the slot keeps the label's low 8 bits). Top-level caches in
  98745 have 256, 512 and 2 048 entries (D); a builder must not emit a smaller top-level cache.
- **No backtracking.** Siblings are tried in LOUDS order; a link that consumes part of the query and then fails ends the
  lookup. Sibling fragments never share a first byte, so this is exact.

## Building a MAR

What a writer must produce for the 96921 client. C = from the loader / lookup code, D = holds in all databases of the 98745
root, I = marisa's builder, not read from the client.

- **Bit vectors** (D, `scripts/mar_index_check.py`: all 17 vectors of 98745 rebuilt equal). Words: whole 64-bit
  units. Base values: one per 512 bits plus a final entry whose `base` is the total ones; `rel1..7` = ones before each 64-bit
  sub-block of the block, sub-blocks past the end carry the running count. `select1s` / `select0s`: the bit index of ones /
  zeros number 0, 512, 1024 …, then the bit count. Which select arrays are present: top-level `louds_` both, next-trie `louds_`
  `select1s` only, `terminal_flags_` `select1s` only, `link_flags_` and the tail end flags none. The client reads `select0` of the
  top-level `louds_` (`find_child`, enumeration), `select1` of `louds_` at every level (parent step, `match_` and reverse lookup) and
  `select1` of the top-level `terminal_flags_` (reverse lookup: item id to node) (C).
- **Config word** = `0x21000 | num_tries` at every level in 98745 (normal cache, text tail, weight order; D). The loader also
  accepts label order `0x10000` and binary tail `0x2000` (C); the lookup functions above never read the order field (C).
- **`num_tries`** = levels from this one down (5 … 1 in MAR2). A level has a next trie iff `link_flags_` has ones and the tail is
  empty (C, the stream rule); the deepest level keeps its fragments in the tail. marisa sends the link strings of a level to the
  next trie reversed when `num_tries > 1`, else to the tail (I).
- **`num_l1_nodes_`**: the root's child count (I; 98745: 3, 19, 3 at top level, 65–72 in MAR2's next tries, D). It is
  the stop rule of every walk up to the root (C): `match_` in next tries, and reverse lookup (item id to name) in the top-level
  database. A wrong value breaks those lookups.
- **Cache**: a power of two (`mask = n - 1`, C), at least 256 entries at top level (rule above). Every slot must hold a real edge
  `{parent, child, link}` with `link` = the child's full link or `0xFFFFFF00 | label`, or an entry that cannot match. An all-zero
  slot is a real hazard: `find_child` at the root (node 0) would take it. In 98745 every slot holds a distinct real edge (0
  all-zero, D); a safe filler is `{0xFFFFFFFF, 0, 0}` (no node is `0xFFFFFFFF`, no queried id is 0; I from the compares).
  Which edge wins a slot does not affect correctness; marisa keeps the heaviest (I).
- **Item ids are not free**: an item id is `rank1(terminal_flags_, node)` (C), so the trie's shape and sibling order
  fix it. The container must follow: record package bits = MAR0 item ids, group *i* = MAR1 item *i* (C, see [mndx-root.md](mndx-root.md)).
  A builder that reorders names must renumber packages and reorder record groups to match.
- **Names**: no key may contain a NUL byte (text tail) or end in `/` (the client strips one trailing separator from every
  query, so such a key is unreachable; C for the strip, found by a builder stress test).
- **Minimal fixture**: one level (`num_tries` 1), text tail, no next trie, label or weight order, cache of 256 meets every rule
  above. An independent builder rebuilt the whole 98745 root this way (md5 `7e94e3ebe586620d787e904793074bfb`, 22 534 496 B):
  `mar_stream.py` exact, `mar_index_check.py` equal, `mar_ref.py` 0 lookup mismatches and record / name sets equal to the
  original (D). The client loads roots with one-level tries built by WhiteoutLib (live, 2026-12-29, S2C 98370 and
  Global 98745, [mndx-root.md](mndx-root.md)); this exact root has not been tried. `scripts/mar_fixture_gen.py` generates synthetic multi-level fixtures.

## Functions (5.0.15.96921)

Prototypes of the functions in this domain; every row was checked against the client code and reviewed. Prototypes follow the client's type information for build 5.0.15.96921, and the public names are the ones the published headers use.

The 44 other functions in the same code range are library code (expat, MSVC STL / CRT, exception-handling funclets), not MAR logic, and are not listed. The two stream helpers that read and skip bytes operate on a `MarMapView`, hence their `MarMapView_*` public names.

| Public name | Internal name | Prototype |
|---|---|---|
| `SHA256_Init` | `SHA256__Init` | `void SHA256_Init(Sha256Ctx * ctx);` |
| `SHA256_UpdateCStr` | `SHA256__UpdateCStr` | `void SHA256_UpdateCStr(Sha256Ctx * ctx, const char * s);` |
| `SHA256_Update` | `SHA256__Update` | `void SHA256_Update(Sha256Ctx * ctx, const uint8_t * data, size_t len);` |
| `MarSearcher_ctor` | `NGDP__MarSearcher__ctor` | `MarSearcher * MarSearcher_ctor(MarSearcher * self);` |
| `MarSearcher_dtor` | `NGDP__MarSearcher__dtor` | `void MarSearcher_dtor(MarSearcher * self);` |
| `MarSearcher_EnsureState` | `NGDP__MarSearcher__EnsureState` | `int32_t MarSearcher_EnsureState(MarSearcher * self);` |
| `MarSearcher_SetMask` | `NGDP__MarSearcher__SetMask` | `int32_t MarSearcher_SetMask(MarSearcher * self, const char * mask, size_t mask_len);` |
| `MarSearcher_SetIndex` | `NGDP__MarSearcher__SetIndex` | `void MarSearcher_SetIndex(MarSearcher * self, size_t index);` |
| `MarDbPtr_Init` | `NGDP__MarDbPtr__Init` | `MarDbPtr * MarDbPtr_Init(MarDbPtr * self);` |
| `MarDbPtr_dtor` | `NGDP__MarDbPtr__dtor` | `void MarDbPtr_dtor(MarDbPtr * self);` |
| `MarDbPtr_FindFile` | `NGDP__MarDbPtr__FindFile` | `int32_t MarDbPtr_FindFile(MarDbPtr * self, MarSearcher * searcher, bool * found);` |
| `MarDbPtr_Load` | `NGDP__MarDbPtr__Load` | `int32_t MarDbPtr_Load(MarDbPtr * self, const uint8_t * buffer, size_t size);` |
| `MarDbPtr_GetFileNameCount` | `NGDP__MarDbPtr__GetFileNameCount` | `int32_t MarDbPtr_GetFileNameCount(MarDbPtr * self, size_t * out_count);` |
| `MarDbPtr_PredictiveSearch` | `NGDP__MarDbPtr__PredictiveSearch` | `int32_t MarDbPtr_PredictiveSearch(MarDbPtr * self, MarSearcher * searcher, bool * found);` |
| `MarDbPtr_GetNameByIndex` | `NGDP__MarDbPtr__GetNameByIndex` | `int32_t MarDbPtr_GetNameByIndex(MarDbPtr * self, MarSearcher * searcher);` |
| `MarMapView_ctor` | `NGDP__MarMapView__ctor` | `MarMapView * MarMapView_ctor(MarMapView * self);` |
| `MarMapView_dtor` | `NGDP__MarMapView__dtor` | `void MarMapView_dtor(MarMapView * self);` |
| `MarMapView_ReadView` | `NGDP__MarStream__ReadView` | `int32_t MarMapView_ReadView(MarMapView * stream, size_t size, const uint8_t ** out_view);` |
| `MarMapView_SetBuffer` | `NGDP__MarMapView__SetBuffer` | `int32_t MarMapView_SetBuffer(MarMapView * self, const uint8_t * buffer, size_t size);` |
| `MarMapView_Skip` | `NGDP__MarStream__Skip` | `int32_t MarMapView_Skip(MarMapView * stream, size_t size);` |
| `MarMapView_Swap` | `NGDP__MarMapView__Swap` | `void MarMapView_Swap(MarMapView * a, MarMapView * b);` |
| `MarDatabase_ctor` | `NGDP__MarDb__ctor` | `MarDatabase * MarDatabase_ctor(MarDatabase * self);` |
| `MarSparseArray_dtor` | `NGDP__MarSparseArray__dtor` | `void MarSparseArray_dtor(MarSparseArray * self);` |
| `MarDatabase_dtor` | `NGDP__MarDb__dtor` | `void MarDatabase_dtor(MarDatabase * self);` |
| `MarPathFragTable_dtor` | `NGDP__MarPathFragTable__dtor` | `void MarPathFragTable_dtor(MarPathFragTable * self);` |
| `MarDatabase_ComparePathFragment` | `NGDP__MarDb__ComparePathFragment` | `bool MarDatabase_ComparePathFragment(const MarDatabase * self, MarSearcher * searcher);` |
| `MarDatabase_GetChildFragIndex` | `NGDP__MarDb__GetChildFragIndex` | `size_t MarDatabase_GetChildFragIndex(const MarDatabase * self, size_t lobits_index, size_t hibits_index);` |
| `MarDatabase_FindFile` | `NGDP__MarDb__FindFile` | `bool MarDatabase_FindFile(const MarDatabase * self, MarSearcher * searcher);` |
| `MarArray_LoadDwordsFromStream` | `NGDP__MarArray__LoadDwordsFromStream` | `int32_t MarArray_LoadDwordsFromStream(MarDwordArray * self, MarMapView * stream);` |
| `MarSparseArray_Load` | `NGDP__MarSparseArray__Load` | `int32_t MarSparseArray_Load(MarSparseArray * self, MarMapView * stream);` |
| `MarDatabase_LoadSigned` | `NGDP__MarDb__LoadSigned` | `int32_t MarDatabase_LoadSigned(MarDatabase * self, MarMapView * stream);` |
| `MarSparseArray_LoadFromStream` | `NGDP__MarSparseArray__LoadFromStream` | `int32_t MarSparseArray_LoadFromStream(MarSparseArray * self, MarMapView * stream);` |
| `MarDatabase_LoadFromStream` | `NGDP__MarDb__LoadFromStream` | `int32_t MarDatabase_LoadFromStream(MarDatabase * self, MarMapView * stream);` |
| `MarDatabase_ComparePathFragmentDispatch` | `NGDP__MarDb__ComparePathFragmentDispatch` | `bool MarDatabase_ComparePathFragmentDispatch(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarDatabase_ComparePathFragmentByIndex` | `NGDP__MarDb__ComparePathFragmentByIndex` | `bool MarDatabase_ComparePathFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarConfig_Decode` | `NGDP__MarConfig__Decode` | `int32_t MarConfig_Decode(MarConfig * self, uint32_t word);` |
| `MarDatabase_MatchHashedFragment` | `NGDP__MarDb__MatchHashedFragment` | `bool MarDatabase_MatchHashedFragment(const MarDatabase * self, MarSearcher * searcher);` |
| `MarDatabase_PredictiveSearch` | `NGDP__MarDb__PredictiveSearch` | `bool MarDatabase_PredictiveSearch(const MarDatabase * self, MarSearcher * searcher);` |
| `MarDatabase_MatchAndAppendFragment` | `NGDP__MarDb__MatchAndAppendFragment` | `bool MarDatabase_MatchAndAppendFragment(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarDatabase_MatchAndAppendFragmentByIndex` | `NGDP__MarDb__MatchAndAppendFragmentByIndex` | `bool MarDatabase_MatchAndAppendFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarCharVec_PushBack` | `NGDP__MarCharVec__PushBack` | `void MarCharVec_PushBack(MarCharVec * self, const uint8_t * value);` |
| `MarCharVec_Reserve` | `NGDP__MarCharVec__Reserve` | `void MarCharVec_Reserve(MarCharVec * self, size_t min_capacity);` |
| `MarPathStopVec_Reserve` | `NGDP__MarPathStopVec__Reserve` | `void MarPathStopVec_Reserve(MarPathStopVec * self, size_t min_capacity);` |
| `MarDatabase_AppendFragment` | `NGDP__MarDb__AppendFragment` | `void MarDatabase_AppendFragment(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarDatabase_AppendFragmentByIndex` | `NGDP__MarDb__AppendFragmentByIndex` | `void MarDatabase_AppendFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);` |
| `MarDatabase_GetNameByIndex` | `NGDP__MarDb__GetNameByIndex` | `int32_t MarDatabase_GetNameByIndex(const MarDatabase * self, MarSearcher * searcher);` |
| `MarSparseArray_Swap` | `NGDP__MarSparseArray__Swap` | `void MarSparseArray_Swap(MarSparseArray * self, MarSparseArray * other);` |
| `MarDatabase_Swap` | `NGDP__MarDb__Swap` | `void MarDatabase_Swap(MarDatabase * self, MarDatabase * other);` |
| `MarSparseArray_Rank` | `NGDP__MarSparseArray__Rank` | `size_t MarSparseArray_Rank(const MarSparseArray * self, size_t index);` |
| `MarSparseArray_SelectZero` | `NGDP__MarSparseArray__SelectZero` | `size_t MarSparseArray_SelectZero(const MarSparseArray * self, size_t n);` |
| `MarSparseArray_SelectOne` | `NGDP__MarSparseArray__SelectOne` | `size_t MarSparseArray_SelectOne(const MarSparseArray * self, size_t n);` |
| `MarPathFragTable_ctor` | `NGDP__MarPathFragTable__ctor` | `MarPathFragTable * MarPathFragTable_ctor(MarPathFragTable * self);` |
| `MarPathFragTable_Load` | `NGDP__MarPathFragTable__Load` | `int32_t MarPathFragTable_Load(MarPathFragTable * self, MarMapView * stream);` |
| `MarPathFragTable_LoadFromStream` | `NGDP__MarPathFragTable__LoadFromStream` | `int32_t MarPathFragTable_LoadFromStream(MarPathFragTable * self, MarMapView * stream);` |
| `MarPathFragTable_ComparePathFragment` | `NGDP__MarPathFragTable__ComparePathFragment` | `bool MarPathFragTable_ComparePathFragment(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);` |
| `MarPathFragTable_MatchAndAppend` | `NGDP__MarPathFragTable__MatchAndAppend` | `bool MarPathFragTable_MatchAndAppend(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);` |
| `MarPathFragTable_Append` | `NGDP__MarPathFragTable__Append` | `void MarPathFragTable_Append(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);` |
| `MarPathFragTable_Swap` | `NGDP__MarPathFragTable__Swap` | `void MarPathFragTable_Swap(MarPathFragTable * self, MarPathFragTable * other);` |

## In-memory types (5.0.15.96921)

The loaded arrays (`MarByteArray`, `MarDwordArray`, `MarHashArray`, `MarBaseValueArray`) are borrowed views into the MAR image (`borrowed` = 1; `owned_buf` / `owned_aux` stay 0 on every observed load path, hence `void *`). `Sha256Ctx` is the context of the SHA-256 helpers (`SHA256_Init`, `SHA256_UpdateCStr`, `SHA256_Update`) that sit with the MAR code.

- `MarCharVec.data_dup` and `MarPathStopVec.data_dup` are copies of `data`; no code that reads them was found.
- `MarMapView` can describe a mapped file, but the only code that creates one sets it on memory, so `mapped_view` and the two handles
  stay null.

<!-- generated: struct:MarDbPtr -->
```c
struct MarDbPtr {                       // 8 bytes (0x8)
    /* +0x00 */ MarDatabase *    db;
};
```
<!-- /generated: struct:MarDbPtr -->

<!-- generated: struct:MarSearcher -->
```c
struct MarSearcher {                    // 48 bytes (0x30)
    /* +0x00 */ const char *     mask;
    /* +0x08 */ uint64_t         mask_len;
    /* +0x10 */ uint64_t         start_index;
    /* +0x18 */ const char *     found_path;
    /* +0x20 */ uint32_t         found_len;
    /* +0x24 */ uint32_t         found_index;
    /* +0x28 */ MarSearchState * state;
};
```
<!-- /generated: struct:MarSearcher -->

<!-- generated: struct:MarSearchState -->
```c
struct MarSearchState {                 // 112 bytes (0x70)
    /* +0x00 */ MarCharVec       path;
    /* +0x30 */ MarPathStopVec   stops;
    /* +0x60 */ uint32_t         node_index;
    /* +0x64 */ uint32_t         path_length;
    /* +0x68 */ uint32_t         stop_index;
    /* +0x6C */ MarSearchPhase   phase;
};
```
<!-- /generated: struct:MarSearchState -->

<!-- generated: enum:MarSearchPhase -->
```c
enum MarSearchPhase : uint32_t {
    MAR_SEARCH_INIT = 0,
    MAR_SEARCH_RUNNING = 2,
    MAR_SEARCH_DONE = 4,
};
```
<!-- /generated: enum:MarSearchPhase -->

<!-- generated: struct:MarCharVec -->
```c
struct MarCharVec {                     // 48 bytes (0x30)
    /* +0x00 */ char *           owned_buf;
    /* +0x08 */ char *           data;
    /* +0x10 */ char *           data_dup;  // set to the same pointer as data on every reallocation
    /* +0x18 */ uint64_t         size;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarCharVec -->

<!-- generated: struct:MarPathStopVec -->
```c
struct MarPathStopVec {                 // 48 bytes (0x30)
    /* +0x00 */ MarSearchHistory * owned_buf;
    /* +0x08 */ MarSearchHistory * data;
    /* +0x10 */ MarSearchHistory * data_dup;  // set to the same pointer as data on every reallocation
    /* +0x18 */ uint64_t         size;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarPathStopVec -->

<!-- generated: struct:MarMapView -->
```c
struct MarMapView {                     // 48 bytes (0x30)
    /* +0x00 */ const uint8_t *  cursor;
    /* +0x08 */ void *           mapped_view;  // base of a mapped file, unmapped by the destructor; null when the view is set on memory
    /* +0x10 */ uint64_t         remaining;
    /* +0x18 */ uint64_t         unused_18;    // zeroed by the constructor and SetBuffer; otherwise only swapped
    /* +0x20 */ void *           mapping_handle;
    /* +0x28 */ void *           file_handle;
};
```
<!-- /generated: struct:MarMapView -->

<!-- generated: struct:MarSparseArray -->
```c
struct MarSparseArray {                 // 208 bytes (0xD0)
    /* +0x00 */ MarDwordArray    item_bits;
    /* +0x30 */ uint64_t         total_count;
    /* +0x38 */ uint64_t         valid_count;
    /* +0x40 */ MarBaseValueArray base_values;
    /* +0x70 */ MarDwordArray    select_index0;
    /* +0xA0 */ MarDwordArray    select_index1;
};
```
<!-- /generated: struct:MarSparseArray -->

<!-- generated: struct:MarPathFragTable -->
```c
struct MarPathFragTable {               // 256 bytes (0x100)
    /* +0x000 */ MarByteArray     fragments;
    /* +0x030 */ MarSparseArray   path_marks;
};
```
<!-- /generated: struct:MarPathFragTable -->

<!-- generated: struct:MarByteArray -->
```c
struct MarByteArray {                   // 48 bytes (0x30)
    /* +0x00 */ void *           owned_buf;
    /* +0x08 */ void *           owned_aux;
    /* +0x10 */ uint8_t *        data;
    /* +0x18 */ uint64_t         count;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarByteArray -->

<!-- generated: struct:MarDwordArray -->
```c
struct MarDwordArray {                  // 48 bytes (0x30)
    /* +0x00 */ void *           owned_buf;
    /* +0x08 */ void *           owned_aux;
    /* +0x10 */ uint32_t *       data;
    /* +0x18 */ uint64_t         count;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarDwordArray -->

<!-- generated: struct:MarHashArray -->
```c
struct MarHashArray {                   // 48 bytes (0x30)
    /* +0x00 */ void *           owned_buf;
    /* +0x08 */ void *           owned_aux;
    /* +0x10 */ MarHashEntry *   data;
    /* +0x18 */ uint64_t         count;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarHashArray -->

<!-- generated: struct:MarBaseValueArray -->
```c
struct MarBaseValueArray {              // 48 bytes (0x30)
    /* +0x00 */ void *           owned_buf;
    /* +0x08 */ void *           owned_aux;
    /* +0x10 */ MarBaseValue *   data;
    /* +0x18 */ uint64_t         count;
    /* +0x20 */ uint64_t         capacity;
    /* +0x28 */ uint8_t          borrowed;
    /* +0x29 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:MarBaseValueArray -->

<!-- generated: struct:MarBitEntryArray -->
```c
struct MarBitEntryArray {               // 72 bytes (0x48)
    /* +0x00 */ MarDwordArray    data;
    /* +0x30 */ uint64_t         bits_per_entry;
    /* +0x38 */ uint32_t         mask;
    /* +0x3C */ uint32_t         _pad;
    /* +0x40 */ uint64_t         entry_count;
};
```
<!-- /generated: struct:MarBitEntryArray -->

<!-- generated: struct:Sha256Ctx -->
```c
struct Sha256Ctx {                      // 104 bytes (0x68)
    /* +0x00 */ uint64_t         bit_count;
    /* +0x08 */ uint32_t         state[8];
    /* +0x28 */ uint8_t          buffer[64];
};
```
<!-- /generated: struct:Sha256Ctx -->

## Measured (98745, D)

| MAR kind | Size | `terminal_flags_` size / `num_1s` | `bases_` bytes | `extras_` bits per entry / entries | `tail_` bytes | `cache_` entries | Next trie |
|---|---|---|---|---|---|---|---|
| 0 packages | 26 148 | 7 787 / 5 561 | 7 786 | 5 / 6 122 | 6 332 | 256 | no |
| 1 file paths | 1 826 252 | 312 120 / 199 767 | 312 119 | 12 / 282 977 | 891 440 | 512 | no |
| 2 full names | 3 034 340 | 1 029 163 / 666 850 | 1 029 162 | 8 / 941 883 | 0 | 2 048 | 4 nested (5 levels) |

Full-name MAR levels (98745, D): config word, `bases_` bytes, `cache_` entries, `tail_` bytes per level —
L0 135173, 1 029 162, 2 048, 0; L1 135172, 65 303, 128, 0; L2 135171, 37 076, 64, 0; L3 135170, 20 295, 32, 0;
L4 135169, 12 814, 32, 119 898 (only the deepest level stores fragments inline).

**Invariants** (D: all 8 databases of the 98745 root, root and next-trie levels; the first was also checked by
an independent builder): `bases_` byte count `= link_flags_.size = louds_.num_1s`;
`louds_.size = 2 × (bases_ byte count + 1)`; `link_flags_.num_1s = extras_.size`; cache entries a power of
two (`cache_mask = entries - 1`); `end_flags_` empty (size 0, `num_1s` 0) everywhere. Only in top-level databases (which have a populated `terminal_flags_`):
`bases_` byte count `= terminal_flags_.size - 1`; next tries have an empty `terminal_flags_`.

`terminal_flags_.num_1s` is the database's item count (the names it holds).

**Checked against the game client (D):** the in-memory databases of the stock S2C install's own root (build 96921; 675 259 records,
199 019 groups) give coherent values in every field of the layout above. The invariants held where they were read; every array was borrowed. That root's
full-name MAR chains four next tries, and the config word's low field (`& 0x7F`) reads
5, 4, 3, 2, 1 down the chain and 1 in MAR0 / MAR1: the number of trie levels from that point down (I).
