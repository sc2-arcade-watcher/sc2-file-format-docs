# MPQ Archive Format (SC2)

StarCraft II uses the Storm/SFile MPQ library compiled directly into the game binary (not a separate DLL). One reader class (the MPQ directory reader) handles both packed MPQ archives and loose filesystem directories, distinguished at runtime by an `is_mpq` flag set after opening.

---

## MPQ Header

Storm scans for the magic value `0x1A51504D` (`"MPQ\x1A"`) at 512-byte-aligned offsets within the file. On finding a valid magic, it reads and validates the header.

<!-- generated: struct:MPQHeader -->
```c
struct MPQHeader {                      // 32 bytes (0x20)
    /* +0x00 */ uint32_t         magic;              // 0x1A51504D ("MPQ\x1A")
    /* +0x04 */ uint32_t         header_size;        // 32 for version 0, 44 for 1, 68 or 44 for 2 (read as 1), at least 208 for 3 and later
    /* +0x08 */ uint32_t         archive_size;       // used by versions 0-1 without a hi-block table, capped at the end of the block table
    /* +0x0C */ uint16_t         format_version;     // 0 and 1 are the classic layouts; 2 is read as 1; 3 and later need a header of 208 bytes or more
    /* +0x0E */ uint16_t         sector_size_shift;  // sector size = 512 << low byte
    /* +0x10 */ uint32_t         hash_table_offset;
    /* +0x14 */ uint32_t         block_table_offset;
    /* +0x18 */ uint32_t         hash_table_count;
    /* +0x1C */ uint32_t         block_table_count;
};
```
<!-- /generated: struct:MPQHeader -->

<!-- generated: bytes:MPQHeader -->
<img src="img/bytes/MPQHeader.svg" alt="Byte map of MPQHeader">

<!-- /generated: bytes:MPQHeader -->

The structure above is the version 0 header, <!-- generated: size:MPQHeader -->32<!-- /generated: size:MPQHeader --> bytes. Later versions continue after it. The client copies the header it read (208 bytes) into its archive handle at `+0x048` (see *Archive Handle Internals*), so a handle offset minus `0x48` is the offset in the header.

The 208-byte header of version 3 and later:

<!-- generated: struct:MPQHeaderV4 -->
```c
struct MPQHeaderV4 {                    // 208 bytes (0xD0)
    /* +0x00 */ uint32_t         magic;                  // 0x1A51504D ("MPQ\x1A")
    /* +0x04 */ uint32_t         header_size;            // at least 208 for this layout
    /* +0x08 */ uint32_t         archive_size;
    /* +0x0C */ uint16_t         format_version;         // 3 or later
    /* +0x0E */ uint16_t         sector_size_shift;      // sector size = 512 << low byte
    /* +0x10 */ uint32_t         hash_table_offset;
    /* +0x14 */ uint32_t         block_table_offset;
    /* +0x18 */ uint32_t         hash_table_count;
    /* +0x1C */ uint32_t         block_table_count;
    /* +0x20 */ uint64_t         hi_block_table_offset;  // table of the upper 16 bits of each file offset; 0 if absent
    /* +0x28 */ uint16_t         hash_table_offset_hi;   // bits 32-47 of hash_table_offset
    /* +0x2A */ uint16_t         block_table_offset_hi;  // bits 32-47 of block_table_offset
    /* +0x2C */ uint64_t         archive_size64;
    /* +0x34 */ uint64_t         bet_table_offset;
    /* +0x3C */ uint64_t         het_table_offset;
    /* +0x44 */ uint64_t         hash_table_size;
    /* +0x4C */ uint64_t         block_table_size;
    /* +0x54 */ uint64_t         hi_block_table_size;
    /* +0x5C */ uint64_t         het_table_size;
    /* +0x64 */ uint64_t         bet_table_size;
    /* +0x6C */ uint32_t         raw_chunk_size;
    /* +0x70 */ uint8_t          md5_block_table[16];
    /* +0x80 */ uint8_t          md5_hash_table[16];
    /* +0x90 */ uint8_t          md5_hi_block_table[16];
    /* +0xA0 */ uint8_t          md5_bet_table[16];
    /* +0xB0 */ uint8_t          md5_het_table[16];
    /* +0xC0 */ uint8_t          md5_header[16];         // MD5 of the first 192 bytes of the header
};
```
<!-- /generated: struct:MPQHeaderV4 -->

**Header version sizes:**

| `format_version` | Nominal size | SC2 handling |
|-----------------|--------------|-------------|
| 0 (classic)     | 32 bytes     | Used as-is |
| 1 (extended)    | 44 bytes     | Used as-is |
| 2               | 68 or 44 bytes | Silently rewritten to version 1 in-place |
| 3+              | at least 208 bytes | Full v3+ fields read |

