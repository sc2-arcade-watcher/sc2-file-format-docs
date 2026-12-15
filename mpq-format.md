# MPQ Archive Format (SC2)

StarCraft II uses the Storm/SFile MPQ library compiled directly into the game binary (not a separate DLL). One reader class (the MPQ directory reader) handles both packed MPQ archives and loose filesystem directories, distinguished at runtime by an `is_mpq` flag set after opening.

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
- Storm can write this block and read it back as a file handle.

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

In SC2's in-memory archive handle, the HET and BET tables have their compressed sizes stored at `+0x0A4` and `+0x0AC` respectively — fields that standard StormLib uses for MD5 hashes (see SC2-Specific Divergences below).

---

## SC2-Specific Divergences

SC2's embedded Storm library diverges from standard StormLib behavior in four documented ways:

1. **HET/BET size fields repurposed from MD5 fields.** Fields at handle offsets `+0x0A4` and `+0x0AC` (which v3+ StormLib defines as `MD5_HashTable` and `MD5_BlockTable`) are repurposed in SC2 to store the compressed byte sizes of the HET and BET tables respectively.

2. **Header validation overwrites raw header fields with computed offsets.** After copying the raw MPQ header into the handle at `+0x048`, the validation step overwrites `+0x08C` through `+0x0B4` with computed absolute byte offsets for the block table, hash table, and hi-block table. This clobbers the raw v3+ `RawChunkSize` and `MD5_BlockTable` fields that would normally live there.

3. **Format version 2 is silently rewritten to 1.** When header validation encounters `hdr_format_version == 2`, it writes `1` back to `hdr_format_version` in-place and handles the archive as version 1.

4. **Last-error is per-thread (TLS), not per-handle.** The last-error setter and getter use thread-local storage, making error state thread-local. Standard StormLib typically stores error state per-handle.

---

## Archive Handle Internals

The Storm-internal representation of an opened archive is a 1048-byte (0x418) heap block. The block is zero-allocated; the part that mirrors the on-disk header is followed by runtime bookkeeping (scan state, tables, open-file and patch-chain lists, locks and a reference count).

