# MPQ Archive Format (SC2)

StarCraft II uses the Storm/SFile MPQ library compiled directly into the game binary (not a separate DLL). One reader class (the MPQ directory reader) handles both packed MPQ archives and loose filesystem directories, distinguished at runtime by an `is_mpq` flag set after opening.

> Observed on S2C 5.0.15.96921. The rules for tables, names, keys, sectors and checksums below were tested with a small reader written from this text alone: it unpacked 12,268 files of 357 maps, mods and replays (format versions 0, 1 and 3), and all 11,371 CRC32 and 11,059 MD5 values of their `(attributes)` matched. Not covered by the test: the implode codec, LZMA, the hi-block table and compressed tables.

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

**Sector size:** `sector_size = 512 << sector_size_shift` (low byte of the field). Archives that the client creates use `0x4000` (16 KB), `sector_size_shift = 5`, with format version 3 and a `raw_chunk_size` of `0x4000`.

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

The hash table is a flat array of 16-byte entries mapping file names to blocks. Each entry holds two name hashes (A and B), a 16-bit locale, an 8-bit platform, a flags byte cleared on load, and a block index. The entry count is a power of two.

**Search.** Start at `HashString(name, 0) & (count - 1)` and step forward, wrapping, until an entry with block index `0xFFFFFFFF` (never used). An entry with both hashes equal and a block index other than `0xFFFFFFFE` (deleted) is a candidate. If its locale and platform equal those of the archive, it is the result. Otherwise it is kept if both are either equal or 0 (neutral), and the last one kept is the result. The locale and platform of an opened archive are 0, so in practice an entry with locale 0 and platform 0 is found.

Deleted entries exist only in memory: a table read from a file may hold only `0xFFFFFFFF` or an index below the block count.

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

Version 1+ archives can have a **hi-block table** at the 64-bit header offset `+0x20`: one 16-bit value per block, the bits 32 to 47 of the file offset. It is neither encrypted nor compressed.

### BET and HET Tables (v3+)

Version 3 archives can have two additional tables. The client reads them if the header version is 3 or later (2 is rewritten to 1), open flag `0x400` is set and `0x10` (writable) is clear. If one of them cannot be read it uses the classic tables. After loading classic tables with these flags it builds BET and HET in memory from them and from `(listfile)`.

Both tables start with a 12-byte header that is not encrypted. The data after it is encrypted (keys above) and compressed if `data_size` differs from the stored size minus 12. The header digests cover the whole stored table with these 12 bytes. When `raw_chunk_size` is above 0 the writer adds one MD5 per chunk behind each of the two tables; the loader does not read them.

<!-- generated: struct:MPQExtTableHeader -->
```c
struct MPQExtTableHeader {              // 12 bytes (0xC)
    /* +0x00 */ uint32_t         magic;      // 0x1A544542 ("BET\x1A") or 0x1A544548 ("HET\x1A")
    /* +0x04 */ uint32_t         version;    // written as 1; not checked on load
    /* +0x08 */ uint32_t         data_size;  // size of the table data after decompression, without this header
};
```
<!-- /generated: struct:MPQExtTableHeader -->

**HET** (hash entry table) is a compact index that replaces the classic hash table: it finds the file index for a name. Its offset is `het_table_offset` in the header. The data is the header below, one byte per slot (`slot_count` bytes), then the file index array, a bit array.

<!-- generated: struct:MPQHetHeader -->
```c
struct MPQHetHeader {                   // 32 bytes (0x20)
    /* +0x00 */ uint32_t         table_size;        // size of the HET data with this header
    /* +0x04 */ uint32_t         entry_count;       // number of files the table was made for
    /* +0x08 */ uint32_t         slot_count;        // number of slots; also the size of the name hash array in bytes
    /* +0x0C */ uint32_t         hash_bits;         // number of bits kept of the 64-bit name hash
    /* +0x10 */ uint32_t         index_bits_total;  // distance between two entries of the file index array, in bits
    /* +0x14 */ uint32_t         index_bits_extra;  // 0
    /* +0x18 */ uint32_t         index_bits;        // bits of one file index
    /* +0x1C */ uint32_t         index_array_size;  // size of the file index array in bytes
};
```
<!-- /generated: struct:MPQHetHeader -->

**BET** (block entry table) replaces the classic block table: it holds the block entries as bit fields. Its offset is `bet_table_offset`. The data is the header below, `flag_count` 32-bit block flags, the entries (`entry_bits * entry_count` bits, rounded up to bytes), then the name hashes (`name_hash_array_size` bytes).

<!-- generated: struct:MPQBetHeader -->
```c
struct MPQBetHeader {                   // 76 bytes (0x4C)
    /* +0x00 */ uint32_t         table_size;            // size of the BET data with this header
    /* +0x04 */ uint32_t         entry_count;
    /* +0x08 */ uint32_t         writer_flags;          // open flags of the archive that wrote the table; not used on load
    /* +0x0C */ uint32_t         entry_bits;            // size of one entry in bits
    /* +0x10 */ uint32_t         offset_pos;            // bit position of the file offset in an entry
    /* +0x14 */ uint32_t         file_size_pos;
    /* +0x18 */ uint32_t         compressed_size_pos;
    /* +0x1C */ uint32_t         flag_index_pos;
    /* +0x20 */ uint32_t         unused_pos;
    /* +0x24 */ uint32_t         offset_bits;           // width of the file offset in bits
    /* +0x28 */ uint32_t         file_size_bits;
    /* +0x2C */ uint32_t         compressed_size_bits;
    /* +0x30 */ uint32_t         flag_index_bits;       // 0 when all files have the same flags
    /* +0x34 */ uint32_t         unused_bits;           // 0
    /* +0x38 */ uint32_t         name_hash_bits_total;  // distance between two name hashes, in bits
    /* +0x3C */ uint32_t         name_hash_bits_extra;  // 0
    /* +0x40 */ uint32_t         name_hash_bits;        // bits of one name hash
    /* +0x44 */ uint32_t         name_hash_array_size;  // size of the name hash array in bytes
    /* +0x48 */ uint32_t         flag_count;            // number of different block flags in the flag list
};
```
<!-- /generated: struct:MPQBetHeader -->