**Sector size:** `sector_size = 512 << sector_size_shift` (low byte of the field). Archives that the client creates use `0x4000` (16 KB), `sector_size_shift = 5`.

### User-Data Block

Before the main MPQ header, some archives contain a user-data block identified by a separate magic:

- Magic: `0x1B51504D` (`"MPQ\x1B"`)
- Contains an application-defined payload preceding the actual MPQ header.
- The magic is followed by two 32-bit fields: the size of the user data, and the distance from the start of this block to the MPQ header (a multiple of 512). The user data starts 12 bytes into the block.
- Storm can write this block and read it back as a file handle.

<!-- generated: struct:MPQUserDataHeader -->
```c
struct MPQUserDataHeader {              // 12 bytes (0xC)
    /* +0x00 */ uint32_t         magic;           // 0x1B51504D ("MPQ\x1B")
    /* +0x04 */ uint32_t         user_data_size;  // size of the user data, which starts 12 bytes into the block
    /* +0x08 */ uint32_t         header_offset;   // distance from the start of this block to the MPQ header; a multiple of 512
};
```
<!-- /generated: struct:MPQUserDataHeader -->

---

## Hash and Block Tables

### Hash Table

The hash table is a flat array of 16-byte entries mapping filenames to blocks. Each entry holds two name hashes (A and B), a 16-bit locale, an 8-bit platform, a flags byte cleared on load, and a block index. Lookup starts at the position hash masked with `count - 1` (the position hash is not stored) and probes linearly, wrapping, until a match or a never-used entry (block index `0xFFFFFFFF`). Deleted entries (`0xFFFFFFFE`) are skipped; they exist only in memory, because a table read from a file may hold only `0xFFFFFFFF` or an index below the block count. An exact locale and platform match is preferred; otherwise a neutral (0) value can be accepted.

<!-- generated: struct:MPQHashEntry -->
```c
struct MPQHashEntry {                   // 16 bytes (0x10)
    /* +0x00 */ uint32_t         name_hash_a;  // first name hash
    /* +0x04 */ uint32_t         name_hash_b;  // second name hash
    /* +0x08 */ uint16_t         locale;
    /* +0x0A */ uint8_t          platform;
    /* +0x0B */ uint8_t          flags;        // cleared on load
    /* +0x0C */ uint32_t         block_index;  // 0xFFFFFFFF: never used. In memory 0xFFFFFFFE marks a deleted entry; when a table is loaded, every other value must be below the block count
};
```
<!-- /generated: struct:MPQHashEntry -->

### Block Table

The block table is an array of 16-byte entries, indexed by the block index from the hash table. Each entry holds four 32-bit values: the file offset within the archive, the compressed size, the uncompressed size, and flags describing compression and encryption.

<!-- generated: struct:MPQBlockEntry -->
```c
struct MPQBlockEntry {                  // 16 bytes (0x10)
    /* +0x00 */ uint32_t         file_offset;  // offset of the file in the archive, low 32 bits
    /* +0x04 */ uint32_t         compressed_size;
    /* +0x08 */ uint32_t         file_size;
    /* +0x0C */ uint32_t         flags;
};
```
<!-- /generated: struct:MPQBlockEntry -->

### v1+ Extensions

Version 1+ archives add a **hi-block table**; its 64-bit offset is at `+0x20` of the header (`hdr_hi_block_table_pos` in the handle). This table stores the upper 16 bits of the file offset for each block entry, extending the addressing range beyond 4 GB.

### BET and HET Tables (v3+)

Version 3+ archives introduce two additional table types:

- **HET (Hash Entry Table):** A compact hash index replacing the classic hash table. The offset is stored in `hdr_het_table_pos` (handle field `+0x084`).
- **BET (Block Entry Table):** A compact block index replacing the classic block table. The offset is stored in `hdr_bet_table_pos` (handle field `+0x07C`).

The in-memory handle keeps the HET and BET table sizes at `+0x0A4` and `+0x0AC`, copied with the rest of the header. The client reads these tables only when an open flag (`0x400`) is set and `0x10` is clear; otherwise, or if reading fails, it uses the classic tables.

---

## SC2-Specific Divergences

Behaviour worth noting in SC2's embedded Storm library:

1. **Header validation fills in table sizes for v0 and v1.** For versions 0 and 1 the validation step writes the hash, block and hi-block table sizes in bytes at `+0x08C`, `+0x094` and `+0x09C`, and clears the raw chunk size at `+0x0B4`. Longer headers keep the values read from the file.

2. **Format version 2 is silently rewritten to 1.** When header validation encounters `hdr_format_version == 2`, it writes `1` back to `hdr_format_version` in-place and handles the archive as version 1.

3. **Last-error is per-thread (TLS).**

---

## Archive Handle Internals

The Storm-internal representation of an opened archive is a 1048-byte (0x418) heap block. The block is zero-allocated; the part that mirrors the on-disk header is followed by runtime bookkeeping (scan state, tables, linked lists, locks and a reference count).

