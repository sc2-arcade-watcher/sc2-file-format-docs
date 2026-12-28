// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: engine (51 definitions).
#pragma once
#include "base.h"
#include "content.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: engine
struct FileDescRegistryEntry {  // 40 bytes (0x28)
    uint8_t object_header[8];  // object header
    uint32_t key_hash;  // hash of the key, copied from the key object
    char _pad_C[4];
    void * key_node;  // the key object (reference counted)
    void * list_next;  // next link of the hash chain; bit 0 marks the end
    void * file_desc;  // the file node (the value)
};
static_assert(sizeof(FileDescRegistryEntry) == 40, "FileDescRegistryEntry");
static_assert(offsetof(FileDescRegistryEntry, object_header) == 0x0, "FileDescRegistryEntry.object_header");
static_assert(offsetof(FileDescRegistryEntry, key_hash) == 0x8, "FileDescRegistryEntry.key_hash");
static_assert(offsetof(FileDescRegistryEntry, _pad_C) == 0xC, "FileDescRegistryEntry._pad_C");
static_assert(offsetof(FileDescRegistryEntry, key_node) == 0x10, "FileDescRegistryEntry.key_node");
static_assert(offsetof(FileDescRegistryEntry, list_next) == 0x18, "FileDescRegistryEntry.list_next");
static_assert(offsetof(FileDescRegistryEntry, file_desc) == 0x20, "FileDescRegistryEntry.file_desc");

// domain: engine
struct LocalHeader {  // 30 bytes (0x1E)
    uint8_t ekey_reversed[16];  // the EKey, byte order reversed
    uint32_t size;  // little-endian, includes this header
    uint8_t flags;  // 0 data, 1 segment reconstruction header
    uint8_t zero;  // 0
    uint32_t hash;  // hashlittle(header, 22, 0x3D6BE971), over the bytes before this field
    uint8_t fold[4];  // checksum over the 26 bytes before this field
};
static_assert(sizeof(LocalHeader) == 30, "LocalHeader");
static_assert(offsetof(LocalHeader, ekey_reversed) == 0x0, "LocalHeader.ekey_reversed");
static_assert(offsetof(LocalHeader, size) == 0x10, "LocalHeader.size");
static_assert(offsetof(LocalHeader, flags) == 0x14, "LocalHeader.flags");
static_assert(offsetof(LocalHeader, zero) == 0x15, "LocalHeader.zero");
static_assert(offsetof(LocalHeader, hash) == 0x16, "LocalHeader.hash");
static_assert(offsetof(LocalHeader, fold) == 0x1A, "LocalHeader.fold");

// domain: engine
struct MPQAttributesHeader {  // 8 bytes (0x8)
    uint32_t version;  // written as 100; not checked on load
    uint32_t flags;  // 1 CRC32, 2 file time, 4 MD5, 8 delta bits
};
static_assert(sizeof(MPQAttributesHeader) == 8, "MPQAttributesHeader");
static_assert(offsetof(MPQAttributesHeader, version) == 0x0, "MPQAttributesHeader.version");
static_assert(offsetof(MPQAttributesHeader, flags) == 0x4, "MPQAttributesHeader.flags");

