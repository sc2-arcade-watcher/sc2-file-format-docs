# MPQ Archive Format (SC2)

StarCraft II uses the Storm/SFile MPQ library compiled directly into the game binary (not a separate DLL). The same reader class (`VFS__MPQDirReader`) handles both packed MPQ archives and loose filesystem directories, distinguished at runtime by the `is_mpq` flag set after opening.

---

## MPQ Header

Storm scans for the magic value `0x1A51504D` (`"MPQ\x1A"`) at 512-byte-aligned offsets within the file. On finding a valid magic, it reads and validates the header.

```c
struct MPQHeader {                           // version-dependent size
    /* +0x00 */ uint32_t magic;              // 0x1A51504D ("MPQ\x1A")
    /* +0x04 */ uint32_t header_size;        // v0=32, v1=44, v2=68(→v1), v3+=208
    /* +0x08 */ uint32_t archive_size;       // (v0 only)
    /* +0x0C */ uint16_t format_version;     // 0=classic, 1=extended, 2=v3, 3+=large
    /* +0x0E */ uint8_t  sector_size_shift;  // sector size = 512 << this
    /* +0x10 */ uint32_t hash_table_offset;
    /* +0x14 */ uint32_t block_table_offset;
    /* +0x18 */ uint32_t hash_table_count;
    /* +0x1C */ uint32_t block_table_count;
    // v1+ extras at +0x20...
};
```

**Header version sizes:**

| `format_version` | Nominal size | SC2 handling |
|-----------------|--------------|-------------|
| 0 (classic)     | 32 bytes     | Used as-is |
| 1 (extended)    | 44 bytes     | Used as-is |
| 2               | 68 bytes     | Silently rewritten to version 1 in-place |
| 3+              | 208 bytes    | Full v3+ fields read |

**Sector size:** `sector_size = 512 << sector_size_shift`. The default in SC2 archives is `0x4000` (16 KB), corresponding to `sector_size_shift = 5`.

### User-Data Block

Before the main MPQ header, some archives contain a user-data block identified by a separate magic:

- Magic: `0x1B51504D` (`"MPQ\x1B"`)
- Contains an application-defined payload preceding the actual MPQ header.
- SC2 uses `SFile__CreateArchiveUserData` to write this block and `SFile__OpenArchiveUserData` to read it back as a file handle.

---

## Hash and Block Tables

### Hash Table

The hash table is a flat array of fixed-size entries used for filename-to-block mapping. Each entry stores three hash values derived from the filename — a file-position hash, a name hash A, and a name hash B — plus locale and platform fields and a block index. Lookup walks the hash table starting at `filename_hash % hash_table_count`, using linear probing until a match is found or an empty slot is encountered.

### Block Table

The block table is a parallel array indexed by the block index from the hash table. Each block entry records the file offset within the archive, compressed size, uncompressed size, and flags describing compression and encryption.

### v1+ Extensions

Version 1+ archives add a **hi-block table** at the offset recorded in `hdr_hi_block_table_pos`. This table stores the upper 16 bits of the file offset for each block entry, extending the addressing range beyond 4 GB.

### BET and HET Tables (v3+)

Version 3+ archives introduce two additional table types:

- **HET (Hash Entry Table):** A compact hash index replacing the classic hash table. The offset is stored in `hdr_het_table_pos` (handle field `+0x084`).
- **BET (Block Entry Table):** A compact block index replacing the classic block table. The offset is stored in `hdr_bet_table_pos` (handle field `+0x07C`).

In SC2's internal handle layout, the HET and BET tables have their compressed sizes stored at `+0x0A4` and `+0x0AC` respectively — fields that standard StormLib uses for MD5 hashes (see SC2-Specific Divergences below).

---

## SC2-Specific Divergences

SC2's embedded Storm library diverges from standard StormLib behavior in four documented ways:

1. **HET/BET size fields repurposed from MD5 fields.** Fields at handle offsets `+0x0A4` and `+0x0AC` (which v3+ StormLib defines as `MD5_HashTable` and `MD5_BlockTable`) are repurposed in SC2 to store the compressed byte sizes of the HET and BET tables respectively.