<!-- generated: struct:ArchiveHandle -->
```c
struct ArchiveHandle {                  // 1048 bytes (0x418)
    /* +0x000 */ char             cs_main[40];               // main lock of the handle; held by the table loader
    /* +0x028 */ uint64_t         handle_id;                 // opaque handle value; its low 10 bits index the handle table
    /* +0x030 */ void *           file_stream;               // file stream object; absent for a folder archive
    /* +0x038 */ uint32_t         priority;                  // search priority, from the open call
    /* +0x03C */ uint32_t         serial;                    // counter value assigned at open
    /* +0x040 */ uint64_t         parent_handle_id;          // for a view of a sub-path: handle of the containing archive, whose tables it uses; 0 otherwise
    /* +0x048 */ uint32_t         hdr_magic;                 // 0x1A51504D ("MPQ\x1A")
    /* +0x04C */ uint32_t         hdr_size;                  // header size in bytes
    /* +0x050 */ uint32_t         hdr_archive_size32;        // 32-bit archive size, used by versions 0-1
    /* +0x054 */ uint16_t         hdr_format_version;        // format version; 2 is rewritten to 1; 3 and later need a header of 208 bytes or more
    /* +0x056 */ uint16_t         hdr_block_size_shift;      // sector size = 512 << low byte
    /* +0x058 */ uint32_t         hdr_hash_table_pos;        // low 32 bits of the hash table offset
    /* +0x05C */ uint32_t         hdr_block_table_pos;       // low 32 bits of the block table offset
    /* +0x060 */ uint32_t         hdr_hash_table_count;      // hash table entry count (16-byte entries)
    /* +0x064 */ uint32_t         hdr_block_table_count;     // block table entry count (16-byte entries in the file)
    /* +0x068 */ uint64_t         hdr_hi_block_table_pos;    // 64-bit hi-block table offset, 0 if absent; zeroed for version 0
    /* +0x070 */ uint16_t         hdr_hash_table_pos_hi;     // high 16 bits of the hash table offset; zeroed for version 0
    /* +0x072 */ uint16_t         hdr_block_table_pos_hi;    // high 16 bits of the block table offset; zeroed for version 0
    /* +0x074 */ uint64_t         hdr_archive_size64;        // 64-bit archive size; computed for versions 0 and 1
    /* +0x07C */ uint64_t         hdr_bet_table_pos;         // BET table offset (version 3 and later)
    /* +0x084 */ uint64_t         hdr_het_table_pos;         // HET table offset (version 3 and later)
    /* +0x08C */ uint64_t         hash_table_size;           // hash table size in bytes; computed for versions 0-1, read from the header for 3 and later
    /* +0x094 */ uint64_t         block_table_size;          // block table size in bytes; computed for versions 0-1, read from the header for 3 and later
    /* +0x09C */ uint64_t         hi_block_table_size;       // hi-block table size in bytes; 2 per block entry, computed for versions 0-1
    /* +0x0A4 */ uint32_t         hdr_het_table_size;        // HET table size in bytes, from the header
    /* +0x0A8 */ uint32_t         _pad_A8;
    /* +0x0AC */ uint32_t         hdr_bet_table_size;        // BET table size in bytes, from the header
    /* +0x0B0 */ uint32_t         _pad_B0;
    /* +0x0B4 */ uint32_t         _pad_B4;
    /* +0x0B8 */ char             _hdr_tail[96];             // rest of the version 3 header, including the MD5 digests of the block, hash, hi-block, BET and HET tables
    /* +0x118 */ uint64_t         header_scan_offset;        // file position where the header search is looking; steps by 512
    /* +0x120 */ uint64_t         archive_end_pos;           // file position where the archive ends: header position plus archive size
    /* +0x128 */ uint64_t         userdata_offset;           // file position of the user data itself, 12 bytes past the user-data block start
    /* +0x130 */ uint32_t         userdata_size;             // second field of the user-data block header (user data size)
    /* +0x134 */ uint32_t         open_flags;                // flags passed to the archive-open call
    /* +0x138 */ uint32_t         sector_size;               // sector size in bytes; 0x4000 until a header is read, then 512 << shift
    /* +0x13C */ uint32_t         _pad_13C;
    /* +0x140 */ uint16_t         _pad_140;
    /* +0x142 */ uint16_t         table_mismatch;            // not used by the table loader; a compressed hash or block table is flagged 2 bytes earlier (unverified)
    /* +0x144 */ uint32_t         _pad_144;
    /* +0x148 */ uint8_t          _pad_148;                  // set to 1 at allocation; use unknown (unverified)
    /* +0x149 */ char             _pad_149[7];
    /* +0x150 */ uint64_t         _pad_150;
    /* +0x158 */ char             path_buf[260];             // NUL-terminated archive path
    /* +0x25C */ uint32_t         _pad_25C;
    /* +0x260 */ char *           name_ptr;                  // sub-path string of an archive view; points to the inline buffer or the heap
    /* +0x268 */ uint64_t         name_len;
    /* +0x270 */ uint64_t         name_cap_flags;
    /* +0x278 */ char             name_inline[16];           // inline buffer of the sub-path string (15 characters and NUL) (unverified)
    /* +0x288 */ uint32_t         _pad_288;
    /* +0x28C */ uint32_t         _pad_28C;
    /* +0x290 */ uint64_t         bet_table;                 // BET table object (232 bytes), when the archive has or builds one
    /* +0x298 */ uint64_t         het_table;                 // HET table object, when present
    /* +0x2A0 */ void *           block_table_data;
    /* +0x2A8 */ uint64_t         block_table_count;
    /* +0x2B0 */ uint64_t         block_table_cap_flags;
    /* +0x2B8 */ void *           hash_table_data;
    /* +0x2C0 */ uint64_t         hash_table_count;
    /* +0x2C8 */ uint64_t         hash_table_cap_flags;
    /* +0x2D0 */ void *           file_list_head;            // head of a linked list whose nodes are freed with the handle; purpose unknown (unverified)
    /* +0x2D8 */ void *           file_list_sentinel_fwd;    // list sentinel; points back to the list head when empty
    /* +0x2E0 */ void *           file_list_sentinel_bck;    // list sentinel; points back to the list head when empty
    /* +0x2E8 */ uint64_t         file_list_unk;
    /* +0x2F0 */ uint8_t          tables_modified;           // 1 after empty tables are created in memory; 0 after tables are loaded from the file
    /* +0x2F1 */ char             _pad_2F1[7];
    /* +0x2F8 */ char             unk_array2[24];            // growable array (pointer, count, capacity) (unverified)
    /* +0x310 */ uint8_t          tables_loaded;             // 1 once the file tables are loaded
    /* +0x311 */ char             _pad_311[3];
    /* +0x314 */ uint32_t         table_init_state;          // byte: platform value used to match and write hash entries
    /* +0x318 */ char             _pad_318[8];
    /* +0x320 */ char             locale_list[24];           // growable array holding the locale or open-mode list (unverified)
    /* +0x338 */ uint64_t         _pad_338;
    /* +0x340 */ void *           close_callback;
    /* +0x348 */ uint32_t         _pad_348;
    /* +0x34C */ uint32_t         _pad_34C;
    /* +0x350 */ void *           ext_struct_ptr;            // pointer to a 32-byte object used while listing file names (unverified)
    /* +0x358 */ char             unk_array3[24];            // growable array of 16-byte name entries (unverified)
    /* +0x370 */ uint64_t         _pad_370;
    /* +0x378 */ uint64_t         _pad_378;
    /* +0x380 */ void *           unk_380_ptr;
    /* +0x388 */ uint8_t          _pad_388;
    /* +0x389 */ char             _pad_389[7];
    /* +0x390 */ char             cs_files[40];              // 40-byte lock; only its creation and deletion were found (unverified)
    /* +0x3B8 */ uint64_t         _pad_3B8;                  // next free write position; -1 until computed
    /* +0x3C0 */ char             _pad_3C0[8];
    /* +0x3C8 */ char             cs_patch[40];              // lock of the write-position allocator
    /* +0x3F0 */ void *           patch_chain_head;
    /* +0x3F8 */ void *           patch_chain_sentinel_fwd;  // list sentinel; points back to the list head when empty
    /* +0x400 */ void *           patch_chain_sentinel_bck;  // list sentinel; points back to the list head when empty
    /* +0x408 */ uint64_t         patch_chain_unk;
    /* +0x410 */ int32_t          ref_count;                 // reference count, changed with interlocked operations
    /* +0x414 */ uint32_t         _pad_414;
};
```
<!-- /generated: struct:ArchiveHandle -->