// domain: engine
struct MPQBetHeader {  // 76 bytes (0x4C)
    uint32_t table_size;  // size of the BET data with this header
    uint32_t entry_count;
    uint32_t writer_flags;  // open flags of the archive that wrote the table; not used on load
    uint32_t entry_bits;  // size of one entry in bits
    uint32_t offset_pos;  // bit position of the file offset in an entry
    uint32_t file_size_pos;
    uint32_t compressed_size_pos;
    uint32_t flag_index_pos;
    uint32_t unused_pos;
    uint32_t offset_bits;  // width of the file offset in bits
    uint32_t file_size_bits;
    uint32_t compressed_size_bits;
    uint32_t flag_index_bits;  // 0 when all files have the same flags
    uint32_t unused_bits;  // 0
    uint32_t name_hash_bits_total;  // distance between two name hashes, in bits
    uint32_t name_hash_bits_extra;  // 0
    uint32_t name_hash_bits;  // bits of one name hash
    uint32_t name_hash_array_size;  // size of the name hash array in bytes
    uint32_t flag_count;  // number of different block flags in the flag list
};
static_assert(sizeof(MPQBetHeader) == 76, "MPQBetHeader");
static_assert(offsetof(MPQBetHeader, table_size) == 0x0, "MPQBetHeader.table_size");
static_assert(offsetof(MPQBetHeader, entry_count) == 0x4, "MPQBetHeader.entry_count");
static_assert(offsetof(MPQBetHeader, writer_flags) == 0x8, "MPQBetHeader.writer_flags");
static_assert(offsetof(MPQBetHeader, entry_bits) == 0xC, "MPQBetHeader.entry_bits");
static_assert(offsetof(MPQBetHeader, offset_pos) == 0x10, "MPQBetHeader.offset_pos");
static_assert(offsetof(MPQBetHeader, file_size_pos) == 0x14, "MPQBetHeader.file_size_pos");
static_assert(offsetof(MPQBetHeader, compressed_size_pos) == 0x18, "MPQBetHeader.compressed_size_pos");
static_assert(offsetof(MPQBetHeader, flag_index_pos) == 0x1C, "MPQBetHeader.flag_index_pos");
static_assert(offsetof(MPQBetHeader, unused_pos) == 0x20, "MPQBetHeader.unused_pos");
static_assert(offsetof(MPQBetHeader, offset_bits) == 0x24, "MPQBetHeader.offset_bits");
static_assert(offsetof(MPQBetHeader, file_size_bits) == 0x28, "MPQBetHeader.file_size_bits");
static_assert(offsetof(MPQBetHeader, compressed_size_bits) == 0x2C, "MPQBetHeader.compressed_size_bits");
static_assert(offsetof(MPQBetHeader, flag_index_bits) == 0x30, "MPQBetHeader.flag_index_bits");
static_assert(offsetof(MPQBetHeader, unused_bits) == 0x34, "MPQBetHeader.unused_bits");
static_assert(offsetof(MPQBetHeader, name_hash_bits_total) == 0x38, "MPQBetHeader.name_hash_bits_total");
static_assert(offsetof(MPQBetHeader, name_hash_bits_extra) == 0x3C, "MPQBetHeader.name_hash_bits_extra");
static_assert(offsetof(MPQBetHeader, name_hash_bits) == 0x40, "MPQBetHeader.name_hash_bits");
static_assert(offsetof(MPQBetHeader, name_hash_array_size) == 0x44, "MPQBetHeader.name_hash_array_size");
static_assert(offsetof(MPQBetHeader, flag_count) == 0x48, "MPQBetHeader.flag_count");

// domain: engine
struct MPQBlockEntry {  // 16 bytes (0x10)
    uint32_t file_offset;  // offset of the file in the archive, low 32 bits
    uint32_t compressed_size;
    uint32_t file_size;
    uint32_t flags;
};
static_assert(sizeof(MPQBlockEntry) == 16, "MPQBlockEntry");
static_assert(offsetof(MPQBlockEntry, file_offset) == 0x0, "MPQBlockEntry.file_offset");
static_assert(offsetof(MPQBlockEntry, compressed_size) == 0x4, "MPQBlockEntry.compressed_size");
static_assert(offsetof(MPQBlockEntry, file_size) == 0x8, "MPQBlockEntry.file_size");
static_assert(offsetof(MPQBlockEntry, flags) == 0xC, "MPQBlockEntry.flags");

// domain: engine
struct MPQExtTableHeader {  // 12 bytes (0xC)
    uint32_t magic;  // 0x1A544542 ("BET\x1A") or 0x1A544548 ("HET\x1A")
    uint32_t version;  // written as 1; not checked on load
    uint32_t data_size;  // size of the table data after decompression, without this header
};
static_assert(sizeof(MPQExtTableHeader) == 12, "MPQExtTableHeader");
static_assert(offsetof(MPQExtTableHeader, magic) == 0x0, "MPQExtTableHeader.magic");
static_assert(offsetof(MPQExtTableHeader, version) == 0x4, "MPQExtTableHeader.version");
static_assert(offsetof(MPQExtTableHeader, data_size) == 0x8, "MPQExtTableHeader.data_size");

// domain: engine
struct MPQHashEntry {  // 16 bytes (0x10)
    uint32_t name_hash_a;  // first name hash
    uint32_t name_hash_b;  // second name hash
    uint16_t locale;
    uint8_t platform;
    uint8_t flags;  // cleared on load
    uint32_t block_index;  // 0xFFFFFFFF: never used. In memory 0xFFFFFFFE marks a deleted entry; when a table is loaded, every other value must be below the block count
};
static_assert(sizeof(MPQHashEntry) == 16, "MPQHashEntry");
static_assert(offsetof(MPQHashEntry, name_hash_a) == 0x0, "MPQHashEntry.name_hash_a");
static_assert(offsetof(MPQHashEntry, name_hash_b) == 0x4, "MPQHashEntry.name_hash_b");
static_assert(offsetof(MPQHashEntry, locale) == 0x8, "MPQHashEntry.locale");
static_assert(offsetof(MPQHashEntry, platform) == 0xA, "MPQHashEntry.platform");
static_assert(offsetof(MPQHashEntry, flags) == 0xB, "MPQHashEntry.flags");
static_assert(offsetof(MPQHashEntry, block_index) == 0xC, "MPQHashEntry.block_index");