```c
struct ArchiveHandle {                       // 1048 bytes (0x418)
    /* +0x000 */ RTL_CRITICAL_SECTION cs_main;       // 40 bytes
    /* +0x028 */ uint64_t   handle_id;               // opaque token; slot = table[id & 0x3FF]
    /* +0x030 */ void      *file_stream;             // file-stream object
    /* +0x038 */ uint32_t   priority;                // archive search priority (open parameter)
    /* +0x03C */ uint32_t   serial;                  // auto-incrementing open counter
    /* +0x040 */ uint64_t   parent_handle_id;        // handle_id of parent archive (patch chain); 0 = root

    // --- Raw MPQ header copy (208 bytes at +0x048) ---
    // Header validation overwrites fields at +0x08C..+0x0B4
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
    // +0x08C..+0x0B4: OVERWRITTEN by header validation with computed offsets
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
    /* +0x134 */ uint32_t   open_flags;              // flags passed to the archive-open call
    /* +0x138 */ uint32_t   sector_size;             // default 0x4000; = 512 << block_size_shift
    /* +0x13C */ uint32_t   _pad;
    /* +0x140 */ uint16_t   unk_140;
    /* +0x142 */ uint16_t   table_mismatch;          // 1 if hash/block table size mismatch
    /* +0x144 */ uint32_t   unk_144;
    /* +0x148 */ uint8_t    unk_148;                 // set to 1 at allocation
    /* +0x149 */ uint8_t    _pad[7];
    /* +0x150 */ uint64_t   unk_150;

    // --- Archive path (MAX_PATH buffer) ---
    /* +0x158 */ char       path_buf[260];           // NUL-terminated archive path

    // --- Secondary name (SSOString, 15-char inline) ---
    /* +0x260 */ char      *name_ptr;                // inline -> name_inline, or heap
    /* +0x268 */ uint64_t   name_len;
    /* +0x270 */ uint64_t   name_cap_flags;
    /* +0x278 */ char       name_inline[16];          // 15 chars + NUL

    // --- BET/HET table pointers ---
    /* +0x288 */ uint32_t   unk_288;
    /* +0x28C */ uint32_t   _pad;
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
    /* +0x2D0 */ void      *file_list_head;          // first open file handle
    /* +0x2D8 */ void      *file_list_sentinel_fwd;  // -> this+0x2D0
    /* +0x2E0 */ void      *file_list_sentinel_bck;  // -> this+0x2D0
    /* +0x2E8 */ uint64_t   file_list_unk;

    // --- State flags ---
    /* +0x2F0 */ uint8_t    tables_modified;         // 1 after table free
    /* +0x2F1 */ uint8_t    _pad[7];
    /* +0x2F8 */ char       unk_array2[24];          // 3-QWORD container
    /* +0x310 */ uint8_t    tables_loaded;           // 0=not loaded, 1=loaded
    /* +0x311 */ uint8_t    _pad[3];
    /* +0x314 */ uint32_t   table_init_state;        // set to 5 after MPQ header parse
    /* +0x318 */ uint8_t    _pad[8];
    /* +0x320 */ char       locale_list[24];         // 3-QWORD locale/open-mode list

    // --- Callbacks and ext ---
    /* +0x338 */ uint64_t   unk_338;
    /* +0x340 */ void     (*close_callback)(void*, uint64_t, uint64_t);
    /* +0x348 */ uint32_t   unk_348;
    /* +0x34C */ uint32_t   _pad;
    /* +0x350 */ void      *ext_struct_ptr;          // 32-byte external struct
    /* +0x358 */ char       unk_array3[24];          // 3-QWORD container
    /* +0x370 */ uint64_t   unk_370;
    /* +0x378 */ uint64_t   unk_378;
    /* +0x380 */ void      *unk_380_ptr;

    // --- Patch state ---
    /* +0x388 */ uint8_t    unk_388;
    /* +0x389 */ uint8_t    _pad[7];

    // --- Critical section for the file list ---
    /* +0x390 */ RTL_CRITICAL_SECTION cs_files;      // 40 bytes
    /* +0x3B8 */ uint64_t   unk_3B8;                 // set to -1 at allocation

    // --- Critical section for the patch chain ---
    /* +0x3C0 */ uint8_t    _pad[8];
    /* +0x3C8 */ RTL_CRITICAL_SECTION cs_patch;      // 40 bytes

    // --- Patch chain linked list ---
    /* +0x3F0 */ void      *patch_chain_head;
    /* +0x3F8 */ void      *patch_chain_sentinel_fwd;// -> this+0x3F0
    /* +0x400 */ void      *patch_chain_sentinel_bck;// -> this+0x3F0
    /* +0x408 */ uint64_t   patch_chain_unk;

    // --- Reference count ---
    /* +0x410 */ int32_t    ref_count;               // interlocked increment/decrement
    /* +0x414 */ uint32_t   _pad;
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

Each opened archive receives a unique `serial` value at `+0x03C`, assigned by an auto-incrementing global counter. The serial is used as a tie-breaker when two archives have the same priority: the archive with the higher serial (opened later) wins.

### How Archives Are Identified at Runtime

An archive's identity string is `"path#view"` for sub-archive views, or just `"path"` for top-level archives. The `path_buf` at `+0x158` holds the NUL-terminated path. An archive lookup cache (keyed by Jenkins hash of the path) lets the archive manager reuse previously opened handles without re-scanning.

---

## MPQ vs Directory Mode

Both MPQ archives and loose filesystem directories are opened through the same reader class. After the archive open call returns, an MPQ check probes whether the handle refers to a packed MPQ or a directory and sets the reader's `is_mpq` flag accordingly:

- `is_mpq=1`: the path contains the MPQ magic (`0x1A51504D`) — packed archive.
- `is_mpq=0`: the path is a filesystem directory — loose files.

The behavioral differences between the two modes:

| Behavior | MPQ (`is_mpq=1`) | DIR (`is_mpq=0`) |
|----------|------------------|------------------|
| File lookup | Hash/block table search | `GetFileAttributes` + filesystem scan |
| File read | Sector-based decompression | Direct `ReadFile` I/O |
| File create | Block allocation | `CreateDirectoryW` + direct write |
| Path resolution | Archive-internal names | `MultiByteToWideChar` → Win32 path |
| Enumeration | MPQ hash table walk | `FindFirstFile`/`FindNextFile` |
| Enable/disable | Same archive enable/disable routine (Storm handles both) | Same |

**DIR-mode path helpers:**

- The directory existence check wraps `GetFileAttributes` and tests `FILE_ATTRIBUTE_DIRECTORY` (bit 3).
- The directory path creation routine is a recursive `CreateDirectoryW`; it converts the path via `MultiByteToWideChar` and treats `ERROR_ALREADY_EXISTS` (183) as success.

---

## Archive Reader

### Reader Base Class

All archive readers extend one abstract base (904 bytes):

```c
struct ArchiveReader {                       // 904 bytes (abstract base)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ int64_t       slot_index;   // archive manager slot index
    /* +0x010 */ int           flags;        // serial number assigned by an interlocked increment at open; tie-breaker in the priority sort
    /* +0x018 */ SSOString260  inner_path;   // archive-relative path (for sub-archive views)
    /* +0x138 */ SSOString260  archive_path; // archive filesystem path
    /* +0x258 */ SSOString260  fs_path;      // filesystem/view path
    /* +0x378 */ int           open_flags2;  // secondary open flags (+888); bit 0 = writable archive
    /* +0x37C */ int           priority;     // search order across archives (+892); higher value = searched first
    /* +0x380 */ int64_t       parent_handle;// non-zero when opened as a sub-archive view inside a CASC/NGDP parent (+896)
};
```

The path members are [SSOString260](sso-string.md) values. The base reader interface (all methods except the destructor are pure virtual):

| Method | MPQ/DIR reader | NGDP reader |
|--------|----------------|-------------|
| `Dtor(free_mem)` | closes the Storm handle, frees the read buffer | releases the NGDP entry |
| `GetType()` | returns 1 (both MPQ and DIR) | returns 2 |
| `SetEnabled(en)` | calls the archive enable/disable routine; updates `sfile_state` bit 0 | updates `state_flags` |
| `IsEnabled()` | `(sfile_state & 1) == 0` | reads `state_flags` |
| `FindFile(path)` | hash/block table search or filesystem lookup | CDN content lookup |

`FindFile` takes the path as a `{ptr, len}` pair: the leading part of a `PathView` ([archive-system.md](archive-system.md#path-and-helper-types)), which is what callers pass. The reader, file-handle and path helper functions of this code range are catalogued in [archive-system.md](archive-system.md#functions-501596921).

The MPQ directory reader extends the base by 40 bytes:

```c
struct MPQDirReader {                        // 944 bytes (0x3B0)
    // --- inherited ArchiveReader (904 bytes) ---
    // --- MPQDirReader-specific (40 bytes) ---
    /* +0x388 */ int64_t     sfile_handle;   // +904  Storm archive handle
    /* +0x390 */ int         sfile_state;    // +912  bit 0 = disabled
    /* +0x394 */ uint8_t     is_mpq;         // +916  1=MPQ archive, 0=DIR filesystem
    /* +0x395 */ char        _pad[3];
    /* +0x398 */ int         buf_size;       // +920
    /* +0x39C */ int         buf_capacity;   // +924  default 256 entries
    /* +0x3A0 */ int         buf_flags;      // +928
    /* +0x3A4 */ char        _pad2[4];
    /* +0x3A8 */ int64_t    *read_buf;       // +936  optional read buffer
};
```

### Open Dispatch Logic

The MPQ directory reader's open routine selects the Storm open call from its flags:

1. Open flag bit 0 set: **create** a writable archive (`SFileCreateArchive`).
2. Otherwise, a non-zero parent handle: open an **archive view** inside the CASC parent (the sub-archive path), passing the reader's priority.
3. Otherwise: open directly from the filesystem (`SFileOpenArchive`) with the reader's priority and open flags.

It then runs the MPQ check (setting `is_mpq`), records the parent slot path on the archive, and sets the archive limit to 5.

### The Three Reader Backend Types

| `GetType()` | Backend | Reader | Size | Notes |
|-------------|---------|--------|------|-------|
| 1 | MPQ | MPQ directory reader | 944 B | `is_mpq=1` — Storm/SFile packed archive |
| 1 | DIR | MPQ directory reader | 944 B | `is_mpq=0` — loose filesystem directory |
| 2 | NGDP | NGDP archive entry | 920 B | CASC/CDN content-addressed storage (see [ngdp-casc.md](ngdp-casc.md)) |

MPQ and DIR share one class and one dispatch table. NGDP is a separate class extending the same base.

### Reader Selection Logic

The archive manager's reader-open routine chooses the backend per path:

- If an NGDP session exists and the NGDP file lookup finds the path in the CASC content, it allocates the 920-byte NGDP archive entry, registers it in the slot, and opens it by the found index.
- Otherwise it allocates the 944-byte MPQ directory reader, registers it in the slot, and opens it through Storm, which auto-detects MPQ versus DIR.

### Enable/Disable

Enabling or disabling a reader calls the archive enable/disable routine and updates the state word at `+0x390`. An archive is enabled when `(sfile_state & 1) == 0`. Disabled readers are skipped during file lookup iteration.

### Numbered Sub-Archive Variants

Asset sub-archives can be split into numbered variants (`<stem>_%03u.<ext>`); naming, gating and open order are described in [archive-system.md](archive-system.md#numbered-variants).

### File Handles

Opening a file through the archive framework dispatches on the reader type: NGDP readers allocate the 400-byte NGDP file handle (see [archive-system.md](archive-system.md)), all other readers allocate the 328-byte MPQ/DIR file handle. Both share a common 308-byte prefix:

```c
struct CFileHandleBase {                // 308 bytes (0x134)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ void *           owner_out;
    /* +0x010 */ SSOString260     path;
    /* +0x120 */ PathMeta16       path_meta;
    /* +0x130 */ int32_t          open_flags;
};

