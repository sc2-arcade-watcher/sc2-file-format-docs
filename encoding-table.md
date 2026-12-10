# ENCODING table (CASC CKey → EKey map)

The build config's `encoding` key ([casc-config.md](casc-config.md)) names this file. It maps content keys (CKey, the MD5 of the decoded file) to encoding keys
(EKey, the name of the BLTE-encoded blob), with each file's size, and maps EKeys to the encoding spec string (ESpec) that
produced them. The client reads it in the linked TACT library, not in the game's NGDP code. The NGDP root reader
([mndx-root.md](mndx-root.md)) works on CKeys; this table turns them into the EKeys that the storage indexes find. The NGDP
surroundings are in [ngdp-casc.md](ngdp-casc.md).
Observed on the StarCraft II client 5.0.15.96921 (parser behaviour, marked C) and on the data builds 98745, 94137 and 89720
(files, marked D). C = seen in the client's code, I = inferred, D = seen in data.

## Layout

Every multi-byte integer is **big-endian**. The file is the decoded content (after [BLTE](blte.md)).

| Part | Offset | Size |
|---|---|---|
| Header | 0 | 22 |
| ESpec block | 22 | `espec_size` |
| CE page index | `22 + espec_size` | `ce_page_count × (ckey_size + 16)` |
| CE pages | after the CE index | `ce_page_count × ce_page_size` |
| E page index | after the CE pages | `e_page_count × (ekey_size + 16)` |
| E pages | after the E index | `e_page_count × e_page_size` |
| Trailing ESpec | after the E pages | the rest of the file: the ESpec of the encoding file itself |

```c
struct EncodingHeader {                 // 22 bytes (0x16)
    /* +0x000 */ char             magic[2];
    /* +0x002 */ uint8_t          version;
    /* +0x003 */ uint8_t          ckey_size;
    /* +0x004 */ uint8_t          ekey_size;
    /* +0x005 */ uint8_t          ce_page_kb_be[2];
    /* +0x007 */ uint8_t          e_page_kb_be[2];
    /* +0x009 */ uint8_t          ce_page_count_be[4];
    /* +0x00D */ uint8_t          e_page_count_be[4];
    /* +0x011 */ uint8_t          reserved;
    /* +0x012 */ uint8_t          espec_size_be[4];
};

struct EncodingPageIndexEntry {         // 32 bytes (0x20)
    /* +0x000 */ uint8_t          first_key[16];
    /* +0x010 */ uint8_t          page_md5[16];
};

struct EncodingCEKeyEntryHead {         // 6 bytes (0x6)
    /* +0x000 */ uint8_t          ekey_count;
    /* +0x001 */ uint8_t          content_size_be[5];
};

struct EncodingEKeySpecEntry {          // 25 bytes (0x19)
    /* +0x000 */ uint8_t          ekey[16];
    /* +0x010 */ uint8_t          espec_index_be[4];
    /* +0x014 */ uint8_t          enc_size_be[5];
};
```

The header, the index entry's MD5 and the CE entry head are fixed. The keys take `ckey_size` / `ekey_size` bytes (16 in every
SC2 build checked), so the structs above are the 16-byte form: the page index entry is 32 B, the CE entry is the 6-byte head,
then `ckey[ckey_size]`, then `ekey[ekey_count][ekey_size]`, and the E entry is 25 B. Header fields: page size = `*_page_kb << 10`
(bytes); `ce_page_kb`, `e_page_kb`, both page counts and `espec_size` are non-zero; `version` is 1; `reserved` is 0; the key sizes
are 1..32. A CE entry with `ekey_count` 0 ends its page and the rest of the page is padding. `espec_index` indexes the ESpec
block's strings. The ESpec block is NUL-separated strings, indexed by position.

## What the client checks (C)

A failure returns error 17 (format), unless noted.
- **Header.** "EN", version 1, reserved 0; key sizes 1..32; every page size, page count and the ESpec size non-zero. The
  computed end of the E pages must not pass the file size. A second header check then re-reads the header and compares the
  size with the stored maximum.
- **ESpec block.** It must end in NUL and contain no empty string.
- **Page indexes.** The first keys must be strictly increasing.
- **Pages.** Each page's MD5 must equal its index entry. A mismatch returns 16, logs `failed to invalidate bad page`, and marks
  the page non-resident.
- **CE entries.** An entry must fit in its page (`ckey + ekey × count + 6`); a count of 0 ends the page.
- **E table.** The E pages must list exactly the EKeys of all CE entries, in sorted order. A missing, extra or out-of-order
  key, or an ESpec index out of range, fails.

The CE pages are walked twice: once to count, once to build.

## Real files (D)

Checked on builds 98745, 94137 and 89720.

**BLTE wrapper.** Each file is [BLTE](blte.md) with a 180-byte header and 7 chunks (5 `N`, 2 `Z`). The header MD5 equals the EKey, every
chunk MD5 matches, the content MD5 equals the CKey, and the decoded size equals the build config's `encoding-size`.

**Every client check above holds.**
- **Sizes:** key sizes 16 and page size 4 KB in all three builds.
- **Order:** CE entries are sorted and unique by CKey across pages, and each index entry's first key is the first entry of its
  page.
- **Counts (98745):** 6,751 CE pages and 4,432 E pages; 722,263 CE entries; 3,738 ESpec strings, every one used.
- **Multi-EKey entries:** exactly 22 entries per build hold 2 EKeys, all others 1. No EKey is shared between two CKeys.

