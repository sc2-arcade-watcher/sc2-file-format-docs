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

## Key-width validation and output capacity (C)

The in-memory key (`Key24`, above) has a 1-byte length and a **23-byte** data member. The header check accepts `ckey_size` /
`ekey_size` anywhere in **1..32**, while the key copy uses the supplied byte length without checking it against that
member's capacity. The accepted header range is therefore wider than the representation can hold. Page and file integrity
checks are separate from this structural validation.

The Get EKeys operation takes an **element-count** capacity, not a byte-length capacity. On the ordinary table path it
reports the entry's full EKey count and copies the smaller of that count and the caller's capacity. A zero capacity allows a
null output pointer and a count-only query, so a successful return can report more keys than were copied. The override path
reports a single result and writes it only when the capacity is nonzero.

Bounding the element count does not validate the byte width of each key. A safe reader rejects unsupported key widths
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

struct EncodingTableRef {               // 24 bytes (0x18)
    /* +0x000 */ uint64_t         ckey_size_copy;  // copied from the table at creation; GetInfo reports it
    /* +0x008 */ uint64_t         ekey_size_copy;  // same
    /* +0x010 */ EncodingTable *  table;
};

struct EncodingReadSlot {               // 16 bytes (0x10)
    /* +0x000 */ tactRequestContext * ctx;
    /* +0x008 */ SRWLOCK          lock;
};

struct EncodingOverride {               // 72 bytes (0x48)
    /* +0x000 */ Key24            ckey;
    /* +0x018 */ Key24            ekey;
    /* +0x030 */ char *           espec;
    /* +0x038 */ uint64_t         content_size;
    /* +0x040 */ uint64_t         enc_size;
};

struct TactRequestDesc {                // 88 bytes (0x58)
    /* +0x000 */ uint32_t         type;  // bit mask: 4 read, 8 size query, 12 read with size out; bits 0-1 write-side operations
    /* +0x004 */ Key24            key;
    /* +0x01C */ uint32_t         _pad;
    /* +0x020 */ uint64_t         offset;
    /* +0x028 */ uint64_t         length;
    /* +0x030 */ uint64_t         size_30;  // operation-dependent size: 0 on reads, the expected encoded size on the initial write request, the re-allocation size for type 1
    /* +0x038 */ uint8_t *        data_buf;
    /* +0x040 */ uint64_t         async_token;  // opaque pass-through; meaning not verified
    /* +0x048 */ uint32_t         flags;
    /* +0x04C */ uint32_t         _pad;
    /* +0x050 */ tactRequestContext * ctx;  // opaque request context (general TACT registry)
};

struct TactQueryResult {                // 32 bytes (0x20)
    /* +0x000 */ int32_t          status;
    /* +0x004 */ uint32_t         _pad;
    /* +0x008 */ uint64_t         transferred;  // bytes read / decoded
    /* +0x010 */ uint64_t         size;  // size from a size query (encoded size) or a sized read
    /* +0x018 */ uint32_t         field_18;
    /* +0x01C */ uint8_t          field_1C;
    /* +0x01D */ uint8_t          _pad[3];
};

struct TactSpan {                       // 16 bytes (0x10)
    /* +0x000 */ uint64_t         offset;
    /* +0x008 */ uint64_t         length;
};

struct TactSrwLockGuard {               // 16 bytes (0x10)
    /* +0x000 */ PSRWLOCK         lock;
    /* +0x008 */ bool             owned;
    /* +0x009 */ uint8_t          _pad[7];
};

struct EncodingHandler {                // 24 bytes (0x18)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ uint64_t         refcount;  // 64-bit; AddRef returns the old count
    /* +0x010 */ EncodingHandlerImpl * impl;
};

struct EncodingHandlerVtbl {            // 72 bytes (0x48)
    /* +0x000 */ tactEncodingHandler *(fastcall *)(struct tactEncodingHandler *self, unsigned int flags) deleting_dtor;
    /* +0x008 */ unsigned int64 (fastcall *)(struct tactEncodingHandler *self) AddRef;
    /* +0x010 */ void (fastcall *)(struct tactEncodingHandler *self) Release;
    /* +0x018 */ tactQueryResult *(fastcall *)(struct tactEncodingHandler *self, tactQueryResult *result_out, const tactRequestDesc *request) Query;
    /* +0x020 */ int (fastcall *)(const struct tactEncodingHandler *self, struct tactEncodingInfo *info_out) GetInfo;
    /* +0x028 */ int (fastcall *)(struct tactEncodingHandler *self, const tactKey24 *ckey, unsigned int64 *content_size_out, tactKey24 *ekeys_out, size_t ekeys_cap, size_t *ekey_count_out) GetEKeys;
    /* +0x030 */ int (fastcall *)(struct tactEncodingHandler *self, const tactKey24 *ekey, char *espec_out, size_t espec_cap, size_t *espec_len_out, unsigned int64 *encoded_size_out) GetESpec;
    /* +0x038 */ int (fastcall *)(struct tactEncodingHandler *self, const tactKey24 *ekey, const tactSpan *in_span, tactSpan *out_span, unsigned int flags, tactRequestContext *ctx) GetESpan;
    /* +0x040 */ int (fastcall *)(struct tactEncodingHandler *self, const tactKey24 *ekeys, tactKey24 *ckeys_out, size_t count) GetCKeys;
};