// domain: engine
struct MPQHeader {  // 32 bytes (0x20)
    uint32_t magic;  // 0x1A51504D ("MPQ\x1A")
    uint32_t header_size;  // 32 for version 0, 44 for 1, 68 or 44 for 2 (read as 1), at least 208 for 3 and later
    uint32_t archive_size;  // used by versions 0-1 without a hi-block table, capped at the end of the block table
    uint16_t format_version;  // 0 and 1 are the classic layouts; 2 is read as 1; 3 and later need a header of 208 bytes or more
    uint16_t sector_size_shift;  // sector size = 512 << low byte
    uint32_t hash_table_offset;
    uint32_t block_table_offset;
    uint32_t hash_table_count;
    uint32_t block_table_count;
};
static_assert(sizeof(MPQHeader) == 32, "MPQHeader");
static_assert(offsetof(MPQHeader, magic) == 0x0, "MPQHeader.magic");
static_assert(offsetof(MPQHeader, header_size) == 0x4, "MPQHeader.header_size");
static_assert(offsetof(MPQHeader, archive_size) == 0x8, "MPQHeader.archive_size");
static_assert(offsetof(MPQHeader, format_version) == 0xC, "MPQHeader.format_version");
static_assert(offsetof(MPQHeader, sector_size_shift) == 0xE, "MPQHeader.sector_size_shift");
static_assert(offsetof(MPQHeader, hash_table_offset) == 0x10, "MPQHeader.hash_table_offset");
static_assert(offsetof(MPQHeader, block_table_offset) == 0x14, "MPQHeader.block_table_offset");
static_assert(offsetof(MPQHeader, hash_table_count) == 0x18, "MPQHeader.hash_table_count");
static_assert(offsetof(MPQHeader, block_table_count) == 0x1C, "MPQHeader.block_table_count");

// domain: engine
struct MPQHeaderV4 {  // 208 bytes (0xD0)
    uint32_t magic;  // 0x1A51504D ("MPQ\x1A")
    uint32_t header_size;  // at least 208 for this layout
    uint32_t archive_size;
    uint16_t format_version;  // 3 or later
    uint16_t sector_size_shift;  // sector size = 512 << low byte
    uint32_t hash_table_offset;
    uint32_t block_table_offset;
    uint32_t hash_table_count;
    uint32_t block_table_count;
    uint64_t hi_block_table_offset;  // table of the upper 16 bits of each file offset; 0 if absent
    uint16_t hash_table_offset_hi;  // bits 32-47 of hash_table_offset
    uint16_t block_table_offset_hi;  // bits 32-47 of block_table_offset
    uint64_t archive_size64;
    uint64_t bet_table_offset;
    uint64_t het_table_offset;
    uint64_t hash_table_size;
    uint64_t block_table_size;
    uint64_t hi_block_table_size;
    uint64_t het_table_size;
    uint64_t bet_table_size;
    uint32_t raw_chunk_size;
    uint8_t md5_block_table[16];
    uint8_t md5_hash_table[16];
    uint8_t md5_hi_block_table[16];
    uint8_t md5_bet_table[16];
    uint8_t md5_het_table[16];
    uint8_t md5_header[16];  // MD5 of the first 192 bytes of the header
};
static_assert(sizeof(MPQHeaderV4) == 208, "MPQHeaderV4");
static_assert(offsetof(MPQHeaderV4, magic) == 0x0, "MPQHeaderV4.magic");
static_assert(offsetof(MPQHeaderV4, header_size) == 0x4, "MPQHeaderV4.header_size");
static_assert(offsetof(MPQHeaderV4, archive_size) == 0x8, "MPQHeaderV4.archive_size");
static_assert(offsetof(MPQHeaderV4, format_version) == 0xC, "MPQHeaderV4.format_version");
static_assert(offsetof(MPQHeaderV4, sector_size_shift) == 0xE, "MPQHeaderV4.sector_size_shift");
static_assert(offsetof(MPQHeaderV4, hash_table_offset) == 0x10, "MPQHeaderV4.hash_table_offset");
static_assert(offsetof(MPQHeaderV4, block_table_offset) == 0x14, "MPQHeaderV4.block_table_offset");
static_assert(offsetof(MPQHeaderV4, hash_table_count) == 0x18, "MPQHeaderV4.hash_table_count");
static_assert(offsetof(MPQHeaderV4, block_table_count) == 0x1C, "MPQHeaderV4.block_table_count");
static_assert(offsetof(MPQHeaderV4, hi_block_table_offset) == 0x20, "MPQHeaderV4.hi_block_table_offset");
static_assert(offsetof(MPQHeaderV4, hash_table_offset_hi) == 0x28, "MPQHeaderV4.hash_table_offset_hi");
static_assert(offsetof(MPQHeaderV4, block_table_offset_hi) == 0x2A, "MPQHeaderV4.block_table_offset_hi");
static_assert(offsetof(MPQHeaderV4, archive_size64) == 0x2C, "MPQHeaderV4.archive_size64");
static_assert(offsetof(MPQHeaderV4, bet_table_offset) == 0x34, "MPQHeaderV4.bet_table_offset");
static_assert(offsetof(MPQHeaderV4, het_table_offset) == 0x3C, "MPQHeaderV4.het_table_offset");
static_assert(offsetof(MPQHeaderV4, hash_table_size) == 0x44, "MPQHeaderV4.hash_table_size");
static_assert(offsetof(MPQHeaderV4, block_table_size) == 0x4C, "MPQHeaderV4.block_table_size");
static_assert(offsetof(MPQHeaderV4, hi_block_table_size) == 0x54, "MPQHeaderV4.hi_block_table_size");
static_assert(offsetof(MPQHeaderV4, het_table_size) == 0x5C, "MPQHeaderV4.het_table_size");
static_assert(offsetof(MPQHeaderV4, bet_table_size) == 0x64, "MPQHeaderV4.bet_table_size");
static_assert(offsetof(MPQHeaderV4, raw_chunk_size) == 0x6C, "MPQHeaderV4.raw_chunk_size");
static_assert(offsetof(MPQHeaderV4, md5_block_table) == 0x70, "MPQHeaderV4.md5_block_table");
static_assert(offsetof(MPQHeaderV4, md5_hash_table) == 0x80, "MPQHeaderV4.md5_hash_table");
static_assert(offsetof(MPQHeaderV4, md5_hi_block_table) == 0x90, "MPQHeaderV4.md5_hi_block_table");
static_assert(offsetof(MPQHeaderV4, md5_bet_table) == 0xA0, "MPQHeaderV4.md5_bet_table");
static_assert(offsetof(MPQHeaderV4, md5_het_table) == 0xB0, "MPQHeaderV4.md5_het_table");
static_assert(offsetof(MPQHeaderV4, md5_header) == 0xC0, "MPQHeaderV4.md5_header");