The BET and HET table objects that the handle points to are 232 and 64 bytes.

---

## File Lookup

### handle_id Slot Indexing

The `handle_id` field at `+0x028` is an opaque 64-bit token. To locate the live handle struct from an external handle value, the runtime computes:

```
slot = handle_id & 0x3FF
```

This indexes into a global 1024-entry handle table. The upper bits of `handle_id` serve as a generation/uniqueness tag.

### Archive Serial Numbering

Each opened archive receives a unique `serial` value at `+0x03C`, assigned by an auto-incrementing global counter. The serial is used as a tie-breaker when two archives have the same priority: the archive with the higher serial (opened later) wins (unverified).

### How Archives Are Identified at Runtime

An archive's identity string is `"path#view"` for sub-archive views, or just `"path"` for top-level archives. The `path_buf` at `+0x158` holds the NUL-terminated path. The archive manager also keeps a cache keyed by a Jenkins hash of the path, used after opening to check which sub-archives were expected; it reuses a handle only when the caller passes it in.

---

## MPQ vs Directory Mode

Both MPQ archives and loose filesystem directories are opened through the same reader class. After the archive open call returns, an MPQ check probes whether the handle refers to a packed MPQ or a directory and sets the reader's `is_mpq` flag accordingly:

- `is_mpq=1`: the archive handle has a file stream — packed archive.
- `is_mpq=0`: there is no file stream; the path is a filesystem directory — loose files.

