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

The Storm-internal representation of an opened archive is a 1048-byte (0x418) heap block. The part that mirrors the on-disk header is laid out as follows; the remainder is runtime bookkeeping, summarized after the struct.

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
    /* +0x0B8 */ uint8_t    _hdr_tail[0x60];         // remaining v3+ header bytes / work area
    // +0x118 .. +0x417: runtime state (see below)
};
```

Runtime state after the header copy:

| Offset | Content |
|--------|---------|
| `+0x118` | Current MPQ-magic scan position |
| `+0x120` | Data start position (`header_offset + archive_size64`) |
| `+0x128` / `+0x130` | File offset and size of the `MPQ\x1B` user-data block |
| `+0x138` | Sector size (default `0x4000`; `512 << block_size_shift`) |
| `+0x142` | Flag: hash/block table size mismatch |
| `+0x158` | Archive path (260-byte NUL-terminated buffer) |
| `+0x260` | Secondary name (inline string, 15 chars + NUL) |
| `+0x290` / `+0x298` | Pointers to the parsed BET/patch-info and HET structures |
| `+0x2A0` / `+0x2B8` | Block table and hash table dynamic arrays (pointer, count, capacity) |
| `+0x2D0` | Linked list of open file handles (guarded by a critical section at `+0x390`) |
| `+0x3F0` | Patch chain linked list (guarded by a critical section at `+0x3C8`) |
| `+0x410` | Reference count (interlocked increment/decrement) |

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

All VFS archive readers extend one abstract base (904 bytes). Fields that matter to a tool author:

| Field | Meaning |
|-------|---------|
| slot index | Index in the archive manager's slot table |
| `flags` (offset 16) | Serial number assigned by an interlocked increment at open time; tie-breaker in the priority sort |
| inner path | Archive-relative path for sub-archive views |
| archive path | Filesystem path of the archive itself |
| open flags 2 (offset 888) | Secondary open flags; bit 0 = writable archive |
| `priority` (offset 892) | Search order across archives; higher value = searched first |
| parent handle (offset 896) | Non-zero when this reader was opened as a sub-archive view inside a CASC/NGDP parent |

The MPQ directory reader extends the base by 40 bytes (944 bytes total): the Storm archive handle (offset 904), a state word (offset 912, bit 0 = disabled), the `is_mpq` byte (offset 916), and a small optional read buffer (default capacity 256 entries).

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

---

## Archive Enumeration

### MPQ Enumeration Pattern

Enumerating files inside a packed MPQ archive walks the hash table with an enumerator object (144 bytes) exposing: destructor, `Next`, `GetName`, `GetSize`, `Reset`. The archive enumeration routine creates the appropriate enumerator type based on whether the backend is MPQ or DIR.

### DIR Enumeration Pattern

Enumerating a loose-file directory uses a 128-byte enumerator wrapping `FindFirstFile`/`FindNextFile`. Besides the MPQ enumerator's operations (destructor, `Next`, `GetName`, `GetSize`) it adds `IsValid`, `GetType` and `GetFlags`, reflecting the richer metadata available from the Win32 filesystem APIs. The MPQ enumerator does not expose type or flag queries.