// domain: engine
struct MPQHetHeader {  // 32 bytes (0x20)
    uint32_t table_size;  // size of the HET data with this header
    uint32_t entry_count;  // number of files the table was made for
    uint32_t slot_count;  // number of slots; also the size of the name hash array in bytes
    uint32_t hash_bits;  // number of bits kept of the 64-bit name hash
    uint32_t index_bits_total;  // distance between two entries of the file index array, in bits
    uint32_t index_bits_extra;  // 0
    uint32_t index_bits;  // bits of one file index
    uint32_t index_array_size;  // size of the file index array in bytes
};
static_assert(sizeof(MPQHetHeader) == 32, "MPQHetHeader");
static_assert(offsetof(MPQHetHeader, table_size) == 0x0, "MPQHetHeader.table_size");
static_assert(offsetof(MPQHetHeader, entry_count) == 0x4, "MPQHetHeader.entry_count");
static_assert(offsetof(MPQHetHeader, slot_count) == 0x8, "MPQHetHeader.slot_count");
static_assert(offsetof(MPQHetHeader, hash_bits) == 0xC, "MPQHetHeader.hash_bits");
static_assert(offsetof(MPQHetHeader, index_bits_total) == 0x10, "MPQHetHeader.index_bits_total");
static_assert(offsetof(MPQHetHeader, index_bits_extra) == 0x14, "MPQHetHeader.index_bits_extra");
static_assert(offsetof(MPQHetHeader, index_bits) == 0x18, "MPQHetHeader.index_bits");
static_assert(offsetof(MPQHetHeader, index_array_size) == 0x1C, "MPQHetHeader.index_array_size");

// domain: engine
struct MPQUserDataHeader {  // 12 bytes (0xC)
    uint32_t magic;  // 0x1B51504D ("MPQ\x1B")
    uint32_t user_data_size;  // size of the user data, which starts 12 bytes into the block
    uint32_t header_offset;  // distance from the start of this block to the MPQ header; a multiple of 512
};
static_assert(sizeof(MPQUserDataHeader) == 12, "MPQUserDataHeader");
static_assert(offsetof(MPQUserDataHeader, magic) == 0x0, "MPQUserDataHeader.magic");
static_assert(offsetof(MPQUserDataHeader, user_data_size) == 0x4, "MPQUserDataHeader.user_data_size");
static_assert(offsetof(MPQUserDataHeader, header_offset) == 0x8, "MPQUserDataHeader.header_offset");

// domain: engine
struct PaintedLayerHeader {  // 16 bytes (0x10)
    int32_t bounds_min_x;
    int32_t bounds_min_y;
    int32_t bounds_max_x;
    int32_t bounds_max_y;
};
static_assert(sizeof(PaintedLayerHeader) == 16, "PaintedLayerHeader");
static_assert(offsetof(PaintedLayerHeader, bounds_min_x) == 0x0, "PaintedLayerHeader.bounds_min_x");
static_assert(offsetof(PaintedLayerHeader, bounds_min_y) == 0x4, "PaintedLayerHeader.bounds_min_y");
static_assert(offsetof(PaintedLayerHeader, bounds_max_x) == 0x8, "PaintedLayerHeader.bounds_max_x");
static_assert(offsetof(PaintedLayerHeader, bounds_max_y) == 0xC, "PaintedLayerHeader.bounds_max_y");