The behavioral differences between the two modes:

| Behavior | MPQ (`is_mpq=1`) | DIR (`is_mpq=0`) |
|----------|------------------|------------------|
| File lookup | Hash/block table search | `GetFileAttributes` + filesystem scan |
| File read | Sector-based decompression | Direct `ReadFile` I/O |
| File create | Block allocation | `CreateDirectoryW` + direct write |
| Path resolution | Archive-internal names | `MultiByteToWideChar` → Win32 path |
| Enumeration | walk of the archive's name list | `FindFirstFile`/`FindNextFile` |
| Enable/disable | Same archive enable/disable routine (Storm handles both) | Same |

**DIR-mode path helpers:**

- The directory existence check wraps `GetFileAttributes` and tests `FILE_ATTRIBUTE_DIRECTORY` (bit 3).
- The directory path creation routine is a recursive `CreateDirectoryW`; it converts the path via `MultiByteToWideChar` and treats `ERROR_ALREADY_EXISTS` (183) as success.

---

## Archive Reader

### Reader Base Class

All archive readers extend one abstract base (904 bytes):

<!-- generated: struct:ArchiveReader -->
```c
struct ArchiveReader {                  // 904 bytes (0x388)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ int64_t          owner_slot;         // reader slot that owns this reader
    /* +0x010 */ int32_t          flags;              // serial number from an interlocked increment at open; breaks priority ties
    /* +0x014 */ int32_t          _pad;
    /* +0x018 */ char             inner_path[288];    // path as passed to the open call, relative to the parent archive for a view
    /* +0x138 */ char             archive_path[288];  // full path: the parent's path or the data root, then the path passed
    /* +0x258 */ char             fs_path[288];       // file system path: the parent's, or the path passed when there is no parent
    /* +0x378 */ int32_t          open_flags2;        // open flags; bit 0: create the archive, bit 1: writable
    /* +0x37C */ int32_t          priority;           // search order across archives; higher values are searched first
    /* +0x380 */ int64_t          parent_handle;      // parent reader slot when opened as a view inside another archive; an NGDP parent is refused
};
```
<!-- /generated: struct:ArchiveReader -->

The path members are [SSOString260](sso-string.md) values. The base reader interface (all methods except the destructor are pure virtual):

| Method | MPQ/DIR reader | NGDP reader |
|--------|----------------|-------------|
| `Dtor(free_mem)` | closes the Storm handle, frees the read buffer | releases the NGDP entry |
| `GetType()` | returns 1 (both MPQ and DIR) | returns 2 |
| `SetEnabled(en)` | calls the archive enable/disable routine; updates `sfile_state` bit 0 | updates `state_flags` |
| `IsEnabled()` | `(sfile_state & 1) == 0` | reads `state_flags` |
| `FindFile(path)` | hash/block table search or filesystem lookup | CDN content lookup |