2. **`ValidateArchiveHeader` overwrites raw header fields with computed offsets.** After copying the raw MPQ header into the handle at `+0x048`, the validation step overwrites `+0x08C` through `+0x0B4` with computed absolute byte offsets for the block table, hash table, and hi-block table. This clobbers the raw v3+ `RawChunkSize` and `MD5_BlockTable` fields that would normally live there.

3. **Format version 2 is silently rewritten to 1.** When `ValidateArchiveHeader` encounters `hdr_format_version == 2`, it writes `1` back to `hdr_format_version` in-place and handles the archive as version 1.

4. **Last-error is per-thread via TLS, not per-handle.** `SFile__SetLastError` writes to `TLS[TlsIndex] + 8680`, making error state thread-local. `SFile__GetLastError` reads from the same location. Standard StormLib typically stores error state per-handle.

---

## Archive Handle Internals

The Storm-internal representation of an opened archive. Allocated via `calloc(0x418)` by `SFile__ArchiveHandle__Alloc`, freed by `SFile__ArchiveHandle__Dtor`.

```c
struct SFile__ArchiveHandle {                // 1048 bytes (0x418)

    // --- Main lock ---
    /* +0x000 */ RTL_CRITICAL_SECTION cs_main;       // 40 bytes

    // --- Handle identity ---
    /* +0x028 */ uint64_t   handle_id;               // opaque token; slot = table[id & 0x3FF]
    /* +0x030 */ void      *file_stream;             // 232-byte file-stream object
    /* +0x038 */ uint32_t   priority;                // archive search priority (OpenArchive param)
    /* +0x03C */ uint32_t   serial;                  // auto-increment from g_archive_serial
    /* +0x040 */ uint64_t   parent_handle_id;        // handle_id of parent archive (patch chain); 0 = root

    // --- Raw MPQ header copy (208 bytes at +0x048) ---
    // Populated by memcpy in SFile__OpenArchive__Body.
    // ValidateArchiveHeader overwrites fields at +0x08C..+0x0B4
    // with computed absolute offsets, clobbering v3+ MD5 fields.
    /* +0x048 */ uint32_t   hdr_magic;               // 0x1A51504D ('MPQ\x1a')
    /* +0x04C */ uint32_t   hdr_size;                // header byte count
    /* +0x050 */ uint32_t   hdr_archive_size32;      // v0/v1 archive size (32-bit)
    /* +0x054 */ uint16_t   hdr_format_version;      // 0=v0, 1=v1, 2→rewritten to 1, 3+=v3+
    /* +0x056 */ uint16_t   hdr_block_size_shift;    // sector = 512 << (low byte)
    /* +0x058 */ uint32_t   hdr_hash_table_pos;      // hash table file offset (low 32)
    /* +0x05C */ uint32_t   hdr_block_table_pos;     // block table file offset (low 32)
    /* +0x060 */ uint32_t   hdr_hash_table_count;    // hash table entry count
    /* +0x064 */ uint32_t   hdr_block_table_count;   // block table entry count
    /* +0x068 */ uint64_t   hdr_hi_block_table_pos;  // v1+: hi-block table offset (64-bit)
    /* +0x070 */ uint16_t   hdr_hash_table_pos_hi;   // v1+: hash offset high 16 bits
    /* +0x072 */ uint16_t   hdr_block_table_pos_hi;  // v1+: block offset high 16 bits
    /* +0x074 */ uint64_t   hdr_archive_size64;      // v2+: 64-bit archive size
    /* +0x07C */ uint64_t   hdr_bet_table_pos;       // v3+: BET file offset
    /* +0x084 */ uint64_t   hdr_het_table_pos;       // v3+: HET file offset
    // +0x08C..+0x0B4: OVERWRITTEN by ValidateArchiveHeader with computed offsets
    /* +0x08C */ uint64_t   computed_block_table_offset;  // absolute block table byte offset
    /* +0x094 */ uint64_t   computed_hash_table_offset;   // absolute hash table byte offset
    /* +0x09C */ uint64_t   computed_hi_block_bytes;      // = 2 * block_table_count
    /* +0x0A4 */ uint32_t   hdr_het_table_size;      // SC2-specific: repurposed from MD5_HashTable
    /* +0x0AC */ uint32_t   hdr_bet_table_size;      // SC2-specific: repurposed from MD5_HashTable
    // +0x0B8..+0x117: remaining v3+ header bytes (decrypt buffers, etc.)
    /* +0x0B8 */ uint8_t    _hdr_tail[0x60];         // raw tail / decrypt work area

    // --- Scan / position state ---
    /* +0x118 */ uint64_t   header_scan_offset;      // current MPQ-magic scan position
    /* +0x120 */ uint64_t   data_start_pos;          // header_offset + archive_size64

    // --- MPQ user-data block (MPQ\x1b) ---
    /* +0x128 */ uint64_t   userdata_offset;         // file offset of user-data block
    /* +0x130 */ uint32_t   userdata_size;           // size from MPQ\x1b header
    /* +0x134 */ uint32_t   open_flags;              // flags from SFileOpenArchive
    /* +0x138 */ uint32_t   sector_size;             // default 0x4000; = 512 << block_size_shift
    /* +0x13C */ uint32_t   _pad_13C;
    /* +0x140 */ uint16_t   _reserved_140;
    /* +0x142 */ uint16_t   table_mismatch;          // 1 if hash/block table size mismatch
    /* +0x144 */ uint32_t   _reserved_144;
    /* +0x148 */ uint8_t    _reserved_148;           // set to 1 in Alloc
    /* +0x149 */ uint8_t    _pad_149[7];
    /* +0x150 */ uint64_t   _reserved_150;

    // --- Archive path (MAX_PATH buffer) ---
    /* +0x158 */ char       path_buf[260];           // NUL-terminated archive path

    // --- Secondary name (SSOString, 15-char inline) ---
    /* +0x260 */ char      *name_ptr;                // inline → name_inline, or heap
    /* +0x268 */ uint64_t   name_len;
    /* +0x270 */ uint64_t   name_cap_flags;
    /* +0x278 */ char       name_inline[16];         // 15 chars + NUL

    // --- BET/HET table pointers ---
    /* +0x288 */ uint32_t   _reserved_288;
    /* +0x28C */ uint32_t   _pad_28C;
    /* +0x290 */ uint64_t   patch_info;              // 232-byte BET/patch-info struct
    /* +0x298 */ uint64_t   het_table;               // 64-byte HET struct

    // --- Block table (dynamic array) ---
    /* +0x2A0 */ void      *block_table_data;
    /* +0x2A8 */ uint64_t   block_table_count;
    /* +0x2B0 */ uint64_t   block_table_cap_flags;

    // --- Hash table (dynamic array) ---
    /* +0x2B8 */ void      *hash_table_data;
    /* +0x2C0 */ uint64_t   hash_table_count;
    /* +0x2C8 */ uint64_t   hash_table_cap_flags;

    // --- Open-file linked list ---
    /* +0x2D0 */ void      *file_list_head;          // first open SFile__FileHandle
    /* +0x2D8 */ void      *file_list_sentinel_fwd;  // → this+0x2D0
    /* +0x2E0 */ void      *file_list_sentinel_bck;  // → this+0x2D0
    /* +0x2E8 */ uint64_t   file_list_unk;

    // --- State flags ---
    /* +0x2F0 */ uint8_t    tables_modified;         // 1 after table free
    /* +0x2F1 */ uint8_t    _pad_2F1[7];
    /* +0x2F8 */ char       _reserved_array2[24];    // 3-QWORD container
    /* +0x310 */ uint8_t    tables_loaded;           // 0=not loaded, 1=loaded
    /* +0x311 */ uint8_t    _pad_311[3];
    /* +0x314 */ uint32_t   table_init_state;        // set to 5 after MPQ header parse
    /* +0x318 */ uint8_t    _pad_318[8];
    /* +0x320 */ char       locale_list[24];         // 3-QWORD locale/open-mode list

    // --- Callbacks and ext ---
    /* +0x338 */ uint64_t   _reserved_338;
    /* +0x340 */ void     (*close_callback)(void*, uint64_t, uint64_t);
    /* +0x348 */ uint32_t   _reserved_348;
    /* +0x34C */ uint32_t   _pad_34C;
    /* +0x350 */ void      *ext_struct_ptr;          // 32-byte external struct
    /* +0x358 */ char       _reserved_array3[24];    // 3-QWORD container
    /* +0x370 */ uint64_t   _reserved_370;
    /* +0x378 */ uint64_t   _reserved_378;
    /* +0x380 */ void      *_reserved_380_ptr;

    // --- Patch state ---
    /* +0x388 */ uint8_t    _reserved_388;
    /* +0x389 */ uint8_t    _pad_389[7];

    // --- Critical section for file-list ---
    /* +0x390 */ RTL_CRITICAL_SECTION cs_files;      // 40 bytes
    /* +0x3B8 */ uint64_t   _reserved_3B8;           // set to -1 in Alloc

    // --- Critical section for patch-chain ---
    /* +0x3C0 */ uint8_t    _pad_3C0[8];
    /* +0x3C8 */ RTL_CRITICAL_SECTION cs_patch;      // 40 bytes

    // --- Patch chain linked list ---
    /* +0x3F0 */ void      *patch_chain_head;
    /* +0x3F8 */ void      *patch_chain_sentinel_fwd;// → this+0x3F0
    /* +0x400 */ void      *patch_chain_sentinel_bck;// → this+0x3F0
    /* +0x408 */ uint64_t   patch_chain_unk;

    // --- Reference count ---
    /* +0x410 */ int32_t    ref_count;               // InterlockedIncrement/Decrement
    /* +0x414 */ uint32_t   _pad_414;
};
```