// domain: engine
struct ZpmC_Header {  // 16 bytes (0x10)
    char magic[4];  // bytes "ZpmC" (little-endian u32 0x436D705A)
    uint32_t version;  // must be 0
    uint64_t uncompressedSize;  // size of the inflated data, little-endian; sizes the output buffer and must not be 0
};
static_assert(sizeof(ZpmC_Header) == 16, "ZpmC_Header");
static_assert(offsetof(ZpmC_Header, magic) == 0x0, "ZpmC_Header.magic");
static_assert(offsetof(ZpmC_Header, version) == 0x4, "ZpmC_Header.version");
static_assert(offsetof(ZpmC_Header, uncompressedSize) == 0x8, "ZpmC_Header.uncompressedSize");

// domain: engine
struct t3FluffDoodadHeader {  // 24 bytes (0x18)
    uint32_t magic;  // 'DLFT' (0x54464C44)
    uint32_t version;  // 101, 102 or 103; each has its own entry layout
    uint8_t padding[16];  // read with the header, not used; written as zeros
};
static_assert(sizeof(t3FluffDoodadHeader) == 24, "t3FluffDoodadHeader");
static_assert(offsetof(t3FluffDoodadHeader, magic) == 0x0, "t3FluffDoodadHeader.magic");
static_assert(offsetof(t3FluffDoodadHeader, version) == 0x4, "t3FluffDoodadHeader.version");
static_assert(offsetof(t3FluffDoodadHeader, padding) == 0x8, "t3FluffDoodadHeader.padding");

// domain: engine
struct t3HardTileHeader {  // 24 bytes (0x18)
    uint32_t magic;  // 'HRDT' (0x54445248)
    uint32_t version;  // must be 102
    uint8_t padding[16];  // read with the header, not used; written as zeros
};
static_assert(sizeof(t3HardTileHeader) == 24, "t3HardTileHeader");
static_assert(offsetof(t3HardTileHeader, magic) == 0x0, "t3HardTileHeader.magic");
static_assert(offsetof(t3HardTileHeader, version) == 0x4, "t3HardTileHeader.version");
static_assert(offsetof(t3HardTileHeader, padding) == 0x8, "t3HardTileHeader.padding");

// domain: engine
struct t3TextureMasksHeader {  // 64 bytes (0x40)
    uint32_t magic;  // 'MASK' (0x4B53414D)
    uint32_t version;  // at most 102; 102 = tiled 4-bit layers, lower = two raw 16-bit planes
    uint32_t reserved;  // must be 0
    uint32_t width;  // mask width in texels (a terrain cell spans 8); at most 2048, multiple of 64
    uint32_t height;  // mask height in texels (a terrain cell spans 8); at most 2048, multiple of 64
    uint8_t padding[44];  // read with the header, not used; written as zeros
};
static_assert(sizeof(t3TextureMasksHeader) == 64, "t3TextureMasksHeader");
static_assert(offsetof(t3TextureMasksHeader, magic) == 0x0, "t3TextureMasksHeader.magic");
static_assert(offsetof(t3TextureMasksHeader, version) == 0x4, "t3TextureMasksHeader.version");
static_assert(offsetof(t3TextureMasksHeader, reserved) == 0x8, "t3TextureMasksHeader.reserved");
static_assert(offsetof(t3TextureMasksHeader, width) == 0xC, "t3TextureMasksHeader.width");
static_assert(offsetof(t3TextureMasksHeader, height) == 0x10, "t3TextureMasksHeader.height");
static_assert(offsetof(t3TextureMasksHeader, padding) == 0x14, "t3TextureMasksHeader.padding");

// domain: engine
struct MapDocument {  // 4888 bytes (0x1318)
    uint8_t _pad_0[24];
    SSOPath288 archive_path;  // path of the archive; its base name is the fallback for the document name
    uint8_t _pad_138[296];
    DocumentHeader header;
    DocumentInfo doc_info;  // filled from the DocumentInfo file; the parser stores further lists directly behind this part
    uint8_t _pad_928[184];
    MapInfoObject map_info;  // filled from the MapInfo file
    int32_t world_width;  // map width times 4096
    int32_t world_height;  // map height times 4096
    float world_width_f;  // world_width / 4096, so the width in cells
    float world_height_f;  // world_height / 4096, so the height in cells
};
static_assert(sizeof(MapDocument) == 4888, "MapDocument");
static_assert(offsetof(MapDocument, _pad_0) == 0x0, "MapDocument._pad_0");
static_assert(offsetof(MapDocument, archive_path) == 0x18, "MapDocument.archive_path");
static_assert(offsetof(MapDocument, _pad_138) == 0x138, "MapDocument._pad_138");
static_assert(offsetof(MapDocument, header) == 0x260, "MapDocument.header");
static_assert(offsetof(MapDocument, doc_info) == 0x2C0, "MapDocument.doc_info");
static_assert(offsetof(MapDocument, _pad_928) == 0x928, "MapDocument._pad_928");
static_assert(offsetof(MapDocument, map_info) == 0x9E0, "MapDocument.map_info");
static_assert(offsetof(MapDocument, world_width) == 0x1308, "MapDocument.world_width");
static_assert(offsetof(MapDocument, world_height) == 0x130C, "MapDocument.world_height");
static_assert(offsetof(MapDocument, world_width_f) == 0x1310, "MapDocument.world_width_f");
static_assert(offsetof(MapDocument, world_height_f) == 0x1314, "MapDocument.world_height_f");

