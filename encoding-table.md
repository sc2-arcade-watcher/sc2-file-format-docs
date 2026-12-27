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

<!-- generated: struct:EncodingHeader -->
```c
struct EncodingHeader {                 // 22 bytes (0x16)
    /* +0x00 */ char             magic[2];             // "EN"
    /* +0x02 */ uint8_t          version;              // must be 1
    /* +0x03 */ uint8_t          ckey_size;            // CKey length in bytes, 1..32
    /* +0x04 */ uint8_t          ekey_size;            // EKey length in bytes, 1..32
    /* +0x05 */ uint8_t          ce_page_kb_be[2];     // big-endian; CE page size in KiB, not 0
    /* +0x07 */ uint8_t          e_page_kb_be[2];      // big-endian; E page size in KiB, not 0
    /* +0x09 */ uint8_t          ce_page_count_be[4];  // big-endian; not 0
    /* +0x0D */ uint8_t          e_page_count_be[4];   // big-endian; not 0
    /* +0x11 */ uint8_t          reserved;             // must be 0
    /* +0x12 */ uint8_t          espec_size_be[4];     // big-endian; size of the ESpec block in bytes, not 0
};
```
<!-- /generated: struct:EncodingHeader -->

<!-- generated: bytes:EncodingHeader -->
<img src="img/bytes/EncodingHeader.svg" alt="Byte map of EncodingHeader">

<!-- /generated: bytes:EncodingHeader -->

<!-- generated: struct:EncodingPageIndexEntry -->
```c
struct EncodingPageIndexEntry {         // 32 bytes (0x20)
    /* +0x00 */ uint8_t          first_key[16];  // key of the page; must increase strictly from page to page
    /* +0x10 */ uint8_t          page_md5[16];   // MD5 of the whole page
};
```
<!-- /generated: struct:EncodingPageIndexEntry -->

<!-- generated: bytes:EncodingPageIndexEntry -->
<img src="img/bytes/EncodingPageIndexEntry.svg" alt="Byte map of EncodingPageIndexEntry">

<!-- /generated: bytes:EncodingPageIndexEntry -->

<!-- generated: struct:EncodingCEKeyEntryHead -->
```c
struct EncodingCEKeyEntryHead {         // 6 bytes (0x6)
    /* +0x00 */ uint8_t          ekey_count;          // 0 ends the page
    /* +0x01 */ uint8_t          content_size_be[5];  // big-endian; decoded size of the file
};
```
<!-- /generated: struct:EncodingCEKeyEntryHead -->

<!-- generated: bytes:EncodingCEKeyEntryHead -->
<img src="img/bytes/EncodingCEKeyEntryHead.svg" alt="Byte map of EncodingCEKeyEntryHead">

<!-- /generated: bytes:EncodingCEKeyEntryHead -->

<!-- generated: struct:EncodingEKeySpecEntry -->
```c
struct EncodingEKeySpecEntry {          // 25 bytes (0x19)
    /* +0x00 */ uint8_t          ekey[16];           // must be the next EKey of the CE table in sorted order
    /* +0x10 */ uint8_t          espec_index_be[4];  // big-endian; index of a string in the ESpec block; 0xFFFFFFFF ends the page
    /* +0x14 */ uint8_t          enc_size_be[5];     // big-endian; encoded (BLTE) size
};
```
<!-- /generated: struct:EncodingEKeySpecEntry -->

<!-- generated: bytes:EncodingEKeySpecEntry -->
<img src="img/bytes/EncodingEKeySpecEntry.svg" alt="Byte map of EncodingEKeySpecEntry">

<!-- /generated: bytes:EncodingEKeySpecEntry -->

The header, the index entry's MD5 and the CE entry head are fixed. The keys take `ckey_size` / `ekey_size` bytes (16 in every
SC2 build checked), so the structs above are the 16-byte form: the page index entry is <!-- generated: size:EncodingPageIndexEntry -->32<!-- /generated: size:EncodingPageIndexEntry --> B, the CE entry is the <!-- generated: size:EncodingCEKeyEntryHead -->6<!-- /generated: size:EncodingCEKeyEntryHead -->-byte head,
then `ckey[ckey_size]`, then `ekey[ekey_count][ekey_size]`, and the E entry is <!-- generated: size:EncodingEKeySpecEntry -->25<!-- /generated: size:EncodingEKeySpecEntry --> B. Header fields: page size = `*_page_kb << 10`
(bytes); `ce_page_kb`, `e_page_kb`, both page counts and `espec_size` are non-zero; `version` is 1; `reserved` is 0; the key sizes
are 1..32. A CE entry with `ekey_count` 0 ends its page and the rest of the page is padding. `espec_index` indexes the ESpec
block's strings. The ESpec block is NUL-separated strings, indexed by position.

## What the client checks (C)

A failure returns error 17 (format), unless noted.
- **Header.** "EN", version 1, reserved 0; key sizes 1..32; every page size, page count and the ESpec size non-zero. The
  computed end of the E pages must not pass the file size. When the caller supplies both table sizes, the total
  must equal the file size, else error 16. If the table's EKey is known, a second step asks storage for the encoded size
  when it is missing and reads the 22 header bytes again; it uses only the status of that read.
- **ESpec block.** It must end in NUL and contain no empty string.
- **Page indexes.** The first keys must be strictly increasing.
- **Pages.** Each page's MD5 must equal its index entry. A mismatch returns 16 and asks storage to
  mark the page's span non-resident; `failed to invalidate bad page` is logged only when that request fails.
- **CE entries.** An entry must fit in its page (`ckey + ekey × count + 6`); a count of 0 ends the page.
- **E table.** The E pages must list the EKeys of all CE entries in sorted order. A key missing before a later one, an extra
  or out-of-order key, or an ESpec index out of range, fails. The load is complete once all E pages are read;
  an entry whose EKey comes after the last listed one keeps no ESpec and size 0.

The CE pages are walked twice: once to count, once to build.

**E-page loader rule (C).** After the page MD5, slots are read while a whole 25-byte slot fits. A slot whose ESpec index is
`0xFFFFFFFF` ends **that page** (key and size are not looked at). Any other slot must have an ESpec index below the ESpec count
and an EKey equal to the **next expected EKey**, taken from the CE table's EKeys in sorted order; otherwise the load fails with
error 17. So every page that is not exactly full needs the marker slot, the last page included. A marker in a mid-table page
would be accepted; a zero slot fails (it reads as key 0 / ESpec 0). Once every expected EKey has been consumed, any further
non-marker slot also fails. The 40-bit size field is stored as the entry's encoded size (`enc_size`, returned by `GetESpec`),
with no check at load. The trailing-ESpec load reads the rest of the file after the E pages into a NUL-terminated string and
fails only on a short read; the content is not parsed there.