---

## File Lookup

### handle_id Slot Indexing

The `handle_id` field at `+0x028` is an opaque 64-bit token. To locate the live handle struct from an external handle value, the runtime computes:

```
slot = handle_id & 0x3FF
```

This indexes into a global 1024-entry handle table. The upper bits of `handle_id` serve as a generation/uniqueness tag.

### Archive Serial Numbering

Each opened archive receives a unique `serial` value at `+0x03C`, assigned by an auto-incrementing global counter (`g_archive_serial`). The serial is used as a tie-breaker when two archives have the same priority: the archive with the higher serial (opened later) wins.

### How Archives Are Identified at Runtime

`SFile__GetArchiveName` formats the archive's identity string as `"path#view"` for sub-archive views, or just `"path"` for top-level archives. The `path_buf` at `+0x158` holds the NUL-terminated path. An archive lookup cache (keyed by Jenkins hash of the path) is used by `ArchiveManager__LookupByHash` to reuse previously opened handles without re-scanning.

---

## MPQ vs Directory Mode

Both MPQ archives and loose filesystem directories are opened through the same `VFS__MPQDirReader` class. After `SFileOpenArchive` returns, `SFile__IsArchiveMPQ` probes whether the handle refers to a packed MPQ or a directory, and sets `is_mpq` at reader offset `+916` accordingly.