// domain: engine
struct SlowOpBucket {  // 8 bytes (0x8)
    uint32_t count;  // operations of 5 ms or more recorded in this one-second bucket
    uint32_t ms_sum;  // summed duration of those operations, in ms
};
static_assert(sizeof(SlowOpBucket) == 8, "SlowOpBucket");
static_assert(offsetof(SlowOpBucket, count) == 0x0, "SlowOpBucket.count");
static_assert(offsetof(SlowOpBucket, ms_sum) == 0x4, "SlowOpBucket.ms_sum");

// domain: engine
struct TelemetryMetricSlot {  // 104 bytes (0x68)
    void * descriptor;
    uint8_t enabled;  // per-metric switch
    uint8_t _pad_9[3];
    uint32_t status_class;
    int32_t value_kind;
    uint32_t _pad_14;
    void * ring;
    uint32_t ring_length;
    uint32_t write_index;
    int64_t accumulator;  // atomic sum of reported values or timed ticks; read and zeroed each frame for enabled slots
    double average;
    uint32_t last_tick;
    uint32_t _pad_3C;
    double peak;
    uint32_t severe_count;
    uint32_t _pad_4C;
    double peak2;
    uint32_t last_report_tick;
    int32_t ref_count;  // nesting count of a timed section
    uint64_t start_timestamp;  // high-resolution tick taken when the nesting count went from 0 to 1
};
static_assert(sizeof(TelemetryMetricSlot) == 104, "TelemetryMetricSlot");
static_assert(offsetof(TelemetryMetricSlot, descriptor) == 0x0, "TelemetryMetricSlot.descriptor");
static_assert(offsetof(TelemetryMetricSlot, enabled) == 0x8, "TelemetryMetricSlot.enabled");
static_assert(offsetof(TelemetryMetricSlot, _pad_9) == 0x9, "TelemetryMetricSlot._pad_9");
static_assert(offsetof(TelemetryMetricSlot, status_class) == 0xC, "TelemetryMetricSlot.status_class");
static_assert(offsetof(TelemetryMetricSlot, value_kind) == 0x10, "TelemetryMetricSlot.value_kind");
static_assert(offsetof(TelemetryMetricSlot, _pad_14) == 0x14, "TelemetryMetricSlot._pad_14");
static_assert(offsetof(TelemetryMetricSlot, ring) == 0x18, "TelemetryMetricSlot.ring");
static_assert(offsetof(TelemetryMetricSlot, ring_length) == 0x20, "TelemetryMetricSlot.ring_length");
static_assert(offsetof(TelemetryMetricSlot, write_index) == 0x24, "TelemetryMetricSlot.write_index");
static_assert(offsetof(TelemetryMetricSlot, accumulator) == 0x28, "TelemetryMetricSlot.accumulator");
static_assert(offsetof(TelemetryMetricSlot, average) == 0x30, "TelemetryMetricSlot.average");
static_assert(offsetof(TelemetryMetricSlot, last_tick) == 0x38, "TelemetryMetricSlot.last_tick");
static_assert(offsetof(TelemetryMetricSlot, _pad_3C) == 0x3C, "TelemetryMetricSlot._pad_3C");
static_assert(offsetof(TelemetryMetricSlot, peak) == 0x40, "TelemetryMetricSlot.peak");
static_assert(offsetof(TelemetryMetricSlot, severe_count) == 0x48, "TelemetryMetricSlot.severe_count");
static_assert(offsetof(TelemetryMetricSlot, _pad_4C) == 0x4C, "TelemetryMetricSlot._pad_4C");
static_assert(offsetof(TelemetryMetricSlot, peak2) == 0x50, "TelemetryMetricSlot.peak2");
static_assert(offsetof(TelemetryMetricSlot, last_report_tick) == 0x58, "TelemetryMetricSlot.last_report_tick");
static_assert(offsetof(TelemetryMetricSlot, ref_count) == 0x5C, "TelemetryMetricSlot.ref_count");
static_assert(offsetof(TelemetryMetricSlot, start_timestamp) == 0x60, "TelemetryMetricSlot.start_timestamp");