`FindFile` takes the path as a `{ptr, len}` pair: the leading part of a `PathView` ([archive-system.md](archive-system.md#path-and-helper-types)), which is what callers pass. The reader, file-handle and path helper functions of this code range are catalogued in [archive-system.md](archive-system.md#functions-501596921).

The MPQ directory reader extends the base by 40 bytes. In this layout and in the NGDP entry's, the member shown as `slot_index` is the same value as `owner_slot` above, and `flags` is the serial number:

<!-- generated: struct:MPQDirReader -->
```c
struct MPQDirReader {                   // 944 bytes (0x3B0)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ int64_t          slot_index;
    /* +0x010 */ int32_t          flags;
    /* +0x014 */ int32_t          _pad_14;
    /* +0x018 */ SSOPath288       inner_path;
    /* +0x138 */ SSOPath288       archive_path;
    /* +0x258 */ SSOPath288       fs_path;
    /* +0x378 */ int32_t          open_flags2;
    /* +0x37C */ int32_t          priority;
    /* +0x380 */ int64_t          parent_handle;
    /* +0x388 */ int64_t          sfile_handle;  // storm archive handle
    /* +0x390 */ int32_t          sfile_state;   // bit 0 = disabled
    /* +0x394 */ uint8_t          is_mpq;        // 1 = the handle has a packed file stream (MPQ); 0 = folder
    /* +0x395 */ char             _pad_395[3];
    /* +0x398 */ int32_t          buf_size;      // element count of the read buffer array (unverified)
    /* +0x39C */ char             _pad_39C[4];
    /* +0x3A0 */ uint32_t         buf_capacity;  // allocated capacity of the read buffer
    /* +0x3A4 */ uint32_t         buf_grow;      // low 31 bits: minimum number of elements added when the array grows (default 256); bit 31: the buffer is on the general heap
    /* +0x3A8 */ int64_t *        read_buf;      // optional buffer, freed with the reader (unverified)
};
```
<!-- /generated: struct:MPQDirReader -->

### Open Dispatch Logic

The MPQ directory reader's open routine selects the Storm open call from its flags:

1. Open flag bit 0 set: **create** a writable archive (`SFileCreateArchive`).
2. Otherwise, a non-zero parent handle: open an **archive view** inside the parent archive (a CASC parent is refused earlier), passing the reader's priority.
3. Otherwise: open directly from the filesystem (`SFileOpenArchive`) with the reader's priority and open flags.

It then runs the MPQ check (setting `is_mpq`), records the parent slot path on the archive, and sets a limit of 5 on the archive (meaning unverified).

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

<!-- generated: struct:CFileHandleBase -->
```c
struct CFileHandleBase {                // 308 bytes (0x134)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ void *           owner_out;
    /* +0x010 */ SSOString260     path;
    /* +0x120 */ PathMeta16       path_meta;
    /* +0x130 */ int32_t          open_flags;
};
```
<!-- /generated: struct:CFileHandleBase -->

<!-- generated: struct:CFileHandleMPQDir -->
```c
struct CFileHandleMPQDir {              // 328 bytes (0x148)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ void *           owner_out;
    /* +0x010 */ char             path[272];
    /* +0x120 */ uint32_t         path_byte_len;
    /* +0x124 */ int32_t          path_dir_end;
    /* +0x128 */ int32_t          path_file_start;
    /* +0x12C */ int32_t          path_ext_start;
    /* +0x130 */ CFileOpenFlags   open_flags;
    /* +0x134 */ int32_t          _pad_134;
    /* +0x138 */ int64_t          sfile_handle;
    /* +0x140 */ char             is_writable;
    /* +0x141 */ char             _pad_141[7];
};
```
<!-- /generated: struct:CFileHandleMPQDir -->

<!-- generated: enum:CFileOpenFlags -->
```c
enum CFileOpenFlags : uint32_t {   // bit flags
    CFILE_WRITE = 0x1,
    CFILE_WRITE_SECONDARY = 0x2,
    CFILE_READ_MODIFIER = 0x4,
    CFILE_DIRECT_CREATE = 0x8,
    CFILE_NO_FALLBACK = 0x10,
    CFILE_EXTENDED = 0x20,
};
```
<!-- /generated: enum:CFileOpenFlags -->

| Flag | Effect |
|------|--------|
| `CFILE_WRITE` `0x01` | write mode: the file is created |
| `CFILE_WRITE_SECONDARY` `0x02` | sets Storm flag `0x04` |
| `CFILE_READ_MODIFIER` `0x04` | adds Storm flag `0x01` |
| `CFILE_DIRECT_CREATE` `0x08` | Storm flags are set to `9` |
| `CFILE_NO_FALLBACK` `0x10` | skips the fallback archive check |
| `CFILE_EXTENDED` `0x20` | sets Storm flag `0x8000` |

The base declares the path metadata as one 16-byte `PathMeta16 path_meta` at `+0x120`: the path byte length (`+0x120`) followed by three cached ints (`+0x124`, `+0x128`, `+0x12C`). The three ints are a lazy path-meta cache over the path string, copied from the open's path view and filled on demand; -1 means "not computed". `+0x124` (`path_dir_end`) is the end of the root prefix (`X:`, `X:\`, or `\\server\share\`) and is 0 for an ordinary relative path; it is not a directory-separator position. `+0x128` (`path_file_start`) is the index where the filename starts. `+0x12C` (`path_ext_start`) is the index of the extension dot, or the path length if there is no extension. The derived MPQ/DIR and NGDP handle layouts show the same bytes as separate ints (`path_byte_len`, `path_dir_end`, `path_file_start`, `path_ext_start`) and copy them verbatim.

The MPQ/DIR file handle interface (11 slots). The slot contracts are shared with the NGDP handle, whose slots carry behaviour-based names in [archive-system.md](archive-system.md#reader-backends): slot 1 returns the type tag (1 here, 2 for NGDP), slot 6 reports the writable flag (`is_writable` here, false for NGDP):

| Method | Notes |
|--------|-------|
| `Dtor(free_mem)` | |
| `GetLength()` | |
| `Read(buf, size)` | |
| `GetPosition()` | |
| `Seek(pos)` | absolute position |
| `Write(buf, size)` | |
| `IsWritable()` | returns `is_writable` |
| `GetNormalizedPath(out)` | full name of the open file as a path string |
| `GetOwnerSlot()` | slot of the reader that the file came from; null for a loose file |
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

## Functions

Client functions, build 5.0.15.96921. `archive` is the 64-bit handle value, not a pointer; 0 stands for all open archives where a function searches. Unnamed or unknown parameters are called `unknown_*`. The functions that hash names, decrypt tables and unpack sectors are not listed yet.

<!-- generated: functions:mpq-format -->
| Prototype | Purpose |
|---|---|
| `bool SFile_OpenArchive(const char * path, int32_t priority, uint32_t flags, uint64_t * out_archive)` | Opens an MPQ file, or a folder as an archive, from disk; returns an archive handle value. |
| `bool SFile_OpenArchiveView(uint64_t parent_archive, const char * sub_path, int32_t priority, uint64_t * out_archive)` | Opens a view of a folder inside an open archive; the view shares the parent's file and header. |
| `bool SFile_CreateArchiveByPath(const char * path, int32_t priority, uint32_t user_data_size, uint64_t * out_archive, const SFileCreateParams * params)` | Creates an archive file on disk, writes the user-data block if asked, and returns the handle value. |
| `bool SFile_CloseArchive(uint64_t archive)` | Closes an archive handle; the archive is freed when the last reference is gone. |
| `bool SFile_OpenArchiveBody(ArchiveHandle * archive, uint32_t flags, uint64_t * out_archive)` | Header search: steps through the file in 512-byte steps, skips a user-data block, checks the version 3 header digest, copies the header and, if asked, loads the tables. |
| `bool SFile_ValidateArchiveHeader(ArchiveHandle * archive, int64_t max_offset)` | Checks magic, header size per version and the order of the tables; turns version 2 into 1 and fills in the table sizes for versions 0 and 1. |
| `bool SFile_IsArchiveMPQ(uint64_t archive, bool * out_is_mpq)` | Tells a packed archive (1) from a folder opened as an archive (0). Always returns true. |
| `bool SFile_GetArchiveName(uint64_t archive, char * out_name, uint32_t out_size)` | Writes `path`, or `path#view` for a view, into a buffer. |
| `int32_t SFile_FindFileEntry(uint64_t archive, const char * name, const void * unknown_a3, uint32_t flags, uint64_t * out_archive, ArchiveHandle ** out_handle, int32_t * file_index, char * out_path, int64_t unknown_a9)` | The file search across archives: in one archive, in every open archive, or in the archives after a given one. |
| `int32_t SFile_FindFile(uint64_t archive, const char * name, uint32_t flags, uint64_t * out_archive)` | Short form of the file search: says whether and in which archive a file exists. |
| `bool SFile_CreateFile(uint64_t archive, const char * name, uint32_t size, uint32_t flags, void ** out_file)` | Creates a file in an archive (adds the name and a block entry) or on disk, and returns the open file. |
| `bool SFile_CloseFile(void * file)` | Closes a file opened in an archive or on disk; a null file is a success. |
| `bool SFile_ReadStream(void ** stream, void * buffer, int64_t offset, uint32_t size, uint32_t * out_read)` | Reads raw bytes of the archive file at a position; used by the header search. No table, key or codec is involved. |
| `bool SFile_OpenArchiveUserData(uint64_t archive, void ** out_file)` | Opens the user-data block of a packed archive as a file; in a folder or a view it opens the file `(user data)`. |
| `bool SFile_CreateArchiveUserData(uint64_t archive, uint32_t size, void ** out_file)` | Opens the reserved user-data block for writing; in a folder or a view it creates the file `(user data)`. |
| `bool SFile_OpenArchiveEnumerator(uint64_t archive, const char * sub_path, uint32_t flags, void ** out_enumerator)` | Creates and starts a file listing: plain (112 bytes) or sorted (144 bytes) for a packed archive, 128 bytes for a folder. |
| `int32_t SFileMpqEnum_GetNext(SFileMpqEnum * self, char * out_name, uint64_t out_size)` | Next entry of a plain listing of a packed archive, taken from the archive's name list, not from the hash table. |
| `int32_t SFileMpqSortedEnum_GetNext(SFileMpqSortedEnum * self, char * out_name, uint64_t out_size)` | Next entry of a sorted listing of a packed archive, from the enumerator's own sorted copy of the name list. |
| `int32_t SFileDirEnum_GetNext(SFileDirEnum * self, char * out_name, uint64_t out_size)` | Next entry of a listing of a folder; reads a folder on disk when the queue of files is empty. |
| `int32_t Vfs_MapStormErrorToResult(int32_t storm_error)` | Turns a Storm error into the result code that file and archive calls return, e.g. 2 and 111 to 537067531 (not found), 108 (no archive header) to 537067538. |
<!-- /generated: functions:mpq-format -->

<!-- generated: struct:SFileCreateParams -->
```c
struct SFileCreateParams {              // 32 bytes (0x20)
    /* +0x00 */ uint32_t         sector_size;      // sector size in bytes; the reader passes 0x4000
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ uint8_t          field_08;         // unknown; the reader passes 0
    /* +0x09 */ uint8_t          extended_header;  // non-zero: the archive gets format version 3 and a 208-byte header
    /* +0x0A */ uint8_t          _pad_A[2];
    /* +0x0C */ int32_t          raw_chunk_size;   // above 0: also format version 3; copied to raw_chunk_size of the header
    /* +0x10 */ uint8_t          field_10;         // unknown; 1 in the defaults and at the reader
    /* +0x11 */ uint8_t          _pad_11[7];
    /* +0x18 */ uint64_t         field_18;         // unknown; 0 in the defaults and at the reader
};
```
<!-- /generated: struct:SFileCreateParams -->

## Archive Enumeration

A listing is an object that is started once and then asked for the next entry until it returns 0. It is created for a sub-path and a set of flags: 1 = include subfolders, 2 = files, 4 = folders (2 or 4 is required), 8 = also files with a special block flag, `0x10` = sorted.

| Listing | Size | Source of the names |
|---|---|---|
| packed archive | 112 B | the archive's name list (array of 16-byte name entries at `+0x358` of the archive handle) |
| packed archive, sorted | 144 B | a sorted copy of that list |
| folder | 128 B | `FindFirstFile`/`FindNextFile`, with a queue of files and a queue of folders |

The listing of a packed archive therefore shows only files whose names are known; the hash table alone holds no names.

`GetNext` writes the name, without the sub-path, and returns:

| Result | Meaning |
|---|---|
| 0 | end |
| 1 | end, but the name list could not be loaded (inferred) |
| 2 | file |
| 3 | folder |
| 4 | file with a special block flag, only with flag 8 |
| 6 | the name does not fit into the buffer |

<!-- generated: struct:SFileMpqEnum -->
```c
struct SFileMpqEnum {                   // 112 bytes (0x70)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ ArchiveHandle *  archive;
    /* +0x10 */ uint32_t         flags;              // 1 subfolders, 2 files, 4 folders, 8 also files with a special block flag, 0x10 sorted
    /* +0x14 */ uint32_t         _pad_14;
    /* +0x18 */ char *           prefix;             // sub-path of the listing
    /* +0x20 */ uint64_t         prefix_len;         // cut from every name returned
    /* +0x28 */ uint64_t         prefix_cap_flags;
    /* +0x30 */ char             prefix_inline[16];  // inferred from the gap
    /* +0x40 */ uint8_t          list_loaded;        // result of loading the archive's name list
    /* +0x41 */ uint8_t          _pad_41[7];
    /* +0x48 */ void *           cursor;             // current 16-byte name entry
    /* +0x50 */ uint64_t         dir_bucket_count;   // set of folders
    /* +0x58 */ void **          dir_buckets;
    /* +0x60 */ uint64_t         dir_count;
    /* +0x68 */ uint64_t         field_68;           // unknown
};
```
<!-- /generated: struct:SFileMpqEnum -->

<!-- generated: struct:SFileMpqSortedEnum -->
```c
struct SFileMpqSortedEnum {             // 144 bytes (0x90)
    /* +0x00 */ SFileMpqEnum     base;
    /* +0x70 */ void *           entries;  // 16-byte entries: block index (4 bytes), gap, name pointer
    /* +0x78 */ uint64_t         entry_count;
    /* +0x80 */ uint64_t         entry_cap_flags;
    /* +0x88 */ void *           entry_cursor;
};
```
<!-- /generated: struct:SFileMpqSortedEnum -->

<!-- generated: struct:SFileDirEnum -->
```c
struct SFileDirEnum {                   // 128 bytes (0x80)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ ArchiveHandle *  archive;
    /* +0x10 */ uint32_t         flags;
    /* +0x14 */ uint32_t         _pad;
    /* +0x18 */ char *           prefix;
    /* +0x20 */ uint64_t         prefix_len;
    /* +0x28 */ uint64_t         prefix_cap_flags;
    /* +0x30 */ char             prefix_inline[16];
    /* +0x40 */ void **          file_blocks;  // queue of files: blocks of 8 strings, 40 bytes each
    /* +0x48 */ uint64_t         file_block_count;
    /* +0x50 */ uint64_t         file_first;
    /* +0x58 */ uint64_t         file_count;
    /* +0x60 */ void **          dir_blocks;   // queue of folders, same layout
    /* +0x68 */ uint64_t         dir_block_count;
    /* +0x70 */ uint64_t         dir_first;
    /* +0x78 */ uint64_t         dir_count;
};
```
<!-- /generated: struct:SFileDirEnum -->