Bit arrays start with the lowest bit of byte 0. Entry `i` starts at bit `i * entry_bits`; the four fields lie at their `_pos` with their `_bits`. The flag field is an index into the flag list; if the list has one value, that value is used and no index is read.

**Search.**
1. Name in lower case with `\` instead of `/`; `h` = Jenkins lookup3 (`hashlittle2`) with the start values `pc = 2`, `pb = 1`, as `pc | pb << 32`.
2. `h = (h & ((1 << hash_bits) - 1)) | (1 << (hash_bits - 1))` (all 64 bits are kept when `hash_bits` is 64).
3. `slot = h % slot_count`, `top = h >> (hash_bits - 8)`, `rest = h` without its top 8 bits.
4. A slot byte of 0 ends the search without a result. If the byte equals `top`, read the file index `n` at bit `slot * index_bits_total` of the index array and the name hash at bit `n * name_hash_bits_total` of the BET hashes. If it equals `rest`, `n` is the result.
5. Otherwise go to the next slot, wrapping, until all were tried.

---

## Name Hashes and Encryption

**Crypt table.** 1280 32-bit values: `seed = 0x00100001`; for each `i` in 0..255 and `j` in 0..4: `seed = (seed * 125 + 3) % 0x2AAAAB`, `high = seed & 0xFFFF`, the same step again, `low = seed & 0xFFFF`, `table[j * 256 + i] = (high << 16) | low`.

**`HashString(name, type)`.** `a = 0x7FED7FED`, `b = 0xEEEEEEEE`; for each character `c`, in upper case and with `/` as `\`: `a = table[type * 256 + c] ^ (a + b)`, `b = c + a + b * 33 + 3`. The result is `a`.

| type | use |
|---|---|
| 0 | start position in the hash table |
| 1 | `name_hash_a` |
| 2 | `name_hash_b` |
| 3 | encryption key |

**Decryption**, for each whole 32-bit word (bytes after the last whole word stay as they are): start with `s = 0xEEEEEEEE`; `s += table[0x400 + (key & 0xFF)]`, `plain = word ^ (key + s)`, `s = plain + s * 33 + 3`, `key = ((~key << 21) + 0x11111111) | (key >> 11)`.

**Table keys.** The hash table and the HET table use `HashString("(hash table)", 3)` = `0xC3AF3770`, the block table and the BET table use `HashString("(block table)", 3)` = `0xEC83B3A3`. The hi-block table is not encrypted.

**Compressed tables.** The stored size of the hash table is the distance from the hash table to the block table; that of the block table is the distance from the block table to the hi-block table or, without one, to the end of the archive. If it differs from 16 bytes per entry, the table is compressed: decrypt first, then unpack as in *Compression*. The size fields of the version 3 header are not used for this.

**Digests.** If `raw_chunk_size` is above 0, the client compares the MD5 of each stored table (encrypted and compressed, as in the file) with the header and refuses the table on a difference. Without a raw chunk size it does not compare them.

---

## File Data

**Block flags**

| Flag | Meaning |
|---|---|
| `0x00000100` | imploded (PKWARE), no codec byte |
| `0x00000200` | compressed, each sector starts with a codec byte |
| `0x00010000` | encrypted; the client tests the mask `0xF0000` |
| `0x00020000` | the key depends on the position and size of the file |
| `0x00100000` | patch file (inferred); files with a flag of the mask `0xF00000` are read another way, not described here |
| `0x01000000` | single unit: one block instead of sectors |
| `0x02000000` | delete marker: the file counts as not found |
| `0x04000000` | written for files with sector checksums; the reader looks at the sector table instead |
| `0x80000000` | the entry is in use; needed for every file |

A file without `0x100` and `0x200` is stored as it is. The client opens such a file only if both sizes are equal or another flag of the mask `0x1FFF00` is set. The key is made only in the reader for compressed files, so the encryption flags have no effect on a file that is not compressed.

**File key.** `HashString(name, 3)` of the part of the name after the last slash. With flag `0x20000`: `key = (key + file_offset - header_position) ^ file_size`, with 32-bit values, where `file_offset` is the value of the block table and `header_position` the position of the MPQ header in the file (0 without a user-data block). The usual descriptions of MPQ do not have this subtraction. It is in the client's code, and it only matters for archives with a user-data block; no such archive with this flag was at hand to test it.

**Sectors.** A file has `n = (file_size - 1) / sector_size + 1` sectors. The stored data starts with a table of 32-bit offsets, counted from the start of the stored data. The client always reads `n + 2` values and decrypts them with `key - 1`. Offset `i` and `i + 1` limit sector `i`. The offsets must rise and must not exceed the compressed size. Each sector is decrypted on its own with `key + i`; then it is unpacked. All sectors but the last unpack to `sector_size` bytes; a sector that is already that long is copied.

A single-unit file has no table: its stored data is one sector as long as the file, with the key `key + 0`.

**Sector checksums.** If the first offset is at least `4 * n + 8`, the table has one more offset, and the bytes from offset `n` to offset `n + 1` hold the checksums: one 32-bit value per sector, compressed if shorter than `4 * n`, not encrypted. An empty range means that there are none. A value is the Adler-32 of the stored sector after decryption, calculated with the start value 0; a result of 0 is written as `0xFFFFFFFF`, and a stored 0 means "not checked". The client stores values only for sectors that are not packed with zlib or bzip2 alone.

**Compression.** If the stored size equals the unpacked size, the data is copied. Otherwise the first byte names the codec:

| Byte | Codec |
|---|---|
| `0x02` | zlib |
| `0x08` | PKWARE implode |
| `0x10` | bzip2 |
| `0x12` | LZMA; can be read, not written |
| `0x20` | sparse |
| `0x22` | zlib, then sparse |
| `0x30` | bzip2, then sparse |

The byte is compared as a whole, it is not a set of flags. Every other value is an error, also the Huffman and ADPCM codecs of older MPQ files (`0x01`, `0x40`, `0x80`).

**Sparse codec.** The unpacked size as a 32-bit big-endian value, then commands: a byte with bit 7 set is followed by `(byte & 0x7F) + 1` bytes to copy; a byte without it stands for `(byte & 0x7F) + 3` zeros.

**Raw chunk digests.** If `raw_chunk_size` is above 0, the stored data of every file (without a flag of the mask `0xF00000`) is followed by one MD5 per `raw_chunk_size` bytes, the last chunk being shorter. They are not part of the compressed size. The digests are made from the stored bytes and are checked on every read.

---

## Internal Files

**`(listfile)`**: one name per line, ended by CR, LF or CR LF. The client drops a last line that has no end. `(listfile)`, `(attributes)`, `(signature)` and `(patch_metadata)` are known without it.

**`(attributes)`** starts with this header:

<!-- generated: struct:MPQAttributesHeader -->
```c
struct MPQAttributesHeader {            // 8 bytes (0x8)
    /* +0x00 */ uint32_t         version;  // written as 100; not checked on load
    /* +0x04 */ uint32_t         flags;    // 1 CRC32, 2 file time, 4 MD5, 8 delta bits
};
```
<!-- /generated: struct:MPQAttributesHeader -->

The parts named by the flags follow in this order, each with one value per block:

| Flag | Part | Size |
|---|---|---|
| 1 | CRC32 of the unpacked file | 4 bytes |
| 2 | file time | 8 bytes |
| 4 | MD5 of the unpacked file | 16 bytes |
| 8 | delta bit | 1 bit, the highest bit of a byte first, `(n + 6) / 8` bytes in all; 4 bytes per block are accepted too |

The version is written as 100 and is not checked. 0 stands for a missing value. The client computes CRC32 and MD5 for the files that it writes.

---

## SC2-Specific Divergences

Behaviour worth noting in SC2's embedded Storm library:

1. **Header validation fills in table sizes for v0 and v1.** For versions 0 and 1 the validation step writes the hash, block and hi-block table sizes in bytes at `+0x08C`, `+0x094` and `+0x09C`, and clears the raw chunk size at `+0x0B4`, so these versions have no digests. Longer headers keep the values read from the file.

2. **Format version 2 is silently rewritten to 1.** When header validation encounters `hdr_format_version == 2`, it writes `1` back to `hdr_format_version` in-place and handles the archive as version 1.

3. **Last-error is per-thread (TLS).**

---

## Archive Handle Internals

The Storm-internal representation of an opened archive is a 1048-byte (0x418) heap block. The block is zero-allocated; the part that mirrors the on-disk header is followed by runtime bookkeeping (scan state, tables, linked lists, locks and a reference count).

<!-- generated: struct:ArchiveHandle -->
```c
struct ArchiveHandle {                  // 1048 bytes (0x418)
    /* +0x000 */ char             cs_main[40];             // main lock of the handle; held by the table loader
    /* +0x028 */ uint64_t         handle_id;               // opaque handle value; its low 10 bits index the handle table
    /* +0x030 */ void *           file_stream;             // file stream object; absent for a folder archive
    /* +0x038 */ uint32_t         priority;                // search priority, from the open call
    /* +0x03C */ uint32_t         serial;                  // counter value assigned at open
    /* +0x040 */ uint64_t         parent_handle_id;        // for a view of a sub-path: handle of the containing archive, whose tables it uses; 0 otherwise
    /* +0x048 */ uint32_t         hdr_magic;               // 0x1A51504D ("MPQ\x1A")
    /* +0x04C */ uint32_t         hdr_size;                // header size in bytes
    /* +0x050 */ uint32_t         hdr_archive_size32;      // 32-bit archive size, used by versions 0-1
    /* +0x054 */ uint16_t         hdr_format_version;      // format version; 2 is rewritten to 1; 3 and later need a header of 208 bytes or more
    /* +0x056 */ uint16_t         hdr_block_size_shift;    // sector size = 512 << low byte
    /* +0x058 */ uint32_t         hdr_hash_table_pos;      // low 32 bits of the hash table offset
    /* +0x05C */ uint32_t         hdr_block_table_pos;     // low 32 bits of the block table offset
    /* +0x060 */ uint32_t         hdr_hash_table_count;    // hash table entry count (16-byte entries)
    /* +0x064 */ uint32_t         hdr_block_table_count;   // block table entry count (16-byte entries in the file)
    /* +0x068 */ uint64_t         hdr_hi_block_table_pos;  // 64-bit hi-block table offset, 0 if absent; zeroed for version 0
    /* +0x070 */ uint16_t         hdr_hash_table_pos_hi;   // high 16 bits of the hash table offset; zeroed for version 0
    /* +0x072 */ uint16_t         hdr_block_table_pos_hi;  // high 16 bits of the block table offset; zeroed for version 0
    /* +0x074 */ uint64_t         hdr_archive_size64;      // 64-bit archive size; computed for versions 0 and 1
    /* +0x07C */ uint64_t         hdr_bet_table_pos;       // BET table offset (version 3 and later)
    /* +0x084 */ uint64_t         hdr_het_table_pos;       // HET table offset (version 3 and later)
    /* +0x08C */ uint64_t         hash_table_size;         // hash table size in bytes; computed for versions 0-1, read from the header for 3 and later
    /* +0x094 */ uint64_t         block_table_size;        // block table size in bytes; computed for versions 0-1, read from the header for 3 and later
    /* +0x09C */ uint64_t         hi_block_table_size;     // hi-block table size in bytes; 2 per block entry, computed for versions 0-1
    /* +0x0A4 */ uint32_t         hdr_het_table_size;      // HET table size in bytes, from the header
    /* +0x0A8 */ uint32_t         _pad_A8;
    /* +0x0AC */ uint32_t         hdr_bet_table_size;      // BET table size in bytes, from the header
    /* +0x0B0 */ uint32_t         _pad_B0;
    /* +0x0B4 */ int32_t          hdr_raw_chunk_size;      // raw chunk size from the header; above 0 the table digests are checked and every stored file is followed by one MD5 per chunk
    /* +0x0B8 */ char             _hdr_tail[96];           // rest of the version 3 header, including the MD5 digests of the block, hash, hi-block, BET and HET tables
    /* +0x118 */ uint64_t         header_scan_offset;      // file position where the header search is looking; steps by 512
    /* +0x120 */ uint64_t         archive_end_pos;         // file position where the archive ends: header position plus archive size
    /* +0x128 */ uint64_t         userdata_offset;         // file position of the user data itself, 12 bytes past the user-data block start
    /* +0x130 */ uint32_t         userdata_size;           // second field of the user-data block header (user data size)
    /* +0x134 */ uint32_t         open_flags;              // flags passed to the archive-open call
    /* +0x138 */ uint32_t         sector_size;             // sector size in bytes; 0x4000 until a header is read, then 512 << shift
    /* +0x13C */ uint32_t         _pad_13C;
    /* +0x140 */ uint8_t          compress_tables;         // 1: a table of the archive was stored compressed; tables are then written compressed too
    /* +0x141 */ uint8_t          extended_header;         // from the create parameters: write format version 3
    /* +0x142 */ uint16_t         _pad_142;
    /* +0x144 */ int32_t          create_raw_chunk_size;   // from the create parameters; copied to the raw chunk size of the header
    /* +0x148 */ uint8_t          trim_on_close;           // 1 (default): the file is cut or grown to its archive size after changes are written
    /* +0x149 */ char             _pad_149[7];
    /* +0x150 */ uint64_t         min_file_size;           // smallest file size when trimming
    /* +0x158 */ char             path_buf[260];           // NUL-terminated archive path
    /* +0x25C */ uint32_t         _pad_25C;
    /* +0x260 */ char *           name_ptr;                // sub-path string of an archive view; points to the inline buffer or the heap
    /* +0x268 */ uint64_t         name_len;
    /* +0x270 */ uint64_t         name_cap_flags;
    /* +0x278 */ char             name_inline[16];         // inline buffer of the sub-path string (15 characters and NUL)
    /* +0x288 */ uint32_t         attribute_parts;         // parts found in (attributes): 1 CRC32, 2 file time, 4 MD5, 8 delta bits
    /* +0x28C */ uint32_t         _pad_28C;
    /* +0x290 */ SFileBetTable *  bet_table;               // BET table, read from the file or built from the classic tables
    /* +0x298 */ SFileHetTable *  het_table;               // HET table; when present and the hash table is empty, names are looked up here
    /* +0x2A0 */ SFileFileEntry * file_entries;            // one 58-byte entry per block; the 16-byte block table is widened on load
    /* +0x2A8 */ uint64_t         file_entry_count;        // number of file entries
    /* +0x2B0 */ uint64_t         file_entry_cap_flags;
    /* +0x2B8 */ MPQHashEntry *   hash_table_data;         // classic hash table, 16 bytes per entry
    /* +0x2C0 */ uint64_t         hash_table_count;
    /* +0x2C8 */ uint64_t         hash_table_cap_flags;
    /* +0x2D0 */ void *           tree_2D0_root;           // root of a binary tree that is emptied when the tables are reset; no code that fills it was found
    /* +0x2D8 */ void *           tree_2D0_first;          // first node of the tree, or its own head
    /* +0x2E0 */ void *           tree_2D0_last;           // last node of the tree, or its own head
    /* +0x2E8 */ uint64_t         tree_2D0_count;          // number of nodes
    /* +0x2F0 */ uint8_t          tables_modified;         // 1 after empty tables are created in memory; 0 after tables are loaded from the file
    /* +0x2F1 */ char             _pad_2F1[7];
    /* +0x2F8 */ char             unk_array2[24];          // growable array (pointer, count, capacity) (unverified)
    /* +0x310 */ uint8_t          tables_loaded;           // 1 once the file tables are loaded
    /* +0x311 */ char             _pad_311;
    /* +0x312 */ uint16_t         locale;                  // locale used to match and write hash entries; 0 = neutral, no code that sets another value was found
    /* +0x314 */ uint8_t          platform;                // platform used to match and write hash entries; 0 = neutral
    /* +0x315 */ char             _pad_315[3];
    /* +0x318 */ uint32_t         new_file_attributes;     // attributes computed for new files: 1 CRC32, 4 MD5; 5 by default
    /* +0x31C */ char             _pad_31C[4];
    /* +0x320 */ char             codec_list[24];          // growable array of 16-bit values: codecs tried for new files, the codec byte is the low byte; zlib (2) by default
    /* +0x338 */ void *           user_ptr;                // pointer of the owner; the archive reader stores its reader slot here
    /* +0x340 */ void *           close_callback;          // set when the archive becomes writable; writes the changes when the last reference goes
    /* +0x348 */ int32_t          disable_count;           // above 0 the archive is left out of searches
    /* +0x34C */ uint32_t         _pad_34C;
    /* +0x350 */ SFileNameList *  name_list;               // lines of (listfile)
    /* +0x358 */ char             name_entries[24];        // growable array of 16-byte entries: name pointer, block index (-1 = internal file), gap
    /* +0x370 */ uint8_t          names_complete;          // 1 if every file of the archive has a name in the list
    /* +0x371 */ char             _pad_371[3];
    /* +0x374 */ int32_t          name_list_users;         // number of users of the name list; it is emptied when none is left
    /* +0x378 */ uint64_t         _pad_378;
    /* +0x380 */ void *           unk_380_ptr;
    /* +0x388 */ uint8_t          _pad_388;
    /* +0x389 */ char             _pad_389[7];
    /* +0x390 */ char             cs_files[40];            // 40-byte lock; only its creation and deletion were found (unverified)
    /* +0x3B8 */ int64_t          next_write_pos;          // next free write position; -1 until computed
    /* +0x3C0 */ int64_t          reserved_size;           // bytes promised to files that are being created
    /* +0x3C8 */ char             cs_space[40];            // lock of the free-space functions
    /* +0x3F0 */ void *           free_space_root;         // root of a binary tree of unused gaps in the file, ordered by size; a node holds the size and the block index
    /* +0x3F8 */ void *           free_space_first;        // smallest gap, or the head of the tree
    /* +0x400 */ void *           free_space_last;         // largest gap, or the head of the tree
    /* +0x408 */ uint64_t         free_space_count;        // number of gaps
    /* +0x410 */ int32_t          ref_count;               // reference count, changed with interlocked operations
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

This indexes into a global 1024-entry handle table. The whole value is `slot | serial << 10 | priority << 48`. A search over all archives goes through the handles from the highest to the lowest value: higher priority first, then the archive opened later. A priority of `0x10000` or more gives no valid handle.

### Archive Serial Numbering

Each opened archive receives a unique `serial` value at `+0x03C` from a global counter. It decides between archives of the same priority: the one opened later is searched first.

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

It then runs the MPQ check (setting `is_mpq`), stores its reader slot in the archive (`user_ptr`, used to get from an archive back to its reader), and asks for CRC32 and MD5 in `(attributes)` for new files (value 5).

Flags of the Storm open call:

| Flag | Meaning |
|---|---|
| `0x10` | writable; HET and BET are not used |
| `0x40` | keep the MD5 values of `(attributes)` when BET is used |
| `0x80` | keep the CRC32 values when BET is used |
| `0x200` | one more bit per file in the BET table in memory, meaning unknown |
| `0x400` | use or build HET and BET |
| `0x800` | load the tables at once instead of at the first search |
| `0x1000` | keep the delta bits when BET is used |

The archive reader opens with `0x400`, normally also with `0x40`, `0x80`, `0x200`, `0x800` and `0x1000`, and with `0x10` for a writable archive.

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
| `GetSizeInfo(which)` | 0 = size of the file, 1 = not explained |
| `GetContentKey(out)` | MD5 of the file from `(attributes)`, or zeros |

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

Client functions, build 5.0.15.96921. `archive` is the 64-bit handle value, not a pointer; 0 stands for all open archives where a function searches. The names after `System_Mopaq::` and `System_SComp::` in the client's own error messages (`SectorReadHandler`, `MD5VerifyData`, `Decompress`) are used here as well.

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
| `int32_t SFile_FindFileEntry(uint64_t archive, const char * name, const uint8_t * required_md5, uint32_t flags, uint64_t * out_archive, ArchiveHandle ** out_handle, int32_t * file_index, char * out_path, int64_t required_compressed_size)` | The file search across archives: in one archive, in every open archive, or in the archives after a given one. A file only counts if it has the required MD5 (zeros = any) and the required compressed size (-1 = any). |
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
| `uint32_t SFile_HashString(const char * name, int32_t type)` | Classic name hash. `type`: 0 = position in the hash table, 1 and 2 = the two stored hashes, 3 = key. |
| `uint64_t SFile_HashName(const char * name)` | Both stored name hashes as one 64-bit value: hash A low, hash B high. |
| `uint64_t SFile_HashName64(const char * name)` | 64-bit name hash of the HET and BET tables: the name in lower case with backslashes, then Jenkins lookup3 (hashlittle2) with the start values 1 and 2. |
| `int32_t SFile_FindHashEntry(ArchiveHandle * archive, const char * name, bool allow_neutral)` | Searches the classic hash table for a name with the locale and platform of the archive; returns the hash table index or -1. |
| `int32_t SFile_FindHetEntry(const SFileHetTable * het, const uint64_t * name_hash, const SFileBetTable * bet)` | Searches the HET table for a 64-bit name hash and confirms the hit with the rest of the hash in the BET table; returns the file index or -1. |
| `int32_t SFile_FindFileInArchive(ArchiveHandle * archive, const char * name, const uint64_t * name_hash, const uint8_t * required_md5, int32_t unused_index, int64_t required_compressed_size, char flags, SFileSearchResult * result)` | The search in one archive or folder: 0 = not found, 1 = in the archive, 2 = in the folder on disk, 3 = on disk instead of the archive, 4 = the entry is a delete marker. |
| `SFileFileEntry * SFile_GetFileEntry(ArchiveHandle * archive, SFileFileEntry * out, uint32_t file_index)` | Copies a file entry out of the block table, or puts it together from the bit fields of the BET table. |
| `ArchiveHandle * SFile_GetArchivePtr(uint64_t archive, bool add_reference)` | Turns a handle value into the archive object; null if the handle is stale. |
| `bool SFile_RegisterArchive(void * handle_table, ArchiveHandle * archive, int32_t * out_slot)` | Takes a free slot of the 1024-entry handle table and makes the handle value from slot, serial number and priority. |
| `int64_t SFile_ListArchives(uint64_t * out_archives, int64_t max_count)` | Lists all open archives in search order: descending handle value, that is by priority, then the one opened later. |
| `bool SFile_LoadTables(ArchiveHandle * archive)` | Loads HET and BET, or the hash, block and extended block tables, and then the attributes. |
| `bool SFile_ReadEncryptedTable(ArchiveHandle * archive, void * out, void * scratch, uint32_t stored_size, uint32_t size, int64_t offset, uint32_t key, const uint8_t * md5)` | Reads the hash or block table: checks the digest, decrypts, and unpacks if the stored size differs from the real size. |
| `bool SFile_ReadChecked(ArchiveHandle * archive, void * out, int64_t offset, uint32_t size, const uint8_t * md5)` | Reads a stored table and compares its MD5, as stored in the file; without a raw chunk size nothing is compared. |
| `void SFile_DecryptBlock(void * data, uint32_t size, uint32_t key)` | Decrypts whole 32-bit words in place; one to three bytes at the end stay as they are. |
| `bool SFile_LoadAttributes(ArchiveHandle * archive)` | Reads the file `(attributes)` and copies CRC32, time, MD5 and delta bits into the file entries. A missing file is a success. |
| `void SFile_ReadBits(const SFileBitArray * array, uint32_t bit_offset, uint32_t bit_count, void * out, uint32_t out_size)` | Copies a bit field to whole bytes; the lowest bit comes first. Bytes of the output beyond the field are not touched. |
| `uint8_t * SFile_Md5(uint8_t * out_md5, const void * data, uint32_t size)` | MD5 of a buffer, used for the header, the tables and the raw chunks. |
| `bool SFile_AcquireNameList(ArchiveHandle * archive)` | Loads the name list of an archive from `(listfile)` and gives every name its file index; false if the archive has files without a name. |
| `void SFile_MatchNamesToEntries(ArchiveHandle * archive)` | Looks up every name of `(listfile)` in the classic hash table and notes whether all entries got a name. |
| `void SFile_ParseNameList(SFileNameList * list, char * text, int64_t size)` | Splits the text of `(listfile)` into lines. CR, LF and CR LF end a line; a last line without an end is lost. |
| `int32_t SFile_OpenFileEx(uint64_t archive, const char * name, const uint8_t * required_md5, uint32_t flags, void ** out_file, int32_t * file_index, int64_t required_compressed_size)` | Finds a file and opens it: 1 = in an archive, 2 = on disk, 0 = failed. |
| `int32_t SFile_OpenFile(uint64_t archive, const char * name, uint32_t flags, void ** out_file)` | Opens a file by name; short form without conditions. |
| `void SFile_OpenArchivedFile(const char * name, uint64_t archive, ArchiveHandle * archive_ptr, const SFileFileEntry * entry, int32_t file_index, uint32_t flags, void ** out_file)` | Builds the open file for an entry; adds the check of the raw chunk digests when the archive has them. |
| `bool SFile_ReadFile(void ** file, void * buffer, uint32_t size, uint32_t * out_read)` | Reads from the current position of an open file and moves it; sets error 38 at the end of the file. |
| `int64_t SFile_SetFilePointer(void ** file, int64_t distance, int32_t method)` | Moves the position of an open file: method 0 from the start, 1 from the position, 2 from the end; returns the new position. |
| `int64_t SFile_GetFileSize(void ** file)` | Size of an open file, or -1. |
| `SectorReadHandler * SectorReadHandler_Ctor(SectorReadHandler * self, void ** file, uint32_t * sector_table, bool allocate_table)` | Prepares reading of a compressed file: sector size, file key, codec, and a one-sector table for a single-unit file. |
| `bool SectorReadHandler_InitSectorTable(SectorReadHandler * self)` | Reads the sector offset table, decrypts it with the file key minus 1 and checks that the offsets rise and stay inside the stored file. |
| `bool SectorReadHandler_InitChecksumTable(SectorReadHandler * self)` | Reads and unpacks the sector checksums if the sector table has room for one more offset; true if there are none. |
| `bool SectorReadHandler_ReadData(SectorReadHandler * self, void * out, int64_t offset, const uint32_t * size)` | Reads any range of the unpacked file; whole sectors go straight to the buffer, the rest through a one-sector cache. |
| `bool SectorReadHandler_ReadSectors(SectorReadHandler * self, void * out, const SFileSectorRange * range)` | Reads whole sectors in one piece to the end of the buffer and unpacks them one by one to its start. |
| `bool SectorReadHandler_DecryptSector(SectorReadHandler * self, void * stored, void * out, uint32_t stored_size, uint32_t size, uint32_t sector)` | Sector function without checksums: decrypts a sector with the file key plus its number, then unpacks it. |
| `bool SectorReadHandler_DecryptCheckedSector(SectorReadHandler * self, void * stored, void * out, uint32_t stored_size, uint32_t size, uint32_t sector)` | Sector function with checksums: decrypts, compares the checksum, then unpacks; a stored checksum of 0 means none. |
| `bool SComp_Decompress(void * out, uint32_t * io_size, const void * in, uint32_t size)` | Unpacks a block: the first byte names the codec. A block of full size is copied as it is. |
| `bool SComp_DecompressSparse(void * out, uint32_t * out_size, const uint8_t * in, uint32_t size)` | Unpacks the sparse codec: runs of zeros and copied bytes, after a big-endian size. |
| `bool SComp_DecompressImplode(void * out, uint32_t * io_size, const void * in, uint32_t size)` | Unpacks a sector of a file with block flag 0x100 (PKWARE implode): no codec byte, a sector of full size is copied. |
| `bool MD5VerifyData_ValidateRead(MD5VerifyData * self, int32_t read_kind, int64_t offset)` | Checks a finished read against the raw chunk digests; reads the digests on first use from behind the stored file. |
| `bool MD5VerifyData_ValidateBlocks(MD5VerifyData * self, const void * data, int64_t offset, int64_t size)` | Checks several whole chunks against their digests. |
| `bool MD5VerifyData_ValidateBlock(MD5VerifyData * self, const void * data, int32_t chunk, uint32_t size, bool * out_repaired)` | Checks one chunk against its digest; the last chunk of a file may be shorter. |
| `bool SComp_Compress(void * out, uint32_t * io_size, bool * out_needs_checksum, const void * in, uint32_t size, uint32_t codec_count, const uint8_t * codecs)` | Tries a list of codecs, keeps the smallest result and puts its codec byte in front; LZMA cannot be written. |
| `bool SFile_WriteBetTable(ArchiveHandle * archive)` | Writes the BET table: header, flag list, entries, name hashes; then packed, encrypted and followed by its chunk digests. |
| `bool SFile_WriteHetTable(ArchiveHandle * archive)` | Writes the HET table: header, name hash array, file index array; then as for the BET table. |
| `bool SFile_WriteAttributes(ArchiveHandle * archive, bool ok_so_far)` | Writes the file `(attributes)`, version 100, with the parts that at least one file uses. |
<!-- /generated: functions:mpq-format -->

<!-- generated: struct:SFileCreateParams -->
```c
struct SFileCreateParams {              // 32 bytes (0x20)
    /* +0x00 */ uint32_t         sector_size;      // sector size in bytes; the reader passes 0x4000
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ uint8_t          compress_tables;  // non-zero: hash, block, HET and BET tables are stored zlib compressed; the reader passes 0
    /* +0x09 */ uint8_t          extended_header;  // non-zero: the archive gets format version 3 and a 208-byte header
    /* +0x0A */ uint8_t          _pad_A[2];
    /* +0x0C */ int32_t          raw_chunk_size;   // above 0: also format version 3; copied to raw_chunk_size of the header
    /* +0x10 */ uint8_t          trim_on_close;    // non-zero: the file is set to its archive size after writing; 1 in the defaults and at the reader
    /* +0x11 */ uint8_t          _pad_11[7];
    /* +0x18 */ uint64_t         min_file_size;    // smallest file size when trimming; 0 in the defaults and at the reader
};
```
<!-- /generated: struct:SFileCreateParams -->

<!-- generated: struct:SFileFileEntry -->
```c
struct SFileFileEntry {                 // 58 bytes (0x3A)
    /* +0x00 */ uint64_t         file_offset;  // from the archive header
    /* +0x08 */ uint64_t         compressed_size;
    /* +0x10 */ uint64_t         file_size;
    /* +0x18 */ uint32_t         flags;
    /* +0x1C */ uint64_t         file_time;    // from (attributes)
    /* +0x24 */ uint32_t         crc32;        // from (attributes); 0 = none
    /* +0x28 */ uint8_t          md5[16];      // from (attributes); all zero = none
    /* +0x38 */ uint8_t          field_38;     // unknown; cleared on load
    /* +0x39 */ uint8_t          is_delta;     // delta bit from (attributes)
};
```
<!-- /generated: struct:SFileFileEntry -->

<!-- generated: struct:SFileBitArray -->
```c
struct SFileBitArray {                  // 16 bytes (0x10)
    /* +0x00 */ uint8_t *        data;  // bit 0 is the lowest bit of byte 0
    /* +0x08 */ uint32_t         bit_count;
    /* +0x0C */ uint32_t         _pad;
};
```
<!-- /generated: struct:SFileBitArray -->

<!-- generated: struct:SFileHetTable -->
```c
struct SFileHetTable {                  // 64 bytes (0x40)
    /* +0x00 */ uint32_t         index_bits_total;
    /* +0x04 */ uint32_t         index_bits_extra;
    /* +0x08 */ uint32_t         index_bits;
    /* +0x0C */ uint32_t         _pad_C;
    /* +0x10 */ uint8_t *        name_hashes;  // top 8 bits of the name hash per slot; 0 = never used
    /* +0x18 */ SFileBitArray *  file_indexes;
    /* +0x20 */ uint32_t         entry_count;
    /* +0x24 */ uint32_t         slot_count;
    /* +0x28 */ uint32_t         hash_bits;
    /* +0x2C */ uint32_t         _pad_2C;
    /* +0x30 */ uint64_t         and_mask;     // low hash_bits bits set
    /* +0x38 */ uint64_t         or_mask;      // highest of these bits set
};
```
<!-- /generated: struct:SFileHetTable -->

<!-- generated: struct:SFileBetTable -->
```c
struct SFileBetTable {                  // 232 bytes (0xE8)
    /* +0x00 */ uint32_t *       flag_list;         // different block flags
    /* +0x08 */ uint64_t         flag_count;
    /* +0x10 */ uint64_t         flag_cap_flags;
    /* +0x18 */ uint32_t         entry_bits;        // this and the next ten as in the header of the table
    /* +0x1C */ uint32_t         offset_pos;
    /* +0x20 */ uint32_t         file_size_pos;
    /* +0x24 */ uint32_t         compressed_size_pos;
    /* +0x28 */ uint32_t         flag_index_pos;
    /* +0x2C */ uint32_t         unused_pos;
    /* +0x30 */ uint32_t         offset_bits;
    /* +0x34 */ uint32_t         file_size_bits;
    /* +0x38 */ uint32_t         compressed_size_bits;
    /* +0x3C */ uint32_t         flag_index_bits;
    /* +0x40 */ uint32_t         unused_bits;
    /* +0x44 */ uint32_t         name_hash_bits_total;
    /* +0x48 */ uint32_t         name_hash_bits_extra;
    /* +0x4C */ uint32_t         name_hash_bits;
    /* +0x50 */ uint32_t         extra_bits_total;  // one more bit per file, only with open flag 0x200; meaning unknown
    /* +0x54 */ uint32_t         extra_bit_pos;
    /* +0x58 */ uint32_t         extra_bits;
    /* +0x5C */ uint32_t         _pad_5C;
    /* +0x60 */ SFileBitArray *  extra_array;
    /* +0x68 */ SFileBitArray *  name_hash_array;
    /* +0x70 */ SFileBitArray *  entries;
    /* +0x78 */ uint32_t         entry_count;
    /* +0x7C */ uint32_t         _pad_7C;
    /* +0x80 */ uint8_t          field_80[24];      // cleared by the constructor
    /* +0x98 */ uint32_t *       crc32_list;        // with open flag 0x80
    /* +0xA0 */ uint64_t         crc32_count;
    /* +0xA8 */ uint64_t         crc32_cap_flags;
    /* +0xB0 */ uint8_t *        md5_list;          // 16 bytes per file, with open flag 0x40
    /* +0xB8 */ uint64_t         md5_count;
    /* +0xC0 */ uint64_t         md5_cap_flags;
    /* +0xC8 */ uint8_t *        delta_bits;        // one bit per file, with open flag 0x1000
    /* +0xD0 */ uint64_t         delta_size;
    /* +0xD8 */ uint64_t         delta_cap_flags;
    /* +0xE0 */ uint32_t         open_flags;
    /* +0xE4 */ uint32_t         _pad_E4;
};
```
<!-- /generated: struct:SFileBetTable -->

<!-- generated: struct:SFileSearchResult -->
```c
struct SFileSearchResult {              // 32 bytes (0x20)
    /* +0x00 */ uint8_t          disk_checked;  // 1 = the name was already looked for on disk
    /* +0x01 */ uint8_t          _pad_1[7];
    /* +0x08 */ ArchiveHandle *  archive;       // where the file was found
    /* +0x10 */ int32_t          file_index;    // -1 = none
    /* +0x14 */ uint32_t         _pad_14;
    /* +0x18 */ char *           out_path;      // receives the path of a file on disk; may be null
};
```
<!-- /generated: struct:SFileSearchResult -->

<!-- generated: struct:SFileNameList -->
```c
struct SFileNameList {                  // 32 bytes (0x20)
    /* +0x00 */ char **          names;
    /* +0x08 */ uint64_t         name_count;
    /* +0x10 */ uint64_t         name_cap_flags;
    /* +0x18 */ void *           text_buffers;  // linked list of the texts that the names point into
};
```
<!-- /generated: struct:SFileNameList -->

<!-- generated: struct:SFileSectorRange -->
```c
struct SFileSectorRange {               // 8 bytes (0x8)
    /* +0x00 */ uint32_t         offset;  // in the unpacked file, on a sector border
    /* +0x04 */ uint32_t         size;
};
```
<!-- /generated: struct:SFileSectorRange -->

<!-- generated: struct:SectorReadHandler -->
```c
struct SectorReadHandler {              // 144 bytes (0x90)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ void *           file;          // open file; it starts with its SFileFileEntry
    /* +0x10 */ void *           stream;        // archive file
    /* +0x18 */ int64_t          data_offset;   // offset of the stored file from the archive header
    /* +0x20 */ uint32_t         sector_size;   // for a single-unit file: the file size
    /* +0x24 */ uint32_t         file_key;      // 0 if not encrypted
    /* +0x28 */ uint32_t *       sector_table;  // offsets of the sectors in the stored file
    /* +0x30 */ uint32_t *       checksums;     // one per sector, or null
    /* +0x38 */ uint32_t         first_sector;  // of the current read
    /* +0x3C */ uint32_t         last_sector;
    /* +0x40 */ uint32_t         sector_count;
    /* +0x44 */ uint32_t         _pad_44;
    /* +0x48 */ void *           sector_cache;  // one unpacked sector and its index, for reads inside a sector
    /* +0x50 */ void *           transform;     // sector function: with or without decryption and checksum
    /* +0x58 */ void *           decode;        // codec function: SComp or implode
    /* +0x60 */ int32_t          table_state;   // 1 = to be allocated, 0 = allocated, 2 = memory of the caller
    /* +0x64 */ uint32_t         _pad_64;
    /* +0x68 */ uint8_t          lock[40];
};
```
<!-- /generated: struct:SectorReadHandler -->

<!-- generated: struct:MD5VerifyData -->
```c
struct MD5VerifyData {                  // 104 bytes (0x68)
    /* +0x00 */ uint64_t         digests_size;   // 0 until the digests are read
    /* +0x08 */ uint8_t *        digests;        // 16 bytes per chunk, stored after the file data
    /* +0x10 */ uint64_t         scratch_size;
    /* +0x18 */ uint8_t *        scratch;        // whole chunks at the ends of a read
    /* +0x20 */ uint8_t *        request_data;   // buffer of the current read
    /* +0x28 */ int32_t          request_size;
    /* +0x2C */ int32_t          chunk_size;     // raw_chunk_size of the archive
    /* +0x30 */ int64_t          data_size;      // stored size of the file; the digests start here
    /* +0x38 */ int32_t          chunk_count;
    /* +0x3C */ uint32_t         _pad_3C;
    /* +0x40 */ int64_t          file_offset;
    /* +0x48 */ uint8_t          starts_inside;  // the read starts inside a chunk
    /* +0x49 */ uint8_t          ends_inside;
    /* +0x4A */ uint8_t          in_last_chunk;  // the read reaches the short last chunk
    /* +0x4B */ uint8_t          _pad_4B[5];
    /* +0x50 */ void *           file;
    /* +0x58 */ uint8_t          for_writing;    // then a digest of zero is accepted
    /* +0x59 */ uint8_t          _pad_59[7];
    /* +0x60 */ int64_t          written_size;
};
```
<!-- /generated: struct:MD5VerifyData -->

## Archive Enumeration

A listing is an object that is started once and then asked for the next entry until it returns 0. It is created for a sub-path and a set of flags: 1 = include subfolders, 2 = files, 4 = folders (2 or 4 is required), 8 = also delete markers, `0x10` = sorted.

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
| 1 | end, but the archive has files without a name in `(listfile)` |
| 2 | file |
| 3 | folder |
| 4 | file whose entry is a delete marker (block flag `0x02000000`), only with flag 8 |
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
    /* +0x40 */ uint8_t          names_complete;     // 1 if every file of the archive has a name in the list; result of loading the name list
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