// domain: engine
struct TelemetryContext {  // 5016 bytes (0x1398)
    uint8_t enabled;  // master switch; 0 disables every metric
    uint8_t debug_mode;  // non-zero: report interval 60 s instead of 300 s
    uint8_t _pad_2[6];
    TelemetryMetricSlot slots[45];  // one slot per metric id
    uint8_t perf_icons[304];  // 19 notifier icon entries of 16 bytes: descriptor pointer and texture handle
    void * ring_storage;  // one heap block holding the sample rings of all slots
    void * icon_background_yellow;  // texture handle of the yellow notifier icon background
    void * icon_background_red;  // texture handle of the red notifier icon background
};
static_assert(sizeof(TelemetryContext) == 5016, "TelemetryContext");
static_assert(offsetof(TelemetryContext, enabled) == 0x0, "TelemetryContext.enabled");
static_assert(offsetof(TelemetryContext, debug_mode) == 0x1, "TelemetryContext.debug_mode");
static_assert(offsetof(TelemetryContext, _pad_2) == 0x2, "TelemetryContext._pad_2");
static_assert(offsetof(TelemetryContext, slots) == 0x8, "TelemetryContext.slots");
static_assert(offsetof(TelemetryContext, perf_icons) == 0x1250, "TelemetryContext.perf_icons");
static_assert(offsetof(TelemetryContext, ring_storage) == 0x1380, "TelemetryContext.ring_storage");
static_assert(offsetof(TelemetryContext, icon_background_yellow) == 0x1388, "TelemetryContext.icon_background_yellow");
static_assert(offsetof(TelemetryContext, icon_background_red) == 0x1390, "TelemetryContext.icon_background_red");

// domain: engine
struct SSOStringHeader {  // 8 bytes (0x8)
    uint32_t size_x4;
    uint32_t cap_flags;
};
static_assert(sizeof(SSOStringHeader) == 8, "SSOStringHeader");
static_assert(offsetof(SSOStringHeader, size_x4) == 0x0, "SSOStringHeader.size_x4");
static_assert(offsetof(SSOStringHeader, cap_flags) == 0x4, "SSOStringHeader.cap_flags");

// domain: engine
struct SSOStringN {  // 16 bytes (0x10)
    uint32_t size_x4;  // byte length << 2; bit 1 = a value was truncated; Assign keeps the two flag bits
    uint32_t cap_flags;  // capacity << 2; bit 0 = may grow to the heap, bit 1 = data holds a heap pointer
    char data[8];  // inline characters, or a heap pointer in the first 8 bytes when bit 1 of cap_flags is set
};
static_assert(sizeof(SSOStringN) == 16, "SSOStringN");
static_assert(offsetof(SSOStringN, size_x4) == 0x0, "SSOStringN.size_x4");
static_assert(offsetof(SSOStringN, cap_flags) == 0x4, "SSOStringN.cap_flags");
static_assert(offsetof(SSOStringN, data) == 0x8, "SSOStringN.data");

// domain: engine
struct StreamContext {  // 56 bytes (0x38)
    uint8_t object_header[8];  // object header: slot 4 (+32): bytes available at a position; slot 5 (+40): make a range readable; slot 6 (+48): make a range writable
    uint8_t * data;  // buffer that holds the bytes window_start..window_end
    uint32_t window_start;
    uint32_t window_end;
    uint32_t field_18;  // set to the file size when a file is opened (unverified)
    uint32_t dirty_start;  // lowest position written
    uint32_t dirty_end;  // highest position written
    uint32_t flags;  // 1 = reading, else the serializers write; 0x10 = a read went past the end
    uint32_t read_pos;  // larger than write_pos = the stream has failed
    uint32_t write_pos;  // end of the data when reading
    uint32_t size;  // highest value of write_pos
    uint32_t _pad_34;
};
static_assert(sizeof(StreamContext) == 56, "StreamContext");
static_assert(offsetof(StreamContext, object_header) == 0x0, "StreamContext.object_header");
static_assert(offsetof(StreamContext, data) == 0x8, "StreamContext.data");
static_assert(offsetof(StreamContext, window_start) == 0x10, "StreamContext.window_start");
static_assert(offsetof(StreamContext, window_end) == 0x14, "StreamContext.window_end");
static_assert(offsetof(StreamContext, field_18) == 0x18, "StreamContext.field_18");
static_assert(offsetof(StreamContext, dirty_start) == 0x1C, "StreamContext.dirty_start");
static_assert(offsetof(StreamContext, dirty_end) == 0x20, "StreamContext.dirty_end");
static_assert(offsetof(StreamContext, flags) == 0x24, "StreamContext.flags");
static_assert(offsetof(StreamContext, read_pos) == 0x28, "StreamContext.read_pos");
static_assert(offsetof(StreamContext, write_pos) == 0x2C, "StreamContext.write_pos");
static_assert(offsetof(StreamContext, size) == 0x30, "StreamContext.size");
static_assert(offsetof(StreamContext, _pad_34) == 0x34, "StreamContext._pad_34");