**Live (D, 2026-12-20, an offline boot of the pristine client):** an edited table that passes every check above but has zero-padded **partial E
pages before the last one** (from a local page split) is rejected: `failed to load ESpec page table`, five retries, then
`failed to create encoding handler` and `NGDP:E_FAILURE` (error `0x20010000`). Blizzard's tables have only the last E page
partial, ending in the marker slot (zero EKey, ESpec `0xFFFFFFFF`, size 0). After inserting entries, re-page greedily (see the
paging rule under [Real files](#real-files-d)); the client's local-store byte formats are in [casc-local-store.md](casc-local-store.md).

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
  The client stops on the ESpec index (loader rule above).
- **Paging rule (98745, 2026-12-20):** both page sets are plain greedy fill: each page takes entries until the next one does not
  fit (a partial last E page needs room for its marker slot; an exactly full last page carries no marker, loader rule above).
  Re-paging all entries this way and re-serializing reproduces the file byte for byte. Because pages are full (CE slack 14-30 B
  against a 38-B one-EKey entry; E slack 21 B against 25 B), any inserted entry overflows its page: splitting only that page
  changes 2 pages per table, while a greedy repack from the start rewrites every page after the insertion point.

**Trailing ESpec.** It is not NUL-terminated: it is the rest of the file, 61 bytes in 98745,
`b:{22=n,182263=z,216032=n,27652096=n,141824=n,18153472=n,*=z}`. Its spans are the file's own parts in order: header, ESpec
block, CE index, CE pages, E index, E pages.

**Independent reader.** A third-party reader's rule (first EKey only) agrees on 100 random CKeys per build and on the first EKey
of all 22 two-EKey entries. That reader's `EncodingTable::serialize` does **not** reproduce a real file: it drops every ESpec
(one-string pool), keeps one EKey per CKey and writes no trailing ESpec.

## In memory (C)

The client creates the table by allocating a 528-byte table object and running, in order: header load, header verify, CE page
load, ESpec and E page load, trailing ESpec load.

The whole table ends up in memory as sorted arrays. Lookups binary-search those arrays and never touch the page index again.

<!-- generated: struct:Key24 -->
```c
struct Key24 {                          // 24 bytes (0x18)
    /* +0x00 */ uint8_t          len;
    /* +0x01 */ uint8_t          data[23];
};
```
<!-- /generated: struct:Key24 -->

<!-- generated: struct:EncodingCEEntry -->
```c
struct EncodingCEEntry {                // 48 bytes (0x30)
    /* +0x00 */ Key24            ckey;
    /* +0x18 */ uint64_t         content_size;
    /* +0x20 */ uint64_t         ekey_count;
    /* +0x28 */ Key24 *          ekeys;
};
```
<!-- /generated: struct:EncodingCEEntry -->

<!-- generated: struct:EncodingEEntry -->
```c
struct EncodingEEntry {                 // 40 bytes (0x28)
    /* +0x00 */ Key24            ekey;
    /* +0x18 */ char *           espec;
    /* +0x20 */ uint64_t         enc_size;
};
```
<!-- /generated: struct:EncodingEEntry -->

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
| Get ESpec | EKey → ESpec string, encoded size | 5 not found, 6 no ESpec, 13 buffer too small, 2 bad arguments or key-size mismatch (logged) |
| Get CKeys | sorted EKeys → CKeys (reverse); the input must be sorted | logged on unsorted input |
| Add override | adds or updates an override entry (at most 2) | 0 when full or on a key-size mismatch |

The handler that wraps the table is created up to 5 times by the TACT container's access-component setup. It holds the table
through a 24-byte holder, `EncodingTableRef` (`{ckey_size_copy, ekey_size_copy, table}`; the table points back to it at `+0`).
The holder-level wrappers load the table pointer and forward: `EncodingTableRef_GetEKeys`, `_GetEncodedSize`, `_GetESpec`,
`_GetTrailingESpec`, `_GetTotalSize` and `_AddOverride`. Besides the four operations above they expose the encoded size, the
trailing ESpec and the total size. The handler's interface slots forward to the same wrappers; its reverse (EKey to CKey)
lookup goes through a holder-level thunk. `EncodingTable_AcquireReadContext` try-locks a free read slot and returns its
request context, or creates a caller-owned context when all 4 slots are busy. `EncodingTableRef_Destroy` takes the holder and
frees the table; the holder is freed by its owner. Handler, state and request types:
[Handler layer](#handler-layer-c).

The TACT container reaches this setup through its access-component factory; that call and the key service it passes down are
in [blte.md](blte.md#key-service-link-c).

## Key widths and output capacity (C)

The in-memory key (`Key24`, above) has a 1-byte length and a **23-byte** data member. The header field allows `ckey_size` /
`ekey_size` from **1 to 32**, but every SC2 build checked uses 16 for both, and a writer should too.

The Get EKeys operation takes an **element-count** capacity, not a byte-length capacity. On the ordinary table path it
reports the entry's full EKey count and copies the smaller of that count and the caller's capacity. A zero capacity allows a
null output pointer and a count-only query, so a successful return can report more keys than were copied. The override path
reports a single result and writes it only when the capacity is nonzero.

The element count and the byte width of a key are separate limits. A safe reader of this format rejects unsupported key widths
before decoding entries, checks every copy against the destination's capacity, and validates output allocation sizes on
their own. A reader limited to the shipped 16-byte keys can require exactly that width. A reader accepting other widths needs
a representation that holds them, since silent truncation changes a key's identity. Callers use only the number of elements
actually copied.

## Handler layer (C)

`EncodingHandler` (RTTI chain `EncodingHandler : IEncodingHandler : IQueryHandler : IRefCounted / RefCounted`) is a 24-byte
refcounted object: an 8-byte object header, a 64-bit refcount and a pointer to the implementation object. Its interface has 9
slots, in order: deleting destructor, AddRef / Release (shared `IQueryHandler` code; AddRef returns the old 64-bit count),
`Query`, `GetInfo`, `GetEKeys`, `GetESpec`, `GetESpan`, `GetCKeys`. `EncodingHandler_GetTableRef` is a plain function, not a
slot.

`EncodingHandler_Create` takes a 120-byte `EncodingHandlerParams`: the owner query handler that stores the encoded data, the
ENCODING file's CKey / EKey, the key service (see [blte.md](blte.md#key-service-link-c)), the optional table sizes and a few
options. It builds the 2088-byte `EncodingHandlerImpl` (`EncodingHandler_ctor`) and the table (`EncodingTable_Create`).

**Queries.** Every lookup arrives as an 88-byte `TactRequestDesc` and returns a 32-byte `TactQueryResult` (status, bytes
transferred, size). `EncodingHandlerImpl_Query` maps a CKey to its EKey candidates (table lookup, optional candidate filter,
then a 16-entry C-key hint cache that starts the rotation at the candidate that last succeeded,
`EncodingHandlerImpl_SetCKeyHint`) and tries each through `EncodingHandlerImpl_QueryEKey`. That routes writes to
`EncodingHandlerImpl_EncodeAndWrite` and reads to `EncodingHandlerImpl_ReadEKey`, which reads the BLTE header
(`EncodingHandlerImpl_ReadBlteHeader`), seeks, and decodes into the caller's buffer (`EncodingHandlerImpl_ReadDecodeSpan`,
`EncodingHandlerImpl_DecodeBlockTailToCache`) or forwards a translated encoded range to the owner. A status-16 (bad data)
read triggers `EncodingHandlerImpl_ScanAndRepairEKey`, which verifies the E-key block by block and asks the owner to
invalidate bad blocks, or the whole E-key through `EncodingHandlerImpl_InvalidateEKey`.

**Read / write states.** Decoding state lives in `EncodingFileReadState` (184 B) and `EncodingFileWriteState` (176 B), both
over the 120-byte `EncodingFileState` base (RTTI `QueryState` -> `FileState` -> `FileReadState` / `FileWriteState`). They come
from an 8-entry read pool and 8 inline write states (LRU by a tick), or from the request's context registry when the request
carries one (`EncodingHandlerImpl_AcquireReadStateForContext` / `_AcquireWriteStateForContext`). The `*_StateForContext` and
pool functions return a strong reference in an out slot.

**Notes on the types below.** Member comments in the type blocks carry the per-field remarks.
- `TactRequestDesc.type` combines operation bits; 12 (4 + 8) is a read that also returns the object size. The meaning of
  `async_token` is unknown (unverified); this layer only passes it on.
- `EncodingFileReadState.size_checked` is not an independent "size known" flag: it is also set when storage could not report a size.
- `TactQueryState` is the part that all states share, as far as it is known here; the complete base class may hold more.
- In `EncodingHandlerImpl_QueryOwnerRead` a known size hint is left unchanged; an unknown size is filled in only on success,
  from the type-12 query.
- `HandlerFactory_FetchConfigFile` retries up to 5 times after its validator rejects a file and then returns the last query
  status, which can be 0; a 0 return alone does not mean the validator accepted the data.
- Opaque in the headers (forward declarations only): the general TACT request context, the owner query handler interface,
  the config validator, the BLTE decoder / encoder, the key service, the candidate filter and the five ClientHandler
  components.

## Functions (5.0.15.96921)

Prototypes of the ENCODING range of the content-lookup chain, each checked against the client's code and reviewed. The
first column is the public name used in the type headers, the second the client's internal symbol name.

The 31 other functions of the ENCODING range are not listed: 22 compiler-generated stubs (exception cleanup, interface-pointer
resets) and 9 shared or framework functions kept out of the format publication (TACT memory-handler containers, a generic
introsort instantiation for the E-entry array, the TACT virtual-file layer). The ClientHandler component helpers in the range
are listed because they are named members; their objects stay opaque.

| Public name | Internal name | Prototype |
|---|---|---|
| `ClientHandler_InitStepToString` | `tact__ClientHandler__InitStepToString` | `const char * ClientHandler_InitStepToString(int32_t);` |
| `DownloadComponent_ctor` | `tact__DownloadComponent__ctor` | `tactDownloadComponent * DownloadComponent_ctor(tactDownloadComponent * self);` |
| `DownloadComponent_dtor` | `tact__DownloadComponent__dtor` | `void DownloadComponent_dtor(tactDownloadComponent * self);` |
| `ArchiveComponent_ctor` | `tact__ArchiveComponent__ctor` | `tactArchiveComponent * ArchiveComponent_ctor(tactArchiveComponent * self);` |
| `ArchiveComponent_dtor` | `tact__ArchiveComponent__dtor` | `void ArchiveComponent_dtor(tactArchiveComponent * self);` |
| `ClientHandler_EevRepairToString` | `tact__ClientHandler__EevRepairToString` | `const char * ClientHandler_EevRepairToString(int32_t);` |
| `RepairMarker_PostEvent` | `tact__RepairMarker__PostEvent` | `void RepairMarker_PostEvent(const char * name, int32_t marker);` |
| `StorageComponent_ctor` | `tact__StorageComponent__ctor` | `tactStorageComponent * StorageComponent_ctor(tactStorageComponent * self);` |
| `StorageComponent_dtor` | `tact__StorageComponent__dtor` | `void StorageComponent_dtor(tactStorageComponent * self);` |
| `StreamingComponent_ctor` | `tact__StreamingComponent__ctor` | `tactStreamingComponent * StreamingComponent_ctor(tactStreamingComponent * self);` |
| `StreamingComponent_dtor` | `tact__StreamingComponent__dtor` | `void StreamingComponent_dtor(tactStreamingComponent * self);` |
| `AccessComponent_ctor` | `tact__AccessComponent__ctor` | `tactAccessComponent * AccessComponent_ctor(tactAccessComponent * self);` |
| `AccessComponent_dtor` | `tact__AccessComponent__dtor` | `void AccessComponent_dtor(tactAccessComponent * self);` |
| `TactReadDecodeAndHash` | `tact__ReadDecodeAndHash` | `int32_t TactReadDecodeAndHash(const Key24 * ekey, uint64_t encoded_size, Key24 * hash_out, uint64_t * decoded_size_out, tactIQueryHandler * reader, uint32_t flags);` |
| `HandlerFactory_FetchConfigFile` | `tact__HandlerFactory__FetchConfigFile` | `int32_t HandlerFactory_FetchConfigFile(const char * name, const Key24 * key, char ** buf_out, size_t * size_out, tactIQueryHandler * handler, const tactConfigValidator * validator, uint32_t flags);` Retries up to 5 times after a validator rejection and returns the last query status, which can be 0; 0 alone does not mean the data was accepted. |
| `EncodingHandler_ctor` | `tact__EncodingHandler__ctor` | `EncodingHandler * EncodingHandler_ctor(EncodingHandler * self, tactIQueryHandler * const* owner, const Key24 * ckey, const Key24 * ekey, tactKeyService * key_service);` |
| `EncodingFileReadState_ctor` | `tact__EncodingHandlerImpl__FileReadState__ctor` | `void EncodingFileReadState_ctor(EncodingFileReadState * self);` |
| `EncodingFileState_ctor` | `tact__EncodingHandlerImpl__FileState__ctor` | `EncodingFileState * EncodingFileState_ctor(EncodingFileState * self);` |
| `EncodingFileWriteState_ctor` | `tact__EncodingHandlerImpl__FileWriteState__ctor` | `void EncodingFileWriteState_ctor(EncodingFileWriteState * self);` |
| `EncodingHandlerImpl_Destroy` | `tact__EncodingHandlerImpl__Destroy` | `void EncodingHandlerImpl_Destroy(EncodingHandlerImpl ** impl_slot);` |
| `EncodingFileReadState_dtor` | `tact__EncodingHandlerImpl__FileReadState__dtor` | `void EncodingFileReadState_dtor(EncodingFileReadState * self);` |
| `EncodingFileWriteState_dtor` | `tact__EncodingHandlerImpl__FileWriteState__dtor` | `void EncodingFileWriteState_dtor(EncodingFileWriteState * self);` |
| `TactIQueryHandler_dtor` | `tact__IQueryHandler__dtor` | `void TactIQueryHandler_dtor(tactIQueryHandler * self);` |
| `TactQueryState_dtor` | `tact__QueryState__dtor` | `void TactQueryState_dtor(TactQueryState * self);` |
| `EncodingFileReadState_deleting_dtor` | `tact__EncodingHandlerImpl__FileReadState__deleting_dtor` | `void * EncodingFileReadState_deleting_dtor(EncodingFileReadState * self, uint32_t flags);` |
| `EncodingHandler_deleting_dtor` | `tact__EncodingHandler__deleting_dtor` | `EncodingHandler * EncodingHandler_deleting_dtor(EncodingHandler * self, uint32_t flags);` |
| `EncodingFileState_deleting_dtor` | `tact__EncodingHandlerImpl__FileState__deleting_dtor` | `EncodingFileState * EncodingFileState_deleting_dtor(EncodingFileState * self, uint32_t flags);` |
| `EncodingFileWriteState_deleting_dtor` | `tact__EncodingHandlerImpl__FileWriteState__deleting_dtor` | `EncodingFileWriteState * EncodingFileWriteState_deleting_dtor(EncodingFileWriteState * self, uint32_t flags);` |
| `TactQueryState_deleting_dtor` | `tact__QueryState__deleting_dtor` | `TactQueryState * TactQueryState_deleting_dtor(TactQueryState * self, uint32_t flags);` |
| `EncodingFileState_EnsureBufferCapacity` | `tact__EncodingHandlerImpl__FileState__EnsureBufferCapacity` | `void EncodingFileState_EnsureBufferCapacity(EncodingFileState * self, size_t min_capacity);` |
| `EncodingFileReadState_Reset` | `tact__EncodingHandlerImpl__FileReadState__Reset` | `void EncodingFileReadState_Reset(EncodingFileReadState * self);` |
| `EncodingFileWriteState_Reset` | `tact__EncodingHandlerImpl__FileWriteState__Reset` | `void EncodingFileWriteState_Reset(EncodingFileWriteState * self);` |
| `EncodingHandler_Create` | `tact__EncodingHandler__Create` | `EncodingHandler ** EncodingHandler_Create(EncodingHandler ** out, const EncodingHandlerParams * params, int32_t * status);` |
| `TactQueryState_DeleteThis` | `tact__QueryState__DeleteThis` | `void TactQueryState_DeleteThis(TactQueryState * self);` |
| `EncodingHandler_Query` | `tact__EncodingHandler__Query` | `TactQueryResult * EncodingHandler_Query(EncodingHandler * self, TactQueryResult * result_out, const TactRequestDesc * request);` |
| `EncodingHandler_GetCKeys` | `tact__EncodingHandler__GetCKeys` | `int32_t EncodingHandler_GetCKeys(EncodingHandler * self, const Key24 * ekeys, Key24 * ckeys_out, size_t count);` |
| `EncodingHandler_GetEKeys` | `tact__EncodingHandler__GetEKeys` | `int32_t EncodingHandler_GetEKeys(EncodingHandler * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);` |
| `EncodingHandler_GetESpan` | `tact__EncodingHandler__GetESpan` | `int32_t EncodingHandler_GetESpan(EncodingHandler * self, const Key24 * ekey, const TactSpan * in_span, TactSpan * out_span, uint32_t flags, tactRequestContext * ctx);` |
| `EncodingHandler_GetESpec` | `tact__EncodingHandler__GetESpec` | `int32_t EncodingHandler_GetESpec(EncodingHandler * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);` |
| `EncodingHandler_GetTableRef` | `tact__EncodingHandler__GetTableRef` | `EncodingTableRef * EncodingHandler_GetTableRef(const EncodingHandler * self);` |
| `EncodingHandler_GetInfo` | `tact__EncodingHandler__GetInfo` | `int32_t EncodingHandler_GetInfo(const EncodingHandler * self, EncodingInfo * info_out);` |
| `EncodingFileReadState_Init` | `tact__EncodingHandlerImpl__FileReadState__Init` | `void EncodingFileReadState_Init(EncodingFileReadState * self, const Key24 * ckey, const Key24 * ekey, const EncodingHandlerImpl * impl);` |
| `EncodingFileWriteState_Init` | `tact__EncodingHandlerImpl__FileWriteState__Init` | `void EncodingFileWriteState_Init(EncodingFileWriteState * self, const Key24 * ckey, const Key24 * ekey);` |
| `EncodingHandlerImpl_EncodeAndWrite` | `tact__EncodingHandlerImpl__EncodeAndWrite` | `TactQueryResult * EncodingHandlerImpl_EncodeAndWrite(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, uint64_t content_size, const Key24 * ekey);` |
| `EncodingHandlerImpl_CreateDecoder` | `tact__EncodingHandlerImpl__CreateDecoder` | `BlteDecoder ** EncodingHandlerImpl_CreateDecoder(const EncodingHandlerImpl * self, BlteDecoder ** out, bool use_decoder_option);` |
| `EncodingHandlerImpl_Query` | `tact__EncodingHandlerImpl__Query` | `TactQueryResult * EncodingHandlerImpl_Query(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request);` |
| `EncodingHandlerImpl_QueryEKey` | `tact__EncodingHandlerImpl__QueryEKey` | `TactQueryResult * EncodingHandlerImpl_QueryEKey(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, const Key24 * ekey, uint64_t content_size);` |
| `EncodingHandlerImpl_ReadEncoded` | `tact__EncodingHandlerImpl__ReadEncoded` | `TactQueryResult * EncodingHandlerImpl_ReadEncoded(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, uint64_t async_token, uint64_t offset, uint64_t length, uint64_t * transferred_out);` |
| `EncodingHandlerImpl_AcquireReadState` | `tact__EncodingHandlerImpl__AcquireReadState` | `EncodingFileReadState ** EncodingHandlerImpl_AcquireReadState(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, const Key24 * ckey, const Key24 * ekey, bool try_lock, TactSrwLockGuard * guard);` |
| `EncodingHandlerImpl_FindReadStateByEKey` | `tact__EncodingHandlerImpl__FindReadStateByEKey` | `EncodingFileReadState ** EncodingHandlerImpl_FindReadStateByEKey(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, const Key24 * ekey, TactSrwLockGuard * guard);` |
| `EncodingHandlerImpl_AcquireWriteState` | `tact__EncodingHandlerImpl__AcquireWriteState` | `EncodingFileWriteState ** EncodingHandlerImpl_AcquireWriteState(EncodingHandlerImpl * self, EncodingFileWriteState ** state_out, const Key24 * ckey, const Key24 * ekey, uint64_t offset, TactSrwLockGuard * guard);` |
| `EncodingHandlerImpl_AcquireReadStateForContext` | `tact__EncodingHandlerImpl__AcquireReadStateForContext` | `EncodingFileReadState ** EncodingHandlerImpl_AcquireReadStateForContext(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, tactRequestContext * ctx, const Key24 * ckey, const Key24 * ekey, bool try_lock, TactSrwLockGuard * guard);` |
| `EncodingHandlerImpl_AcquireWriteStateForContext` | `tact__EncodingHandlerImpl__AcquireWriteStateForContext` | `EncodingFileWriteState ** EncodingHandlerImpl_AcquireWriteStateForContext(EncodingHandlerImpl * self, EncodingFileWriteState ** state_out, tactRequestContext * ctx, const Key24 * ckey, const Key24 * ekey, uint64_t offset, TactSrwLockGuard * guard);` |
| `EncodingHandlerImpl_GetESpan` | `tact__EncodingHandlerImpl__GetESpan` | `int32_t EncodingHandlerImpl_GetESpan(EncodingHandlerImpl * self, const Key24 * ekey, const TactSpan * in_span, TactSpan * out_span, uint32_t flags, tactRequestContext * ctx);` |
| `EncodingHandlerImpl_ReadBlteHeader` | `tact__EncodingHandlerImpl__ReadBlteHeader` | `TactQueryResult * EncodingHandlerImpl_ReadBlteHeader(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, bool * decoded_out, uint64_t content_size, uint64_t async_token);` |
| `EncodingHandlerImpl_InvalidateEKey` | `tact__EncodingHandlerImpl__InvalidateEKey` | `int32_t EncodingHandlerImpl_InvalidateEKey(EncodingHandlerImpl * self, const Key24 * ekey, uint32_t flags, uint64_t stored_size, uint64_t expected_size);` |
| `EncodingHandlerImpl_SetCKeyHint` | `tact__EncodingHandlerImpl__SetCKeyHint` | `void EncodingHandlerImpl_SetCKeyHint(EncodingHandlerImpl * self, const Key24 * ckey, uint64_t ekey_index);` |
| `EncodingHandlerImpl_ReadDecodeSpan` | `tact__EncodingHandlerImpl__ReadDecodeSpan` | `TactQueryResult * EncodingHandlerImpl_ReadDecodeSpan(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint64_t chunk_limit, uint32_t flags, uint64_t async_token, uint8_t * dst, uint64_t * produced_io);` |
| `EncodingHandlerImpl_DecodeBlockTailToCache` | `tact__EncodingHandlerImpl__DecodeBlockTailToCache` | `TactQueryResult * EncodingHandlerImpl_DecodeBlockTailToCache(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, uint64_t async_token, bool skip_cache);` |
| `EncodingHandlerImpl_ReadEKey` | `tact__EncodingHandlerImpl__ReadEKey` | `TactQueryResult * EncodingHandlerImpl_ReadEKey(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, uint64_t * content_size_io, const Key24 * ekey);` |
| `EncodingHandlerImpl_QueryOwnerRead` | `tact__EncodingHandlerImpl__QueryOwnerRead` | `TactQueryResult * EncodingHandlerImpl_QueryOwnerRead(EncodingHandlerImpl * self, TactQueryResult * result_out, const Key24 * ekey, uint32_t flags, uint8_t * data_buf, uint64_t offset, uint64_t async_token, uint64_t * length_io, uint64_t * encoded_size_io);` |
| `EncodingFileReadState_AdvanceWindow` | `tact__EncodingHandlerImpl__FileReadState__AdvanceWindow` | `void EncodingFileReadState_AdvanceWindow(EncodingHandlerImpl * self, EncodingFileReadState * state, uint64_t offset);` |
| `EncodingHandlerImpl_QueryOwnerFiltered` | `tact__EncodingHandlerImpl__QueryOwnerFiltered` | `TactQueryResult * EncodingHandlerImpl_QueryOwnerFiltered(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, const TactRequestDesc * request, uint32_t flags);` |
| `EncodingHandlerImpl_ScanAndRepairEKey` | `tact__EncodingHandlerImpl__ScanAndRepairEKey` | `int32_t EncodingHandlerImpl_ScanAndRepairEKey(EncodingHandlerImpl * self, const TactSpan * span, uint64_t content_size, const Key24 * ekey, uint32_t flags);` |
| `TactLog_AppendNamedSlice` | `tact__Log__AppendNamedSlice` | `TactFormatContext * TactLog_AppendNamedSlice(TactFormatContext * ctx, const TactNamedSlice * item);` |
| `EncodingReadSlot_ctor` | `tact__EncodingReadSlot__ctor` | `void EncodingReadSlot_ctor(EncodingReadSlot * self);` |
| `EncodingOverride_ctor` | `tact__EncodingOverride__ctor` | `void EncodingOverride_ctor(EncodingOverride * self);` |
| `EncodingReadSlot_dtor` | `tact__EncodingReadSlot__dtor` | `void EncodingReadSlot_dtor(EncodingReadSlot * self);` |
| `EncodingTableRef_Destroy` | `tact__EncodingTableRef__Destroy` | `void EncodingTableRef_Destroy(EncodingTableRef * self);` |
| `EncodingOverride_dtor` | `tact__EncodingOverride__dtor` | `void EncodingOverride_dtor(EncodingOverride * self);` |
| `EncodingTableRef_AddOverride` | `tact__EncodingTableRef__AddOverride` | `bool EncodingTableRef_AddOverride(EncodingTableRef * self, const Key24 * ckey, const Key24 * ekey, uint64_t content_size, uint64_t encoded_size, const char * espec);` |
| `EncodingTable_Create` | `tact__EncodingTable__Create` | `int32_t EncodingTable_Create(EncodingTableRef ** out_ref, tactIQueryHandler * handler, const Key24 * ckey, const Key24 * ekey, uint32_t flags, uint64_t total_size, uint64_t encoded_size);` |
| `EncodingTableRef_GetEKeys` | `tact__EncodingTableRef__GetEKeys` | `int32_t EncodingTableRef_GetEKeys(EncodingTableRef * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);` |
| `EncodingTableRef_GetEncodedSize` | `tact__EncodingTableRef__GetEncodedSize` | `int32_t EncodingTableRef_GetEncodedSize(EncodingTableRef * self, const Key24 * ekey, uint64_t * encoded_size_out);` |
| `EncodingTableRef_GetESpec` | `tact__EncodingTableRef__GetESpec` | `int32_t EncodingTableRef_GetESpec(EncodingTableRef * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);` |
| `EncodingTableRef_GetTrailingESpec` | `tact__EncodingTableRef__GetTrailingESpec` | `const char * EncodingTableRef_GetTrailingESpec(EncodingTableRef * self);` |
| `EncodingTableRef_GetTotalSize` | `tact__EncodingTableRef__GetTotalSize` | `uint64_t EncodingTableRef_GetTotalSize(EncodingTableRef * self);` |
| `EncodingTable_AddOverride` | `tact__EncodingTable__AddOverride` | `bool EncodingTable_AddOverride(EncodingTable * self, const Key24 * ckey, const Key24 * ekey, uint64_t content_size, uint64_t encoded_size, const char * espec);` |
| `EncodingTable_GetCKeys` | `tact__EncodingTable__GetCKeys` | `int32_t EncodingTable_GetCKeys(EncodingTable * self, const Key24 * ekeys, Key24 * ckeys_out, size_t count);` |
| `EncodingTable_AcquireReadContext` | `tact__EncodingTable__AcquireReadContext` | `tactRequestContext * EncodingTable_AcquireReadContext(EncodingTable * self, tactRequestContext ** overflow_out, TactSrwLockGuard * guard);` |
| `EncodingTable_GetEKeys` | `tact__EncodingTable__GetEKeys` | `int32_t EncodingTable_GetEKeys(EncodingTable * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);` |
| `EncodingTable_GetESpec` | `tact__EncodingTable__GetESpec` | `int32_t EncodingTable_GetESpec(EncodingTable * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);` |
| `EncodingTable_LoadCEPages` | `tact__EncodingTable__LoadCEPages` | `int32_t EncodingTable_LoadCEPages(EncodingTable * self);` |
| `EncodingTable_LoadESpecAndEKeyPages` | `tact__EncodingTable__LoadESpecAndEKeyPages` | `int32_t EncodingTable_LoadESpecAndEKeyPages(EncodingTable * self);` |
| `EncodingTable_LoadTrailingESpec` | `tact__EncodingTable__LoadTrailingESpec` | `int32_t EncodingTable_LoadTrailingESpec(EncodingTable * self);` |
| `EncodingTable_LoadHeader` | `tact__EncodingTable__LoadHeader` | `int32_t EncodingTable_LoadHeader(EncodingTable * self);` |
| `EncodingTable_VerifyHeader` | `tact__EncodingTable__VerifyHeader` | `int32_t EncodingTable_VerifyHeader(EncodingTable * self);` |
| `EncodingTable_VerifyPageHash` | `tact__EncodingTable__VerifyPageHash` | `bool EncodingTable_VerifyPageHash(EncodingTable * self, const uint8_t * page, size_t page_size, const uint8_t * expected_md5, const TactSpan * span);` |
| `StorageComponent_CreateMemoryHandlers` | `tact__StorageComponent__CreateMemoryHandlers` | `int32_t StorageComponent_CreateMemoryHandlers(tactStorageComponent * self);` |

## In-memory types (5.0.15.96921)

Offsets and sizes are from the client build above. Members named `_pad` are alignment padding; the object header of a
class (its interface pointer) is shown as a placeholder row.

<!-- generated: struct:EncodingTable -->
```c
struct EncodingTable {                  // 528 bytes (0x210)
    /* +0x000 */ EncodingTableRef * ref;
    /* +0x008 */ tactIQueryHandler * handler;
    /* +0x010 */ Key24            ckey;
    /* +0x028 */ Key24            ekey;
    /* +0x040 */ uint32_t         flags;
    /* +0x044 */ uint8_t          _pad[4];
    /* +0x048 */ EncodingReadSlot slots[4];
    /* +0x088 */ uint64_t         total_size;
    /* +0x090 */ uint64_t         enc_size;
    /* +0x098 */ uint64_t         ckey_size;
    /* +0x0A0 */ uint64_t         ekey_size;
    /* +0x0A8 */ uint64_t         ce_page_size;
    /* +0x0B0 */ uint64_t         e_page_size;
    /* +0x0B8 */ uint64_t         ce_page_count;
    /* +0x0C0 */ uint64_t         e_page_count;
    /* +0x0C8 */ uint64_t         espec_size;
    /* +0x0D0 */ uint64_t         ce_index_off;
    /* +0x0D8 */ uint64_t         ce_index_size;
    /* +0x0E0 */ uint64_t         ce_index_stride;
    /* +0x0E8 */ uint64_t         ce_pages_off;
    /* +0x0F0 */ uint64_t         ce_pages_size;
    /* +0x0F8 */ uint64_t         e_index_off;
    /* +0x100 */ uint64_t         e_index_size;
    /* +0x108 */ uint64_t         e_index_stride;
    /* +0x110 */ uint64_t         e_pages_off;
    /* +0x118 */ uint64_t         e_pages_size;
    /* +0x120 */ uint64_t         trailer_off;
    /* +0x128 */ uint64_t         trailer_size;
    /* +0x130 */ char *           espec_block;
    /* +0x138 */ char **          espec_strs;
    /* +0x140 */ uint64_t         espec_count;
    /* +0x148 */ EncodingCEEntry * ce_entries;
    /* +0x150 */ uint64_t         ce_count;
    /* +0x158 */ uint8_t *        key_blob;
    /* +0x160 */ EncodingEEntry * e_entries;
    /* +0x168 */ uint64_t         e_count;
    /* +0x170 */ char *           trailing_espec;
    /* +0x178 */ EncodingOverride ovr[2];
    /* +0x208 */ uint64_t         ovr_count;
};
```
<!-- /generated: struct:EncodingTable -->

<!-- generated: struct:EncodingTableRef -->
```c
struct EncodingTableRef {               // 24 bytes (0x18)
    /* +0x00 */ uint64_t         ckey_size_copy;  // taken from the table before its header is read, so always 0; EncodingHandler_GetInfo returns it
    /* +0x08 */ uint64_t         ekey_size_copy;  // taken from the table before its header is read, so always 0; EncodingHandler_GetInfo returns it
    /* +0x10 */ EncodingTable *  table;
};
```
<!-- /generated: struct:EncodingTableRef -->

<!-- generated: struct:EncodingReadSlot -->
```c
struct EncodingReadSlot {               // 16 bytes (0x10)
    /* +0x00 */ tactRequestContext * ctx;
    /* +0x08 */ SRWLOCK          lock;
};
```
<!-- /generated: struct:EncodingReadSlot -->

<!-- generated: struct:EncodingOverride -->
```c
struct EncodingOverride {               // 72 bytes (0x48)
    /* +0x00 */ Key24            ckey;
    /* +0x18 */ Key24            ekey;
    /* +0x30 */ char *           espec;
    /* +0x38 */ uint64_t         content_size;
    /* +0x40 */ uint64_t         enc_size;
};
```
<!-- /generated: struct:EncodingOverride -->

<!-- generated: struct:TactRequestDesc -->
```c
struct TactRequestDesc {                // 88 bytes (0x58)
    /* +0x00 */ uint32_t         type;         // operation bits: 1 allocate, 2 write (without data: invalidate), 4 read, 8 size query
    /* +0x04 */ Key24            key;
    /* +0x1C */ uint32_t         _pad_1C;
    /* +0x20 */ uint64_t         offset;
    /* +0x28 */ uint64_t         length;
    /* +0x30 */ uint64_t         alloc_size;   // object size for an allocate request, otherwise 0: decoded size from the caller, encoded size toward storage
    /* +0x38 */ uint8_t *        data_buf;
    /* +0x40 */ uint64_t         async_token;  // opaque to this layer; passed on unchanged to the storage query
    /* +0x48 */ uint32_t         flags;
    /* +0x4C */ uint32_t         _pad_4C;
    /* +0x50 */ tactRequestContext * ctx;      // optional request context; its own read or write state is tried before the shared ones
};
```
<!-- /generated: struct:TactRequestDesc -->

<!-- generated: struct:TactQueryResult -->
```c
struct TactQueryResult {                // 32 bytes (0x20)
    /* +0x00 */ int32_t          status;
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ uint64_t         transferred;  // bytes read; decoded bytes when the encoding layer answers
    /* +0x10 */ uint64_t         size;         // object size, given when the request type includes 8: decoded size from the encoding layer, encoded size from storage
    /* +0x18 */ uint32_t         field_18;
    /* +0x1C */ uint8_t          field_1C;
    /* +0x1D */ uint8_t          _pad_1D[3];
};
```
<!-- /generated: struct:TactQueryResult -->

<!-- generated: struct:TactSpan -->
```c
struct TactSpan {                       // 16 bytes (0x10)
    /* +0x00 */ uint64_t         offset;
    /* +0x08 */ uint64_t         length;
};
```
<!-- /generated: struct:TactSpan -->

<!-- generated: struct:TactSrwLockGuard -->
```c
struct TactSrwLockGuard {               // 16 bytes (0x10)
    /* +0x00 */ PSRWLOCK         lock;
    /* +0x08 */ bool             owned;
    /* +0x09 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:TactSrwLockGuard -->

<!-- generated: struct:EncodingHandler -->
```c
struct EncodingHandler {                // 24 bytes (0x18)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint64_t         refcount;  // 64-bit; AddRef returns the count before the increment
    /* +0x10 */ EncodingHandlerImpl * impl;
};
```
<!-- /generated: struct:EncodingHandler -->

<!-- generated: struct:EncodingHandlerVtbl -->
```c
struct EncodingHandlerVtbl {            // 72 bytes (0x48)
    /* +0x00 */ EncodingHandler * (*deleting_dtor)(EncodingHandler * self, uint32_t flags);
    /* +0x08 */ uint64_t (*AddRef)(EncodingHandler * self);
    /* +0x10 */ void (*Release)(EncodingHandler * self);
    /* +0x18 */ TactQueryResult * (*Query)(EncodingHandler * self, TactQueryResult * result_out, const TactRequestDesc * request);
    /* +0x20 */ int32_t (*GetInfo)(const EncodingHandler * self, EncodingInfo * info_out);
    /* +0x28 */ int32_t (*GetEKeys)(EncodingHandler * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);
    /* +0x30 */ int32_t (*GetESpec)(EncodingHandler * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);
    /* +0x38 */ int32_t (*GetESpan)(EncodingHandler * self, const Key24 * ekey, const TactSpan * in_span, TactSpan * out_span, uint32_t flags, tactRequestContext * ctx);
    /* +0x40 */ int32_t (*GetCKeys)(EncodingHandler * self, const Key24 * ekeys, Key24 * ckeys_out, size_t count);
};
```
<!-- /generated: struct:EncodingHandlerVtbl -->

<!-- generated: struct:EncodingHandlerParams -->
```c
struct EncodingHandlerParams {          // 120 bytes (0x78)
    /* +0x00 */ tactIQueryHandler * owner;
    /* +0x08 */ Key24            ckey;
    /* +0x20 */ Key24            ekey;
    /* +0x38 */ uint8_t          use_read_pool;
    /* +0x39 */ uint8_t          _pad_39[7];
    /* +0x40 */ tactKeyService * key_service;
    /* +0x48 */ tactIEKeyFilter * ekey_filter;
    /* +0x50 */ uint32_t         decoder_param;
    /* +0x54 */ uint32_t         _pad_54;
    /* +0x58 */ uint64_t         table_total_size;
    /* +0x60 */ uint64_t         table_encoded_size;
    /* +0x68 */ uint64_t         block_cache_limit;
    /* +0x70 */ uint8_t          decoder_flag;
    /* +0x71 */ uint8_t          _pad_71[7];
};
```
<!-- /generated: struct:EncodingHandlerParams -->

<!-- generated: struct:EncodingInfo -->
```c
struct EncodingInfo {                   // 80 bytes (0x50)
    /* +0x00 */ uint64_t         ckey_size;
    /* +0x08 */ uint64_t         ekey_size;
    /* +0x10 */ uint64_t         total_size;
    /* +0x18 */ const char *     trailing_espec;
    /* +0x20 */ Key24            ckey;
    /* +0x38 */ Key24            ekey;
};
```
<!-- /generated: struct:EncodingInfo -->

<!-- generated: struct:EncodingHandlerImpl -->
```c
struct EncodingHandlerImpl {            // 2088 bytes (0x828)
    /* +0x000 */ SRWLOCK          lock;
    /* +0x008 */ tactIQueryHandler * owner;           // storage handler: encoded data is read from it and written to it
    /* +0x010 */ Key24            ckey;
    /* +0x028 */ Key24            ekey;
    /* +0x040 */ uint64_t         table_total_size;
    /* +0x048 */ uint64_t         table_encoded_size;
    /* +0x050 */ EncodingTableRef * table_ref;
    /* +0x058 */ uint64_t         lru_tick;
    /* +0x060 */ uint8_t          use_read_pool;
    /* +0x061 */ uint8_t          decoder_flag;
    /* +0x062 */ uint8_t          _pad_62[6];
    /* +0x068 */ EncodingFileReadState * read_pool;
    /* +0x070 */ EncodingFileWriteState write_states[8];
    /* +0x5F0 */ tactKeyService * key_service;        // key source for encrypted chunks, passed to decoders and encoders; see blte.md
    /* +0x5F8 */ tactIEKeyFilter * ekey_filter;       // optional; may remove EKeys from the candidate list before they are tried
    /* +0x600 */ uint64_t         owner_id;
    /* +0x608 */ EncodingCKeyHint hints[16];
    /* +0x808 */ uint64_t         hint_count;
    /* +0x810 */ SRWLOCK          hint_lock;
    /* +0x818 */ uint32_t         decoder_param;
    /* +0x81C */ uint8_t          _pad_81C[4];
    /* +0x820 */ uint64_t         block_cache_limit;  // largest rest of a decoded block to keep, in bytes; default 512 KiB, 0 disables this cache
};
```
<!-- /generated: struct:EncodingHandlerImpl -->

<!-- generated: struct:EncodingCKeyHint -->
```c
struct EncodingCKeyHint {               // 32 bytes (0x20)
    /* +0x00 */ Key24            ckey;
    /* +0x18 */ uint64_t         ekey_index;
};
```
<!-- /generated: struct:EncodingCKeyHint -->

<!-- generated: struct:TactQueryState -->
```c
struct TactQueryState {                 // 8 bytes (0x8)
    /* +0x00 */ (object header, 8 bytes)
};
```
<!-- /generated: struct:TactQueryState -->

<!-- generated: struct:TactQueryStateVtbl -->
```c
struct TactQueryStateVtbl {             // 16 bytes (0x10)
    /* +0x00 */ TactQueryState * (*deleting_dtor)(TactQueryState * self, uint32_t flags);
    /* +0x08 */ void (*DeleteThis)(TactQueryState * self);
};
```
<!-- /generated: struct:TactQueryStateVtbl -->

<!-- generated: struct:EncodingFileState -->
```c
struct EncodingFileState {              // 120 bytes (0x78)
    /* +0x00 */ TactQueryState   base;
    /* +0x08 */ uint32_t         refcount;  // 32-bit; the state is deleted when it reaches 0
    /* +0x0C */ uint32_t         _pad_C;
    /* +0x10 */ uint32_t         in_use;
    /* +0x14 */ Key24            ckey;
    /* +0x2C */ Key24            ekey;
    /* +0x44 */ uint8_t          _pad_44[4];
    /* +0x48 */ uint8_t *        buffer;
    /* +0x50 */ uint64_t         capacity;
    /* +0x58 */ uint64_t         filled;
    /* +0x60 */ uint64_t         tick;
    /* +0x68 */ uint8_t          busy;
    /* +0x69 */ uint8_t          _pad_69[7];
    /* +0x70 */ SRWLOCK          lock;
};
```
<!-- /generated: struct:EncodingFileState -->

<!-- generated: struct:EncodingFileReadState -->
```c
struct EncodingFileReadState {          // 184 bytes (0xB8)
    /* +0x00 */ EncodingFileState base;
    /* +0x78 */ uint64_t         encoded_size;
    /* +0x80 */ uint8_t          size_checked;  // 1 once encoded_size matched the stored size, or storage could not report a size (status 3)
    /* +0x81 */ uint8_t          _pad[7];
    /* +0x88 */ uint64_t         window_start;
    /* +0x90 */ BlteDecoder *    decoder;
    /* +0x98 */ uint8_t *        cache_buf;
    /* +0xA0 */ uint64_t         cache_start;
    /* +0xA8 */ uint64_t         cache_capacity;
    /* +0xB0 */ uint64_t         cache_len;
};
```
<!-- /generated: struct:EncodingFileReadState -->

<!-- generated: struct:EncodingFileWriteState -->
```c
struct EncodingFileWriteState {         // 176 bytes (0xB0)
    /* +0x00 */ EncodingFileState base;
    /* +0x78 */ uint64_t         content_size;    // decoded size of the file being written
    /* +0x80 */ uint64_t         encoded_size;    // expected encoded size from the table; writing more fails with status 16
    /* +0x88 */ uint64_t         write_offset;    // decoded bytes consumed so far
    /* +0x90 */ uint64_t         encoded_offset;  // storage offset of the next encoded write; starts after the header
    /* +0x98 */ uint64_t         header_size;     // size of the encoder's header
    /* +0xA0 */ BlteEncoder *    encoder;
    /* +0xA8 */ uint8_t          allocated;       // set with the first storage write, the one that also allocates
    /* +0xA9 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:EncodingFileWriteState -->

<!-- generated: struct:TactNamedSlice -->
```c
struct TactNamedSlice {                 // 24 bytes (0x18)
    /* +0x00 */ const char *     name;
    /* +0x08 */ ByteSlice        value;
};
```
<!-- /generated: struct:TactNamedSlice -->

## Other readers

One independent reader (third party, open source) reads the same layout but checks less than the client:
- It rejects only a bad magic or a version other than 1, and does no size or count checks.
- It never reads the E page size, the E page count or the reserved byte, and never reads the E pages or either ESpec.
- It verifies no page MD5, and keeps only the first EKey per CE entry.