```
VFS__MPQDirReader__Open
  └─ SFileOpenArchive(path)
       └─ SFile__IsArchiveMPQ(handle) → is_mpq byte at reader+916
            ├─ is_mpq=1: path contains MPQ magic (0x1A51504D) → packed archive
            └─ is_mpq=0: path is a filesystem directory → loose files
```

The behavioral differences between the two modes:

| Behavior | MPQ (`is_mpq=1`) | DIR (`is_mpq=0`) |
|----------|------------------|------------------|
| File lookup | SFile hash/block table search | `GetFileAttributes` + filesystem scan |
| File read | SFile sector-based decompression | Direct `ReadFile` I/O |
| File create | SFile block allocation | `CreateDirectoryW` + direct write |
| Path resolution | Archive-internal names | `MultiByteToWideChar` → Win32 path |
| Enumeration | MPQ hash table walk (144-byte enumerator) | `FindFirstFile`/`FindNextFile` (128-byte enumerator) |
| Enable/disable | `SFile__SetArchiveEnabled` | Same function (Storm handles both) |

**DIR-mode path helpers:**

- `VFS__Dir__PathExists` — wraps `GetFileAttributes`; checks `FILE_ATTRIBUTE_DIRECTORY` (bit 3).
- `VFS__Dir__EnsurePath` — recursive `CreateDirectoryW`; converts path via `MultiByteToWideChar`; treats `ERROR_ALREADY_EXISTS` (183) as success.