// domain: engine
struct ThreadStartDesc {  // 56 bytes (0x38)
    void * fn;
    char name[32];
    uint32_t stack_size;
    uint32_t affinity_mask;  // 0 = unchanged; else passed to SetThreadAffinityMask after masking with the process mask
    uint32_t priority;
    uint32_t _pad_34;
};
static_assert(sizeof(ThreadStartDesc) == 56, "ThreadStartDesc");
static_assert(offsetof(ThreadStartDesc, fn) == 0x0, "ThreadStartDesc.fn");
static_assert(offsetof(ThreadStartDesc, name) == 0x8, "ThreadStartDesc.name");
static_assert(offsetof(ThreadStartDesc, stack_size) == 0x28, "ThreadStartDesc.stack_size");
static_assert(offsetof(ThreadStartDesc, affinity_mask) == 0x2C, "ThreadStartDesc.affinity_mask");
static_assert(offsetof(ThreadStartDesc, priority) == 0x30, "ThreadStartDesc.priority");
static_assert(offsetof(ThreadStartDesc, _pad_34) == 0x34, "ThreadStartDesc._pad_34");

#pragma pack(pop)

void Filesystem_DirWatcher_OnChange(FilesystemDirWatcher * watcher, uint8_t timer_or_wait_fired);

uint32_t Filesystem_DirWatcher_SetPath(FilesystemDirWatcher * watcher, const PathView * path, bool recursive, bool force);

/** Reads DocumentInfo, then MapInfo, and computes the world size; returns the MapInfo result, so a broken DocumentInfo is not an error. */
uint32_t MapDocument_LoadInfo(MapDocument * doc);

void Path_CopyCachedCurrentDirectory(PathStr288 * dst);

void Path_GetCurrentDirectoryNormalized(PathStr288 * out);

void Path_GetDocumentsAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetLocalAppDataAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetRoamingAppDataAppDir(PathStr288 * out, const uint32_t * flags);

void Path_GetTempAppDir(PathStr288 * out, const uint32_t * flags);

bool Path_MakeUniqueFilename(PathStr288 * path);

void Path_SetCurrentDirectoryCached(const PathView * dir);

SSOStringHeader * SSOString_AppendHex32(SSOStringHeader * str, uint32_t value);

/** Copies size bytes to dst. */
void StreamReader_Read(StreamContext * stream, void * dst, uint32_t size);

/** Reads or writes the element count, the bit count and the bytes; fails above max_size elements or max_size squared bits. */
void StreamReader_SerializeBitSet(StreamContext * stream, VarBitSet * set, uint32_t max_size);

/** Reads or writes one 32-bit value; when reading, a value outside `lower < value < upper` makes the stream fail. Both limits are exclusive. */
void StreamReader_SerializeBounded(StreamContext * stream, int32_t * value, int32_t lower, int32_t upper);

/** Advances by size and returns a pointer to the bytes, or null when they pass the end; the stream then stays failed. */
const void * StreamReader_ReadBytes(StreamContext * stream, uint32_t size);

/** Reads one 32-bit value; past the end value keeps what it had. */
StreamContext * StreamReader_ReadDword(StreamContext * stream, uint32_t * value);

/** Reads or writes a count and that many 32-bit values; a count above max_count makes the stream fail. */
void StreamReader_SerializeDwordArray(StreamContext * stream, VarArray32 * array, uint32_t max_count);

/** Reads one 32-bit value; past the end value becomes 0. */
StreamContext * StreamReader_ReadDwordOrZero(StreamContext * stream, uint32_t * value);

/** Copies count 32-bit values to dst. */
void StreamReader_ReadDwords(StreamContext * stream, uint32_t * dst, uint32_t count);

/** Reads a string into str; the capacity flags of str select a NUL-terminated or a length-prefixed string. */
void StreamReader_ReadString(StreamContext * stream, SSOStringHeader * str);

/** Reads a path string, stores its length and marks the three cached offsets as not computed. */
StreamContext * StreamReader_ReadPath(StreamContext * stream, SSOPath288 * path);

/** Appends size bytes and returns where the caller must store them. */
void * StreamWriter_Reserve(StreamContext * stream, uint32_t size);

/** Appends size bytes. */
void StreamWriter_WriteBytes(StreamContext * stream, const void * src, uint32_t size);

/** Appends count 32-bit values. */
void StreamWriter_WriteDwords(StreamContext * stream, const uint32_t * src, uint32_t count);

/** Writes a string in the form that the reader expects for the same capacity flags. */
void StreamWriter_WriteString(StreamContext * stream, const SSOStringHeader * str);

uint32_t Thread_RunDescriptor(ThreadStartDesc * desc);

}  // namespace sc2