struct CFileHandleMPQDir {              // 328 bytes (0x148)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ void *           owner_out;
    /* +0x010 */ char             path[272];
    /* +0x120 */ uint32_t         path_byte_len;
    /* +0x124 */ int32_t          path_dir_end;
    /* +0x128 */ int32_t          path_file_start;
    /* +0x12C */ int32_t          path_ext_start;
    /* +0x130 */ CFileOpenFlags   open_flags;
    /* +0x134 */ int32_t          _pad;
    /* +0x138 */ int64_t          sfile_handle;
    /* +0x140 */ char             is_writable;
    /* +0x141 */ char             _pad[7];
};

enum CFileOpenFlags : uint32_t {   // bit flags
    CFILE_WRITE           = 0x01,  // write mode -> create file
    CFILE_WRITE_SECONDARY = 0x02,  // secondary write flag -> sets Storm flag 0x04
    CFILE_READ_MODIFIER   = 0x04,  // read flag modifier -> storm_flags |= 1
    CFILE_DIRECT_CREATE   = 0x08,  // direct create mode -> storm_flags = 9
    CFILE_NO_FALLBACK     = 0x10,  // skip fallback archive check
    CFILE_EXTENDED        = 0x20,  // sets Storm flag 0x8000
};
```

The base declares the path metadata as one 16-byte `PathMeta16 path_meta` at `+0x120`: the path byte length (`+0x120`) followed by three cached ints (`+0x124`, `+0x128`, `+0x12C`). The three ints are a lazy path-meta cache over the path string, copied from the open's path view and filled on demand; -1 means "not computed". `+0x124` (`path_dir_end`) is the end of the root prefix (`X:`, `X:\`, or `\\server\share\`) and is 0 for an ordinary relative path; it is not a directory-separator position. `+0x128` (`path_file_start`) is the index where the filename starts. `+0x12C` (`path_ext_start`) is the index of the extension dot, or the path length if there is no extension. The derived MPQ/DIR and NGDP handle layouts show the same bytes as separate ints (`path_byte_len`, `path_dir_end`, `path_file_start`, `path_ext_start`) and copy them verbatim.

The MPQ/DIR file handle interface (11 slots). The slot contracts are shared with the NGDP handle, whose slots carry behaviour-based names in [archive-system.md](archive-system.md#reader-backends): slot 1 returns the type tag (1 here, 2 for NGDP), slot 6 reports the writable flag (`is_writable` here, false for NGDP):

| Method | Notes |
|--------|-------|
| `Dtor(free_mem)` | |
| `GetLength()` | |
| `Read(buf, size)` | |
| `GetPosition()` | |
| `Seek(offset, origin)` | |
| `Write(buf, size)` | |
| `GetPath()` | |
| `Close()` | |
| `GetEnumEntry()` | enumeration entry query on `sfile_handle` |
| `GetArchiveInfo(query)` | 0 = reference count, 1 = archive info |
| `GetEnumEntry2(out)` | second enumeration query on `sfile_handle` |

**Open dispatch** (by `open_flags` bit 0):

- **Read** (bit 0 clear): searches the active archive stack for the file and stores the result in `sfile_handle` (+0x138).
- **Write** (bit 0 set): first tries to locate an existing file. If not found, resolves the full path from the open archives, checks that the directory exists and creates missing directories, then creates the file.

**Open errors** returned by the per-file open path:

| Code | Meaning |
|------|---------|
| `536936466` | Invalid path (empty or null) |
| `537067531` | File not found in any archive |
| `537067529` | Write conflict (reader is read-only) |
| `537067526` | Storm error (mapped from the last-error value) |
| `537067527` | Storm error + writable flag set |

---

## Archive Enumeration

### MPQ Enumeration Pattern

Enumerating files inside a packed MPQ archive walks the hash table with an enumerator object (144 bytes) exposing: destructor, `Next`, `GetName`, `GetSize`, `Reset`.

| MPQ enumerator (144 B) | DIR enumerator (128 B) |
|------------------------|------------------------|
| `dtor()` | `dtor()` |
| `bool Next()` | `bool Next()` |
| `const char *GetName()` | `const char *GetName()` |
| `int64_t GetSize()` | `int64_t GetSize()` |
| `Reset()` | `bool IsValid()` |
| — | `int GetType()` |
| — | `int GetFlags()` |

The archive enumeration routine creates the appropriate enumerator type based on whether the backend is MPQ or DIR.

### DIR Enumeration Pattern

Enumerating a loose-file directory uses a 128-byte enumerator wrapping `FindFirstFile`/`FindNextFile`. Besides the MPQ enumerator's operations (destructor, `Next`, `GetName`, `GetSize`) it adds `IsValid`, `GetType` and `GetFlags`, reflecting the richer metadata available from the Win32 filesystem APIs. The MPQ enumerator does not expose type or flag queries.