---

## Archive Reader

### VFS__ArchiveReader Base Class

The abstract base for all VFS archive readers. Concrete implementations extend this struct.

```c
struct VFS__ArchiveReader {                  // 904 bytes (abstract base)
    /* +0x000 */ VFS__ArchiveReader__vtbl *vtable;
    /* +0x008 */ __int64       slot_index;   // archive manager slot index
    /* +0x010 */ int           flags;        // serial number assigned at open time
    /* +0x018 */ SSOString260  inner_path;   // archive-relative path
    /* +0x138 */ SSOString260  archive_path; // archive filesystem path
    /* +0x258 */ SSOString260  fs_path;      // filesystem/view path
    /* +0x378 */ int           open_flags2;  // secondary open flags (+888)
    /* +0x37C */ int           priority;     // archive priority for sort (+892)
    /* +0x380 */ __int64       parent_handle;// NGDP parent archive handle (+896)
};
```

Key fields:

- `flags` (`+0x010`, offset 16): holds the **serial number** assigned by `_InterlockedIncrement` at open time. Used as a tie-breaker in priority sort.
- `priority` (`+0x37C`, offset 892): controls search order across archives. Higher value = searched first.
- `inner_path` (`+0x018`): archive-relative path for sub-archive views.
- `archive_path` (`+0x138`): the filesystem path of the archive itself.
- `parent_handle` (`+0x380`): non-zero when this reader was opened as a sub-archive view inside a CASC/NGDP parent.

### VFS__MPQDirReader Full Struct

Extends `VFS__ArchiveReader` by 40 bytes:

```c
struct VFS__MPQDirReader {                   // 944 bytes (0x3B0)
    // --- inherited VFS__ArchiveReader (904 bytes) ---
    /* +0x000 */ void      **vtable;
    /* +0x008 */ __int64     slot_index;
    /* +0x010 */ int         flags;          // serial number
    /* +0x018 */ SSOString260 inner_path;
    /* +0x138 */ SSOString260 archive_path;
    /* +0x258 */ SSOString260 fs_path;
    /* +0x378 */ int         open_flags2;    // +888
    /* +0x37C */ int         priority;       // +892
    /* +0x380 */ __int64     parent_handle;  // +896 — NGDP parent (if opened inside CASC)
    // --- MPQDirReader-specific (40 bytes) ---
    /* +0x388 */ __int64     sfile_handle;   // +904  SFile archive handle
    /* +0x390 */ int         sfile_state;    // +912  bit 0 = disabled
    /* +0x394 */ uint8_t     is_mpq;         // +916  1=MPQ archive, 0=DIR filesystem
    /* +0x395 */ char        _pad[3];
    /* +0x398 */ int         buf_size;       // +920
    /* +0x39C */ int         buf_capacity;   // +924  default 256 entries
    /* +0x3A0 */ int         buf_flags;      // +928
    /* +0x3A4 */ char        _pad2[4];
    /* +0x3A8 */ __int64    *read_buf;       // +936  optional read buffer
};
```

### Open Dispatch Logic

`VFS__MPQDirReader__Open` selects the SFile open function based on flags:

```c
uint32_t VFS__MPQDirReader__Open(VFS__MPQDirReader *this) {
    this->is_mpq = 0;

    if (this->open_flags2 & 1) {
        // Writable archive: SFileCreateArchive
        SFile__CreateArchive(path, &create_params, &this->sfile_handle);
    } else if (this->parent_handle) {
        // Sub-archive inside CASC parent: SFileOpenArchiveView
        SFile__OpenArchiveView(casc_handle, path, this->priority, &this->sfile_handle);
    } else {
        // Direct filesystem open: SFileOpenArchive
        SFile__OpenArchive(path, this->priority, flags, &this->sfile_handle);
    }

    // Probe: MPQ packed archive or filesystem directory?
    SFile__IsArchiveMPQ(this->sfile_handle, &this->is_mpq);

    SFile__SetArchivePath(this->sfile_handle, parent_slot_path);
    SFile__SetArchiveLimit(this->sfile_handle, 5);
}
```

### The Three Reader Backend Types

| `GetType()` | Backend | Class | Size | Notes |
|-------------|---------|-------|------|-------|
| 1 | MPQ | `VFS__MPQDirReader` | 944 B | `is_mpq=1` — Storm/SFile packed archive |
| 1 | DIR | `VFS__MPQDirReader` | 944 B | `is_mpq=0` — loose filesystem directory |
| 2 | NGDP | `VFS__NGDPEntry` | 920 B | CASC/CDN content-addressed storage |

MPQ and DIR share one class and one vtable. NGDP is a separate class extending the same base.

### Reader Selection Logic

`VFS__ArchiveManager__OpenReader` selects between NGDP and local backends:

```c
void OpenReader(ArchiveSlot *slot, SSOString *path, int *flags,
                int priority, VFS__ArchiveReader *parent) {
    if (VFS__NGDP__GetSession() && VFS__NGDP__FindFile(session, path, &idx)) {
        // NGDP path: content exists on CDN
        VFS__NGDPEntry *r = NetSession__Alloc(920);
        VFS__NGDPEntry__Ctor(r, slot, priority, path, ...);
        slot->reader = r;
        VFS__NGDPEntry__Open(r, idx);
    } else {
        // Local path: open via SFile (auto-detects MPQ vs DIR)
        VFS__MPQDirReader *r = NetSession__Alloc(944);
        VFS__MPQDirReader__Ctor(r, slot, priority, path, ...);
        slot->reader = r;
        VFS__MPQDirReader__Open(r);
    }
}
```

### Enable/Disable

`VFS__MPQDirReader__SetEnabled` calls `SFile__SetArchiveEnabled` and updates the `sfile_state` field at `+0x390`. An archive is enabled when `(sfile_state & 1) == 0`. Disabled readers are skipped during file lookup iteration.

---

## Archive Enumeration

### MPQ Enumeration Pattern

Enumerating files inside a packed MPQ archive uses a 144-byte enumerator object that walks the hash table. The enumerator implements:

```c
struct SFile__MPQEnum__vtbl {
    void         (*dtor)(void *this);
    bool         (*Next)(void *this);
    const char  *(*GetName)(void *this);
    __int64      (*GetSize)(void *this);
    void         (*Reset)(void *this);
};
```

`SFile__EnumerateArchive` creates the appropriate enumerator type based on whether the backend is MPQ or DIR.

### DIR Enumeration Pattern

Enumerating a loose-file directory uses a 128-byte enumerator wrapping `FindFirstFile`/`FindNextFile`. It has additional methods compared to the MPQ enumerator:

```c
struct SFile__DIREnum__vtbl {
    void     (*dtor)(void *this);
    bool     (*Next)(void *this);
    const char *(*GetName)(void *this);
    __int64  (*GetSize)(void *this);
    bool     (*IsValid)(void *this);
    int      (*GetType)(void *this);
    int      (*GetFlags)(void *this);
};
```

The DIR enumerator supports type and flag queries that the MPQ enumerator does not expose, reflecting the richer metadata available from the Win32 filesystem APIs.