struct EncodingHandlerParams {          // 120 bytes (0x78)
    /* +0x000 */ tactIQueryHandler * owner;
    /* +0x008 */ Key24            ckey;
    /* +0x020 */ Key24            ekey;
    /* +0x038 */ uint8_t          use_read_pool;
    /* +0x039 */ uint8_t          _pad[7];
    /* +0x040 */ tactKeyService * key_service;
    /* +0x048 */ tactIEKeyFilter * ekey_filter;
    /* +0x050 */ uint32_t         decoder_param;
    /* +0x054 */ uint32_t         _pad;
    /* +0x058 */ uint64_t         table_total_size;
    /* +0x060 */ uint64_t         table_encoded_size;
    /* +0x068 */ uint64_t         block_cache_limit;
    /* +0x070 */ uint8_t          decoder_flag;
    /* +0x071 */ uint8_t          _pad[7];
};

struct EncodingInfo {                   // 80 bytes (0x50)
    /* +0x000 */ uint64_t         ckey_size;
    /* +0x008 */ uint64_t         ekey_size;
    /* +0x010 */ uint64_t         total_size;
    /* +0x018 */ const char *     trailing_espec;
    /* +0x020 */ Key24            ckey;
    /* +0x038 */ Key24            ekey;
};

struct EncodingHandlerImpl {            // 2088 bytes (0x828)
    /* +0x000 */ SRWLOCK          lock;
    /* +0x008 */ tactIQueryHandler * owner;  // query handler that stores the encoded data
    /* +0x010 */ Key24            ckey;
    /* +0x028 */ Key24            ekey;
    /* +0x040 */ uint64_t         table_total_size;
    /* +0x048 */ uint64_t         table_encoded_size;
    /* +0x050 */ EncodingTableRef * table_ref;
    /* +0x058 */ uint64_t         lru_tick;
    /* +0x060 */ uint8_t          use_read_pool;
    /* +0x061 */ uint8_t          decoder_flag;
    /* +0x062 */ uint8_t          _pad[6];
    /* +0x068 */ EncodingFileReadState * read_pool;
    /* +0x070 */ EncodingFileWriteState write_states[8];
    /* +0x5F0 */ tactKeyService * key_service;  // see blte.md, key-service link
    /* +0x5F8 */ tactIEKeyFilter * ekey_filter;  // optional candidate filter; opaque
    /* +0x600 */ uint64_t         owner_id;
    /* +0x608 */ EncodingCKeyHint hints[16];
    /* +0x808 */ uint64_t         hint_count;
    /* +0x810 */ SRWLOCK          hint_lock;
    /* +0x818 */ uint32_t         decoder_param;
    /* +0x81C */ uint8_t          _pad[4];
    /* +0x820 */ uint64_t         block_cache_limit;  // default 512 KiB; 0 disables the block-tail cache
};

struct EncodingCKeyHint {               // 32 bytes (0x20)
    /* +0x000 */ Key24            ckey;
    /* +0x018 */ uint64_t         ekey_index;
};

struct TactQueryState {                 // 8 bytes (0x8)
    /* +0x000 */ (object header, 8 bytes)  // modeled shared prefix; no claim about the complete base class
};

struct TactQueryStateVtbl {             // 16 bytes (0x10)
    /* +0x000 */ tactQueryState *(fastcall *)(struct tactQueryState *self, unsigned int flags) deleting_dtor;
    /* +0x008 */ void (fastcall *)(struct tactQueryState *self) DeleteThis;
};

struct EncodingFileState {              // 120 bytes (0x78)
    /* +0x000 */ TactQueryState   base;
    /* +0x008 */ uint32_t         refcount;  // 32-bit intrusive count
    /* +0x00C */ uint32_t         _pad;
    /* +0x010 */ uint32_t         in_use;
    /* +0x014 */ Key24            ckey;
    /* +0x02C */ Key24            ekey;
    /* +0x044 */ uint8_t          _pad[4];
    /* +0x048 */ uint8_t *        buffer;
    /* +0x050 */ uint64_t         capacity;
    /* +0x058 */ uint64_t         filled;
    /* +0x060 */ uint64_t         tick;
    /* +0x068 */ uint8_t          busy;
    /* +0x069 */ uint8_t          _pad[7];
    /* +0x070 */ SRWLOCK          lock;
};

struct EncodingFileReadState {          // 184 bytes (0xB8)
    /* +0x000 */ EncodingFileState base;
    /* +0x078 */ uint64_t         encoded_size;
    /* +0x080 */ uint8_t          flag_80;  // size-query fallback taken (status 3) or stored size compared; not an independent "size known" flag
    /* +0x081 */ uint8_t          _pad[7];
    /* +0x088 */ uint64_t         window_start;
    /* +0x090 */ BlteDecoder *    decoder;
    /* +0x098 */ uint8_t *        cache_buf;
    /* +0x0A0 */ uint64_t         cache_start;
    /* +0x0A8 */ uint64_t         cache_capacity;
    /* +0x0B0 */ uint64_t         cache_len;
};

struct EncodingFileWriteState {         // 176 bytes (0xB0)
    /* +0x000 */ EncodingFileState base;
    /* +0x078 */ uint64_t         field_78;  // zeroed by Init; use not traced
    /* +0x080 */ uint64_t         field_80;
    /* +0x088 */ uint64_t         write_offset;
    /* +0x090 */ uint64_t         field_90;
    /* +0x098 */ uint64_t         field_98;
    /* +0x0A0 */ BlteEncoder *    encoder;
    /* +0x0A8 */ uint8_t          flag_A8;
    /* +0x0A9 */ uint8_t          _pad[7];
};

struct TactNamedSlice {                 // 24 bytes (0x18)
    /* +0x000 */ const char *     name;
    /* +0x008 */ ByteSlice        value;
};
```

## Other readers

One independent reader (third party, open source) reads the same layout but checks less than the client:
- It rejects only a bad magic or a version other than 1, and does no size or count checks.
- It never reads the E page size, the E page count or the reserved byte, and never reads the E pages or either ESpec.
- It verifies no page MD5, and keeps only the first EKey per CE entry.