**Page ends:**
- **CE pages:** after the last entry the page is all zero, and its first byte, a count of 0, ends it. No CE page is full.
- **E pages:** an E page holds `floor(page_size / 25)` slots (163 for 4 KB) plus 21 zero bytes of slack. Only the last E
  page is partial. After its last entry comes one marker slot (zero key, ESpec index `0xFFFFFFFF`, zero size), then zeros.
  These files do not show which of the two (the marker index or the zero key) the client stops on.

**Trailing ESpec.** It is not NUL-terminated: it is the rest of the file, 61 bytes in 98745,
`b:{22=n,182263=z,216032=n,27652096=n,141824=n,18153472=n,*=z}`. Its spans are the file's own parts in order: header, ESpec
block, CE index, CE pages, E index, E pages.

**Independent reader.** A third-party reader's rule (first EKey only) agrees on 100 random CKeys per build and on the first EKey
of all 22 two-EKey entries.

## In memory (C)

The client creates the table by allocating a 528-byte table object and running, in order: header load, header verify, CE page
load, ESpec and E page load, trailing ESpec load.

The whole table ends up in memory as sorted arrays. Lookups binary-search those arrays and never touch the page index again.

```c
struct Key24 {                          // 24 bytes (0x18)
    /* +0x000 */ uint8_t          len;
    /* +0x001 */ uint8_t          data[23];
};

struct EncodingCEEntry {                // 48 bytes (0x30)
    /* +0x000 */ Key24            ckey;
    /* +0x018 */ uint64_t         content_size;
    /* +0x020 */ uint64_t         ekey_count;
    /* +0x028 */ Key24 *          ekeys;
};

struct EncodingEEntry {                 // 40 bytes (0x28)
    /* +0x000 */ Key24            ekey;
    /* +0x018 */ char *           espec;
    /* +0x020 */ uint64_t         enc_size;
};
```

The 528-byte table holds (offsets C):
- the encoding file's own CKey / EKey (`+0x10` / `+0x28`);
- four read slots, each a context and a lock (`+0x48`);
- the header values and the computed layout (`+0x88`..`+0x128`, the same order as the layout table above);
- the ESpec block and its string pointers (`+0x130`, `+0x138`, `+0x140`);
- the CE entries and their count (`+0x148`, `+0x150`), and the key blob (`+0x158`): all CKeys, then all EKeys;
- the E entries and their count (`+0x160`, `+0x168`);
- the trailing ESpec (`+0x170`);
- up to 2 override entries (`+0x178`, 72 B each; count `+0x208`). They hold the encoding file's own keys and sizes, and
  lookups check them first.

## Lookups (C)

| Operation | Input → output | Codes |
|---|---|---|
| Get EKeys | CKey → content size, EKey count, up to `cap` EKeys | 5 not found, 2 bad arguments, key-size mismatch logged |
| Get ESpec | EKey → ESpec string, encoded size | 5 not found, 6 no ESpec, 13 buffer too small |
| Get CKeys | sorted EKeys → CKeys (reverse); the input must be sorted | logged on unsorted input |
| Add override | adds or updates an override entry (at most 2) | 0 when full or on a key-size mismatch |

The handler that wraps the table is created up to 5 times by the TACT container's access-component setup, and forwards to these
operations. Besides the four above it exposes the encoded size, the trailing ESpec and the total size. A read context is taken
from a free read slot, or a new one is allocated (I).

Open:
- Which virtual call reaches the access-component setup.

## Key sizes above the in-memory buffer (C)

The in-memory key (`Key24`, above) holds a 1-byte length plus a **23-byte** data buffer (24 B total). The client copies a
key into it with a `memmove` of the source length, after zeroing all 23 bytes; the length is stored truncated to a byte. The
copy is **not clamped** to 23.

The header check accepts `ckey_size` / `ekey_size` anywhere in **1..32** (reject test `(size - 1) > 0x1F`), and the second
header check adds no key-size limit. The raw size reaches the copy in the CE page load, in the E page load, and in the
get-EKeys lookup. A key size of **24..32** therefore writes **1..9 bytes past** the 23-byte `data` member.

Where the extra bytes land (C):
- **CE / E loaders.** The destination is the key embedded at offset 0 of a CE entry (48 B) or an E entry (40 B), so the extra
  bytes fall into the next fields of the same entry (`content_size` / `ekey_count` for CE; `espec` and the first `enc_size`
  byte for E). The CE loader overwrites its fields immediately afterwards; the E fields are assigned later, during the E-page
  walk.
- **Get-EKeys lookup.** It copies into a caller-supplied output array with a 24-byte stride. The caller's buffer capacity is not
  traced here.

**Reachability.** The CE pages that carry the keys are MD5-verified before the copy (in the CE loader's count pass and again just
before the copy; the E-page hash is checked after E-entry construction). A page with an oversized key must therefore have a
valid MD5; changing one header byte alone does not reach the copy. SC2 ships 16-byte keys, so the path is latent. A reader
should reject key sizes above its own key buffer (23 here, 16 in many readers) at the header instead of trusting the 1..32 range.

## Other readers

One independent reader (third party, open source) reads the same layout but checks less than the client:
- It rejects only a bad magic or a version other than 1, and does no size or count checks.
- It never reads the E page size, the E page count or the reserved byte, and never reads the E pages or either ESpec.
- It verifies no page MD5, and keeps only the first EKey per CE entry.
