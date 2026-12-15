// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: content (528 definitions).
#pragma once
#include "base.h"
#include "engine.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: content
struct ArchiveDatabase {  // 32 bytes (0x20)
    int32_t base_tier_offset;
    int32_t _pad_4;
    uint32_t count;  // number of loaded archives
    int32_t _pad_C;
    uint32_t capacity;  // allocated handle slots
    int32_t growth_flags;  // bit 31 = use heap allocator
    ModArchiveHandle ** handles;  // array of ModArchiveHandle*
};
static_assert(sizeof(ArchiveDatabase) == 32, "ArchiveDatabase");
static_assert(offsetof(ArchiveDatabase, base_tier_offset) == 0x0, "ArchiveDatabase.base_tier_offset");
static_assert(offsetof(ArchiveDatabase, _pad_4) == 0x4, "ArchiveDatabase._pad_4");
static_assert(offsetof(ArchiveDatabase, count) == 0x8, "ArchiveDatabase.count");
static_assert(offsetof(ArchiveDatabase, _pad_C) == 0xC, "ArchiveDatabase._pad_C");
static_assert(offsetof(ArchiveDatabase, capacity) == 0x10, "ArchiveDatabase.capacity");
static_assert(offsetof(ArchiveDatabase, growth_flags) == 0x14, "ArchiveDatabase.growth_flags");
static_assert(offsetof(ArchiveDatabase, handles) == 0x18, "ArchiveDatabase.handles");

// domain: content
struct ArchiveSubSlot {  // 32 bytes (0x20)
    int64_t serial;  // archive serial number
    void * reader;  // primary reader for this slot
    int32_t open_count;  // active file-open references
    int32_t _pad_14;
    SubArchiveNode * sub_list;  // linked list of additional readers (tagged ptrs)
};
static_assert(sizeof(ArchiveSubSlot) == 32, "ArchiveSubSlot");
static_assert(offsetof(ArchiveSubSlot, serial) == 0x0, "ArchiveSubSlot.serial");
static_assert(offsetof(ArchiveSubSlot, reader) == 0x8, "ArchiveSubSlot.reader");
static_assert(offsetof(ArchiveSubSlot, open_count) == 0x10, "ArchiveSubSlot.open_count");
static_assert(offsetof(ArchiveSubSlot, _pad_14) == 0x14, "ArchiveSubSlot._pad_14");
static_assert(offsetof(ArchiveSubSlot, sub_list) == 0x18, "ArchiveSubSlot.sub_list");

// domain: content
struct ReaderSlot {  // 16 bytes (0x10)
    void * reader;  // reader pointer (NULL = empty)
    int32_t open_count;  // active file-open references (>0 → in use)
    int32_t _pad_C;
};
static_assert(sizeof(ReaderSlot) == 16, "ReaderSlot");
static_assert(offsetof(ReaderSlot, reader) == 0x0, "ReaderSlot.reader");
static_assert(offsetof(ReaderSlot, open_count) == 0x8, "ReaderSlot.open_count");
static_assert(offsetof(ReaderSlot, _pad_C) == 0xC, "ReaderSlot._pad_C");

// domain: content
struct ModArchiveHandle {  // 912 bytes (0x390)
    char path_header[16];  // SSOString header — mod archive path
    ReaderSlot root_slot;  // 16 B — root archive reader
    ArchiveSubSlot sub_archives[27];  // 864 B — sub-archive slots (32 B × 27)
    int32_t slot_index;  // index in ArchiveDatabase.handles[]
    char is_new;  // 1 if freshly allocated
    char _pad_385[3];
    int64_t hash_next;  // hash cache linked list
};
static_assert(sizeof(ModArchiveHandle) == 912, "ModArchiveHandle");
static_assert(offsetof(ModArchiveHandle, path_header) == 0x0, "ModArchiveHandle.path_header");
static_assert(offsetof(ModArchiveHandle, root_slot) == 0x10, "ModArchiveHandle.root_slot");
static_assert(offsetof(ModArchiveHandle, sub_archives) == 0x20, "ModArchiveHandle.sub_archives");
static_assert(offsetof(ModArchiveHandle, slot_index) == 0x380, "ModArchiveHandle.slot_index");
static_assert(offsetof(ModArchiveHandle, is_new) == 0x384, "ModArchiveHandle.is_new");
static_assert(offsetof(ModArchiveHandle, _pad_385) == 0x385, "ModArchiveHandle._pad_385");
static_assert(offsetof(ModArchiveHandle, hash_next) == 0x388, "ModArchiveHandle.hash_next");

// domain: content
struct CDependencyManager {  // 72 bytes (0x48)
    uint8_t object_header[8];  // object header
    uint32_t entry_count;  // loaded mod count
    uint32_t _pad_C;
    int64_t field_10;
    DependencyEntry * entries;  // array, 352 bytes per entry
    char field_20;
    char ngdp_flag;  // checked in Refresh for NGDP key
    char _pad_22[6];
    char dep_notif[16];  // notification list — dependency notifications
    char load_notif[16];  // notification list — load notifications
};
static_assert(sizeof(CDependencyManager) == 72, "CDependencyManager");
static_assert(offsetof(CDependencyManager, object_header) == 0x0, "CDependencyManager.object_header");
static_assert(offsetof(CDependencyManager, entry_count) == 0x8, "CDependencyManager.entry_count");
static_assert(offsetof(CDependencyManager, _pad_C) == 0xC, "CDependencyManager._pad_C");
static_assert(offsetof(CDependencyManager, field_10) == 0x10, "CDependencyManager.field_10");
static_assert(offsetof(CDependencyManager, entries) == 0x18, "CDependencyManager.entries");
static_assert(offsetof(CDependencyManager, field_20) == 0x20, "CDependencyManager.field_20");
static_assert(offsetof(CDependencyManager, ngdp_flag) == 0x21, "CDependencyManager.ngdp_flag");
static_assert(offsetof(CDependencyManager, _pad_22) == 0x22, "CDependencyManager._pad_22");
static_assert(offsetof(CDependencyManager, dep_notif) == 0x28, "CDependencyManager.dep_notif");
static_assert(offsetof(CDependencyManager, load_notif) == 0x38, "CDependencyManager.load_notif");

// domain: content
struct CFileHandleBase {  // 308 bytes (0x134)
    uint8_t object_header[8];  // object header
    void * owner_out;
    SSOString260 path;
    PathMeta16 path_meta;
    int32_t open_flags;
};
static_assert(sizeof(CFileHandleBase) == 308, "CFileHandleBase");
static_assert(offsetof(CFileHandleBase, object_header) == 0x0, "CFileHandleBase.object_header");
static_assert(offsetof(CFileHandleBase, owner_out) == 0x8, "CFileHandleBase.owner_out");
static_assert(offsetof(CFileHandleBase, path) == 0x10, "CFileHandleBase.path");
static_assert(offsetof(CFileHandleBase, path_meta) == 0x120, "CFileHandleBase.path_meta");
static_assert(offsetof(CFileHandleBase, open_flags) == 0x130, "CFileHandleBase.open_flags");

// domain: content
enum class CFileOpenFlags : uint32_t {  // bit flags
    CFILE_WRITE = 0x1,
    CFILE_WRITE_SECONDARY = 0x2,
    CFILE_READ_MODIFIER = 0x4,
    CFILE_DIRECT_CREATE = 0x8,
    CFILE_NO_FALLBACK = 0x10,
    CFILE_EXTENDED = 0x20,
};
static_assert(sizeof(CFileOpenFlags) == 4, "CFileOpenFlags");

// domain: content
struct Cache_Handle {  // 40 bytes (0x28)
    char usage[4];  // big-endian FourCC: 3-char 'xml' is "\0xml"
    char region[4];  // big-endian FourCC; "US" is "\0\0US"
    uint8_t sha256[32];
};
static_assert(sizeof(Cache_Handle) == 40, "Cache_Handle");
static_assert(offsetof(Cache_Handle, usage) == 0x0, "Cache_Handle.usage");
static_assert(offsetof(Cache_Handle, region) == 0x4, "Cache_Handle.region");
static_assert(offsetof(Cache_Handle, sha256) == 0x8, "Cache_Handle.sha256");

// domain: content
struct CampaignMapEntry {  // 24 bytes (0x18)
    const char * maps_path;  // e.g. "Campaigns/Liberty.SC2Campaign/Base.SC2Maps"
    const char * era_name;  // e.g. "Liberty"
    uint64_t era_id;  // integer era identifier
};
static_assert(sizeof(CampaignMapEntry) == 24, "CampaignMapEntry");
static_assert(offsetof(CampaignMapEntry, maps_path) == 0x0, "CampaignMapEntry.maps_path");
static_assert(offsetof(CampaignMapEntry, era_name) == 0x8, "CampaignMapEntry.era_name");
static_assert(offsetof(CampaignMapEntry, era_id) == 0x10, "CampaignMapEntry.era_id");

// domain: content
struct DepEntryBase {  // 32 bytes (0x20)
    uint8_t object_header[8];  // object header
    int64_t link_next;  // linked list next (low-bit tagged)
    int64_t link_prev;  // linked list prev (low-bit tagged)
    int64_t list_head;  // backpointer to list head
};
static_assert(sizeof(DepEntryBase) == 32, "DepEntryBase");
static_assert(offsetof(DepEntryBase, object_header) == 0x0, "DepEntryBase.object_header");
static_assert(offsetof(DepEntryBase, link_next) == 0x8, "DepEntryBase.link_next");
static_assert(offsetof(DepEntryBase, link_prev) == 0x10, "DepEntryBase.link_prev");
static_assert(offsetof(DepEntryBase, list_head) == 0x18, "DepEntryBase.list_head");

// domain: content
struct DepExpansionUnloadEntry {  // 384 bytes (0x180)
    uint8_t object_header[8];  // object header: 32 bytes
    int64_t link_next;
    int64_t link_prev;
    int64_t list_head;
    SSOString260 path;  // 272 bytes
    uint32_t path_byte_len;
    int32_t path_dir_end;
    int32_t path_file_start;
    int32_t path_ext_start;
    int32_t load_flags;  // from source +0x120
    char _pad_144[4];
    int32_t field_148;  // from source +0x128
    char ngdp_key[16];  // NGDP key from source +0x12C
    char _pad_15C[4];
    int64_t field_160;  // from source +0x140
    int32_t num_sub_entries;  // copied from source +0x148
    char _pad_16C[4];
    int32_t sub_capacity;  // from source +0x148
    int32_t sub_flags;  // from source +0x154
    void * sub_entries;  // heap-allocated array (296 bytes/entry)
};
static_assert(sizeof(DepExpansionUnloadEntry) == 384, "DepExpansionUnloadEntry");
static_assert(offsetof(DepExpansionUnloadEntry, object_header) == 0x0, "DepExpansionUnloadEntry.object_header");
static_assert(offsetof(DepExpansionUnloadEntry, link_next) == 0x8, "DepExpansionUnloadEntry.link_next");
static_assert(offsetof(DepExpansionUnloadEntry, link_prev) == 0x10, "DepExpansionUnloadEntry.link_prev");
static_assert(offsetof(DepExpansionUnloadEntry, list_head) == 0x18, "DepExpansionUnloadEntry.list_head");
static_assert(offsetof(DepExpansionUnloadEntry, path) == 0x20, "DepExpansionUnloadEntry.path");
static_assert(offsetof(DepExpansionUnloadEntry, path_byte_len) == 0x130, "DepExpansionUnloadEntry.path_byte_len");
static_assert(offsetof(DepExpansionUnloadEntry, path_dir_end) == 0x134, "DepExpansionUnloadEntry.path_dir_end");
static_assert(offsetof(DepExpansionUnloadEntry, path_file_start) == 0x138, "DepExpansionUnloadEntry.path_file_start");
static_assert(offsetof(DepExpansionUnloadEntry, path_ext_start) == 0x13C, "DepExpansionUnloadEntry.path_ext_start");
static_assert(offsetof(DepExpansionUnloadEntry, load_flags) == 0x140, "DepExpansionUnloadEntry.load_flags");
static_assert(offsetof(DepExpansionUnloadEntry, _pad_144) == 0x144, "DepExpansionUnloadEntry._pad_144");
static_assert(offsetof(DepExpansionUnloadEntry, field_148) == 0x148, "DepExpansionUnloadEntry.field_148");
static_assert(offsetof(DepExpansionUnloadEntry, ngdp_key) == 0x14C, "DepExpansionUnloadEntry.ngdp_key");
static_assert(offsetof(DepExpansionUnloadEntry, _pad_15C) == 0x15C, "DepExpansionUnloadEntry._pad_15C");
static_assert(offsetof(DepExpansionUnloadEntry, field_160) == 0x160, "DepExpansionUnloadEntry.field_160");
static_assert(offsetof(DepExpansionUnloadEntry, num_sub_entries) == 0x168, "DepExpansionUnloadEntry.num_sub_entries");
static_assert(offsetof(DepExpansionUnloadEntry, _pad_16C) == 0x16C, "DepExpansionUnloadEntry._pad_16C");
static_assert(offsetof(DepExpansionUnloadEntry, sub_capacity) == 0x170, "DepExpansionUnloadEntry.sub_capacity");
static_assert(offsetof(DepExpansionUnloadEntry, sub_flags) == 0x174, "DepExpansionUnloadEntry.sub_flags");
static_assert(offsetof(DepExpansionUnloadEntry, sub_entries) == 0x178, "DepExpansionUnloadEntry.sub_entries");

// domain: content
struct DepLoadEntry {  // 336 bytes (0x150)
    uint8_t object_header[8];  // object header: 32 bytes
    int64_t link_next;
    int64_t link_prev;
    int64_t list_head;
    SSOString260 path;  // 272 bytes — mod archive path
    uint32_t path_byte_len;
    int32_t path_dir_end;  // root-prefix end; -1 = not computed
    int32_t path_file_start;  // filename start; -1 = not computed
    int32_t path_ext_start;  // extension dot (or length); -1 = not computed
    int32_t load_flags;  // from DependencyEntry +0x120
    char _pad_144[4];
    int32_t mode;  // chain_flag from the factory argument
    char _pad_14C[4];
};
static_assert(sizeof(DepLoadEntry) == 336, "DepLoadEntry");
static_assert(offsetof(DepLoadEntry, object_header) == 0x0, "DepLoadEntry.object_header");
static_assert(offsetof(DepLoadEntry, link_next) == 0x8, "DepLoadEntry.link_next");
static_assert(offsetof(DepLoadEntry, link_prev) == 0x10, "DepLoadEntry.link_prev");
static_assert(offsetof(DepLoadEntry, list_head) == 0x18, "DepLoadEntry.list_head");
static_assert(offsetof(DepLoadEntry, path) == 0x20, "DepLoadEntry.path");
static_assert(offsetof(DepLoadEntry, path_byte_len) == 0x130, "DepLoadEntry.path_byte_len");
static_assert(offsetof(DepLoadEntry, path_dir_end) == 0x134, "DepLoadEntry.path_dir_end");
static_assert(offsetof(DepLoadEntry, path_file_start) == 0x138, "DepLoadEntry.path_file_start");
static_assert(offsetof(DepLoadEntry, path_ext_start) == 0x13C, "DepLoadEntry.path_ext_start");
static_assert(offsetof(DepLoadEntry, load_flags) == 0x140, "DepLoadEntry.load_flags");
static_assert(offsetof(DepLoadEntry, _pad_144) == 0x144, "DepLoadEntry._pad_144");
static_assert(offsetof(DepLoadEntry, mode) == 0x148, "DepLoadEntry.mode");
static_assert(offsetof(DepLoadEntry, _pad_14C) == 0x14C, "DepLoadEntry._pad_14C");

// domain: content
struct DepNGDPEntry {  // 48 bytes (0x30)
    uint8_t object_header[8];  // object header: 32 bytes
    int64_t link_next;
    int64_t link_prev;
    int64_t list_head;
    uint8_t ngdp_key[16];  // 16-byte NGDP root key
};
static_assert(sizeof(DepNGDPEntry) == 48, "DepNGDPEntry");
static_assert(offsetof(DepNGDPEntry, object_header) == 0x0, "DepNGDPEntry.object_header");
static_assert(offsetof(DepNGDPEntry, link_next) == 0x8, "DepNGDPEntry.link_next");
static_assert(offsetof(DepNGDPEntry, link_prev) == 0x10, "DepNGDPEntry.link_prev");
static_assert(offsetof(DepNGDPEntry, list_head) == 0x18, "DepNGDPEntry.list_head");
static_assert(offsetof(DepNGDPEntry, ngdp_key) == 0x20, "DepNGDPEntry.ngdp_key");

// domain: content
struct DependencyEntry {  // 352 bytes (0x160)
    SSOString260 path;  // mod archive path (e.g. "Mods/Liberty.SC2Mod")
    uint32_t path_byte_len;  // actual byte length
    int32_t path_dir_end;  // root-prefix end; -1 = not computed
    int32_t path_file_start;  // filename start; -1 = not computed
    int32_t path_ext_start;  // extension dot (or length); -1 = not computed
    int64_t field_120;  // load flags (copied into the load task, below)
    int32_t chain_flag;  // 0 = standalone, 1 = chained on previous
    char ngdp_key[16];  // NGDP CDN root key (16 bytes)
    char _pad_13C[4];
    uint64_t archive_handle;  // handle returned by the archive manager's open-by-path
    char post_data[24];  // filled after load
};
static_assert(sizeof(DependencyEntry) == 352, "DependencyEntry");
static_assert(offsetof(DependencyEntry, path) == 0x0, "DependencyEntry.path");
static_assert(offsetof(DependencyEntry, path_byte_len) == 0x110, "DependencyEntry.path_byte_len");
static_assert(offsetof(DependencyEntry, path_dir_end) == 0x114, "DependencyEntry.path_dir_end");
static_assert(offsetof(DependencyEntry, path_file_start) == 0x118, "DependencyEntry.path_file_start");
static_assert(offsetof(DependencyEntry, path_ext_start) == 0x11C, "DependencyEntry.path_ext_start");
static_assert(offsetof(DependencyEntry, field_120) == 0x120, "DependencyEntry.field_120");
static_assert(offsetof(DependencyEntry, chain_flag) == 0x128, "DependencyEntry.chain_flag");
static_assert(offsetof(DependencyEntry, ngdp_key) == 0x12C, "DependencyEntry.ngdp_key");
static_assert(offsetof(DependencyEntry, _pad_13C) == 0x13C, "DependencyEntry._pad_13C");
static_assert(offsetof(DependencyEntry, archive_handle) == 0x140, "DependencyEntry.archive_handle");
static_assert(offsetof(DependencyEntry, post_data) == 0x148, "DependencyEntry.post_data");

// domain: content
struct DocHeaderDep {  // 560 bytes (0x230)
    SSOString256 name;  // dependency name (capacity 256, 264 bytes)
    int64_t id;  // dependency identifier
    SSOString260 path;  // dependency archive path (capacity 260, 272 bytes)
    uint32_t path_byte_len;  // plain char count (not size_x4 encoded)
    int32_t dir_sep_off;  // cached FindDirSeparator result; -1 = not computed
    int32_t field_228;  // reserved cache slot; -1 initially
    int32_t ext_sep_off;  // cached FindExtSeparator result; -1 = not computed
};
static_assert(sizeof(DocHeaderDep) == 560, "DocHeaderDep");
static_assert(offsetof(DocHeaderDep, name) == 0x0, "DocHeaderDep.name");
static_assert(offsetof(DocHeaderDep, id) == 0x108, "DocHeaderDep.id");
static_assert(offsetof(DocHeaderDep, path) == 0x110, "DocHeaderDep.path");
static_assert(offsetof(DocHeaderDep, path_byte_len) == 0x220, "DocHeaderDep.path_byte_len");
static_assert(offsetof(DocHeaderDep, dir_sep_off) == 0x224, "DocHeaderDep.dir_sep_off");
static_assert(offsetof(DocHeaderDep, field_228) == 0x228, "DocHeaderDep.field_228");
static_assert(offsetof(DocHeaderDep, ext_sep_off) == 0x22C, "DocHeaderDep.ext_sep_off");

// domain: content
struct DocHeaderLocale {  // 48 bytes (0x30)
    SSOString24 key;  // locale key string (capacity 16, 24 bytes)
    uint32_t locale_id;  // locale/region identifier
    char _pad_1C[4];
    SSOString8 value;  // locale-specific path (capacity 8, 16 bytes)
};
static_assert(sizeof(DocHeaderLocale) == 48, "DocHeaderLocale");
static_assert(offsetof(DocHeaderLocale, key) == 0x0, "DocHeaderLocale.key");
static_assert(offsetof(DocHeaderLocale, locale_id) == 0x18, "DocHeaderLocale.locale_id");
static_assert(offsetof(DocHeaderLocale, _pad_1C) == 0x1C, "DocHeaderLocale._pad_1C");
static_assert(offsetof(DocHeaderLocale, value) == 0x20, "DocHeaderLocale.value");

// domain: content
struct DocumentHeader {  // 96 bytes (0x60)
    uint32_t fourcc;  // product FourCC, validated against expected product FourCC
    uint32_t version;  // format version (max 8)
    uint32_t flags;  // (version > 0; v0 skips 8 bytes)
    uint8_t build_major;
    uint8_t build_minor;
    uint8_t build_revision;
    uint8_t build_flag;
    uint32_t build_lo;  // (v<5: duplicated from single source)
    uint32_t build_hi;  // (v>=5: separate field)
    int32_t field_18;  // default -1 (sentinel)
    uint32_t field_1C;  // (v>=2)
    uint32_t field_20;  // (v>=3)
    uint32_t field_24;
    uint32_t field_28;
    char _pad_2C[4];
    uint32_t dep_count;  // (v>=7)
    char _pad_34[4];
    uint32_t dep_capacity;
    uint32_t dep_grow;  // init 8
    DocHeaderDep * dep_entries;
    uint32_t locale_count;  // (v>=4)
    char _pad_4C[4];
    uint32_t locale_capacity;
    uint32_t locale_grow;  // init 8
    DocHeaderLocale * locale_entries;
};
static_assert(sizeof(DocumentHeader) == 96, "DocumentHeader");
static_assert(offsetof(DocumentHeader, fourcc) == 0x0, "DocumentHeader.fourcc");
static_assert(offsetof(DocumentHeader, version) == 0x4, "DocumentHeader.version");
static_assert(offsetof(DocumentHeader, flags) == 0x8, "DocumentHeader.flags");
static_assert(offsetof(DocumentHeader, build_major) == 0xC, "DocumentHeader.build_major");
static_assert(offsetof(DocumentHeader, build_minor) == 0xD, "DocumentHeader.build_minor");
static_assert(offsetof(DocumentHeader, build_revision) == 0xE, "DocumentHeader.build_revision");
static_assert(offsetof(DocumentHeader, build_flag) == 0xF, "DocumentHeader.build_flag");
static_assert(offsetof(DocumentHeader, build_lo) == 0x10, "DocumentHeader.build_lo");
static_assert(offsetof(DocumentHeader, build_hi) == 0x14, "DocumentHeader.build_hi");
static_assert(offsetof(DocumentHeader, field_18) == 0x18, "DocumentHeader.field_18");
static_assert(offsetof(DocumentHeader, field_1C) == 0x1C, "DocumentHeader.field_1C");
static_assert(offsetof(DocumentHeader, field_20) == 0x20, "DocumentHeader.field_20");
static_assert(offsetof(DocumentHeader, field_24) == 0x24, "DocumentHeader.field_24");
static_assert(offsetof(DocumentHeader, field_28) == 0x28, "DocumentHeader.field_28");
static_assert(offsetof(DocumentHeader, _pad_2C) == 0x2C, "DocumentHeader._pad_2C");
static_assert(offsetof(DocumentHeader, dep_count) == 0x30, "DocumentHeader.dep_count");
static_assert(offsetof(DocumentHeader, _pad_34) == 0x34, "DocumentHeader._pad_34");
static_assert(offsetof(DocumentHeader, dep_capacity) == 0x38, "DocumentHeader.dep_capacity");
static_assert(offsetof(DocumentHeader, dep_grow) == 0x3C, "DocumentHeader.dep_grow");
static_assert(offsetof(DocumentHeader, dep_entries) == 0x40, "DocumentHeader.dep_entries");
static_assert(offsetof(DocumentHeader, locale_count) == 0x48, "DocumentHeader.locale_count");
static_assert(offsetof(DocumentHeader, _pad_4C) == 0x4C, "DocumentHeader._pad_4C");
static_assert(offsetof(DocumentHeader, locale_capacity) == 0x50, "DocumentHeader.locale_capacity");
static_assert(offsetof(DocumentHeader, locale_grow) == 0x54, "DocumentHeader.locale_grow");
static_assert(offsetof(DocumentHeader, locale_entries) == 0x58, "DocumentHeader.locale_entries");

// domain: content
struct LocaleString {  // 88 bytes (0x58)
    SSOString8 str;  // 16 bytes — short string or heap ptr
    uint8_t locale_data[72];  // locale/translation metadata
};
static_assert(sizeof(LocaleString) == 88, "LocaleString");
static_assert(offsetof(LocaleString, str) == 0x0, "LocaleString.str");
static_assert(offsetof(LocaleString, locale_data) == 0x10, "LocaleString.locale_data");

// domain: content
struct DocumentInfo {  // 1640 bytes (0x668)
    int32_t mode;  // type/mode field
    uint8_t _pad_4[4];
    LocaleString locale0;  // 88 bytes (SSOString8 + 72B metadata)
    LocaleString locale1;  // 88 bytes
    SSOString300 description;  // capacity 300, 312 bytes (0x138)
    int32_t field_1F0;
    uint8_t _pad_1F4[4];
    SSOString256 website_url;  // capacity 256, 264 bytes: DocInfo/Website
    SSOString260 icon_path;  // capacity 260, 272 bytes: DocInfo/Icon (path entry)
    PathMeta16 icon_path_meta;
    int32_t field_420;
    uint8_t _pad_424[4];
    SSOString256 tutorial_file;  // capacity 256, 264 bytes: DocInfo/Tutorial/File
    int16_t field_530;
    int16_t field_532;
    char field_534;
    uint8_t _pad_535[3];
    int32_t field_538;
    int32_t field_53C;
    int32_t field_540;
    uint8_t _pad_544[4];
    SSOString256 cluster_parent;  // capacity 256, 264 bytes: DocInfo/ClusterParent
    uint32_t desc_count;
    uint8_t _pad_654[4];
    uint32_t desc_capacity;
    int32_t desc_flags;  // bit 31: heap flag; init 64
    int32_t * desc_array;  // heap pointer to int32 array
};
static_assert(sizeof(DocumentInfo) == 1640, "DocumentInfo");
static_assert(offsetof(DocumentInfo, mode) == 0x0, "DocumentInfo.mode");
static_assert(offsetof(DocumentInfo, _pad_4) == 0x4, "DocumentInfo._pad_4");
static_assert(offsetof(DocumentInfo, locale0) == 0x8, "DocumentInfo.locale0");
static_assert(offsetof(DocumentInfo, locale1) == 0x60, "DocumentInfo.locale1");
static_assert(offsetof(DocumentInfo, description) == 0xB8, "DocumentInfo.description");
static_assert(offsetof(DocumentInfo, field_1F0) == 0x1F0, "DocumentInfo.field_1F0");
static_assert(offsetof(DocumentInfo, _pad_1F4) == 0x1F4, "DocumentInfo._pad_1F4");
static_assert(offsetof(DocumentInfo, website_url) == 0x1F8, "DocumentInfo.website_url");
static_assert(offsetof(DocumentInfo, icon_path) == 0x300, "DocumentInfo.icon_path");
static_assert(offsetof(DocumentInfo, icon_path_meta) == 0x410, "DocumentInfo.icon_path_meta");
static_assert(offsetof(DocumentInfo, field_420) == 0x420, "DocumentInfo.field_420");
static_assert(offsetof(DocumentInfo, _pad_424) == 0x424, "DocumentInfo._pad_424");
static_assert(offsetof(DocumentInfo, tutorial_file) == 0x428, "DocumentInfo.tutorial_file");
static_assert(offsetof(DocumentInfo, field_530) == 0x530, "DocumentInfo.field_530");
static_assert(offsetof(DocumentInfo, field_532) == 0x532, "DocumentInfo.field_532");
static_assert(offsetof(DocumentInfo, field_534) == 0x534, "DocumentInfo.field_534");
static_assert(offsetof(DocumentInfo, _pad_535) == 0x535, "DocumentInfo._pad_535");
static_assert(offsetof(DocumentInfo, field_538) == 0x538, "DocumentInfo.field_538");
static_assert(offsetof(DocumentInfo, field_53C) == 0x53C, "DocumentInfo.field_53C");
static_assert(offsetof(DocumentInfo, field_540) == 0x540, "DocumentInfo.field_540");
static_assert(offsetof(DocumentInfo, _pad_544) == 0x544, "DocumentInfo._pad_544");
static_assert(offsetof(DocumentInfo, cluster_parent) == 0x548, "DocumentInfo.cluster_parent");
static_assert(offsetof(DocumentInfo, desc_count) == 0x650, "DocumentInfo.desc_count");
static_assert(offsetof(DocumentInfo, _pad_654) == 0x654, "DocumentInfo._pad_654");
static_assert(offsetof(DocumentInfo, desc_capacity) == 0x658, "DocumentInfo.desc_capacity");
static_assert(offsetof(DocumentInfo, desc_flags) == 0x65C, "DocumentInfo.desc_flags");
static_assert(offsetof(DocumentInfo, desc_array) == 0x660, "DocumentInfo.desc_array");

// domain: content
struct EraEntry {  // 16 bytes (0x10)
    const char * name;  // era name string
    uint64_t era_id;  // integer era identifier
};
static_assert(sizeof(EraEntry) == 16, "EraEntry");
static_assert(offsetof(EraEntry, name) == 0x0, "EraEntry.name");
static_assert(offsetof(EraEntry, era_id) == 0x8, "EraEntry.era_id");

// domain: content
struct ExpansionBaseMod {  // 16 bytes (0x10)
    const char * path;  // mod path
    uint64_t skip_check;  // 0 = verify the mod on disk, non-zero = skip the check
};
static_assert(sizeof(ExpansionBaseMod) == 16, "ExpansionBaseMod");
static_assert(offsetof(ExpansionBaseMod, path) == 0x0, "ExpansionBaseMod.path");
static_assert(offsetof(ExpansionBaseMod, skip_check) == 0x8, "ExpansionBaseMod.skip_check");

// domain: content
struct BlteChunkEntry {  // 24 bytes (0x18)
    uint8_t compressed_size_be[4];
    uint8_t decompressed_size_be[4];
    uint8_t md5[16];
};
static_assert(sizeof(BlteChunkEntry) == 24, "BlteChunkEntry");
static_assert(offsetof(BlteChunkEntry, compressed_size_be) == 0x0, "BlteChunkEntry.compressed_size_be");
static_assert(offsetof(BlteChunkEntry, decompressed_size_be) == 0x4, "BlteChunkEntry.decompressed_size_be");
static_assert(offsetof(BlteChunkEntry, md5) == 0x8, "BlteChunkEntry.md5");

// domain: content
struct BlteHeader {  // 12 bytes (0xC)
    uint32_t magic;
    uint8_t header_size_be[4];
    uint8_t table_format;
    uint8_t chunk_count_be[3];
};
static_assert(sizeof(BlteHeader) == 12, "BlteHeader");
static_assert(offsetof(BlteHeader, magic) == 0x0, "BlteHeader.magic");
static_assert(offsetof(BlteHeader, header_size_be) == 0x4, "BlteHeader.header_size_be");
static_assert(offsetof(BlteHeader, table_format) == 0x8, "BlteHeader.table_format");
static_assert(offsetof(BlteHeader, chunk_count_be) == 0x9, "BlteHeader.chunk_count_be");

// domain: content
struct EncodingCEKeyEntryHead {  // 6 bytes (0x6)
    uint8_t ekey_count;
    uint8_t content_size_be[5];
};
static_assert(sizeof(EncodingCEKeyEntryHead) == 6, "EncodingCEKeyEntryHead");
static_assert(offsetof(EncodingCEKeyEntryHead, ekey_count) == 0x0, "EncodingCEKeyEntryHead.ekey_count");
static_assert(offsetof(EncodingCEKeyEntryHead, content_size_be) == 0x1, "EncodingCEKeyEntryHead.content_size_be");

// domain: content
struct EncodingEKeySpecEntry {  // 25 bytes (0x19)
    uint8_t ekey[16];
    uint8_t espec_index_be[4];
    uint8_t enc_size_be[5];
};
static_assert(sizeof(EncodingEKeySpecEntry) == 25, "EncodingEKeySpecEntry");
static_assert(offsetof(EncodingEKeySpecEntry, ekey) == 0x0, "EncodingEKeySpecEntry.ekey");
static_assert(offsetof(EncodingEKeySpecEntry, espec_index_be) == 0x10, "EncodingEKeySpecEntry.espec_index_be");
static_assert(offsetof(EncodingEKeySpecEntry, enc_size_be) == 0x14, "EncodingEKeySpecEntry.enc_size_be");

// domain: content
struct EncodingHeader {  // 22 bytes (0x16)
    char magic[2];
    uint8_t version;
    uint8_t ckey_size;
    uint8_t ekey_size;
    uint8_t ce_page_kb_be[2];
    uint8_t e_page_kb_be[2];
    uint8_t ce_page_count_be[4];
    uint8_t e_page_count_be[4];
    uint8_t reserved;
    uint8_t espec_size_be[4];
};
static_assert(sizeof(EncodingHeader) == 22, "EncodingHeader");
static_assert(offsetof(EncodingHeader, magic) == 0x0, "EncodingHeader.magic");
static_assert(offsetof(EncodingHeader, version) == 0x2, "EncodingHeader.version");
static_assert(offsetof(EncodingHeader, ckey_size) == 0x3, "EncodingHeader.ckey_size");
static_assert(offsetof(EncodingHeader, ekey_size) == 0x4, "EncodingHeader.ekey_size");
static_assert(offsetof(EncodingHeader, ce_page_kb_be) == 0x5, "EncodingHeader.ce_page_kb_be");
static_assert(offsetof(EncodingHeader, e_page_kb_be) == 0x7, "EncodingHeader.e_page_kb_be");
static_assert(offsetof(EncodingHeader, ce_page_count_be) == 0x9, "EncodingHeader.ce_page_count_be");
static_assert(offsetof(EncodingHeader, e_page_count_be) == 0xD, "EncodingHeader.e_page_count_be");
static_assert(offsetof(EncodingHeader, reserved) == 0x11, "EncodingHeader.reserved");
static_assert(offsetof(EncodingHeader, espec_size_be) == 0x12, "EncodingHeader.espec_size_be");

// domain: content
struct EncodingPageIndexEntry {  // 32 bytes (0x20)
    uint8_t first_key[16];
    uint8_t page_md5[16];
};
static_assert(sizeof(EncodingPageIndexEntry) == 32, "EncodingPageIndexEntry");
static_assert(offsetof(EncodingPageIndexEntry, first_key) == 0x0, "EncodingPageIndexEntry.first_key");
static_assert(offsetof(EncodingPageIndexEntry, page_md5) == 0x10, "EncodingPageIndexEntry.page_md5");

// domain: content
struct MndxHeaderV1 {  // 40 bytes (0x28)
    char magic[4];
    uint32_t header_version;
    uint32_t format_version;
    uint32_t mar_table_offset;
    uint32_t mar_count;
    uint32_t mar_entry_size;
    uint32_t record_table_offset;
    uint32_t record_count;
    uint32_t group_count;
    uint32_t record_size;
};
static_assert(sizeof(MndxHeaderV1) == 40, "MndxHeaderV1");
static_assert(offsetof(MndxHeaderV1, magic) == 0x0, "MndxHeaderV1.magic");
static_assert(offsetof(MndxHeaderV1, header_version) == 0x4, "MndxHeaderV1.header_version");
static_assert(offsetof(MndxHeaderV1, format_version) == 0x8, "MndxHeaderV1.format_version");
static_assert(offsetof(MndxHeaderV1, mar_table_offset) == 0xC, "MndxHeaderV1.mar_table_offset");
static_assert(offsetof(MndxHeaderV1, mar_count) == 0x10, "MndxHeaderV1.mar_count");
static_assert(offsetof(MndxHeaderV1, mar_entry_size) == 0x14, "MndxHeaderV1.mar_entry_size");
static_assert(offsetof(MndxHeaderV1, record_table_offset) == 0x18, "MndxHeaderV1.record_table_offset");
static_assert(offsetof(MndxHeaderV1, record_count) == 0x1C, "MndxHeaderV1.record_count");
static_assert(offsetof(MndxHeaderV1, group_count) == 0x20, "MndxHeaderV1.group_count");
static_assert(offsetof(MndxHeaderV1, record_size) == 0x24, "MndxHeaderV1.record_size");

// domain: content
struct MndxHeader {  // 48 bytes (0x30)
    char magic[4];  // "MNDX"; else error 0x2001002C (C)
    uint32_t header_version;  // the client accepts <= 2, including 0 (C); CascLib does not check it
    uint32_t format_version;  // the client requires != 0, no upper bound, no other use (C); CascLib requires 1..2; 2 in 98745 (D)
    uint32_t build_id;  // version 2 only; the client zeroes both for version < 2 (C)
    uint32_t build_id2;  // stored, not compared (C); both = data build, 98745 (D)
    uint32_t mar_table_offset;
    uint32_t mar_count;  // <= 3 (C)
    uint32_t mar_entry_size;  // == 20 (C)
    uint32_t record_table_offset;
    uint32_t record_count;
    uint32_t group_count;  // == MAR1 item count (C)
    uint32_t record_size;  // == 24 (C)
};
static_assert(sizeof(MndxHeader) == 48, "MndxHeader");
static_assert(offsetof(MndxHeader, magic) == 0x0, "MndxHeader.magic");
static_assert(offsetof(MndxHeader, header_version) == 0x4, "MndxHeader.header_version");
static_assert(offsetof(MndxHeader, format_version) == 0x8, "MndxHeader.format_version");
static_assert(offsetof(MndxHeader, build_id) == 0xC, "MndxHeader.build_id");
static_assert(offsetof(MndxHeader, build_id2) == 0x10, "MndxHeader.build_id2");
static_assert(offsetof(MndxHeader, mar_table_offset) == 0x14, "MndxHeader.mar_table_offset");
static_assert(offsetof(MndxHeader, mar_count) == 0x18, "MndxHeader.mar_count");
static_assert(offsetof(MndxHeader, mar_entry_size) == 0x1C, "MndxHeader.mar_entry_size");
static_assert(offsetof(MndxHeader, record_table_offset) == 0x20, "MndxHeader.record_table_offset");
static_assert(offsetof(MndxHeader, record_count) == 0x24, "MndxHeader.record_count");
static_assert(offsetof(MndxHeader, group_count) == 0x28, "MndxHeader.group_count");
static_assert(offsetof(MndxHeader, record_size) == 0x2C, "MndxHeader.record_size");

// domain: content
struct MndxMarEntry {  // 20 bytes (0x14)
    uint32_t kind;  // slot: 0 packages, 1 file paths, 2 full names; other values fail (C)
    uint64_t size;  // used as a 64-bit read length and allocation size (C)
    uint64_t offset;
};
static_assert(sizeof(MndxMarEntry) == 20, "MndxMarEntry");
static_assert(offsetof(MndxMarEntry, kind) == 0x0, "MndxMarEntry.kind");
static_assert(offsetof(MndxMarEntry, size) == 0x4, "MndxMarEntry.size");
static_assert(offsetof(MndxMarEntry, offset) == 0xC, "MndxMarEntry.offset");

// domain: content
struct LocaleModEntry {  // 40 bytes (0x28)
    const char * mod;  // this mod's path
    const char * parent_0;  // dependency chain (NULL-terminated)
    const char * parent_1;
    const char * parent_2;
    const char * parent_3;
};
static_assert(sizeof(LocaleModEntry) == 40, "LocaleModEntry");
static_assert(offsetof(LocaleModEntry, mod) == 0x0, "LocaleModEntry.mod");
static_assert(offsetof(LocaleModEntry, parent_0) == 0x8, "LocaleModEntry.parent_0");
static_assert(offsetof(LocaleModEntry, parent_1) == 0x10, "LocaleModEntry.parent_1");
static_assert(offsetof(LocaleModEntry, parent_2) == 0x18, "LocaleModEntry.parent_2");
static_assert(offsetof(LocaleModEntry, parent_3) == 0x20, "LocaleModEntry.parent_3");

// domain: content
struct MapInfoPlayerEntry {  // 432 bytes (0x1B0)
    uint8_t controller;  // player slot identifier — see enum below
    uint8_t _pad_1[3];
    int32_t control_type;  // DUAL-USE — bounded 0..4 on read;
    SSOString80 name;  // player display name — cap=80, total 88 bytes
    int32_t team;  // 0-based team index (derived, see note)
    uint8_t _pad_64[4];
    SSOString256 ai_name;  // AI personality/build name — cap=256, total 264 bytes
    int32_t color_index;  // player color slot; read unconditionally
    int32_t handicap;  // version gate: version >= 6;
    uint32_t resource_flags;  // 1 dword via ReadDwords; version gate: version >= 0x0F
    uint8_t _pad_17C[4];
    SSOString40 ai_personality;  // AI personality string — cap=40, total 48 bytes;
};
static_assert(sizeof(MapInfoPlayerEntry) == 432, "MapInfoPlayerEntry");
static_assert(offsetof(MapInfoPlayerEntry, controller) == 0x0, "MapInfoPlayerEntry.controller");
static_assert(offsetof(MapInfoPlayerEntry, _pad_1) == 0x1, "MapInfoPlayerEntry._pad_1");
static_assert(offsetof(MapInfoPlayerEntry, control_type) == 0x4, "MapInfoPlayerEntry.control_type");
static_assert(offsetof(MapInfoPlayerEntry, name) == 0x8, "MapInfoPlayerEntry.name");
static_assert(offsetof(MapInfoPlayerEntry, team) == 0x60, "MapInfoPlayerEntry.team");
static_assert(offsetof(MapInfoPlayerEntry, _pad_64) == 0x64, "MapInfoPlayerEntry._pad_64");
static_assert(offsetof(MapInfoPlayerEntry, ai_name) == 0x68, "MapInfoPlayerEntry.ai_name");
static_assert(offsetof(MapInfoPlayerEntry, color_index) == 0x170, "MapInfoPlayerEntry.color_index");
static_assert(offsetof(MapInfoPlayerEntry, handicap) == 0x174, "MapInfoPlayerEntry.handicap");
static_assert(offsetof(MapInfoPlayerEntry, resource_flags) == 0x178, "MapInfoPlayerEntry.resource_flags");
static_assert(offsetof(MapInfoPlayerEntry, _pad_17C) == 0x17C, "MapInfoPlayerEntry._pad_17C");
static_assert(offsetof(MapInfoPlayerEntry, ai_personality) == 0x180, "MapInfoPlayerEntry.ai_personality");

// domain: content
struct ModDescriptor {  // 32 bytes (0x20)
    const char * name;  // short key: "Core", "LibertyMod", ...
    const char * path;  // archive path: "Mods/Core.SC2Mod", ...
    uint32_t type_flags;  // bits below
    uint32_t era_idx;  // 0 = WoL/none, 1 = HotS, 2 = LotV
    uint32_t fourcc;  // little-endian FourCC brand tag; 0 = none
    uint32_t _pad_1C;
};
static_assert(sizeof(ModDescriptor) == 32, "ModDescriptor");
static_assert(offsetof(ModDescriptor, name) == 0x0, "ModDescriptor.name");
static_assert(offsetof(ModDescriptor, path) == 0x8, "ModDescriptor.path");
static_assert(offsetof(ModDescriptor, type_flags) == 0x10, "ModDescriptor.type_flags");
static_assert(offsetof(ModDescriptor, era_idx) == 0x14, "ModDescriptor.era_idx");
static_assert(offsetof(ModDescriptor, fourcc) == 0x18, "ModDescriptor.fourcc");
static_assert(offsetof(ModDescriptor, _pad_1C) == 0x1C, "ModDescriptor._pad_1C");

// domain: content
struct MultiModEntry {  // 16 bytes (0x10)
    const char * path;  // mod path
    uint64_t requires_prev;  // 0=standalone, 1=stacks on previous
};
static_assert(sizeof(MultiModEntry) == 16, "MultiModEntry");
static_assert(offsetof(MultiModEntry, path) == 0x0, "MultiModEntry.path");
static_assert(offsetof(MultiModEntry, requires_prev) == 0x8, "MultiModEntry.requires_prev");

// domain: content
struct NGDPBuildConfigData {  // 80 bytes (0x50)
    uint8_t root_hash[16];  // "root" — VFS root content key
    uint8_t install_hash[16];  // "install" — first install content key
    uint8_t build_fixed_hash[16];  // "build-fixed-hash" — version identity hash
    uint8_t build_replay_hash[16];  // "build-replay-hash" — simulation compatibility hash
    uint32_t build_number;  // from "build-name" digit substring
    char _pad_44[4];
    uint8_t _gap_48[8];
};
static_assert(sizeof(NGDPBuildConfigData) == 80, "NGDPBuildConfigData");
static_assert(offsetof(NGDPBuildConfigData, root_hash) == 0x0, "NGDPBuildConfigData.root_hash");
static_assert(offsetof(NGDPBuildConfigData, install_hash) == 0x10, "NGDPBuildConfigData.install_hash");
static_assert(offsetof(NGDPBuildConfigData, build_fixed_hash) == 0x20, "NGDPBuildConfigData.build_fixed_hash");
static_assert(offsetof(NGDPBuildConfigData, build_replay_hash) == 0x30, "NGDPBuildConfigData.build_replay_hash");
static_assert(offsetof(NGDPBuildConfigData, build_number) == 0x40, "NGDPBuildConfigData.build_number");
static_assert(offsetof(NGDPBuildConfigData, _pad_44) == 0x44, "NGDPBuildConfigData._pad_44");

// domain: content
struct NGDPCdnConfig {  // 460 bytes (0x1CC)
    SSOString32 product_str;  // Product!STRING:0
    SSOString32 branch_str;  // Branch!STRING:0 — e.g. "eu"
    uint8_t active_flag;  // Active!DEC:1
    char build_key_lo[16];  // Build Key: first 16 bytes of the 24-byte key object
    char build_key_hi[8];  // remaining 8 bytes
    char bgdl_key_lo[16];  // BGDL Key: first 16 bytes
    char bgdl_key_hi[8];  // remaining 8 bytes
    char cdn_key_lo[16];  // CDN Key: first 16 bytes
    char cdn_key_hi[8];  // remaining 8 bytes
    char install_key_lo[16];  // Install Key: first 16 bytes
    char install_key_hi[8];  // remaining 8 bytes
    char keyring_lo[16];  // KeyRing: first 16 bytes
    char keyring_hi[8];  // remaining 8 bytes
    char _pad_C9[7];
    SSOString32 cdn_path_str;  // CDN Path!STRING:0 — e.g. "tpr/sc2"
    char cdn_hosts_vec[24];  // CDN Hosts: string vector
    char cdn_servers_vec[24];  // CDN Servers: string vector
    SSOString32 tags_str;  // Tags!STRING:0
    SSOString32 armadillo_str;  // Armadillo!STRING:0 — key name
    SSOString32 last_activated_str;  // Last Activated!STRING:0
    SSOString32 version_str;  // Version!STRING:0
    uint32_t init_flag;  // set to 1 after the first read
};
static_assert(sizeof(NGDPCdnConfig) == 460, "NGDPCdnConfig");
static_assert(offsetof(NGDPCdnConfig, product_str) == 0x0, "NGDPCdnConfig.product_str");
static_assert(offsetof(NGDPCdnConfig, branch_str) == 0x28, "NGDPCdnConfig.branch_str");
static_assert(offsetof(NGDPCdnConfig, active_flag) == 0x50, "NGDPCdnConfig.active_flag");
static_assert(offsetof(NGDPCdnConfig, build_key_lo) == 0x51, "NGDPCdnConfig.build_key_lo");
static_assert(offsetof(NGDPCdnConfig, build_key_hi) == 0x61, "NGDPCdnConfig.build_key_hi");
static_assert(offsetof(NGDPCdnConfig, bgdl_key_lo) == 0x69, "NGDPCdnConfig.bgdl_key_lo");
static_assert(offsetof(NGDPCdnConfig, bgdl_key_hi) == 0x79, "NGDPCdnConfig.bgdl_key_hi");
static_assert(offsetof(NGDPCdnConfig, cdn_key_lo) == 0x81, "NGDPCdnConfig.cdn_key_lo");
static_assert(offsetof(NGDPCdnConfig, cdn_key_hi) == 0x91, "NGDPCdnConfig.cdn_key_hi");
static_assert(offsetof(NGDPCdnConfig, install_key_lo) == 0x99, "NGDPCdnConfig.install_key_lo");
static_assert(offsetof(NGDPCdnConfig, install_key_hi) == 0xA9, "NGDPCdnConfig.install_key_hi");
static_assert(offsetof(NGDPCdnConfig, keyring_lo) == 0xB1, "NGDPCdnConfig.keyring_lo");
static_assert(offsetof(NGDPCdnConfig, keyring_hi) == 0xC1, "NGDPCdnConfig.keyring_hi");
static_assert(offsetof(NGDPCdnConfig, _pad_C9) == 0xC9, "NGDPCdnConfig._pad_C9");
static_assert(offsetof(NGDPCdnConfig, cdn_path_str) == 0xD0, "NGDPCdnConfig.cdn_path_str");
static_assert(offsetof(NGDPCdnConfig, cdn_hosts_vec) == 0xF8, "NGDPCdnConfig.cdn_hosts_vec");
static_assert(offsetof(NGDPCdnConfig, cdn_servers_vec) == 0x110, "NGDPCdnConfig.cdn_servers_vec");
static_assert(offsetof(NGDPCdnConfig, tags_str) == 0x128, "NGDPCdnConfig.tags_str");
static_assert(offsetof(NGDPCdnConfig, armadillo_str) == 0x150, "NGDPCdnConfig.armadillo_str");
static_assert(offsetof(NGDPCdnConfig, last_activated_str) == 0x178, "NGDPCdnConfig.last_activated_str");
static_assert(offsetof(NGDPCdnConfig, version_str) == 0x1A0, "NGDPCdnConfig.version_str");
static_assert(offsetof(NGDPCdnConfig, init_flag) == 0x1C8, "NGDPCdnConfig.init_flag");

// domain: content
enum class NGDPDownloadState : uint32_t {
    DLSTATE_NEW = 0x0,
    DLSTATE_QUEUED = 0x1,
    DLSTATE_INFLIGHT = 0x2,
    DLSTATE_STOPPING = 0x3,
    DLSTATE_PREEMPTED = 0x4,
    DLSTATE_SUCCESS = 0x5,
    DLSTATE_FAILED = 0x6,
    DLSTATE_CANCELED = 0x7,
};
static_assert(sizeof(NGDPDownloadState) == 4, "NGDPDownloadState");

// domain: content
struct SSOPath288 {  // 288 bytes (0x120)
    SSOString260 str;  // size_x4 @ +0x00, cap_flags @ +0x04, data[264] @ +0x08
    uint32_t byte_len;  // cached byte count
    int32_t root_end;  // end of the drive / UNC root prefix (X:, X:\, \\srv\share\); -1 = not computed
    int32_t file_start;  // start of the last path segment; -1 = not computed
    int32_t ext_start;  // index of the last '.' of the last segment, else the length; -1 = not computed
};
static_assert(sizeof(SSOPath288) == 288, "SSOPath288");
static_assert(offsetof(SSOPath288, str) == 0x0, "SSOPath288.str");
static_assert(offsetof(SSOPath288, byte_len) == 0x110, "SSOPath288.byte_len");
static_assert(offsetof(SSOPath288, root_end) == 0x114, "SSOPath288.root_end");
static_assert(offsetof(SSOPath288, file_start) == 0x118, "SSOPath288.file_start");
static_assert(offsetof(SSOPath288, ext_start) == 0x11C, "SSOPath288.ext_start");

// domain: content
struct NGDPDownloadRequest {  // 848 bytes (0x350)
    uint8_t object_header[8];  // object header
    uint32_t flags;  // state/list membership flags
    char _pad_C[4];
    int64_t list_fwd;  // intrusive list: next ptr (incoming/pending queues)
    int64_t list_bwd;  // intrusive list: prev ptr
    uint32_t priority_queue_key;  // sort key for pending-queue insertion
    char _pad_24[4];
    int64_t list2_fwd;  // second intrusive list (completed queue)
    int64_t list2_bwd;
    int64_t field_38;  // init=40; role TBD
    int64_t field_40;  // init=0; role TBD
    int64_t field_48;  // init=0; role TBD
    uint8_t field_50[8];  // signed int64; init=64; role TBD
    uint32_t request_id;  // sequential id per request
    char _pad_5C[4];
    SSOPath288 path;  // local file path
    SSOPath288 remote_key;  // remote CDN key / hash string
    uint8_t ngdp_content_hash[16];  // 16-byte NGDP content hash (low 16 bytes of the content key)
    uint8_t ngdp_content_hash2[16];  // high 16 bytes + flags (BYTE8 = -1 if valid)
    int64_t ngdp_handle;  // NNGDP async operation handle
    int64_t file_offset;  // file offset for range request
    int64_t file_size;  // expected content size
    uint32_t priority_packed;  // priority word, byte[0] — big-endian int24
    char _pad_2DC[4];
    int64_t reader_ref;  // back-ptr to owning NGDP reader
    int64_t callback_fn;  // completion callback fn ptr
    int64_t callback_userdata;  // completion callback user data
    int64_t bytes_fetched;  // bytes received so far
    NGDPDownloadState state;  // request state (see enum above)
    uint16_t cancel_flag;  // init=0x0100; CancelRequest sets to 1
    char _pad_306[2];
    int64_t field_308;  // NGDP secondary handle; role TBD
    int64_t field_310;  // NGDP secondary handle; role TBD
    uint32_t result_size_x4;  // SSOString32 packed len
    uint32_t result_cap_flags;  // SSOString32 flags
    char result_data[32];  // SSOString32 inline buffer (capacity 32)
    uint32_t result_code;  // result/error code (init=1)
    uint32_t result_extra_a;  // init=33; role TBD
    uint32_t result_extra_b;  // init=0; role TBD
    uint32_t result_extra_c;  // init=0; role TBD
};
static_assert(sizeof(NGDPDownloadRequest) == 848, "NGDPDownloadRequest");
static_assert(offsetof(NGDPDownloadRequest, object_header) == 0x0, "NGDPDownloadRequest.object_header");
static_assert(offsetof(NGDPDownloadRequest, flags) == 0x8, "NGDPDownloadRequest.flags");
static_assert(offsetof(NGDPDownloadRequest, _pad_C) == 0xC, "NGDPDownloadRequest._pad_C");
static_assert(offsetof(NGDPDownloadRequest, list_fwd) == 0x10, "NGDPDownloadRequest.list_fwd");
static_assert(offsetof(NGDPDownloadRequest, list_bwd) == 0x18, "NGDPDownloadRequest.list_bwd");
static_assert(offsetof(NGDPDownloadRequest, priority_queue_key) == 0x20, "NGDPDownloadRequest.priority_queue_key");
static_assert(offsetof(NGDPDownloadRequest, _pad_24) == 0x24, "NGDPDownloadRequest._pad_24");
static_assert(offsetof(NGDPDownloadRequest, list2_fwd) == 0x28, "NGDPDownloadRequest.list2_fwd");
static_assert(offsetof(NGDPDownloadRequest, list2_bwd) == 0x30, "NGDPDownloadRequest.list2_bwd");
static_assert(offsetof(NGDPDownloadRequest, field_38) == 0x38, "NGDPDownloadRequest.field_38");
static_assert(offsetof(NGDPDownloadRequest, field_40) == 0x40, "NGDPDownloadRequest.field_40");
static_assert(offsetof(NGDPDownloadRequest, field_48) == 0x48, "NGDPDownloadRequest.field_48");
static_assert(offsetof(NGDPDownloadRequest, field_50) == 0x50, "NGDPDownloadRequest.field_50");
static_assert(offsetof(NGDPDownloadRequest, request_id) == 0x58, "NGDPDownloadRequest.request_id");
static_assert(offsetof(NGDPDownloadRequest, _pad_5C) == 0x5C, "NGDPDownloadRequest._pad_5C");
static_assert(offsetof(NGDPDownloadRequest, path) == 0x60, "NGDPDownloadRequest.path");
static_assert(offsetof(NGDPDownloadRequest, remote_key) == 0x180, "NGDPDownloadRequest.remote_key");
static_assert(offsetof(NGDPDownloadRequest, ngdp_content_hash) == 0x2A0, "NGDPDownloadRequest.ngdp_content_hash");
static_assert(offsetof(NGDPDownloadRequest, ngdp_content_hash2) == 0x2B0, "NGDPDownloadRequest.ngdp_content_hash2");
static_assert(offsetof(NGDPDownloadRequest, ngdp_handle) == 0x2C0, "NGDPDownloadRequest.ngdp_handle");
static_assert(offsetof(NGDPDownloadRequest, file_offset) == 0x2C8, "NGDPDownloadRequest.file_offset");
static_assert(offsetof(NGDPDownloadRequest, file_size) == 0x2D0, "NGDPDownloadRequest.file_size");
static_assert(offsetof(NGDPDownloadRequest, priority_packed) == 0x2D8, "NGDPDownloadRequest.priority_packed");
static_assert(offsetof(NGDPDownloadRequest, _pad_2DC) == 0x2DC, "NGDPDownloadRequest._pad_2DC");
static_assert(offsetof(NGDPDownloadRequest, reader_ref) == 0x2E0, "NGDPDownloadRequest.reader_ref");
static_assert(offsetof(NGDPDownloadRequest, callback_fn) == 0x2E8, "NGDPDownloadRequest.callback_fn");
static_assert(offsetof(NGDPDownloadRequest, callback_userdata) == 0x2F0, "NGDPDownloadRequest.callback_userdata");
static_assert(offsetof(NGDPDownloadRequest, bytes_fetched) == 0x2F8, "NGDPDownloadRequest.bytes_fetched");
static_assert(offsetof(NGDPDownloadRequest, state) == 0x300, "NGDPDownloadRequest.state");
static_assert(offsetof(NGDPDownloadRequest, cancel_flag) == 0x304, "NGDPDownloadRequest.cancel_flag");
static_assert(offsetof(NGDPDownloadRequest, _pad_306) == 0x306, "NGDPDownloadRequest._pad_306");
static_assert(offsetof(NGDPDownloadRequest, field_308) == 0x308, "NGDPDownloadRequest.field_308");
static_assert(offsetof(NGDPDownloadRequest, field_310) == 0x310, "NGDPDownloadRequest.field_310");
static_assert(offsetof(NGDPDownloadRequest, result_size_x4) == 0x318, "NGDPDownloadRequest.result_size_x4");
static_assert(offsetof(NGDPDownloadRequest, result_cap_flags) == 0x31C, "NGDPDownloadRequest.result_cap_flags");
static_assert(offsetof(NGDPDownloadRequest, result_data) == 0x320, "NGDPDownloadRequest.result_data");
static_assert(offsetof(NGDPDownloadRequest, result_code) == 0x340, "NGDPDownloadRequest.result_code");
static_assert(offsetof(NGDPDownloadRequest, result_extra_a) == 0x344, "NGDPDownloadRequest.result_extra_a");
static_assert(offsetof(NGDPDownloadRequest, result_extra_b) == 0x348, "NGDPDownloadRequest.result_extra_b");
static_assert(offsetof(NGDPDownloadRequest, result_extra_c) == 0x34C, "NGDPDownloadRequest.result_extra_c");

// domain: content
struct NGDPCoordGlobals {  // 280 bytes (0x118)
    uint64_t pending_session_reader;  // reader being activated; cleared to 0 once activation has called through it
    uint64_t _reserved_08;  // unnamed qword; purpose unconfirmed
    uint32_t request_id_counter;  // auto-increments per RequestFile call
    uint8_t streaming_active;  // 1 while coordinator thread is running
    char _pad_15[3];
    uint8_t pause_event[8];  // HANDLE; thread waits here when pause_count > 0
    NGDPDownloadRequest * incoming_queue_head;  // intrusive list head (incoming)
    NGDPDownloadRequest * incoming_queue_tail;  // intrusive list tail (incoming)
    CRITICAL_SECTION queue_lock;  // 40B — protects all queue ops
    uint64_t cancel_handle;  // active NNGDP cancel token for current request
    NGDPDownloadRequest * pending_queue_head;  // priority-sorted pending queue head
    uint32_t pending_count;  // items in pending queue
    char _pad_6C[4];
    NGDPDownloadRequest * completed_queue_head;  // completed-but-not-dispatched queue head
    NGDPDownloadRequest * completed_queue_tail;  // completed queue tail
    uint8_t resume_event[8];  // HANDLE; signaled to wake coordinator thread
    CRITICAL_SECTION callback_lock;  // 40B — held while firing callback
    uint64_t thread_context;  // Concurrency::_ContextCallback descriptor ptr
    char _pad_B8[16];
    uint32_t idle_start_tick;  // GetTickCount when queue first went idle
    uint32_t pause_count;  // nested pause depth (Pause/Unpause)
    NGDPDownloadRequest * active_request;  // request being dispatched (callback lock held)
    uint32_t enqueued_count;  // total items enqueued (incoming + pending)
    uint32_t download_state;  // (atomic) CAS state machine for in-flight dl
    NGDPDownloadRequest * current_request;  // request currently being downloaded
    uint32_t completed_count;  // total dispatched callbacks
    uint32_t success_count;
    uint64_t bytes_inflight;  // bytes in active download
    uint64_t success_bytes;
    uint32_t canceled_count;
    uint32_t failed_count;
    uint64_t canceled_bytes;
    uint64_t failed_bytes;
};
static_assert(sizeof(NGDPCoordGlobals) == 280, "NGDPCoordGlobals");
static_assert(offsetof(NGDPCoordGlobals, pending_session_reader) == 0x0, "NGDPCoordGlobals.pending_session_reader");
static_assert(offsetof(NGDPCoordGlobals, _reserved_08) == 0x8, "NGDPCoordGlobals._reserved_08");
static_assert(offsetof(NGDPCoordGlobals, request_id_counter) == 0x10, "NGDPCoordGlobals.request_id_counter");
static_assert(offsetof(NGDPCoordGlobals, streaming_active) == 0x14, "NGDPCoordGlobals.streaming_active");
static_assert(offsetof(NGDPCoordGlobals, _pad_15) == 0x15, "NGDPCoordGlobals._pad_15");
static_assert(offsetof(NGDPCoordGlobals, pause_event) == 0x18, "NGDPCoordGlobals.pause_event");
static_assert(offsetof(NGDPCoordGlobals, incoming_queue_head) == 0x20, "NGDPCoordGlobals.incoming_queue_head");
static_assert(offsetof(NGDPCoordGlobals, incoming_queue_tail) == 0x28, "NGDPCoordGlobals.incoming_queue_tail");
static_assert(offsetof(NGDPCoordGlobals, queue_lock) == 0x30, "NGDPCoordGlobals.queue_lock");
static_assert(offsetof(NGDPCoordGlobals, cancel_handle) == 0x58, "NGDPCoordGlobals.cancel_handle");
static_assert(offsetof(NGDPCoordGlobals, pending_queue_head) == 0x60, "NGDPCoordGlobals.pending_queue_head");
static_assert(offsetof(NGDPCoordGlobals, pending_count) == 0x68, "NGDPCoordGlobals.pending_count");
static_assert(offsetof(NGDPCoordGlobals, _pad_6C) == 0x6C, "NGDPCoordGlobals._pad_6C");
static_assert(offsetof(NGDPCoordGlobals, completed_queue_head) == 0x70, "NGDPCoordGlobals.completed_queue_head");
static_assert(offsetof(NGDPCoordGlobals, completed_queue_tail) == 0x78, "NGDPCoordGlobals.completed_queue_tail");
static_assert(offsetof(NGDPCoordGlobals, resume_event) == 0x80, "NGDPCoordGlobals.resume_event");
static_assert(offsetof(NGDPCoordGlobals, callback_lock) == 0x88, "NGDPCoordGlobals.callback_lock");
static_assert(offsetof(NGDPCoordGlobals, thread_context) == 0xB0, "NGDPCoordGlobals.thread_context");
static_assert(offsetof(NGDPCoordGlobals, _pad_B8) == 0xB8, "NGDPCoordGlobals._pad_B8");
static_assert(offsetof(NGDPCoordGlobals, idle_start_tick) == 0xC8, "NGDPCoordGlobals.idle_start_tick");
static_assert(offsetof(NGDPCoordGlobals, pause_count) == 0xCC, "NGDPCoordGlobals.pause_count");
static_assert(offsetof(NGDPCoordGlobals, active_request) == 0xD0, "NGDPCoordGlobals.active_request");
static_assert(offsetof(NGDPCoordGlobals, enqueued_count) == 0xD8, "NGDPCoordGlobals.enqueued_count");
static_assert(offsetof(NGDPCoordGlobals, download_state) == 0xDC, "NGDPCoordGlobals.download_state");
static_assert(offsetof(NGDPCoordGlobals, current_request) == 0xE0, "NGDPCoordGlobals.current_request");
static_assert(offsetof(NGDPCoordGlobals, completed_count) == 0xE8, "NGDPCoordGlobals.completed_count");
static_assert(offsetof(NGDPCoordGlobals, success_count) == 0xEC, "NGDPCoordGlobals.success_count");
static_assert(offsetof(NGDPCoordGlobals, bytes_inflight) == 0xF0, "NGDPCoordGlobals.bytes_inflight");
static_assert(offsetof(NGDPCoordGlobals, success_bytes) == 0xF8, "NGDPCoordGlobals.success_bytes");
static_assert(offsetof(NGDPCoordGlobals, canceled_count) == 0x100, "NGDPCoordGlobals.canceled_count");
static_assert(offsetof(NGDPCoordGlobals, failed_count) == 0x104, "NGDPCoordGlobals.failed_count");
static_assert(offsetof(NGDPCoordGlobals, canceled_bytes) == 0x108, "NGDPCoordGlobals.canceled_bytes");
static_assert(offsetof(NGDPCoordGlobals, failed_bytes) == 0x110, "NGDPCoordGlobals.failed_bytes");

// domain: content
struct NGDPInitGlobals {  // 80 bytes (0x50)
    uint64_t init_lock;  // CAS spin lock protecting initialization
    CRITICAL_SECTION field_8;  // 40B; role TBD
    uint64_t nngdp_session;  // NNGDP session object ptr (set by the init start routine)
    uint32_t session_mode;  // atomic; see Session Mode State Machine
    uint8_t init_in_progress;  // set to 1 at the start of initialization
    uint8_t cancel_requested;  // set to 1 by the cancel request; checked by the init thread
    uint16_t _pad_3E;
    uint32_t field_40;  // error-message string: size field
    uint32_t field_44;  // error-message string: flags
    uint64_t field_48;  // error-message string: data pointer
};
static_assert(sizeof(NGDPInitGlobals) == 80, "NGDPInitGlobals");
static_assert(offsetof(NGDPInitGlobals, init_lock) == 0x0, "NGDPInitGlobals.init_lock");
static_assert(offsetof(NGDPInitGlobals, field_8) == 0x8, "NGDPInitGlobals.field_8");
static_assert(offsetof(NGDPInitGlobals, nngdp_session) == 0x30, "NGDPInitGlobals.nngdp_session");
static_assert(offsetof(NGDPInitGlobals, session_mode) == 0x38, "NGDPInitGlobals.session_mode");
static_assert(offsetof(NGDPInitGlobals, init_in_progress) == 0x3C, "NGDPInitGlobals.init_in_progress");
static_assert(offsetof(NGDPInitGlobals, cancel_requested) == 0x3D, "NGDPInitGlobals.cancel_requested");
static_assert(offsetof(NGDPInitGlobals, _pad_3E) == 0x3E, "NGDPInitGlobals._pad_3E");
static_assert(offsetof(NGDPInitGlobals, field_40) == 0x40, "NGDPInitGlobals.field_40");
static_assert(offsetof(NGDPInitGlobals, field_44) == 0x44, "NGDPInitGlobals.field_44");
static_assert(offsetof(NGDPInitGlobals, field_48) == 0x48, "NGDPInitGlobals.field_48");

// domain: content
struct MarBaseValue {  // 12 bytes (0xC)
    uint32_t base;  // ones before this 512-bit block
    uint32_t packed[2];  // ones before 64-bit sub-block k of the block, k = 1..7: rel1 = p0 & 0x7F, rel2 = p0 >> 7 & 0xFF, rel3 = p0 >> 15 & 0xFF, rel4 = p0 >> 23, rel5 = p1 & 0x1FF, rel6 = p1 >> 9 & 0x1FF, rel7 = p1 >> 18 & 0x1FF
};
static_assert(sizeof(MarBaseValue) == 12, "MarBaseValue");
static_assert(offsetof(MarBaseValue, base) == 0x0, "MarBaseValue.base");
static_assert(offsetof(MarBaseValue, packed) == 0x4, "MarBaseValue.packed");

// domain: content
struct MarBaseValueArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    MarBaseValue * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarBaseValueArray) == 48, "MarBaseValueArray");
static_assert(offsetof(MarBaseValueArray, owned_buf) == 0x0, "MarBaseValueArray.owned_buf");
static_assert(offsetof(MarBaseValueArray, owned_aux) == 0x8, "MarBaseValueArray.owned_aux");
static_assert(offsetof(MarBaseValueArray, data) == 0x10, "MarBaseValueArray.data");
static_assert(offsetof(MarBaseValueArray, count) == 0x18, "MarBaseValueArray.count");
static_assert(offsetof(MarBaseValueArray, capacity) == 0x20, "MarBaseValueArray.capacity");
static_assert(offsetof(MarBaseValueArray, borrowed) == 0x28, "MarBaseValueArray.borrowed");
static_assert(offsetof(MarBaseValueArray, _pad_29) == 0x29, "MarBaseValueArray._pad_29");

// domain: content
struct MarDwordArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    uint32_t * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarDwordArray) == 48, "MarDwordArray");
static_assert(offsetof(MarDwordArray, owned_buf) == 0x0, "MarDwordArray.owned_buf");
static_assert(offsetof(MarDwordArray, owned_aux) == 0x8, "MarDwordArray.owned_aux");
static_assert(offsetof(MarDwordArray, data) == 0x10, "MarDwordArray.data");
static_assert(offsetof(MarDwordArray, count) == 0x18, "MarDwordArray.count");
static_assert(offsetof(MarDwordArray, capacity) == 0x20, "MarDwordArray.capacity");
static_assert(offsetof(MarDwordArray, borrowed) == 0x28, "MarDwordArray.borrowed");
static_assert(offsetof(MarDwordArray, _pad_29) == 0x29, "MarDwordArray._pad_29");

// domain: content
struct MarBitEntryArray {  // 72 bytes (0x48)
    MarDwordArray data;
    uint64_t bits_per_entry;
    uint32_t mask;
    uint32_t _pad_3C;
    uint64_t entry_count;
};
static_assert(sizeof(MarBitEntryArray) == 72, "MarBitEntryArray");
static_assert(offsetof(MarBitEntryArray, data) == 0x0, "MarBitEntryArray.data");
static_assert(offsetof(MarBitEntryArray, bits_per_entry) == 0x30, "MarBitEntryArray.bits_per_entry");
static_assert(offsetof(MarBitEntryArray, mask) == 0x38, "MarBitEntryArray.mask");
static_assert(offsetof(MarBitEntryArray, _pad_3C) == 0x3C, "MarBitEntryArray._pad_3C");
static_assert(offsetof(MarBitEntryArray, entry_count) == 0x40, "MarBitEntryArray.entry_count");

// domain: content
struct MarByteArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    uint8_t * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarByteArray) == 48, "MarByteArray");
static_assert(offsetof(MarByteArray, owned_buf) == 0x0, "MarByteArray.owned_buf");
static_assert(offsetof(MarByteArray, owned_aux) == 0x8, "MarByteArray.owned_aux");
static_assert(offsetof(MarByteArray, data) == 0x10, "MarByteArray.data");
static_assert(offsetof(MarByteArray, count) == 0x18, "MarByteArray.count");
static_assert(offsetof(MarByteArray, capacity) == 0x20, "MarByteArray.capacity");
static_assert(offsetof(MarByteArray, borrowed) == 0x28, "MarByteArray.borrowed");
static_assert(offsetof(MarByteArray, _pad_29) == 0x29, "MarByteArray._pad_29");

// domain: content
struct MarCharVec {  // 48 bytes (0x30)
    char * owned_buf;
    char * data;
    char * data_dup;  // write-only copy of data (set by Reserve / PushBack); never read
    uint64_t size;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarCharVec) == 48, "MarCharVec");
static_assert(offsetof(MarCharVec, owned_buf) == 0x0, "MarCharVec.owned_buf");
static_assert(offsetof(MarCharVec, data) == 0x8, "MarCharVec.data");
static_assert(offsetof(MarCharVec, data_dup) == 0x10, "MarCharVec.data_dup");
static_assert(offsetof(MarCharVec, size) == 0x18, "MarCharVec.size");
static_assert(offsetof(MarCharVec, capacity) == 0x20, "MarCharVec.capacity");
static_assert(offsetof(MarCharVec, borrowed) == 0x28, "MarCharVec.borrowed");
static_assert(offsetof(MarCharVec, _pad_29) == 0x29, "MarCharVec._pad_29");

// domain: content
struct MarConfig {  // 24 bytes (0x18)
    uint64_t num_tries;
    uint32_t cache_level;
    uint32_t tail_mode;
    uint32_t node_order;
    uint32_t _pad_14;
};
static_assert(sizeof(MarConfig) == 24, "MarConfig");
static_assert(offsetof(MarConfig, num_tries) == 0x0, "MarConfig.num_tries");
static_assert(offsetof(MarConfig, cache_level) == 0x8, "MarConfig.cache_level");
static_assert(offsetof(MarConfig, tail_mode) == 0xC, "MarConfig.tail_mode");
static_assert(offsetof(MarConfig, node_order) == 0x10, "MarConfig.node_order");
static_assert(offsetof(MarConfig, _pad_14) == 0x14, "MarConfig._pad_14");

// domain: content
struct MarHashArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    MarHashEntry * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarHashArray) == 48, "MarHashArray");
static_assert(offsetof(MarHashArray, owned_buf) == 0x0, "MarHashArray.owned_buf");
static_assert(offsetof(MarHashArray, owned_aux) == 0x8, "MarHashArray.owned_aux");
static_assert(offsetof(MarHashArray, data) == 0x10, "MarHashArray.data");
static_assert(offsetof(MarHashArray, count) == 0x18, "MarHashArray.count");
static_assert(offsetof(MarHashArray, capacity) == 0x20, "MarHashArray.capacity");
static_assert(offsetof(MarHashArray, borrowed) == 0x28, "MarHashArray.borrowed");
static_assert(offsetof(MarHashArray, _pad_29) == 0x29, "MarHashArray._pad_29");

// domain: content
struct MarMapView {  // 48 bytes (0x30)
    const uint8_t * cursor;
    void * mapped_view;  // handle-style field, stays null: the only creator uses SetBuffer on memory
    uint64_t remaining;
    uint64_t unused_18;  // zeroed by the constructor and SetBuffer, only exchanged by Swap
    void * mapping_handle;
    void * file_handle;
};
static_assert(sizeof(MarMapView) == 48, "MarMapView");
static_assert(offsetof(MarMapView, cursor) == 0x0, "MarMapView.cursor");
static_assert(offsetof(MarMapView, mapped_view) == 0x8, "MarMapView.mapped_view");
static_assert(offsetof(MarMapView, remaining) == 0x10, "MarMapView.remaining");
static_assert(offsetof(MarMapView, unused_18) == 0x18, "MarMapView.unused_18");
static_assert(offsetof(MarMapView, mapping_handle) == 0x20, "MarMapView.mapping_handle");
static_assert(offsetof(MarMapView, file_handle) == 0x28, "MarMapView.file_handle");

// domain: content
struct MarSparseArray {  // 208 bytes (0xD0)
    MarDwordArray item_bits;
    uint64_t total_count;
    uint64_t valid_count;
    MarBaseValueArray base_values;
    MarDwordArray select_index0;
    MarDwordArray select_index1;
};
static_assert(sizeof(MarSparseArray) == 208, "MarSparseArray");
static_assert(offsetof(MarSparseArray, item_bits) == 0x0, "MarSparseArray.item_bits");
static_assert(offsetof(MarSparseArray, total_count) == 0x30, "MarSparseArray.total_count");
static_assert(offsetof(MarSparseArray, valid_count) == 0x38, "MarSparseArray.valid_count");
static_assert(offsetof(MarSparseArray, base_values) == 0x40, "MarSparseArray.base_values");
static_assert(offsetof(MarSparseArray, select_index0) == 0x70, "MarSparseArray.select_index0");
static_assert(offsetof(MarSparseArray, select_index1) == 0xA0, "MarSparseArray.select_index1");

// domain: content
struct MarPathFragTable {  // 256 bytes (0x100)
    MarByteArray fragments;
    MarSparseArray path_marks;
};
static_assert(sizeof(MarPathFragTable) == 256, "MarPathFragTable");
static_assert(offsetof(MarPathFragTable, fragments) == 0x0, "MarPathFragTable.fragments");
static_assert(offsetof(MarPathFragTable, path_marks) == 0x30, "MarPathFragTable.path_marks");

// domain: content
struct MarDatabase {  // 1144 bytes (0x478)
    MarSparseArray collision_table;  // marisa louds_; BitVector: +16 units, +56 size, +80 ranks, +128 select index
    MarSparseArray file_name_indexes;  // marisa terminal_flags_; BitVector; +264 = item count (num_1s)
    MarSparseArray collision_hibits_indexes;  // marisa link_flags_; BitVector
    MarByteArray lobits_table;  // marisa bases_; byte array, data at +640, count at +648
    MarBitEntryArray hibits_table;  // marisa extras_; flat vector: +688 data, +720 bits per entry (<= 32), +728 mask, +736 count
    MarPathFragTable path_fragments;  // marisa tail_; NUL- or bit-terminated fragments (end flags at +0x348)
    MarDatabase * child_db;  // marisa next_trie_; nested database for long fragments, loaded recursively
    MarHashArray hash_table;  // marisa cache_; 12-B entries {parent, child, link}; data +1024, count +1032
    uint64_t hash_table_mask;  // marisa cache_mask; count - 1
    uint64_t num_l1_nodes;
    MarConfig config;  // decoded config word: {u64 num_tries (default 3); u32 cache 512; u32 tail 4096; u32 order 0x20000}
    MarMapView map_view;  // previously reader_state: client-internal byte-stream state
};
static_assert(sizeof(MarDatabase) == 1144, "MarDatabase");
static_assert(offsetof(MarDatabase, collision_table) == 0x0, "MarDatabase.collision_table");
static_assert(offsetof(MarDatabase, file_name_indexes) == 0xD0, "MarDatabase.file_name_indexes");
static_assert(offsetof(MarDatabase, collision_hibits_indexes) == 0x1A0, "MarDatabase.collision_hibits_indexes");
static_assert(offsetof(MarDatabase, lobits_table) == 0x270, "MarDatabase.lobits_table");
static_assert(offsetof(MarDatabase, hibits_table) == 0x2A0, "MarDatabase.hibits_table");
static_assert(offsetof(MarDatabase, path_fragments) == 0x2E8, "MarDatabase.path_fragments");
static_assert(offsetof(MarDatabase, child_db) == 0x3E8, "MarDatabase.child_db");
static_assert(offsetof(MarDatabase, hash_table) == 0x3F0, "MarDatabase.hash_table");
static_assert(offsetof(MarDatabase, hash_table_mask) == 0x420, "MarDatabase.hash_table_mask");
static_assert(offsetof(MarDatabase, num_l1_nodes) == 0x428, "MarDatabase.num_l1_nodes");
static_assert(offsetof(MarDatabase, config) == 0x430, "MarDatabase.config");
static_assert(offsetof(MarDatabase, map_view) == 0x448, "MarDatabase.map_view");

// domain: content
struct MarDbPtr {  // 8 bytes (0x8)
    MarDatabase * db;
};
static_assert(sizeof(MarDbPtr) == 8, "MarDbPtr");
static_assert(offsetof(MarDbPtr, db) == 0x0, "MarDbPtr.db");

// domain: content
struct MarHashEntry {  // 12 bytes (0xC)
    uint32_t parent_node;
    uint32_t child_node;
    uint32_t link;  // 0xFFFFFFxx = single character xx; else a link (next-trie node id or tail offset) (C)
};
static_assert(sizeof(MarHashEntry) == 12, "MarHashEntry");
static_assert(offsetof(MarHashEntry, parent_node) == 0x0, "MarHashEntry.parent_node");
static_assert(offsetof(MarHashEntry, child_node) == 0x4, "MarHashEntry.child_node");
static_assert(offsetof(MarHashEntry, link) == 0x8, "MarHashEntry.link");

// domain: content
struct MarPathStopVec {  // 48 bytes (0x30)
    MarSearchHistory * owned_buf;
    MarSearchHistory * data;
    MarSearchHistory * data_dup;  // write-only copy of data
    uint64_t size;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(MarPathStopVec) == 48, "MarPathStopVec");
static_assert(offsetof(MarPathStopVec, owned_buf) == 0x0, "MarPathStopVec.owned_buf");
static_assert(offsetof(MarPathStopVec, data) == 0x8, "MarPathStopVec.data");
static_assert(offsetof(MarPathStopVec, data_dup) == 0x10, "MarPathStopVec.data_dup");
static_assert(offsetof(MarPathStopVec, size) == 0x18, "MarPathStopVec.size");
static_assert(offsetof(MarPathStopVec, capacity) == 0x20, "MarPathStopVec.capacity");
static_assert(offsetof(MarPathStopVec, borrowed) == 0x28, "MarPathStopVec.borrowed");
static_assert(offsetof(MarPathStopVec, _pad_29) == 0x29, "MarPathStopVec._pad_29");

// domain: content
struct MarSearchHistory {  // 20 bytes (0x14)
    uint32_t node_id;
    uint32_t louds_pos;
    uint32_t key_pos;
    uint32_t link_id;
    uint32_t key_id;
};
static_assert(sizeof(MarSearchHistory) == 20, "MarSearchHistory");
static_assert(offsetof(MarSearchHistory, node_id) == 0x0, "MarSearchHistory.node_id");
static_assert(offsetof(MarSearchHistory, louds_pos) == 0x4, "MarSearchHistory.louds_pos");
static_assert(offsetof(MarSearchHistory, key_pos) == 0x8, "MarSearchHistory.key_pos");
static_assert(offsetof(MarSearchHistory, link_id) == 0xC, "MarSearchHistory.link_id");
static_assert(offsetof(MarSearchHistory, key_id) == 0x10, "MarSearchHistory.key_id");

// domain: content
enum class MarSearchPhase : uint32_t {
    MAR_SEARCH_INIT = 0x0,
    MAR_SEARCH_RUNNING = 0x2,
    MAR_SEARCH_DONE = 0x4,
};
static_assert(sizeof(MarSearchPhase) == 4, "MarSearchPhase");

// domain: content
struct MarSearchState {  // 112 bytes (0x70)
    MarCharVec path;
    MarPathStopVec stops;
    uint32_t node_index;
    uint32_t path_length;
    uint32_t stop_index;
    MarSearchPhase phase;
};
static_assert(sizeof(MarSearchState) == 112, "MarSearchState");
static_assert(offsetof(MarSearchState, path) == 0x0, "MarSearchState.path");
static_assert(offsetof(MarSearchState, stops) == 0x30, "MarSearchState.stops");
static_assert(offsetof(MarSearchState, node_index) == 0x60, "MarSearchState.node_index");
static_assert(offsetof(MarSearchState, path_length) == 0x64, "MarSearchState.path_length");
static_assert(offsetof(MarSearchState, stop_index) == 0x68, "MarSearchState.stop_index");
static_assert(offsetof(MarSearchState, phase) == 0x6C, "MarSearchState.phase");

// domain: content
struct MarSearcher {  // 48 bytes (0x30)
    const char * mask;
    uint64_t mask_len;
    uint64_t start_index;
    const char * found_path;
    uint32_t found_len;
    uint32_t found_index;
    MarSearchState * state;
};
static_assert(sizeof(MarSearcher) == 48, "MarSearcher");
static_assert(offsetof(MarSearcher, mask) == 0x0, "MarSearcher.mask");
static_assert(offsetof(MarSearcher, mask_len) == 0x8, "MarSearcher.mask_len");
static_assert(offsetof(MarSearcher, start_index) == 0x10, "MarSearcher.start_index");
static_assert(offsetof(MarSearcher, found_path) == 0x18, "MarSearcher.found_path");
static_assert(offsetof(MarSearcher, found_len) == 0x20, "MarSearcher.found_len");
static_assert(offsetof(MarSearcher, found_index) == 0x24, "MarSearcher.found_index");
static_assert(offsetof(MarSearcher, state) == 0x28, "MarSearcher.state");

// domain: content
struct NGDPMndxContentRef {  // 32 bytes (0x20)
    uint8_t ckey[16];
    uint64_t content_size;
    uint8_t tier;
    uint8_t _pad_19[7];
};
static_assert(sizeof(NGDPMndxContentRef) == 32, "NGDPMndxContentRef");
static_assert(offsetof(NGDPMndxContentRef, ckey) == 0x0, "NGDPMndxContentRef.ckey");
static_assert(offsetof(NGDPMndxContentRef, content_size) == 0x10, "NGDPMndxContentRef.content_size");
static_assert(offsetof(NGDPMndxContentRef, tier) == 0x18, "NGDPMndxContentRef.tier");
static_assert(offsetof(NGDPMndxContentRef, _pad_19) == 0x19, "NGDPMndxContentRef._pad_19");

// domain: content
struct MndxMar {  // 24 bytes (0x18)
    MarDbPtr * dbp;
    uint8_t * buffer;  // 16-aligned raw MAR image; the database borrows it, so it must outlive the database
    uint64_t size;
};
static_assert(sizeof(MndxMar) == 24, "MndxMar");
static_assert(offsetof(MndxMar, dbp) == 0x0, "MndxMar.dbp");
static_assert(offsetof(MndxMar, buffer) == 0x8, "MndxMar.buffer");
static_assert(offsetof(MndxMar, size) == 0x10, "MndxMar.size");

// domain: content
struct MndxPathRange {  // 16 bytes (0x10)
    const char * data;
    uint32_t length;
    uint32_t _pad_C;
};
static_assert(sizeof(MndxPathRange) == 16, "MndxPathRange");
static_assert(offsetof(MndxPathRange, data) == 0x0, "MndxPathRange.data");
static_assert(offsetof(MndxPathRange, length) == 0x8, "MndxPathRange.length");
static_assert(offsetof(MndxPathRange, _pad_C) == 0xC, "MndxPathRange._pad_C");

// domain: content
struct MndxRecord {  // 24 bytes (0x18)
    uint32_t package_index : 24;  // package index (MAR0 item)
    uint32_t tier : 6;  // last record of its group
    uint32_t unused : 1;  // last record of its group
    uint32_t last_in_group : 1;  // last record of its group
    uint8_t ckey[16];
    uint32_t content_size;  // decoded size; never 0 (D)
};
static_assert(sizeof(MndxRecord) == 24, "MndxRecord");
static_assert(offsetof(MndxRecord, ckey) == 0x4, "MndxRecord.ckey");
static_assert(offsetof(MndxRecord, content_size) == 0x14, "MndxRecord.content_size");

// domain: content
struct MndxRoot {  // 136 bytes (0x88)
    uint8_t loaded;
    uint8_t root_key[16];
    uint8_t _pad_11[3];
    uint32_t header_version;
    uint32_t format_version;
    uint32_t build_id;
    uint32_t build_id2;
    uint32_t mar_table_offset;
    uint32_t mar_count;
    uint32_t mar_entry_size;
    uint32_t record_table_offset;
    uint32_t record_count;
    uint32_t group_count;
    uint32_t record_size;
    MndxMar * mar_packages;
    MndxMar * mar_files;
    MndxMar * mar_full_names;
    MndxRecord * records;
    MndxRecord ** groups;
    MarSearcher * searcher_pool[4];
};
static_assert(sizeof(MndxRoot) == 136, "MndxRoot");
static_assert(offsetof(MndxRoot, loaded) == 0x0, "MndxRoot.loaded");
static_assert(offsetof(MndxRoot, root_key) == 0x1, "MndxRoot.root_key");
static_assert(offsetof(MndxRoot, _pad_11) == 0x11, "MndxRoot._pad_11");
static_assert(offsetof(MndxRoot, header_version) == 0x14, "MndxRoot.header_version");
static_assert(offsetof(MndxRoot, format_version) == 0x18, "MndxRoot.format_version");
static_assert(offsetof(MndxRoot, build_id) == 0x1C, "MndxRoot.build_id");
static_assert(offsetof(MndxRoot, build_id2) == 0x20, "MndxRoot.build_id2");
static_assert(offsetof(MndxRoot, mar_table_offset) == 0x24, "MndxRoot.mar_table_offset");
static_assert(offsetof(MndxRoot, mar_count) == 0x28, "MndxRoot.mar_count");
static_assert(offsetof(MndxRoot, mar_entry_size) == 0x2C, "MndxRoot.mar_entry_size");
static_assert(offsetof(MndxRoot, record_table_offset) == 0x30, "MndxRoot.record_table_offset");
static_assert(offsetof(MndxRoot, record_count) == 0x34, "MndxRoot.record_count");
static_assert(offsetof(MndxRoot, group_count) == 0x38, "MndxRoot.group_count");
static_assert(offsetof(MndxRoot, record_size) == 0x3C, "MndxRoot.record_size");
static_assert(offsetof(MndxRoot, mar_packages) == 0x40, "MndxRoot.mar_packages");
static_assert(offsetof(MndxRoot, mar_files) == 0x48, "MndxRoot.mar_files");
static_assert(offsetof(MndxRoot, mar_full_names) == 0x50, "MndxRoot.mar_full_names");
static_assert(offsetof(MndxRoot, records) == 0x58, "MndxRoot.records");
static_assert(offsetof(MndxRoot, groups) == 0x60, "MndxRoot.groups");
static_assert(offsetof(MndxRoot, searcher_pool) == 0x68, "MndxRoot.searcher_pool");

// domain: content
struct MndxFolderIterator {  // 576 bytes (0x240)
    MarSearcher * searcher;
    NGDPVersionHandle * session;
    PathStr288 prefix;  // string + 16 bytes of path metadata (+0x120..+0x12F), not unused fields
    uint8_t done;
    uint8_t _pad_131[3];
    uint32_t prefix_len;
    char name_buf[264];
};
static_assert(sizeof(MndxFolderIterator) == 576, "MndxFolderIterator");
static_assert(offsetof(MndxFolderIterator, searcher) == 0x0, "MndxFolderIterator.searcher");
static_assert(offsetof(MndxFolderIterator, session) == 0x8, "MndxFolderIterator.session");
static_assert(offsetof(MndxFolderIterator, prefix) == 0x10, "MndxFolderIterator.prefix");
static_assert(offsetof(MndxFolderIterator, done) == 0x130, "MndxFolderIterator.done");
static_assert(offsetof(MndxFolderIterator, _pad_131) == 0x131, "MndxFolderIterator._pad_131");
static_assert(offsetof(MndxFolderIterator, prefix_len) == 0x134, "MndxFolderIterator.prefix_len");
static_assert(offsetof(MndxFolderIterator, name_buf) == 0x138, "MndxFolderIterator.name_buf");

// domain: content
struct MndxPackageIterator {  // 568 bytes (0x238)
    MarSearcher * searcher;
    NGDPVersionHandle * session;
    bool skip_nested;
    bool exhausted;
    uint8_t _pad_12[6];
    uint64_t prev_len;
    char name[264];  // 260 bytes used (max 259 + NUL) + 4 pad; 568 is a reconstructed bound, not the original sizeof
    uint64_t lookahead_len;
    char lookahead[264];
};
static_assert(sizeof(MndxPackageIterator) == 568, "MndxPackageIterator");
static_assert(offsetof(MndxPackageIterator, searcher) == 0x0, "MndxPackageIterator.searcher");
static_assert(offsetof(MndxPackageIterator, session) == 0x8, "MndxPackageIterator.session");
static_assert(offsetof(MndxPackageIterator, skip_nested) == 0x10, "MndxPackageIterator.skip_nested");
static_assert(offsetof(MndxPackageIterator, exhausted) == 0x11, "MndxPackageIterator.exhausted");
static_assert(offsetof(MndxPackageIterator, _pad_12) == 0x12, "MndxPackageIterator._pad_12");
static_assert(offsetof(MndxPackageIterator, prev_len) == 0x18, "MndxPackageIterator.prev_len");
static_assert(offsetof(MndxPackageIterator, name) == 0x20, "MndxPackageIterator.name");
static_assert(offsetof(MndxPackageIterator, lookahead_len) == 0x128, "MndxPackageIterator.lookahead_len");
static_assert(offsetof(MndxPackageIterator, lookahead) == 0x130, "MndxPackageIterator.lookahead");

// domain: content
struct MndxSearcherLease {  // 16 bytes (0x10)
    MndxRoot * root;
    MarSearcher * searcher;
};
static_assert(sizeof(MndxSearcherLease) == 16, "MndxSearcherLease");
static_assert(offsetof(MndxSearcherLease, root) == 0x0, "MndxSearcherLease.root");
static_assert(offsetof(MndxSearcherLease, searcher) == 0x8, "MndxSearcherLease.searcher");

// domain: content
struct NGDPVersionEntry {  // 64 bytes (0x40)
    uint8_t object_header[8];  // object header
    uint32_t refcount;  // shared ownership count
    uint32_t _pad_C;
    uint32_t data_build_id;  // from the version-info header (format version >= 2); -1 = not loaded
    uint32_t build_id;  // the 32-bit value stored next to the build number in the header; meaning unknown
    uint8_t content_hash[16];  // key the version table is searched by (compared in the acquire-by-key lookup)
    uint8_t root_key[16];  // active content key: the 16-byte key used to fetch the live build config
    NGDPVersionHandle * handle;  // 24-byte handle (ref-counted) pointing at the 136-byte parsed version info
};
static_assert(sizeof(NGDPVersionEntry) == 64, "NGDPVersionEntry");
static_assert(offsetof(NGDPVersionEntry, object_header) == 0x0, "NGDPVersionEntry.object_header");
static_assert(offsetof(NGDPVersionEntry, refcount) == 0x8, "NGDPVersionEntry.refcount");
static_assert(offsetof(NGDPVersionEntry, _pad_C) == 0xC, "NGDPVersionEntry._pad_C");
static_assert(offsetof(NGDPVersionEntry, data_build_id) == 0x10, "NGDPVersionEntry.data_build_id");
static_assert(offsetof(NGDPVersionEntry, build_id) == 0x14, "NGDPVersionEntry.build_id");
static_assert(offsetof(NGDPVersionEntry, content_hash) == 0x18, "NGDPVersionEntry.content_hash");
static_assert(offsetof(NGDPVersionEntry, root_key) == 0x28, "NGDPVersionEntry.root_key");
static_assert(offsetof(NGDPVersionEntry, handle) == 0x38, "NGDPVersionEntry.handle");

// domain: content
struct NGDPVersionHandle {  // 24 bytes (0x18)
    uint8_t object_header[8];  // object header
    uint32_t refcount;
    uint32_t _pad_C;
    MndxRoot * root;
};
static_assert(sizeof(NGDPVersionHandle) == 24, "NGDPVersionHandle");
static_assert(offsetof(NGDPVersionHandle, object_header) == 0x0, "NGDPVersionHandle.object_header");
static_assert(offsetof(NGDPVersionHandle, refcount) == 0x8, "NGDPVersionHandle.refcount");
static_assert(offsetof(NGDPVersionHandle, _pad_C) == 0xC, "NGDPVersionHandle._pad_C");
static_assert(offsetof(NGDPVersionHandle, root) == 0x10, "NGDPVersionHandle.root");

// domain: content
struct NGDPVersionHandleVtbl {  // 56 bytes (0x38)
    void * Dtor;
    void * GetRefCount;
    void * AddRef;
    void * Release;
    void * SetRefCount;
    void * DeleteThis;
    void * OnFirstRef;
};
static_assert(sizeof(NGDPVersionHandleVtbl) == 56, "NGDPVersionHandleVtbl");
static_assert(offsetof(NGDPVersionHandleVtbl, Dtor) == 0x0, "NGDPVersionHandleVtbl.Dtor");
static_assert(offsetof(NGDPVersionHandleVtbl, GetRefCount) == 0x8, "NGDPVersionHandleVtbl.GetRefCount");
static_assert(offsetof(NGDPVersionHandleVtbl, AddRef) == 0x10, "NGDPVersionHandleVtbl.AddRef");
static_assert(offsetof(NGDPVersionHandleVtbl, Release) == 0x18, "NGDPVersionHandleVtbl.Release");
static_assert(offsetof(NGDPVersionHandleVtbl, SetRefCount) == 0x20, "NGDPVersionHandleVtbl.SetRefCount");
static_assert(offsetof(NGDPVersionHandleVtbl, DeleteThis) == 0x28, "NGDPVersionHandleVtbl.DeleteThis");
static_assert(offsetof(NGDPVersionHandleVtbl, OnFirstRef) == 0x30, "NGDPVersionHandleVtbl.OnFirstRef");

// domain: content
struct PathRoot {  // 1232 bytes (0x4D0)
    const char16_t * app_user_model_id;  // L"BlizzardEntertainment.StarCraftII.StarCraftII"
    const char16_t * editor_user_model_id;  // L"BlizzardEntertainment.StarCraftII.StarCraftIIEditor"
    uint16_t field_10;  // 101
    char _pad_12[6];
    const char16_t * process_name;  // L"SC2_x64.exe"
    const char * display_name;  // "StarCraft II"
    const char * display_name_test;  // "StarCraft II Public Test"
    const char * exe_name_test;  // "StarCraft II Public Test.exe"
    const char * exe_name;  // "StarCraft II.exe"
    const char * switcher_exe;  // "SC2Switcher_x64.exe"
    const char * editor_exe;  // "StarCraft II Editor_x64 .exe"
    const char * temp_dir;  // "StarCraftIITemp\\"
    const char * ext_assets;  // ".SC2Assets"
    const char * ext_data;  // ".SC2Data"
    const char * ext_bank;  // ".SC2Bank"
    const char * ext_campaign;  // ".SC2Campaign"
    const char * ext_cutscene;  // ".SC2Cutscene"
    const char * ext_hotkeys;  // ".SC2Hotkeys"
    const char * ext_interface;  // ".SC2Interface"
    const char * ext_map;  // ".SC2Map"
    const char * ext_mod;  // ".SC2Mod"
    const char * ext_replay;  // ".SC2Replay"
    const char * ext_save;  // ".SC2Save"
    const char * ext_layout;  // ".SC2Layout"
    const char * ext_scene;  // ".SC2Scene"
    const char * ext_style;  // ".SC2Style"
    const char * ext_game;  // ".game"
    LocaleModEntry * locale_mod_table;  // 21-entry mod/campaign path table (see Locale Mod Dependency Table)
    uint32_t locale_mod_count;  // 21
    char _pad_DC[4];
    const char * dev_mod_path;  // "Mods/Dev.SC2Mod"
    const char * core_mod_path;  // "Mods/Core.SC2Mod"
    const char * protocol_name;  // "starcraft"
    const char * url_protocol;  // "URL:StarCraft Protocol"
    const char * locale_index;  // "Index.SC2Locale"
    uint8_t cvar_default_camerafollow;  // set by the init routine (CVar "camerafollow")
    char _pad_109[3];
    uint32_t cvar_default_controlgroupmode;  // set by the init routine (CVar "controlgroupmode")
    uint32_t cvar_default_mousescrollspeed;  // 20 (CVar "mousescrollspeed")
    char _pad_114[4];
    const char ** base_mod_paths;  // {"Mods/Liberty.SC2Mod","Mods/Swarm.SC2Mod","Mods/Void.SC2Mod"}
    uint32_t base_mod_count;  // 3
    char _pad_124[4];
    const char ** extra_mod_paths;  // {"Mods/Liberty.SC2Mod","Mods/War3.SC2Mod","Campaigns/Liberty.SC2Campaign"}
    uint32_t extra_mod_count;  // 3
    float cvar_default_musicvolume;  // 0.5 (CVar "musicvolume")
    float cvar_default_sounduivolume;  // 0.8 (CVar "sounduivolume")
    float cvar_default_soundeffectsvolume;  // 0.8 (CVar "soundeffectsvolume")
    float cvar_default_soundambiencevolume;  // 0.8 (CVar "soundambiencevolume")
    uint32_t cvar_default_displayunitstatus;  // set by the init routine (CVar "displayunitstatus")
    const void * unit_status_extra;  // -> Unit Status Expansion Header
    const char ** unit_status_table;  // -> Unit Status Strings
    uint32_t unit_status_count;  // 5
    uint16_t field_15C;  // 256 (low byte = voicechat default, false)
    char _pad_15E[2];
    uint32_t product_fourcc_short;  // 0x5332 = "S2" (little-endian)
    char _pad_164[4];
    const char * editor_display_name;  // "StarCraft II Editor"
    const char * retail_name;  // "StarCraft II Retail"
    const char * base_maps_dir;  // "Base.SC2Maps"
    uint16_t field_180;  // 2560 (0x0A00)
    uint8_t field_182;  // 16
    char _pad_183[5];
    const char * app_name_game;  // "StarCraft II Game Application"
    const char * app_name_editor;  // "StarCraft II Editor Application"
    const char * app_name_repair;  // "StarCraft II Repair"
    const char * app_name_game_global;  // "StarCraft II Game Application (Global)"
    const char * app_name_editor_global;  // "StarCraft II Editor Application (Global)"
    const char * app_name_repair_global;  // "StarCraft II Repair (Global)"
    const char * global_repair_path;  // "Global\\StarCraft II Repair (Global)"
    uint8_t version_major;  // 5
    uint8_t version_minor;  // 0
    uint8_t version_patch;  // 15
    char _pad_1C3[5];
    const char * short_name;  // "SC2"
    uint32_t cvar_default_RejoinSaveInterval;  // 0 (CVar "RejoinSaveInterval")
    char _pad_1D4[4];
    const char * s2_tag;  // "S2"
    const char * s2_strings_xml;  // "S2Strings.xml"
    const char * editor_short_name;  // "SC2Editor"
    const char * editor_display;  // "StarCraft II"
    const char * docs_url;  // "http://www.blizzard.com/SC2Docs/"
    const char * ext_components;  // ".SC2Components"
    const char * ext_prefs;  // ".SC2Prefs"
    const char * ext_controls;  // ".SC2Controls"
    const char * ext_lighting;  // ".SC2Lighting"
    const char * ext_lib;  // ".SC2Lib"
    const char * ext_camera;  // ".SC2Camera"
    const char * ext_test_config;  // ".SC2TestConfig"
    const char * ext_publish;  // ".SC2Publish"
    ModDescriptor * expansion_table;  // -> Mod Descriptor Table
    uint32_t expansion_count;  // 22
    char _pad_24C[4];
    const char ** extra_mod_list;  // -> Extra Mod List (9 entries)
    uint32_t extra_mod_list_count;  // 9
    char _pad_25C[4];
    const char ** race_fourcc_table;  // -> {"Terr","Prot","Zerg"}
    uint32_t race_fourcc_count;  // 3
    char _pad_26C[4];
    const void * expansion_era_table;  // -> Expansion Eras
    uint32_t expansion_era_count;  // 6 (3 pairs: name+id)
    char _pad_27C[4];
    const char * cheat_00_HanShotFirst;  // 25 slots to +0x340; slot 1 (+0x288) is NULL; 24 live strings (see Cheat Codes)
    int64_t cheat_pad_288;
    const char * cheat_01_LetsJustBugOut;
    const char * cheat_02_CatFoodForPrawnGuns;
    const char * cheat_03_ImADoctorNotARoachJim;
    const char * cheat_04_Bunker55AliveInside;
    const char * cheat_05_MoreDotsMoreDots;
    const char * cheat_06_WhoRunBarterTown;
    const char * cheat_07_TerribleTerribleDamage;
    const char * cheat_08_SpectralTiger;
    const char * cheat_09_NeverGiveUpNeverSurrender;
    const char * cheat_10_TyuHasLeftTheGame;
    const char * cheat_11_DradisContact;
    const char * cheat_12_TookTheRedPill;
    const char * cheat_13_SoSayWeAll;
    const char * cheat_14_Jaynestown;
    const char * cheat_15_GoTeamVenture;
    const char * cheat_16_IAmIronMan;
    const char * cheat_17_RealMenDrillDeep;
    const char * cheat_18_WhatIsBestInLife;
    const char * cheat_19_LeaveYourSleep;
    const char * cheat_20_EyeOfSauron;
    const char * cheat_21_StayClassyMarSara;
    const char * cheat_22_WhySoSerious;
    const char * cheat_23_HoradricCube;
    const char * desc_index_layout;  // "UI/Layout/DescIndex.SC2Layout"
    const char * font_styles;  // "UI/FontStyles.SC2Style"
    const char * font_styles_localized;  // "LocalizedData/FontStyles.SC2Style"
    const char * base_data_dir;  // "Base.SC2Data"
    const char * game_strings;  // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
    const char * logos_mod;  // "Logos.SC2Mod"
    const char * editor_shared_mem;  // "StarCraft II Editor Shared Memory"
    const char * game_shared_mem;  // "StarCraft II Game Shared Memory"
    const void * cursor_name_table;  // -> Cursor Names
    uint32_t product_fourcc;  // 0x53433248 = "SC2H" (big-endian FourCC)
    uint8_t field_394;  // 1
    char _pad_395[3];
    const char * fourcc_short_1;  // "SC2" (offset+920)
    uint32_t field_3A0;  // 1
    char _pad_3A4[4];
    const char * fourcc_short_2;  // "SC2" (offset+936)
    const char * url_scheme;  // "starcraft:"
    ExpansionBaseMod * expansion_base_mods;  // -> 4 entries: Liberty, Swarm, Void, VoidMulti
    uint32_t expansion_base_mod_count;  // 4
    char _pad_3C4[4];
    const char * latest_expansion_name;  // "Void"
    const void * multi_expansion_mods;  // -> multiplayer expansion names
    const void * multi_mod_pairs;  // -> {path, NULL/flag} pairs
    uint32_t multi_mod_pair_count;  // 4
    char _pad_3E4[4];
    const void * glue_mod_table;  // -> {"Mods/Glue.SC2Mod", NULL, "Glue", NULL}
    uint32_t glue_mod_entry_count;  // 1
    char _pad_3F4[4];
    const void * glue_name_table;  // -> "Glue"
    const char * multi_replay;  // "Multi.SC2Replay"
    const char * multi_save;  // "Multi.SC2Save"
    uint32_t table_1_count;  // 3
    char _pad_414[4];
    const void * table_1_ptr;  // -> Default Expansion IDs (first copy)
    uint32_t table_2_count;  // 3
    char _pad_424[4];
    const void * table_2_ptr;  // -> Default Expansion IDs (second copy)
    const char * campaign_first_map;  // "Campaign/Void/PStory01.SC2Map"
    uint32_t campaign_first_map_flags;  // 1
    char _pad_43C[4];
    const char * ipc_mem_name;  // "StarCraft II IPC Mem"
    const char * replay_magic;  // "StarCraft II replay\x1B"
    const char * save_magic;  // "StarCraft II save\x1B"
    const char * dev_mod_path_2;  // "Mods/Dev.SC2Mod"
    const char * base_data_dir_2;  // "Base.SC2Data"
    const char * liberty_mod;  // "Mods/Liberty.SC2Mod"
    const char * shader_archive;  // "Shaders.SC2Archive"
    const void * campaign_map_table;  // -> campaign base maps + expansion IDs
    uint32_t campaign_map_count;  // 6
    char _pad_484[4];
    int64_t field_488;  // 0
    uint32_t field_490;  // 0
    uint32_t config_flags;  // 0x01010101 (packed byte flags)
    uint32_t field_498;  // 225
    uint32_t field_49C;  // 150
    uint32_t field_4A0;  // 6
    uint32_t field_4A4;  // 0x00010001
    uint8_t field_4A8;  // 0
    char _pad_4A9[7];
    const char * open_paren;  // " ("
    const char * payment_code;  // "BLZSC2PAY"
    const char * engine_tag;  // "SC2"
    char _pad_4C8[8];
};
static_assert(sizeof(PathRoot) == 1232, "PathRoot");
static_assert(offsetof(PathRoot, app_user_model_id) == 0x0, "PathRoot.app_user_model_id");
static_assert(offsetof(PathRoot, editor_user_model_id) == 0x8, "PathRoot.editor_user_model_id");
static_assert(offsetof(PathRoot, field_10) == 0x10, "PathRoot.field_10");
static_assert(offsetof(PathRoot, _pad_12) == 0x12, "PathRoot._pad_12");
static_assert(offsetof(PathRoot, process_name) == 0x18, "PathRoot.process_name");
static_assert(offsetof(PathRoot, display_name) == 0x20, "PathRoot.display_name");
static_assert(offsetof(PathRoot, display_name_test) == 0x28, "PathRoot.display_name_test");
static_assert(offsetof(PathRoot, exe_name_test) == 0x30, "PathRoot.exe_name_test");
static_assert(offsetof(PathRoot, exe_name) == 0x38, "PathRoot.exe_name");
static_assert(offsetof(PathRoot, switcher_exe) == 0x40, "PathRoot.switcher_exe");
static_assert(offsetof(PathRoot, editor_exe) == 0x48, "PathRoot.editor_exe");
static_assert(offsetof(PathRoot, temp_dir) == 0x50, "PathRoot.temp_dir");
static_assert(offsetof(PathRoot, ext_assets) == 0x58, "PathRoot.ext_assets");
static_assert(offsetof(PathRoot, ext_data) == 0x60, "PathRoot.ext_data");
static_assert(offsetof(PathRoot, ext_bank) == 0x68, "PathRoot.ext_bank");
static_assert(offsetof(PathRoot, ext_campaign) == 0x70, "PathRoot.ext_campaign");
static_assert(offsetof(PathRoot, ext_cutscene) == 0x78, "PathRoot.ext_cutscene");
static_assert(offsetof(PathRoot, ext_hotkeys) == 0x80, "PathRoot.ext_hotkeys");
static_assert(offsetof(PathRoot, ext_interface) == 0x88, "PathRoot.ext_interface");
static_assert(offsetof(PathRoot, ext_map) == 0x90, "PathRoot.ext_map");
static_assert(offsetof(PathRoot, ext_mod) == 0x98, "PathRoot.ext_mod");
static_assert(offsetof(PathRoot, ext_replay) == 0xA0, "PathRoot.ext_replay");
static_assert(offsetof(PathRoot, ext_save) == 0xA8, "PathRoot.ext_save");
static_assert(offsetof(PathRoot, ext_layout) == 0xB0, "PathRoot.ext_layout");
static_assert(offsetof(PathRoot, ext_scene) == 0xB8, "PathRoot.ext_scene");
static_assert(offsetof(PathRoot, ext_style) == 0xC0, "PathRoot.ext_style");
static_assert(offsetof(PathRoot, ext_game) == 0xC8, "PathRoot.ext_game");
static_assert(offsetof(PathRoot, locale_mod_table) == 0xD0, "PathRoot.locale_mod_table");
static_assert(offsetof(PathRoot, locale_mod_count) == 0xD8, "PathRoot.locale_mod_count");
static_assert(offsetof(PathRoot, _pad_DC) == 0xDC, "PathRoot._pad_DC");
static_assert(offsetof(PathRoot, dev_mod_path) == 0xE0, "PathRoot.dev_mod_path");
static_assert(offsetof(PathRoot, core_mod_path) == 0xE8, "PathRoot.core_mod_path");
static_assert(offsetof(PathRoot, protocol_name) == 0xF0, "PathRoot.protocol_name");
static_assert(offsetof(PathRoot, url_protocol) == 0xF8, "PathRoot.url_protocol");
static_assert(offsetof(PathRoot, locale_index) == 0x100, "PathRoot.locale_index");
static_assert(offsetof(PathRoot, cvar_default_camerafollow) == 0x108, "PathRoot.cvar_default_camerafollow");
static_assert(offsetof(PathRoot, _pad_109) == 0x109, "PathRoot._pad_109");
static_assert(offsetof(PathRoot, cvar_default_controlgroupmode) == 0x10C, "PathRoot.cvar_default_controlgroupmode");
static_assert(offsetof(PathRoot, cvar_default_mousescrollspeed) == 0x110, "PathRoot.cvar_default_mousescrollspeed");
static_assert(offsetof(PathRoot, _pad_114) == 0x114, "PathRoot._pad_114");
static_assert(offsetof(PathRoot, base_mod_paths) == 0x118, "PathRoot.base_mod_paths");
static_assert(offsetof(PathRoot, base_mod_count) == 0x120, "PathRoot.base_mod_count");
static_assert(offsetof(PathRoot, _pad_124) == 0x124, "PathRoot._pad_124");
static_assert(offsetof(PathRoot, extra_mod_paths) == 0x128, "PathRoot.extra_mod_paths");
static_assert(offsetof(PathRoot, extra_mod_count) == 0x130, "PathRoot.extra_mod_count");
static_assert(offsetof(PathRoot, cvar_default_musicvolume) == 0x134, "PathRoot.cvar_default_musicvolume");
static_assert(offsetof(PathRoot, cvar_default_sounduivolume) == 0x138, "PathRoot.cvar_default_sounduivolume");
static_assert(offsetof(PathRoot, cvar_default_soundeffectsvolume) == 0x13C, "PathRoot.cvar_default_soundeffectsvolume");
static_assert(offsetof(PathRoot, cvar_default_soundambiencevolume) == 0x140, "PathRoot.cvar_default_soundambiencevolume");
static_assert(offsetof(PathRoot, cvar_default_displayunitstatus) == 0x144, "PathRoot.cvar_default_displayunitstatus");
static_assert(offsetof(PathRoot, unit_status_extra) == 0x148, "PathRoot.unit_status_extra");
static_assert(offsetof(PathRoot, unit_status_table) == 0x150, "PathRoot.unit_status_table");
static_assert(offsetof(PathRoot, unit_status_count) == 0x158, "PathRoot.unit_status_count");
static_assert(offsetof(PathRoot, field_15C) == 0x15C, "PathRoot.field_15C");
static_assert(offsetof(PathRoot, _pad_15E) == 0x15E, "PathRoot._pad_15E");
static_assert(offsetof(PathRoot, product_fourcc_short) == 0x160, "PathRoot.product_fourcc_short");
static_assert(offsetof(PathRoot, _pad_164) == 0x164, "PathRoot._pad_164");
static_assert(offsetof(PathRoot, editor_display_name) == 0x168, "PathRoot.editor_display_name");
static_assert(offsetof(PathRoot, retail_name) == 0x170, "PathRoot.retail_name");
static_assert(offsetof(PathRoot, base_maps_dir) == 0x178, "PathRoot.base_maps_dir");
static_assert(offsetof(PathRoot, field_180) == 0x180, "PathRoot.field_180");
static_assert(offsetof(PathRoot, field_182) == 0x182, "PathRoot.field_182");
static_assert(offsetof(PathRoot, _pad_183) == 0x183, "PathRoot._pad_183");
static_assert(offsetof(PathRoot, app_name_game) == 0x188, "PathRoot.app_name_game");
static_assert(offsetof(PathRoot, app_name_editor) == 0x190, "PathRoot.app_name_editor");
static_assert(offsetof(PathRoot, app_name_repair) == 0x198, "PathRoot.app_name_repair");
static_assert(offsetof(PathRoot, app_name_game_global) == 0x1A0, "PathRoot.app_name_game_global");
static_assert(offsetof(PathRoot, app_name_editor_global) == 0x1A8, "PathRoot.app_name_editor_global");
static_assert(offsetof(PathRoot, app_name_repair_global) == 0x1B0, "PathRoot.app_name_repair_global");
static_assert(offsetof(PathRoot, global_repair_path) == 0x1B8, "PathRoot.global_repair_path");
static_assert(offsetof(PathRoot, version_major) == 0x1C0, "PathRoot.version_major");
static_assert(offsetof(PathRoot, version_minor) == 0x1C1, "PathRoot.version_minor");
static_assert(offsetof(PathRoot, version_patch) == 0x1C2, "PathRoot.version_patch");
static_assert(offsetof(PathRoot, _pad_1C3) == 0x1C3, "PathRoot._pad_1C3");
static_assert(offsetof(PathRoot, short_name) == 0x1C8, "PathRoot.short_name");
static_assert(offsetof(PathRoot, cvar_default_RejoinSaveInterval) == 0x1D0, "PathRoot.cvar_default_RejoinSaveInterval");
static_assert(offsetof(PathRoot, _pad_1D4) == 0x1D4, "PathRoot._pad_1D4");
static_assert(offsetof(PathRoot, s2_tag) == 0x1D8, "PathRoot.s2_tag");
static_assert(offsetof(PathRoot, s2_strings_xml) == 0x1E0, "PathRoot.s2_strings_xml");
static_assert(offsetof(PathRoot, editor_short_name) == 0x1E8, "PathRoot.editor_short_name");
static_assert(offsetof(PathRoot, editor_display) == 0x1F0, "PathRoot.editor_display");
static_assert(offsetof(PathRoot, docs_url) == 0x1F8, "PathRoot.docs_url");
static_assert(offsetof(PathRoot, ext_components) == 0x200, "PathRoot.ext_components");
static_assert(offsetof(PathRoot, ext_prefs) == 0x208, "PathRoot.ext_prefs");
static_assert(offsetof(PathRoot, ext_controls) == 0x210, "PathRoot.ext_controls");
static_assert(offsetof(PathRoot, ext_lighting) == 0x218, "PathRoot.ext_lighting");
static_assert(offsetof(PathRoot, ext_lib) == 0x220, "PathRoot.ext_lib");
static_assert(offsetof(PathRoot, ext_camera) == 0x228, "PathRoot.ext_camera");
static_assert(offsetof(PathRoot, ext_test_config) == 0x230, "PathRoot.ext_test_config");
static_assert(offsetof(PathRoot, ext_publish) == 0x238, "PathRoot.ext_publish");
static_assert(offsetof(PathRoot, expansion_table) == 0x240, "PathRoot.expansion_table");
static_assert(offsetof(PathRoot, expansion_count) == 0x248, "PathRoot.expansion_count");
static_assert(offsetof(PathRoot, _pad_24C) == 0x24C, "PathRoot._pad_24C");
static_assert(offsetof(PathRoot, extra_mod_list) == 0x250, "PathRoot.extra_mod_list");
static_assert(offsetof(PathRoot, extra_mod_list_count) == 0x258, "PathRoot.extra_mod_list_count");
static_assert(offsetof(PathRoot, _pad_25C) == 0x25C, "PathRoot._pad_25C");
static_assert(offsetof(PathRoot, race_fourcc_table) == 0x260, "PathRoot.race_fourcc_table");
static_assert(offsetof(PathRoot, race_fourcc_count) == 0x268, "PathRoot.race_fourcc_count");
static_assert(offsetof(PathRoot, _pad_26C) == 0x26C, "PathRoot._pad_26C");
static_assert(offsetof(PathRoot, expansion_era_table) == 0x270, "PathRoot.expansion_era_table");
static_assert(offsetof(PathRoot, expansion_era_count) == 0x278, "PathRoot.expansion_era_count");
static_assert(offsetof(PathRoot, _pad_27C) == 0x27C, "PathRoot._pad_27C");
static_assert(offsetof(PathRoot, cheat_00_HanShotFirst) == 0x280, "PathRoot.cheat_00_HanShotFirst");
static_assert(offsetof(PathRoot, cheat_pad_288) == 0x288, "PathRoot.cheat_pad_288");
static_assert(offsetof(PathRoot, cheat_01_LetsJustBugOut) == 0x290, "PathRoot.cheat_01_LetsJustBugOut");
static_assert(offsetof(PathRoot, cheat_02_CatFoodForPrawnGuns) == 0x298, "PathRoot.cheat_02_CatFoodForPrawnGuns");
static_assert(offsetof(PathRoot, cheat_03_ImADoctorNotARoachJim) == 0x2A0, "PathRoot.cheat_03_ImADoctorNotARoachJim");
static_assert(offsetof(PathRoot, cheat_04_Bunker55AliveInside) == 0x2A8, "PathRoot.cheat_04_Bunker55AliveInside");
static_assert(offsetof(PathRoot, cheat_05_MoreDotsMoreDots) == 0x2B0, "PathRoot.cheat_05_MoreDotsMoreDots");
static_assert(offsetof(PathRoot, cheat_06_WhoRunBarterTown) == 0x2B8, "PathRoot.cheat_06_WhoRunBarterTown");
static_assert(offsetof(PathRoot, cheat_07_TerribleTerribleDamage) == 0x2C0, "PathRoot.cheat_07_TerribleTerribleDamage");
static_assert(offsetof(PathRoot, cheat_08_SpectralTiger) == 0x2C8, "PathRoot.cheat_08_SpectralTiger");
static_assert(offsetof(PathRoot, cheat_09_NeverGiveUpNeverSurrender) == 0x2D0, "PathRoot.cheat_09_NeverGiveUpNeverSurrender");
static_assert(offsetof(PathRoot, cheat_10_TyuHasLeftTheGame) == 0x2D8, "PathRoot.cheat_10_TyuHasLeftTheGame");
static_assert(offsetof(PathRoot, cheat_11_DradisContact) == 0x2E0, "PathRoot.cheat_11_DradisContact");
static_assert(offsetof(PathRoot, cheat_12_TookTheRedPill) == 0x2E8, "PathRoot.cheat_12_TookTheRedPill");
static_assert(offsetof(PathRoot, cheat_13_SoSayWeAll) == 0x2F0, "PathRoot.cheat_13_SoSayWeAll");
static_assert(offsetof(PathRoot, cheat_14_Jaynestown) == 0x2F8, "PathRoot.cheat_14_Jaynestown");
static_assert(offsetof(PathRoot, cheat_15_GoTeamVenture) == 0x300, "PathRoot.cheat_15_GoTeamVenture");
static_assert(offsetof(PathRoot, cheat_16_IAmIronMan) == 0x308, "PathRoot.cheat_16_IAmIronMan");
static_assert(offsetof(PathRoot, cheat_17_RealMenDrillDeep) == 0x310, "PathRoot.cheat_17_RealMenDrillDeep");
static_assert(offsetof(PathRoot, cheat_18_WhatIsBestInLife) == 0x318, "PathRoot.cheat_18_WhatIsBestInLife");
static_assert(offsetof(PathRoot, cheat_19_LeaveYourSleep) == 0x320, "PathRoot.cheat_19_LeaveYourSleep");
static_assert(offsetof(PathRoot, cheat_20_EyeOfSauron) == 0x328, "PathRoot.cheat_20_EyeOfSauron");
static_assert(offsetof(PathRoot, cheat_21_StayClassyMarSara) == 0x330, "PathRoot.cheat_21_StayClassyMarSara");
static_assert(offsetof(PathRoot, cheat_22_WhySoSerious) == 0x338, "PathRoot.cheat_22_WhySoSerious");
static_assert(offsetof(PathRoot, cheat_23_HoradricCube) == 0x340, "PathRoot.cheat_23_HoradricCube");
static_assert(offsetof(PathRoot, desc_index_layout) == 0x348, "PathRoot.desc_index_layout");
static_assert(offsetof(PathRoot, font_styles) == 0x350, "PathRoot.font_styles");
static_assert(offsetof(PathRoot, font_styles_localized) == 0x358, "PathRoot.font_styles_localized");
static_assert(offsetof(PathRoot, base_data_dir) == 0x360, "PathRoot.base_data_dir");
static_assert(offsetof(PathRoot, game_strings) == 0x368, "PathRoot.game_strings");
static_assert(offsetof(PathRoot, logos_mod) == 0x370, "PathRoot.logos_mod");
static_assert(offsetof(PathRoot, editor_shared_mem) == 0x378, "PathRoot.editor_shared_mem");
static_assert(offsetof(PathRoot, game_shared_mem) == 0x380, "PathRoot.game_shared_mem");
static_assert(offsetof(PathRoot, cursor_name_table) == 0x388, "PathRoot.cursor_name_table");
static_assert(offsetof(PathRoot, product_fourcc) == 0x390, "PathRoot.product_fourcc");
static_assert(offsetof(PathRoot, field_394) == 0x394, "PathRoot.field_394");
static_assert(offsetof(PathRoot, _pad_395) == 0x395, "PathRoot._pad_395");
static_assert(offsetof(PathRoot, fourcc_short_1) == 0x398, "PathRoot.fourcc_short_1");
static_assert(offsetof(PathRoot, field_3A0) == 0x3A0, "PathRoot.field_3A0");
static_assert(offsetof(PathRoot, _pad_3A4) == 0x3A4, "PathRoot._pad_3A4");
static_assert(offsetof(PathRoot, fourcc_short_2) == 0x3A8, "PathRoot.fourcc_short_2");
static_assert(offsetof(PathRoot, url_scheme) == 0x3B0, "PathRoot.url_scheme");
static_assert(offsetof(PathRoot, expansion_base_mods) == 0x3B8, "PathRoot.expansion_base_mods");
static_assert(offsetof(PathRoot, expansion_base_mod_count) == 0x3C0, "PathRoot.expansion_base_mod_count");
static_assert(offsetof(PathRoot, _pad_3C4) == 0x3C4, "PathRoot._pad_3C4");
static_assert(offsetof(PathRoot, latest_expansion_name) == 0x3C8, "PathRoot.latest_expansion_name");
static_assert(offsetof(PathRoot, multi_expansion_mods) == 0x3D0, "PathRoot.multi_expansion_mods");
static_assert(offsetof(PathRoot, multi_mod_pairs) == 0x3D8, "PathRoot.multi_mod_pairs");
static_assert(offsetof(PathRoot, multi_mod_pair_count) == 0x3E0, "PathRoot.multi_mod_pair_count");
static_assert(offsetof(PathRoot, _pad_3E4) == 0x3E4, "PathRoot._pad_3E4");
static_assert(offsetof(PathRoot, glue_mod_table) == 0x3E8, "PathRoot.glue_mod_table");
static_assert(offsetof(PathRoot, glue_mod_entry_count) == 0x3F0, "PathRoot.glue_mod_entry_count");
static_assert(offsetof(PathRoot, _pad_3F4) == 0x3F4, "PathRoot._pad_3F4");
static_assert(offsetof(PathRoot, glue_name_table) == 0x3F8, "PathRoot.glue_name_table");
static_assert(offsetof(PathRoot, multi_replay) == 0x400, "PathRoot.multi_replay");
static_assert(offsetof(PathRoot, multi_save) == 0x408, "PathRoot.multi_save");
static_assert(offsetof(PathRoot, table_1_count) == 0x410, "PathRoot.table_1_count");
static_assert(offsetof(PathRoot, _pad_414) == 0x414, "PathRoot._pad_414");
static_assert(offsetof(PathRoot, table_1_ptr) == 0x418, "PathRoot.table_1_ptr");
static_assert(offsetof(PathRoot, table_2_count) == 0x420, "PathRoot.table_2_count");
static_assert(offsetof(PathRoot, _pad_424) == 0x424, "PathRoot._pad_424");
static_assert(offsetof(PathRoot, table_2_ptr) == 0x428, "PathRoot.table_2_ptr");
static_assert(offsetof(PathRoot, campaign_first_map) == 0x430, "PathRoot.campaign_first_map");
static_assert(offsetof(PathRoot, campaign_first_map_flags) == 0x438, "PathRoot.campaign_first_map_flags");
static_assert(offsetof(PathRoot, _pad_43C) == 0x43C, "PathRoot._pad_43C");
static_assert(offsetof(PathRoot, ipc_mem_name) == 0x440, "PathRoot.ipc_mem_name");
static_assert(offsetof(PathRoot, replay_magic) == 0x448, "PathRoot.replay_magic");
static_assert(offsetof(PathRoot, save_magic) == 0x450, "PathRoot.save_magic");
static_assert(offsetof(PathRoot, dev_mod_path_2) == 0x458, "PathRoot.dev_mod_path_2");
static_assert(offsetof(PathRoot, base_data_dir_2) == 0x460, "PathRoot.base_data_dir_2");
static_assert(offsetof(PathRoot, liberty_mod) == 0x468, "PathRoot.liberty_mod");
static_assert(offsetof(PathRoot, shader_archive) == 0x470, "PathRoot.shader_archive");
static_assert(offsetof(PathRoot, campaign_map_table) == 0x478, "PathRoot.campaign_map_table");
static_assert(offsetof(PathRoot, campaign_map_count) == 0x480, "PathRoot.campaign_map_count");
static_assert(offsetof(PathRoot, _pad_484) == 0x484, "PathRoot._pad_484");
static_assert(offsetof(PathRoot, field_488) == 0x488, "PathRoot.field_488");
static_assert(offsetof(PathRoot, field_490) == 0x490, "PathRoot.field_490");
static_assert(offsetof(PathRoot, config_flags) == 0x494, "PathRoot.config_flags");
static_assert(offsetof(PathRoot, field_498) == 0x498, "PathRoot.field_498");
static_assert(offsetof(PathRoot, field_49C) == 0x49C, "PathRoot.field_49C");
static_assert(offsetof(PathRoot, field_4A0) == 0x4A0, "PathRoot.field_4A0");
static_assert(offsetof(PathRoot, field_4A4) == 0x4A4, "PathRoot.field_4A4");
static_assert(offsetof(PathRoot, field_4A8) == 0x4A8, "PathRoot.field_4A8");
static_assert(offsetof(PathRoot, _pad_4A9) == 0x4A9, "PathRoot._pad_4A9");
static_assert(offsetof(PathRoot, open_paren) == 0x4B0, "PathRoot.open_paren");
static_assert(offsetof(PathRoot, payment_code) == 0x4B8, "PathRoot.payment_code");
static_assert(offsetof(PathRoot, engine_tag) == 0x4C0, "PathRoot.engine_tag");
static_assert(offsetof(PathRoot, _pad_4C8) == 0x4C8, "PathRoot._pad_4C8");

// domain: content
struct ProductEntry {  // 24 bytes (0x18)
    uint32_t product_id;  // 0 = SC2, 1 = Heroes
    uint32_t _pad_4;
    char * short_name;  // "SC2" or "Heroes"
    void * init_fn;  // routine that populates PathRoot for this product
};
static_assert(sizeof(ProductEntry) == 24, "ProductEntry");
static_assert(offsetof(ProductEntry, product_id) == 0x0, "ProductEntry.product_id");
static_assert(offsetof(ProductEntry, _pad_4) == 0x4, "ProductEntry._pad_4");
static_assert(offsetof(ProductEntry, short_name) == 0x8, "ProductEntry.short_name");
static_assert(offsetof(ProductEntry, init_fn) == 0x10, "ProductEntry.init_fn");

// domain: content
struct ArchiveHandle {  // 1048 bytes (0x418)
    char cs_main[40];  // 40 bytes
    uint64_t handle_id;  // opaque token; slot = table[id & 0x3FF]
    void * file_stream;  // file-stream object
    uint32_t priority;  // archive search priority (open parameter)
    uint32_t serial;  // auto-incrementing open counter
    uint64_t parent_handle_id;  // handle_id of parent archive (patch chain); 0 = root
    uint32_t hdr_magic;  // 0x1A51504D ('MPQ\x1a')
    uint32_t hdr_size;  // header byte count
    uint32_t hdr_archive_size32;  // v0/v1 archive size (32-bit)
    uint16_t hdr_format_version;  // 0=v0, 1=v1, 2→rewritten to 1, 3+=v3+
    uint16_t hdr_block_size_shift;  // sector = 512 << (low byte)
    uint32_t hdr_hash_table_pos;  // hash table file offset (low 32)
    uint32_t hdr_block_table_pos;  // block table file offset (low 32)
    uint32_t hdr_hash_table_count;  // hash table entry count
    uint32_t hdr_block_table_count;  // block table entry count
    uint64_t hdr_hi_block_table_pos;  // v1+: hi-block table offset (64-bit)
    uint16_t hdr_hash_table_pos_hi;  // v1+: hash offset high 16 bits
    uint16_t hdr_block_table_pos_hi;  // v1+: block offset high 16 bits
    uint64_t hdr_archive_size64;  // v2+: 64-bit archive size
    uint64_t hdr_bet_table_pos;  // v3+: BET file offset
    uint64_t hdr_het_table_pos;  // v3+: HET file offset
    uint64_t computed_block_table_offset;  // absolute block table byte offset
    uint64_t computed_hash_table_offset;  // absolute hash table byte offset
    uint64_t computed_hi_block_bytes;  // = 2 * block_table_count
    uint32_t hdr_het_table_size;  // SC2-specific: repurposed from MD5_HashTable
    uint32_t _pad_A8;
    uint32_t hdr_bet_table_size;  // SC2-specific: repurposed from MD5_HashTable
    uint32_t _pad_B0;
    uint32_t _pad_B4;
    char _hdr_tail[96];  // raw tail / decrypt work area
    uint64_t header_scan_offset;  // current MPQ-magic scan position
    uint64_t data_start_pos;  // header_offset + archive_size64
    uint64_t userdata_offset;  // file offset of user-data block
    uint32_t userdata_size;  // size from MPQ\x1b header
    uint32_t open_flags;  // flags passed to the archive-open call
    uint32_t sector_size;  // default 0x4000; = 512 << block_size_shift
    uint32_t _pad_13C;
    uint16_t _pad_140;
    uint16_t table_mismatch;  // 1 if hash/block table size mismatch
    uint32_t _pad_144;
    uint8_t _pad_148;  // set to 1 at allocation
    char _pad_149[7];
    uint64_t _pad_150;
    char path_buf[260];  // NUL-terminated archive path
    uint32_t _pad_25C;
    char * name_ptr;  // inline -> name_inline, or heap
    uint64_t name_len;
    uint64_t name_cap_flags;
    char name_inline[16];  // 15 chars + NUL
    uint32_t _pad_288;
    uint32_t _pad_28C;
    uint64_t patch_info;  // 232-byte BET/patch-info struct
    uint64_t het_table;  // 64-byte HET struct
    void * block_table_data;
    uint64_t block_table_count;
    uint64_t block_table_cap_flags;
    void * hash_table_data;
    uint64_t hash_table_count;
    uint64_t hash_table_cap_flags;
    void * file_list_head;  // first open file handle
    void * file_list_sentinel_fwd;  // -> this+0x2D0
    void * file_list_sentinel_bck;  // -> this+0x2D0
    uint64_t file_list_unk;
    uint8_t tables_modified;  // 1 after table free
    char _pad_2F1[7];
    char unk_array2[24];  // 3-QWORD container
    uint8_t tables_loaded;  // 0=not loaded, 1=loaded
    char _pad_311[3];
    uint32_t table_init_state;  // set to 5 after MPQ header parse
    char _pad_318[8];
    char locale_list[24];  // 3-QWORD locale/open-mode list
    uint64_t _pad_338;
    void * close_callback;
    uint32_t _pad_348;
    uint32_t _pad_34C;
    void * ext_struct_ptr;  // 32-byte external struct
    char unk_array3[24];  // 3-QWORD container
    uint64_t _pad_370;
    uint64_t _pad_378;
    void * unk_380_ptr;
    uint8_t _pad_388;
    char _pad_389[7];
    char cs_files[40];  // 40 bytes
    uint64_t _pad_3B8;  // set to -1 at allocation
    char _pad_3C0[8];
    char cs_patch[40];  // 40 bytes
    void * patch_chain_head;
    void * patch_chain_sentinel_fwd;  // -> this+0x3F0
    void * patch_chain_sentinel_bck;  // -> this+0x3F0
    uint64_t patch_chain_unk;
    int32_t ref_count;  // interlocked increment/decrement
    uint32_t _pad_414;
};
static_assert(sizeof(ArchiveHandle) == 1048, "ArchiveHandle");
static_assert(offsetof(ArchiveHandle, cs_main) == 0x0, "ArchiveHandle.cs_main");
static_assert(offsetof(ArchiveHandle, handle_id) == 0x28, "ArchiveHandle.handle_id");
static_assert(offsetof(ArchiveHandle, file_stream) == 0x30, "ArchiveHandle.file_stream");
static_assert(offsetof(ArchiveHandle, priority) == 0x38, "ArchiveHandle.priority");
static_assert(offsetof(ArchiveHandle, serial) == 0x3C, "ArchiveHandle.serial");
static_assert(offsetof(ArchiveHandle, parent_handle_id) == 0x40, "ArchiveHandle.parent_handle_id");
static_assert(offsetof(ArchiveHandle, hdr_magic) == 0x48, "ArchiveHandle.hdr_magic");
static_assert(offsetof(ArchiveHandle, hdr_size) == 0x4C, "ArchiveHandle.hdr_size");
static_assert(offsetof(ArchiveHandle, hdr_archive_size32) == 0x50, "ArchiveHandle.hdr_archive_size32");
static_assert(offsetof(ArchiveHandle, hdr_format_version) == 0x54, "ArchiveHandle.hdr_format_version");
static_assert(offsetof(ArchiveHandle, hdr_block_size_shift) == 0x56, "ArchiveHandle.hdr_block_size_shift");
static_assert(offsetof(ArchiveHandle, hdr_hash_table_pos) == 0x58, "ArchiveHandle.hdr_hash_table_pos");
static_assert(offsetof(ArchiveHandle, hdr_block_table_pos) == 0x5C, "ArchiveHandle.hdr_block_table_pos");
static_assert(offsetof(ArchiveHandle, hdr_hash_table_count) == 0x60, "ArchiveHandle.hdr_hash_table_count");
static_assert(offsetof(ArchiveHandle, hdr_block_table_count) == 0x64, "ArchiveHandle.hdr_block_table_count");
static_assert(offsetof(ArchiveHandle, hdr_hi_block_table_pos) == 0x68, "ArchiveHandle.hdr_hi_block_table_pos");
static_assert(offsetof(ArchiveHandle, hdr_hash_table_pos_hi) == 0x70, "ArchiveHandle.hdr_hash_table_pos_hi");
static_assert(offsetof(ArchiveHandle, hdr_block_table_pos_hi) == 0x72, "ArchiveHandle.hdr_block_table_pos_hi");
static_assert(offsetof(ArchiveHandle, hdr_archive_size64) == 0x74, "ArchiveHandle.hdr_archive_size64");
static_assert(offsetof(ArchiveHandle, hdr_bet_table_pos) == 0x7C, "ArchiveHandle.hdr_bet_table_pos");
static_assert(offsetof(ArchiveHandle, hdr_het_table_pos) == 0x84, "ArchiveHandle.hdr_het_table_pos");
static_assert(offsetof(ArchiveHandle, computed_block_table_offset) == 0x8C, "ArchiveHandle.computed_block_table_offset");
static_assert(offsetof(ArchiveHandle, computed_hash_table_offset) == 0x94, "ArchiveHandle.computed_hash_table_offset");
static_assert(offsetof(ArchiveHandle, computed_hi_block_bytes) == 0x9C, "ArchiveHandle.computed_hi_block_bytes");
static_assert(offsetof(ArchiveHandle, hdr_het_table_size) == 0xA4, "ArchiveHandle.hdr_het_table_size");
static_assert(offsetof(ArchiveHandle, _pad_A8) == 0xA8, "ArchiveHandle._pad_A8");
static_assert(offsetof(ArchiveHandle, hdr_bet_table_size) == 0xAC, "ArchiveHandle.hdr_bet_table_size");
static_assert(offsetof(ArchiveHandle, _pad_B0) == 0xB0, "ArchiveHandle._pad_B0");
static_assert(offsetof(ArchiveHandle, _pad_B4) == 0xB4, "ArchiveHandle._pad_B4");
static_assert(offsetof(ArchiveHandle, _hdr_tail) == 0xB8, "ArchiveHandle._hdr_tail");
static_assert(offsetof(ArchiveHandle, header_scan_offset) == 0x118, "ArchiveHandle.header_scan_offset");
static_assert(offsetof(ArchiveHandle, data_start_pos) == 0x120, "ArchiveHandle.data_start_pos");
static_assert(offsetof(ArchiveHandle, userdata_offset) == 0x128, "ArchiveHandle.userdata_offset");
static_assert(offsetof(ArchiveHandle, userdata_size) == 0x130, "ArchiveHandle.userdata_size");
static_assert(offsetof(ArchiveHandle, open_flags) == 0x134, "ArchiveHandle.open_flags");
static_assert(offsetof(ArchiveHandle, sector_size) == 0x138, "ArchiveHandle.sector_size");
static_assert(offsetof(ArchiveHandle, _pad_13C) == 0x13C, "ArchiveHandle._pad_13C");
static_assert(offsetof(ArchiveHandle, _pad_140) == 0x140, "ArchiveHandle._pad_140");
static_assert(offsetof(ArchiveHandle, table_mismatch) == 0x142, "ArchiveHandle.table_mismatch");
static_assert(offsetof(ArchiveHandle, _pad_144) == 0x144, "ArchiveHandle._pad_144");
static_assert(offsetof(ArchiveHandle, _pad_148) == 0x148, "ArchiveHandle._pad_148");
static_assert(offsetof(ArchiveHandle, _pad_149) == 0x149, "ArchiveHandle._pad_149");
static_assert(offsetof(ArchiveHandle, _pad_150) == 0x150, "ArchiveHandle._pad_150");
static_assert(offsetof(ArchiveHandle, path_buf) == 0x158, "ArchiveHandle.path_buf");
static_assert(offsetof(ArchiveHandle, _pad_25C) == 0x25C, "ArchiveHandle._pad_25C");
static_assert(offsetof(ArchiveHandle, name_ptr) == 0x260, "ArchiveHandle.name_ptr");
static_assert(offsetof(ArchiveHandle, name_len) == 0x268, "ArchiveHandle.name_len");
static_assert(offsetof(ArchiveHandle, name_cap_flags) == 0x270, "ArchiveHandle.name_cap_flags");
static_assert(offsetof(ArchiveHandle, name_inline) == 0x278, "ArchiveHandle.name_inline");
static_assert(offsetof(ArchiveHandle, _pad_288) == 0x288, "ArchiveHandle._pad_288");
static_assert(offsetof(ArchiveHandle, _pad_28C) == 0x28C, "ArchiveHandle._pad_28C");
static_assert(offsetof(ArchiveHandle, patch_info) == 0x290, "ArchiveHandle.patch_info");
static_assert(offsetof(ArchiveHandle, het_table) == 0x298, "ArchiveHandle.het_table");
static_assert(offsetof(ArchiveHandle, block_table_data) == 0x2A0, "ArchiveHandle.block_table_data");
static_assert(offsetof(ArchiveHandle, block_table_count) == 0x2A8, "ArchiveHandle.block_table_count");
static_assert(offsetof(ArchiveHandle, block_table_cap_flags) == 0x2B0, "ArchiveHandle.block_table_cap_flags");
static_assert(offsetof(ArchiveHandle, hash_table_data) == 0x2B8, "ArchiveHandle.hash_table_data");
static_assert(offsetof(ArchiveHandle, hash_table_count) == 0x2C0, "ArchiveHandle.hash_table_count");
static_assert(offsetof(ArchiveHandle, hash_table_cap_flags) == 0x2C8, "ArchiveHandle.hash_table_cap_flags");
static_assert(offsetof(ArchiveHandle, file_list_head) == 0x2D0, "ArchiveHandle.file_list_head");
static_assert(offsetof(ArchiveHandle, file_list_sentinel_fwd) == 0x2D8, "ArchiveHandle.file_list_sentinel_fwd");
static_assert(offsetof(ArchiveHandle, file_list_sentinel_bck) == 0x2E0, "ArchiveHandle.file_list_sentinel_bck");
static_assert(offsetof(ArchiveHandle, file_list_unk) == 0x2E8, "ArchiveHandle.file_list_unk");
static_assert(offsetof(ArchiveHandle, tables_modified) == 0x2F0, "ArchiveHandle.tables_modified");
static_assert(offsetof(ArchiveHandle, _pad_2F1) == 0x2F1, "ArchiveHandle._pad_2F1");
static_assert(offsetof(ArchiveHandle, unk_array2) == 0x2F8, "ArchiveHandle.unk_array2");
static_assert(offsetof(ArchiveHandle, tables_loaded) == 0x310, "ArchiveHandle.tables_loaded");
static_assert(offsetof(ArchiveHandle, _pad_311) == 0x311, "ArchiveHandle._pad_311");
static_assert(offsetof(ArchiveHandle, table_init_state) == 0x314, "ArchiveHandle.table_init_state");
static_assert(offsetof(ArchiveHandle, _pad_318) == 0x318, "ArchiveHandle._pad_318");
static_assert(offsetof(ArchiveHandle, locale_list) == 0x320, "ArchiveHandle.locale_list");
static_assert(offsetof(ArchiveHandle, _pad_338) == 0x338, "ArchiveHandle._pad_338");
static_assert(offsetof(ArchiveHandle, close_callback) == 0x340, "ArchiveHandle.close_callback");
static_assert(offsetof(ArchiveHandle, _pad_348) == 0x348, "ArchiveHandle._pad_348");
static_assert(offsetof(ArchiveHandle, _pad_34C) == 0x34C, "ArchiveHandle._pad_34C");
static_assert(offsetof(ArchiveHandle, ext_struct_ptr) == 0x350, "ArchiveHandle.ext_struct_ptr");
static_assert(offsetof(ArchiveHandle, unk_array3) == 0x358, "ArchiveHandle.unk_array3");
static_assert(offsetof(ArchiveHandle, _pad_370) == 0x370, "ArchiveHandle._pad_370");
static_assert(offsetof(ArchiveHandle, _pad_378) == 0x378, "ArchiveHandle._pad_378");
static_assert(offsetof(ArchiveHandle, unk_380_ptr) == 0x380, "ArchiveHandle.unk_380_ptr");
static_assert(offsetof(ArchiveHandle, _pad_388) == 0x388, "ArchiveHandle._pad_388");
static_assert(offsetof(ArchiveHandle, _pad_389) == 0x389, "ArchiveHandle._pad_389");
static_assert(offsetof(ArchiveHandle, cs_files) == 0x390, "ArchiveHandle.cs_files");
static_assert(offsetof(ArchiveHandle, _pad_3B8) == 0x3B8, "ArchiveHandle._pad_3B8");
static_assert(offsetof(ArchiveHandle, _pad_3C0) == 0x3C0, "ArchiveHandle._pad_3C0");
static_assert(offsetof(ArchiveHandle, cs_patch) == 0x3C8, "ArchiveHandle.cs_patch");
static_assert(offsetof(ArchiveHandle, patch_chain_head) == 0x3F0, "ArchiveHandle.patch_chain_head");
static_assert(offsetof(ArchiveHandle, patch_chain_sentinel_fwd) == 0x3F8, "ArchiveHandle.patch_chain_sentinel_fwd");
static_assert(offsetof(ArchiveHandle, patch_chain_sentinel_bck) == 0x400, "ArchiveHandle.patch_chain_sentinel_bck");
static_assert(offsetof(ArchiveHandle, patch_chain_unk) == 0x408, "ArchiveHandle.patch_chain_unk");
static_assert(offsetof(ArchiveHandle, ref_count) == 0x410, "ArchiveHandle.ref_count");
static_assert(offsetof(ArchiveHandle, _pad_414) == 0x414, "ArchiveHandle._pad_414");

// domain: content
struct Sha256Ctx {  // 104 bytes (0x68)
    uint64_t bit_count;
    uint32_t state[8];
    uint8_t buffer[64];
};
static_assert(sizeof(Sha256Ctx) == 104, "Sha256Ctx");
static_assert(offsetof(Sha256Ctx, bit_count) == 0x0, "Sha256Ctx.bit_count");
static_assert(offsetof(Sha256Ctx, state) == 0x8, "Sha256Ctx.state");
static_assert(offsetof(Sha256Ctx, buffer) == 0x28, "Sha256Ctx.buffer");

// domain: content
struct SubArchiveNode {  // 24 bytes (0x18)
    SubArchiveNode * next;  // next node (bit 0 = terminal marker)
    void * reader;  // reader for this sub-archive variant
    int32_t open_count;  // active file-open references
    int32_t _pad_14;
};
static_assert(sizeof(SubArchiveNode) == 24, "SubArchiveNode");
static_assert(offsetof(SubArchiveNode, next) == 0x0, "SubArchiveNode.next");
static_assert(offsetof(SubArchiveNode, reader) == 0x8, "SubArchiveNode.reader");
static_assert(offsetof(SubArchiveNode, open_count) == 0x10, "SubArchiveNode.open_count");
static_assert(offsetof(SubArchiveNode, _pad_14) == 0x14, "SubArchiveNode._pad_14");

// domain: content
struct ArchiveReader {  // 904 bytes (0x388)
    uint8_t object_header[8];  // object header
    int64_t slot_index;  // archive manager slot index
    int32_t flags;  // serial number assigned by an interlocked increment at open; tie-breaker in the priority sort
    int32_t _pad_14;
    char inner_path[288];  // archive-relative path (for sub-archive views)
    char archive_path[288];  // archive filesystem path
    char fs_path[288];  // filesystem/view path
    int32_t open_flags2;  // secondary open flags (+888); bit 0 = writable archive
    int32_t priority;  // search order across archives (+892); higher value = searched first
    int64_t parent_handle;  // non-zero when opened as a sub-archive view inside a CASC/NGDP parent (+896)
};
static_assert(sizeof(ArchiveReader) == 904, "ArchiveReader");
static_assert(offsetof(ArchiveReader, object_header) == 0x0, "ArchiveReader.object_header");
static_assert(offsetof(ArchiveReader, slot_index) == 0x8, "ArchiveReader.slot_index");
static_assert(offsetof(ArchiveReader, flags) == 0x10, "ArchiveReader.flags");
static_assert(offsetof(ArchiveReader, _pad_14) == 0x14, "ArchiveReader._pad_14");
static_assert(offsetof(ArchiveReader, inner_path) == 0x18, "ArchiveReader.inner_path");
static_assert(offsetof(ArchiveReader, archive_path) == 0x138, "ArchiveReader.archive_path");
static_assert(offsetof(ArchiveReader, fs_path) == 0x258, "ArchiveReader.fs_path");
static_assert(offsetof(ArchiveReader, open_flags2) == 0x378, "ArchiveReader.open_flags2");
static_assert(offsetof(ArchiveReader, priority) == 0x37C, "ArchiveReader.priority");
static_assert(offsetof(ArchiveReader, parent_handle) == 0x380, "ArchiveReader.parent_handle");

// domain: content
struct CFileHandleMPQDir {  // 328 bytes (0x148)
    uint8_t object_header[8];  // object header: 4.
    void * owner_out;  // 5.
    char path[272];  // 6.
    uint32_t path_byte_len;  // 7.
    int32_t path_dir_end;  // 8.
    int32_t path_file_start;  // 9.
    int32_t path_ext_start;  // 10.
    CFileOpenFlags open_flags;  // 11.
    int32_t _pad_134;  // 12.
    int64_t sfile_handle;  // 13.
    char is_writable;  // 14.
    char _pad_141[7];  // 15.
};
static_assert(sizeof(CFileHandleMPQDir) == 328, "CFileHandleMPQDir");
static_assert(offsetof(CFileHandleMPQDir, object_header) == 0x0, "CFileHandleMPQDir.object_header");
static_assert(offsetof(CFileHandleMPQDir, owner_out) == 0x8, "CFileHandleMPQDir.owner_out");
static_assert(offsetof(CFileHandleMPQDir, path) == 0x10, "CFileHandleMPQDir.path");
static_assert(offsetof(CFileHandleMPQDir, path_byte_len) == 0x120, "CFileHandleMPQDir.path_byte_len");
static_assert(offsetof(CFileHandleMPQDir, path_dir_end) == 0x124, "CFileHandleMPQDir.path_dir_end");
static_assert(offsetof(CFileHandleMPQDir, path_file_start) == 0x128, "CFileHandleMPQDir.path_file_start");
static_assert(offsetof(CFileHandleMPQDir, path_ext_start) == 0x12C, "CFileHandleMPQDir.path_ext_start");
static_assert(offsetof(CFileHandleMPQDir, open_flags) == 0x130, "CFileHandleMPQDir.open_flags");
static_assert(offsetof(CFileHandleMPQDir, _pad_134) == 0x134, "CFileHandleMPQDir._pad_134");
static_assert(offsetof(CFileHandleMPQDir, sfile_handle) == 0x138, "CFileHandleMPQDir.sfile_handle");
static_assert(offsetof(CFileHandleMPQDir, is_writable) == 0x140, "CFileHandleMPQDir.is_writable");
static_assert(offsetof(CFileHandleMPQDir, _pad_141) == 0x141, "CFileHandleMPQDir._pad_141");

// domain: content
struct CFileHandleNGDP {  // 400 bytes (0x190)
    uint8_t object_header[8];  // object header
    void * owner_out;
    char path[272];
    uint32_t path_byte_len;
    int32_t path_dir_end;
    int32_t path_file_start;
    int32_t path_ext_start;
    CFileOpenFlags open_flags;
    int32_t _pad_134;
    void * package_ref;
    NGDPMndxContentRef content_ref;
    int64_t ngdp_handle;
    uint64_t session_content_size;
    uint64_t read_pos;
    int32_t last_page_idx;
    int32_t _pad_17C;
    uint8_t * mem_data;
    uint8_t auto_download;
    uint8_t no_cache_hint;
    char _pad_18A[6];
};
static_assert(sizeof(CFileHandleNGDP) == 400, "CFileHandleNGDP");
static_assert(offsetof(CFileHandleNGDP, object_header) == 0x0, "CFileHandleNGDP.object_header");
static_assert(offsetof(CFileHandleNGDP, owner_out) == 0x8, "CFileHandleNGDP.owner_out");
static_assert(offsetof(CFileHandleNGDP, path) == 0x10, "CFileHandleNGDP.path");
static_assert(offsetof(CFileHandleNGDP, path_byte_len) == 0x120, "CFileHandleNGDP.path_byte_len");
static_assert(offsetof(CFileHandleNGDP, path_dir_end) == 0x124, "CFileHandleNGDP.path_dir_end");
static_assert(offsetof(CFileHandleNGDP, path_file_start) == 0x128, "CFileHandleNGDP.path_file_start");
static_assert(offsetof(CFileHandleNGDP, path_ext_start) == 0x12C, "CFileHandleNGDP.path_ext_start");
static_assert(offsetof(CFileHandleNGDP, open_flags) == 0x130, "CFileHandleNGDP.open_flags");
static_assert(offsetof(CFileHandleNGDP, _pad_134) == 0x134, "CFileHandleNGDP._pad_134");
static_assert(offsetof(CFileHandleNGDP, package_ref) == 0x138, "CFileHandleNGDP.package_ref");
static_assert(offsetof(CFileHandleNGDP, content_ref) == 0x140, "CFileHandleNGDP.content_ref");
static_assert(offsetof(CFileHandleNGDP, ngdp_handle) == 0x160, "CFileHandleNGDP.ngdp_handle");
static_assert(offsetof(CFileHandleNGDP, session_content_size) == 0x168, "CFileHandleNGDP.session_content_size");
static_assert(offsetof(CFileHandleNGDP, read_pos) == 0x170, "CFileHandleNGDP.read_pos");
static_assert(offsetof(CFileHandleNGDP, last_page_idx) == 0x178, "CFileHandleNGDP.last_page_idx");
static_assert(offsetof(CFileHandleNGDP, _pad_17C) == 0x17C, "CFileHandleNGDP._pad_17C");
static_assert(offsetof(CFileHandleNGDP, mem_data) == 0x180, "CFileHandleNGDP.mem_data");
static_assert(offsetof(CFileHandleNGDP, auto_download) == 0x188, "CFileHandleNGDP.auto_download");
static_assert(offsetof(CFileHandleNGDP, no_cache_hint) == 0x189, "CFileHandleNGDP.no_cache_hint");
static_assert(offsetof(CFileHandleNGDP, _pad_18A) == 0x18A, "CFileHandleNGDP._pad_18A");

// domain: content
struct MPQDirReader {  // 944 bytes (0x3B0)
    uint8_t object_header[8];  // object header
    int64_t slot_index;
    int32_t flags;
    int32_t _pad_14;
    SSOPath288 inner_path;
    SSOPath288 archive_path;
    SSOPath288 fs_path;
    int32_t open_flags2;
    int32_t priority;
    int64_t parent_handle;
    int64_t sfile_handle;  // +904  Storm archive handle
    int32_t sfile_state;  // +912  bit 0 = disabled
    uint8_t is_mpq;  // +916  1=MPQ archive, 0=DIR filesystem
    char _pad_395[3];
    int32_t buf_size;  // +920
    int32_t buf_capacity;  // +924  default 256 entries
    int32_t buf_flags;  // +928
    int32_t _pad_3A4;
    int64_t * read_buf;  // +936  optional read buffer
};
static_assert(sizeof(MPQDirReader) == 944, "MPQDirReader");
static_assert(offsetof(MPQDirReader, object_header) == 0x0, "MPQDirReader.object_header");
static_assert(offsetof(MPQDirReader, slot_index) == 0x8, "MPQDirReader.slot_index");
static_assert(offsetof(MPQDirReader, flags) == 0x10, "MPQDirReader.flags");
static_assert(offsetof(MPQDirReader, _pad_14) == 0x14, "MPQDirReader._pad_14");
static_assert(offsetof(MPQDirReader, inner_path) == 0x18, "MPQDirReader.inner_path");
static_assert(offsetof(MPQDirReader, archive_path) == 0x138, "MPQDirReader.archive_path");
static_assert(offsetof(MPQDirReader, fs_path) == 0x258, "MPQDirReader.fs_path");
static_assert(offsetof(MPQDirReader, open_flags2) == 0x378, "MPQDirReader.open_flags2");
static_assert(offsetof(MPQDirReader, priority) == 0x37C, "MPQDirReader.priority");
static_assert(offsetof(MPQDirReader, parent_handle) == 0x380, "MPQDirReader.parent_handle");
static_assert(offsetof(MPQDirReader, sfile_handle) == 0x388, "MPQDirReader.sfile_handle");
static_assert(offsetof(MPQDirReader, sfile_state) == 0x390, "MPQDirReader.sfile_state");
static_assert(offsetof(MPQDirReader, is_mpq) == 0x394, "MPQDirReader.is_mpq");
static_assert(offsetof(MPQDirReader, _pad_395) == 0x395, "MPQDirReader._pad_395");
static_assert(offsetof(MPQDirReader, buf_size) == 0x398, "MPQDirReader.buf_size");
static_assert(offsetof(MPQDirReader, buf_capacity) == 0x39C, "MPQDirReader.buf_capacity");
static_assert(offsetof(MPQDirReader, buf_flags) == 0x3A0, "MPQDirReader.buf_flags");
static_assert(offsetof(MPQDirReader, _pad_3A4) == 0x3A4, "MPQDirReader._pad_3A4");
static_assert(offsetof(MPQDirReader, read_buf) == 0x3A8, "MPQDirReader.read_buf");

// domain: content
struct NGDPEntry {  // 920 bytes (0x398)
    uint8_t object_header[8];  // object header
    int64_t slot_index;
    int32_t flags;
    int32_t _pad_14;
    SSOPath288 inner_path;
    SSOPath288 archive_path;
    SSOPath288 fs_path;
    int32_t open_flags2;
    int32_t priority;
    int64_t parent_handle;
    int32_t sort_key;  // priority sort key (-1 = unset)
    int32_t state_flags;  // bit 1 = enabled, bit 0 = in lock list
    int64_t file_entry_ptr;  // NGDP file entry / session node
};
static_assert(sizeof(NGDPEntry) == 920, "NGDPEntry");
static_assert(offsetof(NGDPEntry, object_header) == 0x0, "NGDPEntry.object_header");
static_assert(offsetof(NGDPEntry, slot_index) == 0x8, "NGDPEntry.slot_index");
static_assert(offsetof(NGDPEntry, flags) == 0x10, "NGDPEntry.flags");
static_assert(offsetof(NGDPEntry, _pad_14) == 0x14, "NGDPEntry._pad_14");
static_assert(offsetof(NGDPEntry, inner_path) == 0x18, "NGDPEntry.inner_path");
static_assert(offsetof(NGDPEntry, archive_path) == 0x138, "NGDPEntry.archive_path");
static_assert(offsetof(NGDPEntry, fs_path) == 0x258, "NGDPEntry.fs_path");
static_assert(offsetof(NGDPEntry, open_flags2) == 0x378, "NGDPEntry.open_flags2");
static_assert(offsetof(NGDPEntry, priority) == 0x37C, "NGDPEntry.priority");
static_assert(offsetof(NGDPEntry, parent_handle) == 0x380, "NGDPEntry.parent_handle");
static_assert(offsetof(NGDPEntry, sort_key) == 0x388, "NGDPEntry.sort_key");
static_assert(offsetof(NGDPEntry, state_flags) == 0x38C, "NGDPEntry.state_flags");
static_assert(offsetof(NGDPEntry, file_entry_ptr) == 0x390, "NGDPEntry.file_entry_ptr");

// domain: content
struct PathEntry312 {  // 312 bytes (0x138)
    PathStr288 path;
    uint32_t attrs;
    uint32_t _pad_124;
    uint64_t field_128;
    uint64_t field_130;
};
static_assert(sizeof(PathEntry312) == 312, "PathEntry312");
static_assert(offsetof(PathEntry312, path) == 0x0, "PathEntry312.path");
static_assert(offsetof(PathEntry312, attrs) == 0x120, "PathEntry312.attrs");
static_assert(offsetof(PathEntry312, _pad_124) == 0x124, "PathEntry312._pad_124");
static_assert(offsetof(PathEntry312, field_128) == 0x128, "PathEntry312.field_128");
static_assert(offsetof(PathEntry312, field_130) == 0x130, "PathEntry312.field_130");

// domain: content
struct PathEntryArray {  // 24 bytes (0x18)
    uint32_t count;
    uint32_t _pad_4;
    uint32_t capacity;
    uint32_t grow_quantum;
    PathEntry312 * data;
};
static_assert(sizeof(PathEntryArray) == 24, "PathEntryArray");
static_assert(offsetof(PathEntryArray, count) == 0x0, "PathEntryArray.count");
static_assert(offsetof(PathEntryArray, _pad_4) == 0x4, "PathEntryArray._pad_4");
static_assert(offsetof(PathEntryArray, capacity) == 0x8, "PathEntryArray.capacity");
static_assert(offsetof(PathEntryArray, grow_quantum) == 0xC, "PathEntryArray.grow_quantum");
static_assert(offsetof(PathEntryArray, data) == 0x10, "PathEntryArray.data");

// domain: content
struct PathView {  // 24 bytes (0x18)
    const char * ptr;
    uint32_t byte_len;
    int32_t root_end;
    int32_t file_start;
    int32_t ext_start;
};
static_assert(sizeof(PathView) == 24, "PathView");
static_assert(offsetof(PathView, ptr) == 0x0, "PathView.ptr");
static_assert(offsetof(PathView, byte_len) == 0x8, "PathView.byte_len");
static_assert(offsetof(PathView, root_end) == 0xC, "PathView.root_end");
static_assert(offsetof(PathView, file_start) == 0x10, "PathView.file_start");
static_assert(offsetof(PathView, ext_start) == 0x14, "PathView.ext_start");

// domain: content
struct VersionInfo {  // 12 bytes (0xC)
    uint8_t flags;  // always 1
    uint8_t major;  // version major (e.g. 5)
    uint8_t minor;  // version minor (e.g. 0)
    uint8_t patch;  // version patch (e.g. 15)
    uint32_t build_number;  // compile-time build constant
    uint32_t data_build_number;  // data build number (may diverge from code build in hotfixes)
};
static_assert(sizeof(VersionInfo) == 12, "VersionInfo");
static_assert(offsetof(VersionInfo, flags) == 0x0, "VersionInfo.flags");
static_assert(offsetof(VersionInfo, major) == 0x1, "VersionInfo.major");
static_assert(offsetof(VersionInfo, minor) == 0x2, "VersionInfo.minor");
static_assert(offsetof(VersionInfo, patch) == 0x3, "VersionInfo.patch");
static_assert(offsetof(VersionInfo, build_number) == 0x4, "VersionInfo.build_number");
static_assert(offsetof(VersionInfo, data_build_number) == 0x8, "VersionInfo.data_build_number");

// domain: content
struct Arc4State {  // 274 bytes (0x112)
    uint8_t key[16];
    uint8_t sbox[256];
    uint8_t i;
    uint8_t j;
};
static_assert(sizeof(Arc4State) == 274, "Arc4State");
static_assert(offsetof(Arc4State, key) == 0x0, "Arc4State.key");
static_assert(offsetof(Arc4State, sbox) == 0x10, "Arc4State.sbox");
static_assert(offsetof(Arc4State, i) == 0x110, "Arc4State.i");
static_assert(offsetof(Arc4State, j) == 0x111, "Arc4State.j");

// domain: content
struct ArmadilloKey {  // 36 bytes (0x24)
    uint8_t key[32];
    uint32_t len;
};
static_assert(sizeof(ArmadilloKey) == 36, "ArmadilloKey");
static_assert(offsetof(ArmadilloKey, key) == 0x0, "ArmadilloKey.key");
static_assert(offsetof(ArmadilloKey, len) == 0x20, "ArmadilloKey.len");

// domain: content
struct BlteChunkRec {  // 32 bytes (0x20)
    uint32_t comp_size;
    uint32_t decomp_size;
    uint8_t md5[16];
    BlteDecoder * child;
};
static_assert(sizeof(BlteChunkRec) == 32, "BlteChunkRec");
static_assert(offsetof(BlteChunkRec, comp_size) == 0x0, "BlteChunkRec.comp_size");
static_assert(offsetof(BlteChunkRec, decomp_size) == 0x4, "BlteChunkRec.decomp_size");
static_assert(offsetof(BlteChunkRec, md5) == 0x8, "BlteChunkRec.md5");
static_assert(offsetof(BlteChunkRec, child) == 0x18, "BlteChunkRec.child");

// domain: content
struct BlteCodec {  // 112 bytes (0x70)
    uint32_t type;  // 1 Z, 2 4
    uint32_t _pad_4;
    uint8_t zstream[88];  // vendored zlib z_stream, opaque bytes
    tactLz4Stream * lz4;
    bool initialised;
    uint8_t _pad_69[7];
};
static_assert(sizeof(BlteCodec) == 112, "BlteCodec");
static_assert(offsetof(BlteCodec, type) == 0x0, "BlteCodec.type");
static_assert(offsetof(BlteCodec, _pad_4) == 0x4, "BlteCodec._pad_4");
static_assert(offsetof(BlteCodec, zstream) == 0x8, "BlteCodec.zstream");
static_assert(offsetof(BlteCodec, lz4) == 0x60, "BlteCodec.lz4");
static_assert(offsetof(BlteCodec, initialised) == 0x68, "BlteCodec.initialised");
static_assert(offsetof(BlteCodec, _pad_69) == 0x69, "BlteCodec._pad_69");

// domain: content
struct BlteCodecEncoder {  // 128 bytes (0x80)
    uint8_t zstream[88];  // vendored zlib z_stream, opaque bytes
    tactBlteLz4HcStream * lz4hc;
    int32_t mode;  // 1 zlib, 2 zlib with derived window bits, 3 lz4hc
    uint32_t _pad_64;
    uint64_t raw_size;
    int32_t level;
    int32_t window_bits;
    bool initialised;
    bool mode_byte_written;
    bool finished;
    uint8_t _pad_7B[5];
};
static_assert(sizeof(BlteCodecEncoder) == 128, "BlteCodecEncoder");
static_assert(offsetof(BlteCodecEncoder, zstream) == 0x0, "BlteCodecEncoder.zstream");
static_assert(offsetof(BlteCodecEncoder, lz4hc) == 0x58, "BlteCodecEncoder.lz4hc");
static_assert(offsetof(BlteCodecEncoder, mode) == 0x60, "BlteCodecEncoder.mode");
static_assert(offsetof(BlteCodecEncoder, _pad_64) == 0x64, "BlteCodecEncoder._pad_64");
static_assert(offsetof(BlteCodecEncoder, raw_size) == 0x68, "BlteCodecEncoder.raw_size");
static_assert(offsetof(BlteCodecEncoder, level) == 0x70, "BlteCodecEncoder.level");
static_assert(offsetof(BlteCodecEncoder, window_bits) == 0x74, "BlteCodecEncoder.window_bits");
static_assert(offsetof(BlteCodecEncoder, initialised) == 0x78, "BlteCodecEncoder.initialised");
static_assert(offsetof(BlteCodecEncoder, mode_byte_written) == 0x79, "BlteCodecEncoder.mode_byte_written");
static_assert(offsetof(BlteCodecEncoder, finished) == 0x7A, "BlteCodecEncoder.finished");
static_assert(offsetof(BlteCodecEncoder, _pad_7B) == 0x7B, "BlteCodecEncoder._pad_7B");

// domain: content
struct BlteCryptState {  // 344 bytes (0x158)
    uint8_t iv[16];
    uint64_t iv_len;
    uint8_t key[16];
    uint64_t key_len;
    uint64_t block_index;  // init -1
    uint32_t selector;  // 0 S, 1 A
    Arc4State arc4;
    uint8_t _pad_14E[2];
    uint64_t stream_pos;
};
static_assert(sizeof(BlteCryptState) == 344, "BlteCryptState");
static_assert(offsetof(BlteCryptState, iv) == 0x0, "BlteCryptState.iv");
static_assert(offsetof(BlteCryptState, iv_len) == 0x10, "BlteCryptState.iv_len");
static_assert(offsetof(BlteCryptState, key) == 0x18, "BlteCryptState.key");
static_assert(offsetof(BlteCryptState, key_len) == 0x28, "BlteCryptState.key_len");
static_assert(offsetof(BlteCryptState, block_index) == 0x30, "BlteCryptState.block_index");
static_assert(offsetof(BlteCryptState, selector) == 0x38, "BlteCryptState.selector");
static_assert(offsetof(BlteCryptState, arc4) == 0x3C, "BlteCryptState.arc4");
static_assert(offsetof(BlteCryptState, _pad_14E) == 0x14E, "BlteCryptState._pad_14E");
static_assert(offsetof(BlteCryptState, stream_pos) == 0x150, "BlteCryptState.stream_pos");

// domain: content
struct BlteEncoderChunk {  // 40 bytes (0x28)
    uint32_t encoded_size;
    uint32_t raw_size;
    uint8_t md5[16];
    char * espec;
    BlteEncoder * encoder;
};
static_assert(sizeof(BlteEncoderChunk) == 40, "BlteEncoderChunk");
static_assert(offsetof(BlteEncoderChunk, encoded_size) == 0x0, "BlteEncoderChunk.encoded_size");
static_assert(offsetof(BlteEncoderChunk, raw_size) == 0x4, "BlteEncoderChunk.raw_size");
static_assert(offsetof(BlteEncoderChunk, md5) == 0x8, "BlteEncoderChunk.md5");
static_assert(offsetof(BlteEncoderChunk, espec) == 0x18, "BlteEncoderChunk.espec");
static_assert(offsetof(BlteEncoderChunk, encoder) == 0x20, "BlteEncoderChunk.encoder");

// domain: content
struct BlteEncoderFrame {  // 296 bytes (0x128)
    uint32_t chunk_index;
    uint32_t _pad_4;
    uint8_t * stage_buf;
    uint64_t stage_cap;
    uint64_t stage_len;
    uint64_t stage_pos;
    uint64_t chunk_consumed;
    uint64_t chunk_produced;
    Md5Context chunk_md5;
    uint8_t * header;
    uint64_t header_size;
    uint64_t output_bytes;  // write-only (see review notes)
    BlteEncoderChunk * chunks;
    uint64_t chunk_count;
    bool single_chunk;
    bool frame_prefix;
    bool header_done;
    uint8_t _pad_BB[5];
    Md5Context header_md5;
    uint8_t ekey[16];
};
static_assert(sizeof(BlteEncoderFrame) == 296, "BlteEncoderFrame");
static_assert(offsetof(BlteEncoderFrame, chunk_index) == 0x0, "BlteEncoderFrame.chunk_index");
static_assert(offsetof(BlteEncoderFrame, _pad_4) == 0x4, "BlteEncoderFrame._pad_4");
static_assert(offsetof(BlteEncoderFrame, stage_buf) == 0x8, "BlteEncoderFrame.stage_buf");
static_assert(offsetof(BlteEncoderFrame, stage_cap) == 0x10, "BlteEncoderFrame.stage_cap");
static_assert(offsetof(BlteEncoderFrame, stage_len) == 0x18, "BlteEncoderFrame.stage_len");
static_assert(offsetof(BlteEncoderFrame, stage_pos) == 0x20, "BlteEncoderFrame.stage_pos");
static_assert(offsetof(BlteEncoderFrame, chunk_consumed) == 0x28, "BlteEncoderFrame.chunk_consumed");
static_assert(offsetof(BlteEncoderFrame, chunk_produced) == 0x30, "BlteEncoderFrame.chunk_produced");
static_assert(offsetof(BlteEncoderFrame, chunk_md5) == 0x38, "BlteEncoderFrame.chunk_md5");
static_assert(offsetof(BlteEncoderFrame, header) == 0x90, "BlteEncoderFrame.header");
static_assert(offsetof(BlteEncoderFrame, header_size) == 0x98, "BlteEncoderFrame.header_size");
static_assert(offsetof(BlteEncoderFrame, output_bytes) == 0xA0, "BlteEncoderFrame.output_bytes");
static_assert(offsetof(BlteEncoderFrame, chunks) == 0xA8, "BlteEncoderFrame.chunks");
static_assert(offsetof(BlteEncoderFrame, chunk_count) == 0xB0, "BlteEncoderFrame.chunk_count");
static_assert(offsetof(BlteEncoderFrame, single_chunk) == 0xB8, "BlteEncoderFrame.single_chunk");
static_assert(offsetof(BlteEncoderFrame, frame_prefix) == 0xB9, "BlteEncoderFrame.frame_prefix");
static_assert(offsetof(BlteEncoderFrame, header_done) == 0xBA, "BlteEncoderFrame.header_done");
static_assert(offsetof(BlteEncoderFrame, _pad_BB) == 0xBB, "BlteEncoderFrame._pad_BB");
static_assert(offsetof(BlteEncoderFrame, header_md5) == 0xC0, "BlteEncoderFrame.header_md5");
static_assert(offsetof(BlteEncoderFrame, ekey) == 0x118, "BlteEncoderFrame.ekey");

// domain: content
struct BlteEncrypted {  // 368 bytes (0x170)
    BlteCryptState crypt;
    uint64_t header_len;  // write-only (same value as the decoder's header_size)
    BlteDecoder * nested;
    bool keep_state;
    bool hash_disabled;
    uint8_t _pad_16A[6];
};
static_assert(sizeof(BlteEncrypted) == 368, "BlteEncrypted");
static_assert(offsetof(BlteEncrypted, crypt) == 0x0, "BlteEncrypted.crypt");
static_assert(offsetof(BlteEncrypted, header_len) == 0x158, "BlteEncrypted.header_len");
static_assert(offsetof(BlteEncrypted, nested) == 0x160, "BlteEncrypted.nested");
static_assert(offsetof(BlteEncrypted, keep_state) == 0x168, "BlteEncrypted.keep_state");
static_assert(offsetof(BlteEncrypted, hash_disabled) == 0x169, "BlteEncrypted.hash_disabled");
static_assert(offsetof(BlteEncrypted, _pad_16A) == 0x16A, "BlteEncrypted._pad_16A");

// domain: content
struct BlteFrame {  // 96 bytes (0x60)
    BlteChunkRec * records;
    uint64_t count;
    uint64_t total_encoded;  // includes the header for a table frame
    uint64_t total_decoded;
    uint64_t enc_pos;
    uint64_t dec_pos;
    uint64_t cache_index;
    uint64_t cache_enc_start;
    uint64_t cache_dec_start;
    tactKeyService * key_service;
    tactRequestContext * request_ctx;
    uint8_t nested_frame;  // frame behind an F mode byte: hashed as one stream
    bool keep_state;
    bool hash_disabled;
    uint8_t _pad_5B[5];
};
static_assert(sizeof(BlteFrame) == 96, "BlteFrame");
static_assert(offsetof(BlteFrame, records) == 0x0, "BlteFrame.records");
static_assert(offsetof(BlteFrame, count) == 0x8, "BlteFrame.count");
static_assert(offsetof(BlteFrame, total_encoded) == 0x10, "BlteFrame.total_encoded");
static_assert(offsetof(BlteFrame, total_decoded) == 0x18, "BlteFrame.total_decoded");
static_assert(offsetof(BlteFrame, enc_pos) == 0x20, "BlteFrame.enc_pos");
static_assert(offsetof(BlteFrame, dec_pos) == 0x28, "BlteFrame.dec_pos");
static_assert(offsetof(BlteFrame, cache_index) == 0x30, "BlteFrame.cache_index");
static_assert(offsetof(BlteFrame, cache_enc_start) == 0x38, "BlteFrame.cache_enc_start");
static_assert(offsetof(BlteFrame, cache_dec_start) == 0x40, "BlteFrame.cache_dec_start");
static_assert(offsetof(BlteFrame, key_service) == 0x48, "BlteFrame.key_service");
static_assert(offsetof(BlteFrame, request_ctx) == 0x50, "BlteFrame.request_ctx");
static_assert(offsetof(BlteFrame, nested_frame) == 0x58, "BlteFrame.nested_frame");
static_assert(offsetof(BlteFrame, keep_state) == 0x59, "BlteFrame.keep_state");
static_assert(offsetof(BlteFrame, hash_disabled) == 0x5A, "BlteFrame.hash_disabled");
static_assert(offsetof(BlteFrame, _pad_5B) == 0x5B, "BlteFrame._pad_5B");

// domain: content
struct BlteStoreEncoder {  // 1 bytes (0x1)
    bool mode_byte_written;
};
static_assert(sizeof(BlteStoreEncoder) == 1, "BlteStoreEncoder");
static_assert(offsetof(BlteStoreEncoder, mode_byte_written) == 0x0, "BlteStoreEncoder.mode_byte_written");

// domain: content
struct Key24 {  // 24 bytes (0x18)
    uint8_t len;
    uint8_t data[23];
};
static_assert(sizeof(Key24) == 24, "Key24");
static_assert(offsetof(Key24, len) == 0x0, "Key24.len");
static_assert(offsetof(Key24, data) == 0x1, "Key24.data");

// domain: content
struct BuildConfig {  // 488 bytes (0x1E8)
    Key24 self_key;
    Key24 root;
    Key24 patch[2];
    Key24 patch_config;
    Key24 download[2];
    Key24 size[2];
    Key24 partial_priority;
    Key24 install[2];
    Key24 encoding[2];
    Key24 vfs_root[2];
    uint64_t encoding_size[2];
    uint64_t patch_size[2];
    uint64_t download_size[2];
    uint64_t size_size[2];
    uint64_t install_size[2];
    uint64_t vfs_root_size[2];
    uint8_t plain_data_mode;
    uint8_t _pad_1E1[7];
};
static_assert(sizeof(BuildConfig) == 488, "BuildConfig");
static_assert(offsetof(BuildConfig, self_key) == 0x0, "BuildConfig.self_key");
static_assert(offsetof(BuildConfig, root) == 0x18, "BuildConfig.root");
static_assert(offsetof(BuildConfig, patch) == 0x30, "BuildConfig.patch");
static_assert(offsetof(BuildConfig, patch_config) == 0x60, "BuildConfig.patch_config");
static_assert(offsetof(BuildConfig, download) == 0x78, "BuildConfig.download");
static_assert(offsetof(BuildConfig, size) == 0xA8, "BuildConfig.size");
static_assert(offsetof(BuildConfig, partial_priority) == 0xD8, "BuildConfig.partial_priority");
static_assert(offsetof(BuildConfig, install) == 0xF0, "BuildConfig.install");
static_assert(offsetof(BuildConfig, encoding) == 0x120, "BuildConfig.encoding");
static_assert(offsetof(BuildConfig, vfs_root) == 0x150, "BuildConfig.vfs_root");
static_assert(offsetof(BuildConfig, encoding_size) == 0x180, "BuildConfig.encoding_size");
static_assert(offsetof(BuildConfig, patch_size) == 0x190, "BuildConfig.patch_size");
static_assert(offsetof(BuildConfig, download_size) == 0x1A0, "BuildConfig.download_size");
static_assert(offsetof(BuildConfig, size_size) == 0x1B0, "BuildConfig.size_size");
static_assert(offsetof(BuildConfig, install_size) == 0x1C0, "BuildConfig.install_size");
static_assert(offsetof(BuildConfig, vfs_root_size) == 0x1D0, "BuildConfig.vfs_root_size");
static_assert(offsetof(BuildConfig, plain_data_mode) == 0x1E0, "BuildConfig.plain_data_mode");
static_assert(offsetof(BuildConfig, _pad_1E1) == 0x1E1, "BuildConfig._pad_1E1");

// domain: content
struct CdnConfig {  // 200 bytes (0xC8)
    Key24 self_key;
    Key24 * archives;
    uint64_t * archive_sizes;
    uint64_t archive_count;
    Key24 * patch_archives;
    uint64_t * patch_archive_sizes;
    uint64_t patch_archive_count;
    Key24 archive_group;
    Key24 patch_archive_group;
    uint64_t archive_group_index_size;
    uint64_t patch_archive_group_index_size;
    Key24 file_index;
    uint64_t file_index_size;
    Key24 patch_file_index;
    uint64_t patch_file_index_size;
};
static_assert(sizeof(CdnConfig) == 200, "CdnConfig");
static_assert(offsetof(CdnConfig, self_key) == 0x0, "CdnConfig.self_key");
static_assert(offsetof(CdnConfig, archives) == 0x18, "CdnConfig.archives");
static_assert(offsetof(CdnConfig, archive_sizes) == 0x20, "CdnConfig.archive_sizes");
static_assert(offsetof(CdnConfig, archive_count) == 0x28, "CdnConfig.archive_count");
static_assert(offsetof(CdnConfig, patch_archives) == 0x30, "CdnConfig.patch_archives");
static_assert(offsetof(CdnConfig, patch_archive_sizes) == 0x38, "CdnConfig.patch_archive_sizes");
static_assert(offsetof(CdnConfig, patch_archive_count) == 0x40, "CdnConfig.patch_archive_count");
static_assert(offsetof(CdnConfig, archive_group) == 0x48, "CdnConfig.archive_group");
static_assert(offsetof(CdnConfig, patch_archive_group) == 0x60, "CdnConfig.patch_archive_group");
static_assert(offsetof(CdnConfig, archive_group_index_size) == 0x78, "CdnConfig.archive_group_index_size");
static_assert(offsetof(CdnConfig, patch_archive_group_index_size) == 0x80, "CdnConfig.patch_archive_group_index_size");
static_assert(offsetof(CdnConfig, file_index) == 0x88, "CdnConfig.file_index");
static_assert(offsetof(CdnConfig, file_index_size) == 0xA0, "CdnConfig.file_index_size");
static_assert(offsetof(CdnConfig, patch_file_index) == 0xA8, "CdnConfig.patch_file_index");
static_assert(offsetof(CdnConfig, patch_file_index_size) == 0xC0, "CdnConfig.patch_file_index_size");

// domain: content
struct BlteCryptEncoderState {  // 376 bytes (0x178)
    BlteCryptState crypt;
    uint8_t * header;
    uint64_t header_size;
    uint64_t prefix_size;
    BlteEncoder * inner;
};
static_assert(sizeof(BlteCryptEncoderState) == 376, "BlteCryptEncoderState");
static_assert(offsetof(BlteCryptEncoderState, crypt) == 0x0, "BlteCryptEncoderState.crypt");
static_assert(offsetof(BlteCryptEncoderState, header) == 0x158, "BlteCryptEncoderState.header");
static_assert(offsetof(BlteCryptEncoderState, header_size) == 0x160, "BlteCryptEncoderState.header_size");
static_assert(offsetof(BlteCryptEncoderState, prefix_size) == 0x168, "BlteCryptEncoderState.prefix_size");
static_assert(offsetof(BlteCryptEncoderState, inner) == 0x170, "BlteCryptEncoderState.inner");

// domain: content
union BlteDecoderInner {  // 8 bytes (0x8)
    tactBlteStore * store;
    BlteFrame * frame;
    BlteCodec * codec;
    BlteEncrypted * encrypted;
};
static_assert(sizeof(BlteDecoderInner) == 8, "BlteDecoderInner");
static_assert(offsetof(BlteDecoderInner, store) == 0x0, "BlteDecoderInner.store");
static_assert(offsetof(BlteDecoderInner, frame) == 0x0, "BlteDecoderInner.frame");
static_assert(offsetof(BlteDecoderInner, codec) == 0x0, "BlteDecoderInner.codec");
static_assert(offsetof(BlteDecoderInner, encrypted) == 0x0, "BlteDecoderInner.encrypted");

// domain: content
struct BlteDecoder {  // 264 bytes (0x108)
    uint64_t enc_pos;
    uint64_t dec_pos;
    uint64_t skip_remaining;
    uint64_t header_size;
    uint32_t status;
    bool verify_active;  // set by BlteDecoder_Verify, refused by BlteDecoder_Decode, cleared by BlteDecoder_Seek (name inferred)
    uint8_t _pad_25[3];
    uint8_t * hdr_buf;
    uint64_t hdr_len;
    uint64_t hdr_cap;
    uint32_t mode;  // 0 stored, 1 frame, 2 Z / 4, 3 encrypted
    uint32_t _pad_44;
    BlteDecoderInner inner;
    uint8_t allow_short_ekey;  // admits an E-key length other than 16 in BlteDecoder_SetEKey
    uint8_t ekey_data[23];  // 23-B storage; BlteDecoder_SetEKey accepts at most 16 bytes
    uint64_t ekey_len;
    uint64_t enc_size;
    uint64_t dec_size;
    bool hash_enabled;
    bool sizes_known;
    bool hash_disabled;
    bool keep_state_cur;
    bool keep_state_base;
    bool has_mode_byte;  // 1 = chunk decoder (BlteDecoder_ctorChunk)
    bool md5_active;
    uint8_t _pad_87;
    Md5Context md5;
    uint64_t md5_bytes;
    tactKeyService * key_service;
    tactRequestContext * request_ctx;
    uint64_t enc_param;  // chunk index
    uint64_t hash_cmp_len;  // 0 = compare ekey_len bytes
};
static_assert(sizeof(BlteDecoder) == 264, "BlteDecoder");
static_assert(offsetof(BlteDecoder, enc_pos) == 0x0, "BlteDecoder.enc_pos");
static_assert(offsetof(BlteDecoder, dec_pos) == 0x8, "BlteDecoder.dec_pos");
static_assert(offsetof(BlteDecoder, skip_remaining) == 0x10, "BlteDecoder.skip_remaining");
static_assert(offsetof(BlteDecoder, header_size) == 0x18, "BlteDecoder.header_size");
static_assert(offsetof(BlteDecoder, status) == 0x20, "BlteDecoder.status");
static_assert(offsetof(BlteDecoder, verify_active) == 0x24, "BlteDecoder.verify_active");
static_assert(offsetof(BlteDecoder, _pad_25) == 0x25, "BlteDecoder._pad_25");
static_assert(offsetof(BlteDecoder, hdr_buf) == 0x28, "BlteDecoder.hdr_buf");
static_assert(offsetof(BlteDecoder, hdr_len) == 0x30, "BlteDecoder.hdr_len");
static_assert(offsetof(BlteDecoder, hdr_cap) == 0x38, "BlteDecoder.hdr_cap");
static_assert(offsetof(BlteDecoder, mode) == 0x40, "BlteDecoder.mode");
static_assert(offsetof(BlteDecoder, _pad_44) == 0x44, "BlteDecoder._pad_44");
static_assert(offsetof(BlteDecoder, inner) == 0x48, "BlteDecoder.inner");
static_assert(offsetof(BlteDecoder, allow_short_ekey) == 0x50, "BlteDecoder.allow_short_ekey");
static_assert(offsetof(BlteDecoder, ekey_data) == 0x51, "BlteDecoder.ekey_data");
static_assert(offsetof(BlteDecoder, ekey_len) == 0x68, "BlteDecoder.ekey_len");
static_assert(offsetof(BlteDecoder, enc_size) == 0x70, "BlteDecoder.enc_size");
static_assert(offsetof(BlteDecoder, dec_size) == 0x78, "BlteDecoder.dec_size");
static_assert(offsetof(BlteDecoder, hash_enabled) == 0x80, "BlteDecoder.hash_enabled");
static_assert(offsetof(BlteDecoder, sizes_known) == 0x81, "BlteDecoder.sizes_known");
static_assert(offsetof(BlteDecoder, hash_disabled) == 0x82, "BlteDecoder.hash_disabled");
static_assert(offsetof(BlteDecoder, keep_state_cur) == 0x83, "BlteDecoder.keep_state_cur");
static_assert(offsetof(BlteDecoder, keep_state_base) == 0x84, "BlteDecoder.keep_state_base");
static_assert(offsetof(BlteDecoder, has_mode_byte) == 0x85, "BlteDecoder.has_mode_byte");
static_assert(offsetof(BlteDecoder, md5_active) == 0x86, "BlteDecoder.md5_active");
static_assert(offsetof(BlteDecoder, _pad_87) == 0x87, "BlteDecoder._pad_87");
static_assert(offsetof(BlteDecoder, md5) == 0x88, "BlteDecoder.md5");
static_assert(offsetof(BlteDecoder, md5_bytes) == 0xE0, "BlteDecoder.md5_bytes");
static_assert(offsetof(BlteDecoder, key_service) == 0xE8, "BlteDecoder.key_service");
static_assert(offsetof(BlteDecoder, request_ctx) == 0xF0, "BlteDecoder.request_ctx");
static_assert(offsetof(BlteDecoder, enc_param) == 0xF8, "BlteDecoder.enc_param");
static_assert(offsetof(BlteDecoder, hash_cmp_len) == 0x100, "BlteDecoder.hash_cmp_len");

// domain: content
union BlteEncoderInner {  // 8 bytes (0x8)
    BlteStoreEncoder * store;
    BlteEncoderFrame * frame;
    BlteCodecEncoder * codec;
    BlteCryptEncoderState * crypt;
};
static_assert(sizeof(BlteEncoderInner) == 8, "BlteEncoderInner");
static_assert(offsetof(BlteEncoderInner, store) == 0x0, "BlteEncoderInner.store");
static_assert(offsetof(BlteEncoderInner, frame) == 0x0, "BlteEncoderInner.frame");
static_assert(offsetof(BlteEncoderInner, codec) == 0x0, "BlteEncoderInner.codec");
static_assert(offsetof(BlteEncoderInner, crypt) == 0x0, "BlteEncoderInner.crypt");

// domain: content
struct BlteEncoder {  // 48 bytes (0x30)
    uint32_t kind;  // 0 store, 1 frame, 2 codec, 3 crypt
    uint32_t _pad_4;
    BlteEncoderInner inner;
    uint64_t total_in;
    uint64_t consumed;
    uint64_t produced;
    tactKeyService * key_service;  // kinds 1 and 3; write-only
};
static_assert(sizeof(BlteEncoder) == 48, "BlteEncoder");
static_assert(offsetof(BlteEncoder, kind) == 0x0, "BlteEncoder.kind");
static_assert(offsetof(BlteEncoder, _pad_4) == 0x4, "BlteEncoder._pad_4");
static_assert(offsetof(BlteEncoder, inner) == 0x8, "BlteEncoder.inner");
static_assert(offsetof(BlteEncoder, total_in) == 0x10, "BlteEncoder.total_in");
static_assert(offsetof(BlteEncoder, consumed) == 0x18, "BlteEncoder.consumed");
static_assert(offsetof(BlteEncoder, produced) == 0x20, "BlteEncoder.produced");
static_assert(offsetof(BlteEncoder, key_service) == 0x28, "BlteEncoder.key_service");

// domain: content
struct EncodingCEEntry {  // 48 bytes (0x30)
    Key24 ckey;
    uint64_t content_size;
    uint64_t ekey_count;
    Key24 * ekeys;
};
static_assert(sizeof(EncodingCEEntry) == 48, "EncodingCEEntry");
static_assert(offsetof(EncodingCEEntry, ckey) == 0x0, "EncodingCEEntry.ckey");
static_assert(offsetof(EncodingCEEntry, content_size) == 0x18, "EncodingCEEntry.content_size");
static_assert(offsetof(EncodingCEEntry, ekey_count) == 0x20, "EncodingCEEntry.ekey_count");
static_assert(offsetof(EncodingCEEntry, ekeys) == 0x28, "EncodingCEEntry.ekeys");

// domain: content
struct EncodingCKeyHint {  // 32 bytes (0x20)
    Key24 ckey;
    uint64_t ekey_index;
};
static_assert(sizeof(EncodingCKeyHint) == 32, "EncodingCKeyHint");
static_assert(offsetof(EncodingCKeyHint, ckey) == 0x0, "EncodingCKeyHint.ckey");
static_assert(offsetof(EncodingCKeyHint, ekey_index) == 0x18, "EncodingCKeyHint.ekey_index");

// domain: content
struct EncodingEEntry {  // 40 bytes (0x28)
    Key24 ekey;
    char * espec;
    uint64_t enc_size;
};
static_assert(sizeof(EncodingEEntry) == 40, "EncodingEEntry");
static_assert(offsetof(EncodingEEntry, ekey) == 0x0, "EncodingEEntry.ekey");
static_assert(offsetof(EncodingEEntry, espec) == 0x18, "EncodingEEntry.espec");
static_assert(offsetof(EncodingEEntry, enc_size) == 0x20, "EncodingEEntry.enc_size");

// domain: content
struct EncodingHandler {  // 24 bytes (0x18)
    uint8_t object_header[8];  // object header
    uint64_t refcount;  // 64-bit; AddRef returns the old count
    EncodingHandlerImpl * impl;
};
static_assert(sizeof(EncodingHandler) == 24, "EncodingHandler");
static_assert(offsetof(EncodingHandler, object_header) == 0x0, "EncodingHandler.object_header");
static_assert(offsetof(EncodingHandler, refcount) == 0x8, "EncodingHandler.refcount");
static_assert(offsetof(EncodingHandler, impl) == 0x10, "EncodingHandler.impl");

// domain: content
struct TactQueryState {  // 8 bytes (0x8)
    uint8_t object_header[8];  // object header
};
static_assert(sizeof(TactQueryState) == 8, "TactQueryState");
static_assert(offsetof(TactQueryState, object_header) == 0x0, "TactQueryState.object_header");

// domain: content
struct EncodingFileState {  // 120 bytes (0x78)
    TactQueryState base;
    uint32_t refcount;  // 32-bit intrusive count
    uint32_t _pad_C;
    uint32_t in_use;
    Key24 ckey;
    Key24 ekey;
    uint8_t _pad_44[4];
    uint8_t * buffer;
    uint64_t capacity;
    uint64_t filled;
    uint64_t tick;
    uint8_t busy;
    uint8_t _pad_69[7];
    SRWLOCK lock;
};
static_assert(sizeof(EncodingFileState) == 120, "EncodingFileState");
static_assert(offsetof(EncodingFileState, base) == 0x0, "EncodingFileState.base");
static_assert(offsetof(EncodingFileState, refcount) == 0x8, "EncodingFileState.refcount");
static_assert(offsetof(EncodingFileState, _pad_C) == 0xC, "EncodingFileState._pad_C");
static_assert(offsetof(EncodingFileState, in_use) == 0x10, "EncodingFileState.in_use");
static_assert(offsetof(EncodingFileState, ckey) == 0x14, "EncodingFileState.ckey");
static_assert(offsetof(EncodingFileState, ekey) == 0x2C, "EncodingFileState.ekey");
static_assert(offsetof(EncodingFileState, _pad_44) == 0x44, "EncodingFileState._pad_44");
static_assert(offsetof(EncodingFileState, buffer) == 0x48, "EncodingFileState.buffer");
static_assert(offsetof(EncodingFileState, capacity) == 0x50, "EncodingFileState.capacity");
static_assert(offsetof(EncodingFileState, filled) == 0x58, "EncodingFileState.filled");
static_assert(offsetof(EncodingFileState, tick) == 0x60, "EncodingFileState.tick");
static_assert(offsetof(EncodingFileState, busy) == 0x68, "EncodingFileState.busy");
static_assert(offsetof(EncodingFileState, _pad_69) == 0x69, "EncodingFileState._pad_69");
static_assert(offsetof(EncodingFileState, lock) == 0x70, "EncodingFileState.lock");

// domain: content
struct EncodingFileWriteState {  // 176 bytes (0xB0)
    EncodingFileState base;
    uint64_t field_78;  // zeroed by Init; use not traced
    uint64_t field_80;
    uint64_t write_offset;
    uint64_t field_90;
    uint64_t field_98;
    BlteEncoder * encoder;
    uint8_t flag_A8;
    uint8_t _pad_A9[7];
};
static_assert(sizeof(EncodingFileWriteState) == 176, "EncodingFileWriteState");
static_assert(offsetof(EncodingFileWriteState, base) == 0x0, "EncodingFileWriteState.base");
static_assert(offsetof(EncodingFileWriteState, field_78) == 0x78, "EncodingFileWriteState.field_78");
static_assert(offsetof(EncodingFileWriteState, field_80) == 0x80, "EncodingFileWriteState.field_80");
static_assert(offsetof(EncodingFileWriteState, write_offset) == 0x88, "EncodingFileWriteState.write_offset");
static_assert(offsetof(EncodingFileWriteState, field_90) == 0x90, "EncodingFileWriteState.field_90");
static_assert(offsetof(EncodingFileWriteState, field_98) == 0x98, "EncodingFileWriteState.field_98");
static_assert(offsetof(EncodingFileWriteState, encoder) == 0xA0, "EncodingFileWriteState.encoder");
static_assert(offsetof(EncodingFileWriteState, flag_A8) == 0xA8, "EncodingFileWriteState.flag_A8");
static_assert(offsetof(EncodingFileWriteState, _pad_A9) == 0xA9, "EncodingFileWriteState._pad_A9");

// domain: content
struct EncodingHandlerImpl {  // 2088 bytes (0x828)
    SRWLOCK lock;
    tactIQueryHandler * owner;  // query handler that stores the encoded data
    Key24 ckey;
    Key24 ekey;
    uint64_t table_total_size;
    uint64_t table_encoded_size;
    EncodingTableRef * table_ref;
    uint64_t lru_tick;
    uint8_t use_read_pool;
    uint8_t decoder_flag;
    uint8_t _pad_62[6];
    EncodingFileReadState * read_pool;
    EncodingFileWriteState write_states[8];
    tactKeyService * key_service;  // see blte.md, key-service link
    tactIEKeyFilter * ekey_filter;  // optional candidate filter; opaque
    uint64_t owner_id;
    EncodingCKeyHint hints[16];
    uint64_t hint_count;
    SRWLOCK hint_lock;
    uint32_t decoder_param;
    uint8_t _pad_81C[4];
    uint64_t block_cache_limit;  // default 512 KiB; 0 disables the block-tail cache
};
static_assert(sizeof(EncodingHandlerImpl) == 2088, "EncodingHandlerImpl");
static_assert(offsetof(EncodingHandlerImpl, lock) == 0x0, "EncodingHandlerImpl.lock");
static_assert(offsetof(EncodingHandlerImpl, owner) == 0x8, "EncodingHandlerImpl.owner");
static_assert(offsetof(EncodingHandlerImpl, ckey) == 0x10, "EncodingHandlerImpl.ckey");
static_assert(offsetof(EncodingHandlerImpl, ekey) == 0x28, "EncodingHandlerImpl.ekey");
static_assert(offsetof(EncodingHandlerImpl, table_total_size) == 0x40, "EncodingHandlerImpl.table_total_size");
static_assert(offsetof(EncodingHandlerImpl, table_encoded_size) == 0x48, "EncodingHandlerImpl.table_encoded_size");
static_assert(offsetof(EncodingHandlerImpl, table_ref) == 0x50, "EncodingHandlerImpl.table_ref");
static_assert(offsetof(EncodingHandlerImpl, lru_tick) == 0x58, "EncodingHandlerImpl.lru_tick");
static_assert(offsetof(EncodingHandlerImpl, use_read_pool) == 0x60, "EncodingHandlerImpl.use_read_pool");
static_assert(offsetof(EncodingHandlerImpl, decoder_flag) == 0x61, "EncodingHandlerImpl.decoder_flag");
static_assert(offsetof(EncodingHandlerImpl, _pad_62) == 0x62, "EncodingHandlerImpl._pad_62");
static_assert(offsetof(EncodingHandlerImpl, read_pool) == 0x68, "EncodingHandlerImpl.read_pool");
static_assert(offsetof(EncodingHandlerImpl, write_states) == 0x70, "EncodingHandlerImpl.write_states");
static_assert(offsetof(EncodingHandlerImpl, key_service) == 0x5F0, "EncodingHandlerImpl.key_service");
static_assert(offsetof(EncodingHandlerImpl, ekey_filter) == 0x5F8, "EncodingHandlerImpl.ekey_filter");
static_assert(offsetof(EncodingHandlerImpl, owner_id) == 0x600, "EncodingHandlerImpl.owner_id");
static_assert(offsetof(EncodingHandlerImpl, hints) == 0x608, "EncodingHandlerImpl.hints");
static_assert(offsetof(EncodingHandlerImpl, hint_count) == 0x808, "EncodingHandlerImpl.hint_count");
static_assert(offsetof(EncodingHandlerImpl, hint_lock) == 0x810, "EncodingHandlerImpl.hint_lock");
static_assert(offsetof(EncodingHandlerImpl, decoder_param) == 0x818, "EncodingHandlerImpl.decoder_param");
static_assert(offsetof(EncodingHandlerImpl, _pad_81C) == 0x81C, "EncodingHandlerImpl._pad_81C");
static_assert(offsetof(EncodingHandlerImpl, block_cache_limit) == 0x820, "EncodingHandlerImpl.block_cache_limit");

// domain: content
struct EncodingFileReadState {  // 184 bytes (0xB8)
    EncodingFileState base;
    uint64_t encoded_size;
    uint8_t flag_80;  // size-query fallback taken (status 3) or stored size compared; not an independent "size known" flag
    uint8_t _pad_81[7];
    uint64_t window_start;
    BlteDecoder * decoder;
    uint8_t * cache_buf;
    uint64_t cache_start;
    uint64_t cache_capacity;
    uint64_t cache_len;
};
static_assert(sizeof(EncodingFileReadState) == 184, "EncodingFileReadState");
static_assert(offsetof(EncodingFileReadState, base) == 0x0, "EncodingFileReadState.base");
static_assert(offsetof(EncodingFileReadState, encoded_size) == 0x78, "EncodingFileReadState.encoded_size");
static_assert(offsetof(EncodingFileReadState, flag_80) == 0x80, "EncodingFileReadState.flag_80");
static_assert(offsetof(EncodingFileReadState, _pad_81) == 0x81, "EncodingFileReadState._pad_81");
static_assert(offsetof(EncodingFileReadState, window_start) == 0x88, "EncodingFileReadState.window_start");
static_assert(offsetof(EncodingFileReadState, decoder) == 0x90, "EncodingFileReadState.decoder");
static_assert(offsetof(EncodingFileReadState, cache_buf) == 0x98, "EncodingFileReadState.cache_buf");
static_assert(offsetof(EncodingFileReadState, cache_start) == 0xA0, "EncodingFileReadState.cache_start");
static_assert(offsetof(EncodingFileReadState, cache_capacity) == 0xA8, "EncodingFileReadState.cache_capacity");
static_assert(offsetof(EncodingFileReadState, cache_len) == 0xB0, "EncodingFileReadState.cache_len");

// domain: content
struct EncodingHandlerParams {  // 120 bytes (0x78)
    tactIQueryHandler * owner;
    Key24 ckey;
    Key24 ekey;
    uint8_t use_read_pool;
    uint8_t _pad_39[7];
    tactKeyService * key_service;
    tactIEKeyFilter * ekey_filter;
    uint32_t decoder_param;
    uint32_t _pad_54;
    uint64_t table_total_size;
    uint64_t table_encoded_size;
    uint64_t block_cache_limit;
    uint8_t decoder_flag;
    uint8_t _pad_71[7];
};
static_assert(sizeof(EncodingHandlerParams) == 120, "EncodingHandlerParams");
static_assert(offsetof(EncodingHandlerParams, owner) == 0x0, "EncodingHandlerParams.owner");
static_assert(offsetof(EncodingHandlerParams, ckey) == 0x8, "EncodingHandlerParams.ckey");
static_assert(offsetof(EncodingHandlerParams, ekey) == 0x20, "EncodingHandlerParams.ekey");
static_assert(offsetof(EncodingHandlerParams, use_read_pool) == 0x38, "EncodingHandlerParams.use_read_pool");
static_assert(offsetof(EncodingHandlerParams, _pad_39) == 0x39, "EncodingHandlerParams._pad_39");
static_assert(offsetof(EncodingHandlerParams, key_service) == 0x40, "EncodingHandlerParams.key_service");
static_assert(offsetof(EncodingHandlerParams, ekey_filter) == 0x48, "EncodingHandlerParams.ekey_filter");
static_assert(offsetof(EncodingHandlerParams, decoder_param) == 0x50, "EncodingHandlerParams.decoder_param");
static_assert(offsetof(EncodingHandlerParams, _pad_54) == 0x54, "EncodingHandlerParams._pad_54");
static_assert(offsetof(EncodingHandlerParams, table_total_size) == 0x58, "EncodingHandlerParams.table_total_size");
static_assert(offsetof(EncodingHandlerParams, table_encoded_size) == 0x60, "EncodingHandlerParams.table_encoded_size");
static_assert(offsetof(EncodingHandlerParams, block_cache_limit) == 0x68, "EncodingHandlerParams.block_cache_limit");
static_assert(offsetof(EncodingHandlerParams, decoder_flag) == 0x70, "EncodingHandlerParams.decoder_flag");
static_assert(offsetof(EncodingHandlerParams, _pad_71) == 0x71, "EncodingHandlerParams._pad_71");

// domain: content
struct EncodingHandlerVtbl {  // 72 bytes (0x48)
    void * deleting_dtor;
    void * AddRef;
    void * Release;
    void * Query;
    void * GetInfo;
    void * GetEKeys;
    void * GetESpec;
    void * GetESpan;
    void * GetCKeys;
};
static_assert(sizeof(EncodingHandlerVtbl) == 72, "EncodingHandlerVtbl");
static_assert(offsetof(EncodingHandlerVtbl, deleting_dtor) == 0x0, "EncodingHandlerVtbl.deleting_dtor");
static_assert(offsetof(EncodingHandlerVtbl, AddRef) == 0x8, "EncodingHandlerVtbl.AddRef");
static_assert(offsetof(EncodingHandlerVtbl, Release) == 0x10, "EncodingHandlerVtbl.Release");
static_assert(offsetof(EncodingHandlerVtbl, Query) == 0x18, "EncodingHandlerVtbl.Query");
static_assert(offsetof(EncodingHandlerVtbl, GetInfo) == 0x20, "EncodingHandlerVtbl.GetInfo");
static_assert(offsetof(EncodingHandlerVtbl, GetEKeys) == 0x28, "EncodingHandlerVtbl.GetEKeys");
static_assert(offsetof(EncodingHandlerVtbl, GetESpec) == 0x30, "EncodingHandlerVtbl.GetESpec");
static_assert(offsetof(EncodingHandlerVtbl, GetESpan) == 0x38, "EncodingHandlerVtbl.GetESpan");
static_assert(offsetof(EncodingHandlerVtbl, GetCKeys) == 0x40, "EncodingHandlerVtbl.GetCKeys");

// domain: content
struct EncodingInfo {  // 80 bytes (0x50)
    uint64_t ckey_size;
    uint64_t ekey_size;
    uint64_t total_size;
    const char * trailing_espec;
    Key24 ckey;
    Key24 ekey;
};
static_assert(sizeof(EncodingInfo) == 80, "EncodingInfo");
static_assert(offsetof(EncodingInfo, ckey_size) == 0x0, "EncodingInfo.ckey_size");
static_assert(offsetof(EncodingInfo, ekey_size) == 0x8, "EncodingInfo.ekey_size");
static_assert(offsetof(EncodingInfo, total_size) == 0x10, "EncodingInfo.total_size");
static_assert(offsetof(EncodingInfo, trailing_espec) == 0x18, "EncodingInfo.trailing_espec");
static_assert(offsetof(EncodingInfo, ckey) == 0x20, "EncodingInfo.ckey");
static_assert(offsetof(EncodingInfo, ekey) == 0x38, "EncodingInfo.ekey");

// domain: content
struct EncodingOverride {  // 72 bytes (0x48)
    Key24 ckey;
    Key24 ekey;
    char * espec;
    uint64_t content_size;
    uint64_t enc_size;
};
static_assert(sizeof(EncodingOverride) == 72, "EncodingOverride");
static_assert(offsetof(EncodingOverride, ckey) == 0x0, "EncodingOverride.ckey");
static_assert(offsetof(EncodingOverride, ekey) == 0x18, "EncodingOverride.ekey");
static_assert(offsetof(EncodingOverride, espec) == 0x30, "EncodingOverride.espec");
static_assert(offsetof(EncodingOverride, content_size) == 0x38, "EncodingOverride.content_size");
static_assert(offsetof(EncodingOverride, enc_size) == 0x40, "EncodingOverride.enc_size");

// domain: content
struct EncodingReadSlot {  // 16 bytes (0x10)
    tactRequestContext * ctx;
    SRWLOCK lock;
};
static_assert(sizeof(EncodingReadSlot) == 16, "EncodingReadSlot");
static_assert(offsetof(EncodingReadSlot, ctx) == 0x0, "EncodingReadSlot.ctx");
static_assert(offsetof(EncodingReadSlot, lock) == 0x8, "EncodingReadSlot.lock");

// domain: content
struct EncodingTable {  // 528 bytes (0x210)
    EncodingTableRef * ref;
    tactIQueryHandler * handler;
    Key24 ckey;
    Key24 ekey;
    uint32_t flags;
    uint8_t _pad_44[4];
    EncodingReadSlot slots[4];
    uint64_t total_size;
    uint64_t enc_size;
    uint64_t ckey_size;
    uint64_t ekey_size;
    uint64_t ce_page_size;
    uint64_t e_page_size;
    uint64_t ce_page_count;
    uint64_t e_page_count;
    uint64_t espec_size;
    uint64_t ce_index_off;
    uint64_t ce_index_size;
    uint64_t ce_index_stride;
    uint64_t ce_pages_off;
    uint64_t ce_pages_size;
    uint64_t e_index_off;
    uint64_t e_index_size;
    uint64_t e_index_stride;
    uint64_t e_pages_off;
    uint64_t e_pages_size;
    uint64_t trailer_off;
    uint64_t trailer_size;
    char * espec_block;
    char ** espec_strs;
    uint64_t espec_count;
    EncodingCEEntry * ce_entries;
    uint64_t ce_count;
    uint8_t * key_blob;
    EncodingEEntry * e_entries;
    uint64_t e_count;
    char * trailing_espec;
    EncodingOverride ovr[2];
    uint64_t ovr_count;
};
static_assert(sizeof(EncodingTable) == 528, "EncodingTable");
static_assert(offsetof(EncodingTable, ref) == 0x0, "EncodingTable.ref");
static_assert(offsetof(EncodingTable, handler) == 0x8, "EncodingTable.handler");
static_assert(offsetof(EncodingTable, ckey) == 0x10, "EncodingTable.ckey");
static_assert(offsetof(EncodingTable, ekey) == 0x28, "EncodingTable.ekey");
static_assert(offsetof(EncodingTable, flags) == 0x40, "EncodingTable.flags");
static_assert(offsetof(EncodingTable, _pad_44) == 0x44, "EncodingTable._pad_44");
static_assert(offsetof(EncodingTable, slots) == 0x48, "EncodingTable.slots");
static_assert(offsetof(EncodingTable, total_size) == 0x88, "EncodingTable.total_size");
static_assert(offsetof(EncodingTable, enc_size) == 0x90, "EncodingTable.enc_size");
static_assert(offsetof(EncodingTable, ckey_size) == 0x98, "EncodingTable.ckey_size");
static_assert(offsetof(EncodingTable, ekey_size) == 0xA0, "EncodingTable.ekey_size");
static_assert(offsetof(EncodingTable, ce_page_size) == 0xA8, "EncodingTable.ce_page_size");
static_assert(offsetof(EncodingTable, e_page_size) == 0xB0, "EncodingTable.e_page_size");
static_assert(offsetof(EncodingTable, ce_page_count) == 0xB8, "EncodingTable.ce_page_count");
static_assert(offsetof(EncodingTable, e_page_count) == 0xC0, "EncodingTable.e_page_count");
static_assert(offsetof(EncodingTable, espec_size) == 0xC8, "EncodingTable.espec_size");
static_assert(offsetof(EncodingTable, ce_index_off) == 0xD0, "EncodingTable.ce_index_off");
static_assert(offsetof(EncodingTable, ce_index_size) == 0xD8, "EncodingTable.ce_index_size");
static_assert(offsetof(EncodingTable, ce_index_stride) == 0xE0, "EncodingTable.ce_index_stride");
static_assert(offsetof(EncodingTable, ce_pages_off) == 0xE8, "EncodingTable.ce_pages_off");
static_assert(offsetof(EncodingTable, ce_pages_size) == 0xF0, "EncodingTable.ce_pages_size");
static_assert(offsetof(EncodingTable, e_index_off) == 0xF8, "EncodingTable.e_index_off");
static_assert(offsetof(EncodingTable, e_index_size) == 0x100, "EncodingTable.e_index_size");
static_assert(offsetof(EncodingTable, e_index_stride) == 0x108, "EncodingTable.e_index_stride");
static_assert(offsetof(EncodingTable, e_pages_off) == 0x110, "EncodingTable.e_pages_off");
static_assert(offsetof(EncodingTable, e_pages_size) == 0x118, "EncodingTable.e_pages_size");
static_assert(offsetof(EncodingTable, trailer_off) == 0x120, "EncodingTable.trailer_off");
static_assert(offsetof(EncodingTable, trailer_size) == 0x128, "EncodingTable.trailer_size");
static_assert(offsetof(EncodingTable, espec_block) == 0x130, "EncodingTable.espec_block");
static_assert(offsetof(EncodingTable, espec_strs) == 0x138, "EncodingTable.espec_strs");
static_assert(offsetof(EncodingTable, espec_count) == 0x140, "EncodingTable.espec_count");
static_assert(offsetof(EncodingTable, ce_entries) == 0x148, "EncodingTable.ce_entries");
static_assert(offsetof(EncodingTable, ce_count) == 0x150, "EncodingTable.ce_count");
static_assert(offsetof(EncodingTable, key_blob) == 0x158, "EncodingTable.key_blob");
static_assert(offsetof(EncodingTable, e_entries) == 0x160, "EncodingTable.e_entries");
static_assert(offsetof(EncodingTable, e_count) == 0x168, "EncodingTable.e_count");
static_assert(offsetof(EncodingTable, trailing_espec) == 0x170, "EncodingTable.trailing_espec");
static_assert(offsetof(EncodingTable, ovr) == 0x178, "EncodingTable.ovr");
static_assert(offsetof(EncodingTable, ovr_count) == 0x208, "EncodingTable.ovr_count");

// domain: content
struct EncodingTableRef {  // 24 bytes (0x18)
    uint64_t ckey_size_copy;  // copied from the table at creation; GetInfo reports it
    uint64_t ekey_size_copy;  // same
    EncodingTable * table;
};
static_assert(sizeof(EncodingTableRef) == 24, "EncodingTableRef");
static_assert(offsetof(EncodingTableRef, ckey_size_copy) == 0x0, "EncodingTableRef.ckey_size_copy");
static_assert(offsetof(EncodingTableRef, ekey_size_copy) == 0x8, "EncodingTableRef.ekey_size_copy");
static_assert(offsetof(EncodingTableRef, table) == 0x10, "EncodingTableRef.table");

// domain: content
struct TactFormatContext {  // 40 bytes (0x28)
    TactFormatContext * parent;
    const char * fmt;
    char * buf;
    uint64_t cap;
    uint64_t len;
};
static_assert(sizeof(TactFormatContext) == 40, "TactFormatContext");
static_assert(offsetof(TactFormatContext, parent) == 0x0, "TactFormatContext.parent");
static_assert(offsetof(TactFormatContext, fmt) == 0x8, "TactFormatContext.fmt");
static_assert(offsetof(TactFormatContext, buf) == 0x10, "TactFormatContext.buf");
static_assert(offsetof(TactFormatContext, cap) == 0x18, "TactFormatContext.cap");
static_assert(offsetof(TactFormatContext, len) == 0x20, "TactFormatContext.len");

// domain: content
struct Key24Vec {  // 24 bytes (0x18)
    Key24 * data;
    uint64_t count;
    uint64_t cap_flags;
};
static_assert(sizeof(Key24Vec) == 24, "Key24Vec");
static_assert(offsetof(Key24Vec, data) == 0x0, "Key24Vec.data");
static_assert(offsetof(Key24Vec, count) == 0x8, "Key24Vec.count");
static_assert(offsetof(Key24Vec, cap_flags) == 0x10, "Key24Vec.cap_flags");

// domain: content
struct ByteSlice {  // 16 bytes (0x10)
    const uint8_t * data;
    size_t size;
};
static_assert(sizeof(ByteSlice) == 16, "ByteSlice");
static_assert(offsetof(ByteSlice, data) == 0x0, "ByteSlice.data");
static_assert(offsetof(ByteSlice, size) == 0x8, "ByteSlice.size");

// domain: content
struct TactNamedSlice {  // 24 bytes (0x18)
    const char * name;
    ByteSlice value;
};
static_assert(sizeof(TactNamedSlice) == 24, "TactNamedSlice");
static_assert(offsetof(TactNamedSlice, name) == 0x0, "TactNamedSlice.name");
static_assert(offsetof(TactNamedSlice, value) == 0x8, "TactNamedSlice.value");

// domain: content
struct PatchConfig {  // 40 bytes (0x28)
    Key24 patch;
    PatchConfigEntry * entries;
    uint64_t entry_count;
};
static_assert(sizeof(PatchConfig) == 40, "PatchConfig");
static_assert(offsetof(PatchConfig, patch) == 0x0, "PatchConfig.patch");
static_assert(offsetof(PatchConfig, entries) == 0x18, "PatchConfig.entries");
static_assert(offsetof(PatchConfig, entry_count) == 0x20, "PatchConfig.entry_count");

// domain: content
struct PatchConfigEntry {  // 104 bytes (0x68)
    char type_name[16];
    Key24 target_ckey;
    uint64_t target_csize;
    Key24 target_ekey;
    uint64_t target_esize;
    char * name;
    PatchConfigRecord * records;
    uint64_t record_count;
};
static_assert(sizeof(PatchConfigEntry) == 104, "PatchConfigEntry");
static_assert(offsetof(PatchConfigEntry, type_name) == 0x0, "PatchConfigEntry.type_name");
static_assert(offsetof(PatchConfigEntry, target_ckey) == 0x10, "PatchConfigEntry.target_ckey");
static_assert(offsetof(PatchConfigEntry, target_csize) == 0x28, "PatchConfigEntry.target_csize");
static_assert(offsetof(PatchConfigEntry, target_ekey) == 0x30, "PatchConfigEntry.target_ekey");
static_assert(offsetof(PatchConfigEntry, target_esize) == 0x48, "PatchConfigEntry.target_esize");
static_assert(offsetof(PatchConfigEntry, name) == 0x50, "PatchConfigEntry.name");
static_assert(offsetof(PatchConfigEntry, records) == 0x58, "PatchConfigEntry.records");
static_assert(offsetof(PatchConfigEntry, record_count) == 0x60, "PatchConfigEntry.record_count");

// domain: content
struct PatchConfigEntryList {  // 24 bytes (0x18)
    PatchConfigEntryNode * first;
    PatchConfigEntryNode * last;
    uint64_t count;
};
static_assert(sizeof(PatchConfigEntryList) == 24, "PatchConfigEntryList");
static_assert(offsetof(PatchConfigEntryList, first) == 0x0, "PatchConfigEntryList.first");
static_assert(offsetof(PatchConfigEntryList, last) == 0x8, "PatchConfigEntryList.last");
static_assert(offsetof(PatchConfigEntryList, count) == 0x10, "PatchConfigEntryList.count");

// domain: content
struct PatchConfigEntryNode {  // 120 bytes (0x78)
    PatchConfigEntryNode * next;
    PatchConfigEntryNode * prev;
    PatchConfigEntry entry;
};
static_assert(sizeof(PatchConfigEntryNode) == 120, "PatchConfigEntryNode");
static_assert(offsetof(PatchConfigEntryNode, next) == 0x0, "PatchConfigEntryNode.next");
static_assert(offsetof(PatchConfigEntryNode, prev) == 0x8, "PatchConfigEntryNode.prev");
static_assert(offsetof(PatchConfigEntryNode, entry) == 0x10, "PatchConfigEntryNode.entry");

// domain: content
struct PatchConfigRecord {  // 64 bytes (0x40)
    Key24 base_ekey;
    uint64_t base_size;
    Key24 patch_ekey;
    uint64_t patch_size;
};
static_assert(sizeof(PatchConfigRecord) == 64, "PatchConfigRecord");
static_assert(offsetof(PatchConfigRecord, base_ekey) == 0x0, "PatchConfigRecord.base_ekey");
static_assert(offsetof(PatchConfigRecord, base_size) == 0x18, "PatchConfigRecord.base_size");
static_assert(offsetof(PatchConfigRecord, patch_ekey) == 0x20, "PatchConfigRecord.patch_ekey");
static_assert(offsetof(PatchConfigRecord, patch_size) == 0x38, "PatchConfigRecord.patch_size");

// domain: content
struct TactQueryResult {  // 32 bytes (0x20)
    int32_t status;
    uint32_t _pad_4;
    uint64_t transferred;  // bytes read / decoded
    uint64_t size;  // size from a size query (encoded size) or a sized read
    uint32_t field_18;
    uint8_t field_1C;
    uint8_t _pad_1D[3];
};
static_assert(sizeof(TactQueryResult) == 32, "TactQueryResult");
static_assert(offsetof(TactQueryResult, status) == 0x0, "TactQueryResult.status");
static_assert(offsetof(TactQueryResult, _pad_4) == 0x4, "TactQueryResult._pad_4");
static_assert(offsetof(TactQueryResult, transferred) == 0x8, "TactQueryResult.transferred");
static_assert(offsetof(TactQueryResult, size) == 0x10, "TactQueryResult.size");
static_assert(offsetof(TactQueryResult, field_18) == 0x18, "TactQueryResult.field_18");
static_assert(offsetof(TactQueryResult, field_1C) == 0x1C, "TactQueryResult.field_1C");
static_assert(offsetof(TactQueryResult, _pad_1D) == 0x1D, "TactQueryResult._pad_1D");

// domain: content
struct TactQueryStateVtbl {  // 16 bytes (0x10)
    void * deleting_dtor;
    void * DeleteThis;
};
static_assert(sizeof(TactQueryStateVtbl) == 16, "TactQueryStateVtbl");
static_assert(offsetof(TactQueryStateVtbl, deleting_dtor) == 0x0, "TactQueryStateVtbl.deleting_dtor");
static_assert(offsetof(TactQueryStateVtbl, DeleteThis) == 0x8, "TactQueryStateVtbl.DeleteThis");

// domain: content
struct TactRequestDesc {  // 88 bytes (0x58)
    uint32_t type;  // bit mask: 4 read, 8 size query, 12 read with size out; bits 0-1 write-side operations
    Key24 key;
    uint32_t _pad_1C;
    uint64_t offset;
    uint64_t length;
    uint64_t size_30;  // operation-dependent size: 0 on reads, the expected encoded size on the initial write request, the re-allocation size for type 1
    uint8_t * data_buf;
    uint64_t async_token;  // opaque pass-through; meaning not verified
    uint32_t flags;
    uint32_t _pad_4C;
    tactRequestContext * ctx;  // opaque request context (general TACT registry)
};
static_assert(sizeof(TactRequestDesc) == 88, "TactRequestDesc");
static_assert(offsetof(TactRequestDesc, type) == 0x0, "TactRequestDesc.type");
static_assert(offsetof(TactRequestDesc, key) == 0x4, "TactRequestDesc.key");
static_assert(offsetof(TactRequestDesc, _pad_1C) == 0x1C, "TactRequestDesc._pad_1C");
static_assert(offsetof(TactRequestDesc, offset) == 0x20, "TactRequestDesc.offset");
static_assert(offsetof(TactRequestDesc, length) == 0x28, "TactRequestDesc.length");
static_assert(offsetof(TactRequestDesc, size_30) == 0x30, "TactRequestDesc.size_30");
static_assert(offsetof(TactRequestDesc, data_buf) == 0x38, "TactRequestDesc.data_buf");
static_assert(offsetof(TactRequestDesc, async_token) == 0x40, "TactRequestDesc.async_token");
static_assert(offsetof(TactRequestDesc, flags) == 0x48, "TactRequestDesc.flags");
static_assert(offsetof(TactRequestDesc, _pad_4C) == 0x4C, "TactRequestDesc._pad_4C");
static_assert(offsetof(TactRequestDesc, ctx) == 0x50, "TactRequestDesc.ctx");

// domain: content
struct TactSpan {  // 16 bytes (0x10)
    uint64_t offset;
    uint64_t length;
};
static_assert(sizeof(TactSpan) == 16, "TactSpan");
static_assert(offsetof(TactSpan, offset) == 0x0, "TactSpan.offset");
static_assert(offsetof(TactSpan, length) == 0x8, "TactSpan.length");

// domain: content
struct TactSrwLockGuard {  // 16 bytes (0x10)
    uint8_t lock[8];  // PSRWLOCK
    bool owned;
    uint8_t _pad_9[7];
};
static_assert(sizeof(TactSrwLockGuard) == 16, "TactSrwLockGuard");
static_assert(offsetof(TactSrwLockGuard, lock) == 0x0, "TactSrwLockGuard.lock");
static_assert(offsetof(TactSrwLockGuard, owned) == 0x8, "TactSrwLockGuard.owned");
static_assert(offsetof(TactSrwLockGuard, _pad_9) == 0x9, "TactSrwLockGuard._pad_9");

// domain: content
struct TactString {  // 24 bytes (0x18)
    char * data;
    uint64_t len;
    uint64_t cap_flags;
};
static_assert(sizeof(TactString) == 24, "TactString");
static_assert(offsetof(TactString, data) == 0x0, "TactString.data");
static_assert(offsetof(TactString, len) == 0x8, "TactString.len");
static_assert(offsetof(TactString, cap_flags) == 0x10, "TactString.cap_flags");

// domain: content
struct U64Vec {  // 24 bytes (0x18)
    uint64_t * data;
    uint64_t count;
    uint64_t cap_flags;
};
static_assert(sizeof(U64Vec) == 24, "U64Vec");
static_assert(offsetof(U64Vec, data) == 0x0, "U64Vec.data");
static_assert(offsetof(U64Vec, count) == 0x8, "U64Vec.count");
static_assert(offsetof(U64Vec, cap_flags) == 0x10, "U64Vec.cap_flags");

#pragma pack(pop)

int32_t NGDPBuildConfig_Compare(const uint8_t * cur_key, const uint8_t * new_key, const uint8_t * ref_key, SSOString8 * err_str, bool * out_is_newer, uint8_t * out_root_hash);

bool NGDPBuildConfig_Fetch(const Key24 * key, NGDPBuildConfigData * out, SSOString8 * err_str);

bool NGDPBuildConfig_FetchForKey(NGDPBuildConfigData * out, const uint8_t * content_key);

uint8_t * NGDPBuildConfig_GetActiveKey(uint8_t * out);

uint8_t * NGDPBuildConfig_GetReplayHash(uint8_t * out_replay_hash, const uint8_t * content_key);

uint32_t NGDP_GetActiveBuildNumber();

uint8_t * NGDP_GetActiveContentHash(uint8_t * out);

NGDPVersionHandle ** NGDP_GetActiveVersionManifest(NGDPVersionHandle ** arg);

/** CORRECTION 2026-11-12: virtual-method table+72 = tact::ClientHandler::GetBuildConfig (this+0x180); first member = the BuildConfig key (= .build.info Build Key), NOT the CASC root key (root is at +0x190). Live CN 96921: 80121a2d... Server NewV NgdpKeysUpdate later replaces the NGD records via NGDP::BuildVersion::InvokeApplyNgdpKeys -> Creep::Authentication::ApplyNgdpKeysUpdate. NGDP::GetRootKey: under the NGDP init global lock, if session_mode is 3/4 calls nngdp_session->virtual method (+72); TLV result [0]=len==16 -> memmove 16B root key. Returns the Null Hash128 global otherwise. Result feeds OUTGOING payload run_req_build_key (+0x3758). */
uint8_t * NGDP_GetBuildConfigKey(uint8_t * out_key);

int32_t MarArray_LoadDwordsFromStream(MarDwordArray * self, MarMapView * stream);

void MarCharVec_PushBack(MarCharVec * self, const uint8_t * value);

void MarCharVec_Reserve(MarCharVec * self, size_t min_capacity);

int32_t MarConfig_Decode(MarConfig * self, uint32_t word);

int32_t MarDbPtr_FindFile(MarDbPtr * self, MarSearcher * searcher, bool * found);

int32_t MarDbPtr_GetFileNameCount(MarDbPtr * self, size_t * out_count);

int32_t MarDbPtr_GetNameByIndex(MarDbPtr * self, MarSearcher * searcher);

MarDbPtr * MarDbPtr_Init(MarDbPtr * self);

int32_t MarDbPtr_Load(MarDbPtr * self, const uint8_t * buffer, size_t size);

int32_t MarDbPtr_PredictiveSearch(MarDbPtr * self, MarSearcher * searcher, bool * found);

void MarDbPtr_dtor(MarDbPtr * self);

void MarDatabase_AppendFragment(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

void MarDatabase_AppendFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

/** marisa LoudsTrie::find_child (top-level trie, one step) */
bool MarDatabase_ComparePathFragment(const MarDatabase * self, MarSearcher * searcher);

/** marisa LoudsTrie::match_ (next trie, reversed walk to num_l1_nodes) */
bool MarDatabase_ComparePathFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

bool MarDatabase_ComparePathFragmentDispatch(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

/** marisa LoudsTrie::lookup */
bool MarDatabase_FindFile(const MarDatabase * self, MarSearcher * searcher);

size_t MarDatabase_GetChildFragIndex(const MarDatabase * self, size_t lobits_index, size_t hibits_index);

int32_t MarDatabase_GetNameByIndex(const MarDatabase * self, MarSearcher * searcher);

int32_t MarDatabase_LoadFromStream(MarDatabase * self, MarMapView * stream);

int32_t MarDatabase_LoadSigned(MarDatabase * self, MarMapView * stream);

bool MarDatabase_MatchAndAppendFragment(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

bool MarDatabase_MatchAndAppendFragmentByIndex(const MarDatabase * self, MarSearcher * searcher, size_t fragment_index);

bool MarDatabase_MatchHashedFragment(const MarDatabase * self, MarSearcher * searcher);

bool MarDatabase_PredictiveSearch(const MarDatabase * self, MarSearcher * searcher);

void MarDatabase_Swap(MarDatabase * self, MarDatabase * other);

MarDatabase * MarDatabase_ctor(MarDatabase * self);

void MarDatabase_dtor(MarDatabase * self);

int32_t MarMapView_SetBuffer(MarMapView * self, const uint8_t * buffer, size_t size);

void MarMapView_Swap(MarMapView * a, MarMapView * b);

MarMapView * MarMapView_ctor(MarMapView * self);

void MarMapView_dtor(MarMapView * self);

void MarPathFragTable_Append(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);

/** marisa Tail::match (text mode: NUL-terminated; binary mode: end_flags) */
bool MarPathFragTable_ComparePathFragment(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);

int32_t MarPathFragTable_Load(MarPathFragTable * self, MarMapView * stream);

int32_t MarPathFragTable_LoadFromStream(MarPathFragTable * self, MarMapView * stream);

bool MarPathFragTable_MatchAndAppend(const MarPathFragTable * self, MarSearcher * searcher, size_t offset);

void MarPathFragTable_Swap(MarPathFragTable * self, MarPathFragTable * other);

MarPathFragTable * MarPathFragTable_ctor(MarPathFragTable * self);

void MarPathFragTable_dtor(MarPathFragTable * self);

void MarPathStopVec_Reserve(MarPathStopVec * self, size_t min_capacity);

int32_t MarSearcher_EnsureState(MarSearcher * self);

void MarSearcher_SetIndex(MarSearcher * self, size_t index);

int32_t MarSearcher_SetMask(MarSearcher * self, const char * mask, size_t mask_len);

MarSearcher * MarSearcher_ctor(MarSearcher * self);

void MarSearcher_dtor(MarSearcher * self);

int32_t MarSparseArray_Load(MarSparseArray * self, MarMapView * stream);

int32_t MarSparseArray_LoadFromStream(MarSparseArray * self, MarMapView * stream);

size_t MarSparseArray_Rank(const MarSparseArray * self, size_t index);

size_t MarSparseArray_SelectOne(const MarSparseArray * self, size_t n);

size_t MarSparseArray_SelectZero(const MarSparseArray * self, size_t n);

void MarSparseArray_Swap(MarSparseArray * self, MarSparseArray * other);

void MarSparseArray_dtor(MarSparseArray * self);

int32_t MarMapView_ReadView(MarMapView * stream, size_t size, const uint8_t ** out_view);

int32_t MarMapView_Skip(MarMapView * stream, size_t size);

MarSearcher * MndxRoot_AcquireSearcher(MndxRoot * self);

const char * MndxFolderIterator_GetName(MndxFolderIterator * self);

bool MndxFolderIterator_IsDone(MndxFolderIterator * self);

int32_t MndxFolderIterator_Next(MndxFolderIterator * self);

MndxFolderIterator * MndxFolderIterator_ctor(MndxFolderIterator * self, NGDPVersionHandle ** handle, const uint32_t * package_index, bool full_path);

void MndxFolderIterator_dtor(MndxFolderIterator * self);

/** (file index from MAR1, package index = NGDPEntry.sort_key = MAR0 index of the archive path) -> {CKey[16], size, flags6}. 24-byte record: u32 (pkg idx low24 | flags bits24-29 | bit31 last-in-group), CKey, u32 size. Verified 2026-11-30. */
bool MndxRoot_GetContentByPackage(NGDPVersionHandle * handle, NGDPMndxContentRef * out, uint32_t file_index, const uint32_t * package_index);

int32_t MndxRoot_GetContentByPackageList(NGDPVersionHandle * handle, NGDPMndxContentRef * out, uint32_t file_index, const uint32_t * package_list, uint32_t package_count);

int32_t MndxRoot_LoadByKey(NGDPVersionHandle ** out_handle, const uint8_t * content_hash);

/** Path -> MNDX file index: lowercase A-Z, '\\'->'/', strip trailing '/', MAR0 trie walk (an unnamed routine); out = searcher+36. No locale filter. (verified 2026-11-30) */
bool MndxRoot_LookupPath(NGDPVersionHandle * handle, uint32_t * out_package_index, const MndxPathRange * path);

const char * MndxPackageIterator_GetName(const MndxPackageIterator * self);

bool MndxPackageIterator_IsEnd(const MndxPackageIterator * self);

void MndxPackageIterator_Next(MndxPackageIterator * self);

MndxPackageIterator * MndxPackageIterator_ctor(MndxPackageIterator * self, NGDPVersionHandle ** handle, bool skip_nested);

void MndxPackageIterator_dtor(MndxPackageIterator * self);

/** MNDX root parser (build-config root blob): 12-byte header 'MNDX'+ver+?, MAR table (<=3 entries x 20 B: type/size/offset -> MAR0 +64, MAR1 +72, MAR2 +80), then 24-byte records at ctx+88 grouped via ctx+96. Root ctx 136 B. (explorer E-R1 2026-11-30; header/strncmp verified) */
int32_t MndxRoot_Parse(NGDPVersionHandle * handle, const uint8_t * content_hash);

void MndxRoot_ReleaseSearcher(MndxSearcherLease * lease);

void MndxRoot_Unload(NGDPVersionHandle * handle);

bool NGDP_ReadViaSession(const uint8_t * content_key, const uint64_t * offset, uint64_t * io_size, uint8_t * dest, SSOStringHeader * err_str, int64_t nngdp_handle, bool no_cache);

void NGDPTrace_LogRequest(uint32_t request_id, uint32_t priority_tag, int64_t file_offset, int64_t file_size, const uint8_t * content_hash, int64_t bytes_fetched, const PathView * path, const PathView * remote_key, const char * const* messages);

NGDPVersionEntry * NGDPVersionEntry_ctor(NGDPVersionEntry * self, const uint8_t * root_key);

NGDPVersionEntry * NGDPVersionEntry_dtor(NGDPVersionEntry * self, char flags);

uint32_t NGDPVersionHandle_GetBuildId(const NGDPVersionHandle * self);

uint32_t NGDPVersionHandle_GetDataBuildId(const NGDPVersionHandle * self);

const uint8_t * NGDPVersionHandle_GetRootKey(const NGDPVersionHandle * self);

NGDPVersionHandle * NGDPVersionHandle_dtor(NGDPVersionHandle * self, char flags);

void NGDPVersionSlots_ReleaseAll();

void NGDPVersionSlots_ReleaseAll2();

int32_t NGDPVersionTable_AcquireByKey(NGDPVersionHandle ** out_handle, const uint8_t * content_hash);

int32_t NGDPVersionTable_SetActiveByKey(const uint8_t * root_key, const uint8_t * content_hash);

int32_t NGDPVersionTable_StagePendingByKey(const uint8_t * content_hash);

uint64_t NNGDP_GetContentSize(const uint8_t * content_key);

CFileHandleNGDP * CFileHandleNGDP_Ctor(CFileHandleNGDP * self, VFSCFileHandleBase ** owner_out, const PathView * path_info, CFileOpenFlags flags);

void CFileHandleNGDP_Dtor(CFileHandleNGDP * self, char free_mem);

bool CFileHandleNGDP_GetContentKey(CFileHandleNGDP * this_, uint8_t * out_ckey);

SSOPath288 * CFileHandleNGDP_GetNormalizedPath(CFileHandleNGDP * this_, SSOPath288 * out);

ReaderSlot * CFileHandleNGDP_GetOwnerSlot(CFileHandleNGDP * this_);

uint64_t CFileHandleNGDP_GetPosition(CFileHandleNGDP * this_);

uint64_t CFileHandleNGDP_GetSizeInfo(CFileHandleNGDP * this_, int32_t which);

int32_t CFileHandleNGDP_GetType(CFileHandleNGDP * this_);

bool CFileHandleNGDP_IsWritable(CFileHandleNGDP * this_);

int32_t CFileHandleNGDP_Open(CFileHandleNGDP * this_, VFSNGDPPackageRef ** package_ref, const NGDPMndxContentRef * content_ref);

bool CFileHandleNGDP_ReadFromStream(const uint8_t * content_key, const uint64_t * offset, uint64_t * io_size, uint8_t * dest, SSOStringHeader * err_str, int64_t * nngdp_handle_slot, bool no_cache, const VFSNGDPReadArg8 * unused, SSOStringHeader * log_str);

bool CFileHandleNGDP_ReadImpl(CFileHandleNGDP * this_, uint8_t * dest, uint64_t * io_size, uint8_t flags, SSOStringHeader * log_str, SSOStringHeader * err_str);

int32_t CFileHandleNGDP_Seek(CFileHandleNGDP * this_, uint64_t pos);

int32_t CFileHandleNGDP_SeekToEnd(CFileHandleNGDP * this_);

int32_t MPQDirReader_AddFileFromCFile(MPQDirReader * this_, const char ** name, VFSCFileHandleBase ** cfile, int64_t unused, uint8_t extra_flags);

/** NGDPEntry ctor. Alloc 920 bytes. virtual-method table=vtbl_VFS::NGDPEntry. Extra fields: +904=sort_key(int,-1), +908=state_flags, +912=file_entry_ptr. */
NGDPEntry * NGDPEntry_Ctor(NGDPEntry * this_, ReaderSlot * slot, int32_t serial_flags, const PathView * inner_path, const PathView * archive_path, const PathView * fs_path, const int32_t * open_flags2, int32_t priority, ReaderSlot * parent);

void NGDPEntry_Dtor(NGDPEntry * self, char free_mem);

bool NGDPEntry_FindFile(NGDPEntry * this_, const MndxPathRange * path);

int32_t NGDPEntry_GetType(NGDPEntry * this_);

bool NGDPEntry_IsEnabled(NGDPEntry * this_);

uint32_t NGDPEntry_Open(NGDPEntry * self, uint32_t package_index);

void NGDPEntry_SetEnabled(NGDPEntry * this_, bool enabled);

ArchiveReader ** NGDPReader_GetFirst(ArchiveReader ** out_iter);

ReaderSlot * NGDPReader_GetReaderSlot(ArchiveReader ** it);

void NGDPReader_Next(ArchiveReader ** iter);

int32_t VfsNGDP_ActivateSession();

bool VfsNGDP_FindFile(NGDPVersionHandle * handle, uint32_t * out_file_index, const MndxPathRange * path);

NGDPVersionHandle ** VfsNGDP_GetSession(NGDPVersionHandle ** out_handle);

uint32_t * VfsNGDP_ResolvePathIndex(uint32_t * out_index, const PathView * path, ReaderSlot * parent);

void PathEntryArray_GrowAndOpenGap(PathEntryArray * arr, uint32_t new_cap, uint32_t gap_index, uint32_t gap_count);

int32_t StreamReader_Open(VFSStreamReader * self, const PathView * path, ReaderSlot * reader_slot);

tactAccessComponent * AccessComponent_ctor(tactAccessComponent * self);

void AccessComponent_dtor(tactAccessComponent * self);

void Arc4_ClearKeyAndSbox(Arc4State * self);

Arc4State * Arc4_Init(Arc4State * self);

/** Verified 2026-12-10: BLTE cipher A: MD5 of BE64(chunk index) || first four IV bytes (zero-padded) || zero-padded 16-byte key. Initialize S[256], RC4 KSA with digest16, then advance768 PRGA steps. State274 bytes: key16, permutation256, i/j2. Static verification only; no encrypted fixture tested. */
void Arc4_InitChunk(Arc4State * self, const uint8_t * iv4, uint64_t chunk_index);

void Arc4_SetKey(Arc4State * self, const uint8_t * key, uint32_t key_bits);

void Arc4_Skip(Arc4State * self, uint64_t count);

/** Verified 2026-12-10: RC4 PRGA and XOR bytes in place, preserving i/j and permutation between calls; invoked for BLTE cipher A after InitChunk drops768 stream bytes. */
void Arc4_XorBytes(Arc4State * self, uint8_t * data, uint64_t length);

tactArchiveComponent * ArchiveComponent_ctor(tactArchiveComponent * self);

void ArchiveComponent_dtor(tactArchiveComponent * self);

ArmadilloKey * ArmadilloKey_FromHex(ArmadilloKey * out, const char * hex);

int32_t ArmadilloKey_Load(TactString * name, TactString * dir, ArmadilloKey * out);

void BlteChunkRec_ctor(BlteChunkRec * self);

void BlteChunkRec_dtor(BlteChunkRec * self);

int32_t BlteCodecEncoder_Encode(BlteCodecEncoder * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len, bool is_final);

void BlteCodecEncoder_End(BlteCodecEncoder * self);

BlteCodecEncoder * BlteCodecEncoder_PoolAcquire();

void BlteCodecEncoder_PoolRelease(BlteCodecEncoder * self);

BlteCodecEncoder * BlteCodecEncoder_ctor(BlteCodecEncoder * self, int32_t mode, uint64_t raw_size, int32_t level, int32_t window_bits);

void BlteCodec_Finish(BlteCodec * self);

BlteCodec * BlteCodec_PoolAcquire();

void BlteCodec_PoolGrow(BlteCodec ** free_head);

void BlteCodec_PoolRelease(BlteCodec * self);

void BlteCodec_Reset(BlteCodec * self);

void BlteCryptState_Clear(BlteCryptState * self);

BlteCryptState * BlteCryptState_Init(BlteCryptState * self);

void BlteCryptState_ResetArc4Stream(BlteCryptState * self);

void BlteCryptState_SetBlockIndex(BlteCryptState * self, uint64_t block_index);

void BlteCryptState_TransformArc4(BlteCryptState * self, void * data, uint64_t stream_offset, uint64_t length);

void BlteCryptState_TransformSalsa20(const BlteCryptState * self, void * data, uint64_t stream_offset, uint64_t length);

void BlteEncoderChunk_DeleteArray(BlteEncoderChunk ** array_slot);

void BlteEncoderChunk_ctor(BlteEncoderChunk * self);

void BlteEncoderChunk_dtor(BlteEncoderChunk * self);

int32_t BlteEncoderFrame_Create(BlteEncoderFrame ** out, uint64_t total_size, uint32_t outer_wrap, const char * const* block_specs, uint64_t block_count, tactKeyService * key_service, tactRequestContext * request_ctx);

int32_t BlteEncoderFrame_CreateSingle(BlteEncoderFrame ** out, uint64_t total_size, uint32_t outer_wrap, BlteEncoder * inner);

void BlteEncoderFrame_Delete(BlteEncoderFrame ** owner_slot, BlteEncoderFrame * frame);

int32_t BlteEncoderFrame_EncodeChunked(BlteEncoderFrame * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);

int32_t BlteEncoderFrame_EncodeSingle(BlteEncoderFrame * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len, bool is_final);

BlteEncoderFrame * BlteEncoderFrame_PoolAcquire();

void BlteEncoderFrame_PoolRelease(BlteEncoderFrame * self);

void BlteEncoderFrame_ResetOwner(BlteEncoderFrame ** slot, BlteEncoderFrame * new_frame);

BlteEncoderFrame * BlteEncoderFrame_ctor(BlteEncoderFrame * self);

void BlteEncrypted_Delete(BlteEncrypted ** owner_slot, BlteEncrypted * obj);

void BlteEncrypted_DisableHashing(BlteEncrypted * self);

uint64_t BlteEncrypted_GetDecodedSize(const BlteEncrypted * self);

uint64_t BlteEncrypted_GetInputSizeForOutput(const BlteEncrypted * self, uint64_t out_size);

void BlteEncrypted_PoolRelease(BlteEncrypted * self);

void BlteEncrypted_ResetStream(BlteEncrypted * self);

int32_t BlteEncrypted_Seek(BlteEncrypted * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);

void BlteEncrypted_SetEncParam(BlteEncrypted * self, uint64_t chunk_index);

void BlteEncrypted_SetKeepState(BlteEncrypted * self, bool keep);

void BlteEncrypted_dtor(BlteEncrypted * self);

bool BlteFrame_CanResume(const BlteFrame * self);

void BlteFrame_CreateChunkDecoder(BlteFrame * self, BlteChunkRec * rec, uint64_t chunk_index);

void BlteFrame_Delete(BlteFrame ** owner_slot, BlteFrame * frame);

void BlteFrame_DisableHashing(BlteFrame * self);

int32_t BlteFrame_FindBlockByDecodedOffset(const BlteFrame * self, uint64_t dec_offset, uint64_t * block_index_out);

uint64_t BlteFrame_FindChunk(BlteFrame * self, uint64_t * enc_start_out, uint64_t * dec_start_out);

int32_t BlteFrame_GetBlockBoundaries(const BlteFrame * self, uint64_t block_index, uint64_t * enc_off, uint64_t * enc_len, uint64_t * dec_off, uint64_t * dec_len);

int32_t BlteFrame_GetBoundaries(const BlteFrame * self, uint64_t dec_offset, uint64_t * enc_off, uint64_t * dec_off, uint64_t * enc_len, uint64_t * dec_len);

void BlteFrame_GetChunkRemainder(BlteFrame * self, uint64_t * enc_remaining_out, uint64_t * dec_remaining_out);

uint64_t BlteFrame_GetDecodedSize(const BlteFrame * self);

uint64_t BlteFrame_GetEncodedSize(const BlteFrame * self);

int32_t BlteFrame_GetInputBlockSpan(const BlteFrame * self, uint64_t dec_off, uint64_t dec_len, uint64_t * enc_off_out, uint64_t * enc_len_out);

uint64_t BlteFrame_GetInputSizeForOutput(BlteFrame * self, uint64_t out_size);

int32_t BlteFrame_GetOutputBlockSpan(const BlteFrame * self, uint64_t enc_off, uint64_t enc_len, uint64_t * dec_off_out, uint64_t * dec_len_out);

int32_t BlteFrame_GetSpan(BlteFrame * self, uint64_t dec_off, uint64_t dec_len, uint64_t * first_block_dec_off, uint64_t * enc_off, uint64_t * enc_len, uint64_t * first_block_enc_off, uint64_t * first_block_index_opt);

bool BlteFrame_HasTable(const BlteFrame * self);

bool BlteFrame_IsBlockAligned(const BlteFrame * self, uint64_t dec_off, uint64_t dec_len);

bool BlteFrame_IsBlockBoundary(const BlteFrame * self, uint64_t encoded_offset, uint64_t decoded_offset);

void BlteFrame_PoolGrow(BlteFrame ** free_head);

void BlteFrame_PoolRelease(BlteFrame * self);

void BlteFrame_ResetStream(BlteFrame * self);

int32_t BlteFrame_Seek(BlteFrame * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);

void BlteFrame_SetKeepState(BlteFrame * self, bool keep);

void BlteFrame_SetRecords(BlteFrame * self, BlteChunkRec * records);

int32_t BlteFrame_VerifyEncoded(BlteFrame * self, uint64_t enc_off, const void * data, uint64_t * size_io, bool * done, uint32_t flags);

int32_t BlteLz4HcStream_Encode(tactBlteLz4HcStream * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);

void BlteLz4HcStream_FreeState(tactLz4HcState ** owner_slot, tactLz4HcState * state);

tactBlteLz4HcStream * BlteLz4HcStream_ctor(tactBlteLz4HcStream * self, uint64_t total_size, int32_t level, uint64_t block_size);

int32_t BlteStoreEncoder_Encode(BlteStoreEncoder * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);

BlteStoreEncoder * BlteStoreEncoder_PoolAcquire();

void BlteStoreEncoder_PoolRelease(BlteStoreEncoder * self);

tactBlteStore * BlteStore_GetInstance();

int32_t Blte_DecodeEncrypted(BlteEncrypted * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);

int32_t Blte_DecodeFrame(BlteFrame * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);

int32_t Blte_DecodeStore(tactBlteStore * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io);

int32_t Blte_DecodeZlibOrLz4(BlteCodec * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);

void Blte_FinalizeHeader(BlteEncoderFrame * self);

int32_t Blte_ParseEncryptedHeader(BlteEncrypted ** enc_io, const void * data, uint64_t size, uint64_t * header_size_out, uint64_t * bytes_needed_out, tactKeyService * key_service, tactRequestContext * request_ctx);

int32_t Blte_ParseFrameHeader(BlteFrame ** frame_io, const void * data, uint64_t size, uint64_t * header_size_out, uint64_t * bytes_needed_out, tactKeyService * key_service, tactRequestContext * request_ctx);

BuildConfig * BuildConfig_Init(BuildConfig * cfg);

bool BuildConfig_Parse(BuildConfig * out, const char * buf, size_t size, const Key24 * key);

bool CdnConfig_Parse(CdnConfig * cfg, const char * buf, size_t size);

void CdnConfig_SetArchives(CdnConfig * cfg, const Key24 * hashes, const uint64_t * sizes, size_t count, bool patch);

const char * ClientHandler_EevRepairToString(int32_t arg);

const char * ClientHandler_InitStepToString(int32_t arg);

size_t Config_CountTokens(const char * buf, size_t size, const char * key);

size_t Config_DecodeHashToken(Key24 * out, const char * text, size_t len);

int32_t Config_FindValue(const char * buf, size_t size, const char * key, const char ** out_value, size_t * out_len);

const char * Config_NextLineAfterKey(const char * buf, size_t size, const char * key, size_t * out_remaining);

int32_t Config_ParseHash1(const char * buf, size_t size, const char * key, Key24 * out);

bool Config_ParseHashList(const char * buf, size_t size, const char * key, Key24Vec * out_hashes);

int32_t Config_ParseHashTokens(const char * buf, size_t size, const char * key, Key24 * out, size_t count);

bool Config_ParseSizeList(const char * buf, size_t size, const char * key, U64Vec * out_sizes);

int32_t Config_SplitTokens(const char * buf, size_t size, const char * key, char ** out_tokens, size_t max_tokens, char * scratch, size_t scratch_size);

bool Config_Validate(const char * buf, size_t size);

int32_t BlteCryptEncoderState_Create(BlteCryptEncoderState ** out, uint32_t algorithm, const uint8_t * key_name, uint64_t key_name_len, const uint8_t * iv, uint64_t iv_len, uint64_t raw_size, const char * inner_spec, tactKeyService * key_service, tactRequestContext * request_ctx);

void BlteCryptEncoderState_Delete(BlteCryptEncoderState ** owner_slot, BlteCryptEncoderState * state);

int32_t BlteCryptEncoderState_Encode(BlteCryptEncoderState * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);

const uint8_t * BlteCryptEncoderState_GetHeaderData(BlteCryptEncoderState * self);

void BlteCryptEncoderState_PoolRelease(BlteCryptEncoderState * self);

void BlteCryptEncoderState_ResetOwner(BlteCryptEncoderState ** slot, BlteCryptEncoderState * new_state);

void BlteCryptEncoderState_SetBlockIndex(BlteCryptEncoderState * self, uint64_t block_index);

void BlteCryptEncoderState_dtor(BlteCryptEncoderState * self);

int32_t BlteCryptEncoder_Create(BlteEncoder ** encoder_io, uint64_t total_in, const char * const* args, uint64_t argc, tactKeyService * key_service, tactRequestContext * request_ctx);

bool BlteDecoder_AccumulateHeader(BlteDecoder * self, const void * data, uint64_t * size_io, uint32_t * status_io, uint32_t flags);

bool BlteDecoder_CanResume(const BlteDecoder * self);

bool BlteDecoder_CanSeekInPlace(const BlteDecoder * self);

int32_t BlteDecoder_Decode(BlteDecoder * self, const void * data, uint64_t * size_io, void * out, uint64_t * out_size_io, uint32_t flags);

int32_t BlteDecoder_DecodeAll(BlteDecoder * self, const void * data, uint64_t size, void ** out_buf_io, uint64_t * out_size, uint32_t flags);

uint32_t BlteDecoder_DecodeBody(BlteDecoder * self, uint64_t enc_pos, uint64_t dec_pos, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);

int32_t BlteLz4Stream_DecompressFrame(tactLz4Stream * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, bool final);

void BlteDecoder_Destroy(BlteDecoder ** owner_slot, BlteDecoder * decoder);

void BlteDecoder_DisableHashing(BlteDecoder * self);

int32_t BlteDecoder_FindBlockByDecodedOffset(const BlteDecoder * self, uint64_t dec_offset, uint64_t * block_index_out);

bool BlteDecoder_FinishHashVerify(BlteDecoder * self);

int32_t BlteDecoder_GetBlockBoundaries(BlteDecoder * self, uint64_t block_index, uint64_t * enc_off, uint64_t * enc_len, uint64_t * dec_off, uint64_t * dec_len);

uint64_t BlteDecoder_GetBlockCount(const BlteDecoder * self);

int32_t BlteDecoder_GetBoundaries(const BlteDecoder * self, uint64_t dec_offset, uint64_t * enc_off, uint64_t * dec_off, uint64_t * enc_len, uint64_t * dec_len);

bool BlteDecoder_GetChunkRemainder(const BlteDecoder * self, uint64_t * enc_remaining_out, uint64_t * dec_remaining_out);

uint64_t BlteDecoder_GetDecodedSize(const BlteDecoder * self);

Key24 * BlteDecoder_GetEKey(const BlteDecoder * self, Key24 * out);

int32_t BlteDecoder_GetInputBlockSpan(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len, uint64_t * enc_off_out, uint64_t * enc_len_out);

uint64_t BlteDecoder_GetInputSizeForOutput(BlteDecoder * self, uint64_t decoded_size);

int32_t BlteDecoder_GetOutputBlockSpan(const BlteDecoder * self, uint64_t enc_off, uint64_t enc_len, uint64_t * dec_off_out, uint64_t * dec_len_out);

int32_t BlteDecoder_GetPositions(const BlteDecoder * self, uint64_t * enc_pos_out, uint64_t * dec_pos_out);

int32_t BlteDecoder_GetSpan(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len, uint64_t * first_block_dec_off, uint64_t * enc_off, uint64_t * enc_len, uint64_t * first_block_enc_off, uint64_t * first_block_index_opt);

bool BlteDecoder_HashUpdate(BlteDecoder * self, uint64_t enc_pos, const void * data, uint64_t len);

bool BlteDecoder_IsBlockAligned(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len);

int32_t BlteDecoder_ParseModeByte(BlteDecoder * self, const uint8_t * data, uint64_t len, uint64_t * need_out);

BlteDecoder * BlteDecoder_PoolAcquire();

void BlteDecoder_PoolGrow(BlteDecoder ** free_head);

void BlteDecoder_PoolRelease(BlteDecoder * self);

int32_t BlteDecoder_ResetStream(BlteDecoder * self);

void BlteDecoder_ResetToInitial(BlteDecoder * self);

int32_t BlteDecoder_Seek(BlteDecoder * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);

uint32_t BlteDecoder_SeekInner(BlteDecoder * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);

int32_t BlteDecoder_SetEKey(BlteDecoder * self, const Key24 * ekey, uint64_t enc_size, uint64_t dec_size);

void BlteDecoder_SetEncParam(BlteDecoder * self, uint64_t enc_param);

void BlteDecoder_SetKeepState(BlteDecoder * self, bool keep);

int32_t BlteDecoder_Verify(BlteDecoder * self, const void * data, uint64_t * size_io, bool * done, uint32_t flags);

/** Verified 2026-12-10: BLTE frame decoder constructor: 264-byte payload; key-service pointer +0xE8, request context +0xF0. Normal game path supplies ClientHandler+0x380 tact::KeyRing, whose fallback at +0x20 is the TACT game singleton. */
BlteDecoder * BlteDecoder_ctor(BlteDecoder * self, tactKeyService * key_service, tactRequestContext * request_ctx);

/** Verified 2026-12-10: BLTE nested-chunk decoder constructor: same 264-byte payload and key-service/context fields +0xE8/+0xF0 as the frame decoder. Frame/encrypted parents propagate the pair. */
BlteDecoder * BlteDecoder_ctorChunk(BlteDecoder * self, tactKeyService * key_service, tactRequestContext * request_ctx);

tactDownloadComponent * DownloadComponent_ctor(tactDownloadComponent * self);

void DownloadComponent_dtor(tactDownloadComponent * self);

bool ESpec_ParseNode(char * espec, char ** name_out, char *** args_out, uint64_t * argc_out);

int32_t BlteEncoder_Create(BlteEncoder ** encoder_io, uint64_t total_in, const char * espec, uint32_t wrap_in_frame, tactKeyService * key_service, tactRequestContext * request_ctx);

void BlteEncoder_Destroy(BlteEncoder ** owner_slot, BlteEncoder * encoder);

int32_t BlteEncoder_Encode(BlteEncoder * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io);

const uint8_t * BlteEncoder_GetEKey(const BlteEncoder * self);

const uint8_t * BlteEncoder_GetHeaderData(const BlteEncoder * self);

uint64_t BlteEncoder_GetHeaderSize(const BlteEncoder * self);

bool BlteEncoder_IsComplete(const BlteEncoder * self);

BlteEncoder * BlteEncoder_PoolAcquire();

void BlteEncoder_PoolGrow(BlteEncoder ** free_head);

void BlteEncoder_PoolRelease(BlteEncoder * self);

void BlteEncoder_SetBlockIndex(BlteEncoder * self, uint64_t block_index);

EncodingFileReadState ** EncodingHandlerImpl_AcquireReadState(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, const Key24 * ckey, const Key24 * ekey, bool try_lock, TactSrwLockGuard * guard);

EncodingFileReadState ** EncodingHandlerImpl_AcquireReadStateForContext(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, tactRequestContext * ctx, const Key24 * ckey, const Key24 * ekey, bool try_lock, TactSrwLockGuard * guard);

EncodingFileWriteState ** EncodingHandlerImpl_AcquireWriteState(EncodingHandlerImpl * self, EncodingFileWriteState ** state_out, const Key24 * ckey, const Key24 * ekey, uint64_t offset, TactSrwLockGuard * guard);

EncodingFileWriteState ** EncodingHandlerImpl_AcquireWriteStateForContext(EncodingHandlerImpl * self, EncodingFileWriteState ** state_out, tactRequestContext * ctx, const Key24 * ckey, const Key24 * ekey, uint64_t offset, TactSrwLockGuard * guard);

BlteDecoder ** EncodingHandlerImpl_CreateDecoder(const EncodingHandlerImpl * self, BlteDecoder ** out, bool use_decoder_option);

TactQueryResult * EncodingHandlerImpl_DecodeBlockTailToCache(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, uint64_t async_token, bool skip_cache);

void EncodingHandlerImpl_Destroy(EncodingHandlerImpl ** impl_slot);

TactQueryResult * EncodingHandlerImpl_EncodeAndWrite(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, uint64_t content_size, const Key24 * ekey);

void EncodingFileReadState_AdvanceWindow(EncodingHandlerImpl * self, EncodingFileReadState * state, uint64_t offset);

void EncodingFileReadState_Init(EncodingFileReadState * self, const Key24 * ckey, const Key24 * ekey, const EncodingHandlerImpl * impl);

void EncodingFileReadState_Reset(EncodingFileReadState * self);

void EncodingFileReadState_ctor(EncodingFileReadState * self);

void * EncodingFileReadState_deleting_dtor(EncodingFileReadState * self, uint32_t flags);

void EncodingFileReadState_dtor(EncodingFileReadState * self);

void EncodingFileState_EnsureBufferCapacity(EncodingFileState * self, size_t min_capacity);

EncodingFileState * EncodingFileState_ctor(EncodingFileState * self);

EncodingFileState * EncodingFileState_deleting_dtor(EncodingFileState * self, uint32_t flags);

void EncodingFileWriteState_Init(EncodingFileWriteState * self, const Key24 * ckey, const Key24 * ekey);

void EncodingFileWriteState_Reset(EncodingFileWriteState * self);

void EncodingFileWriteState_ctor(EncodingFileWriteState * self);

EncodingFileWriteState * EncodingFileWriteState_deleting_dtor(EncodingFileWriteState * self, uint32_t flags);

void EncodingFileWriteState_dtor(EncodingFileWriteState * self);

EncodingFileReadState ** EncodingHandlerImpl_FindReadStateByEKey(EncodingHandlerImpl * self, EncodingFileReadState ** state_out, const Key24 * ekey, TactSrwLockGuard * guard);

int32_t EncodingHandlerImpl_GetESpan(EncodingHandlerImpl * self, const Key24 * ekey, const TactSpan * in_span, TactSpan * out_span, uint32_t flags, tactRequestContext * ctx);

int32_t EncodingHandlerImpl_InvalidateEKey(EncodingHandlerImpl * self, const Key24 * ekey, uint32_t flags, uint64_t stored_size, uint64_t expected_size);

TactQueryResult * EncodingHandlerImpl_Query(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request);

TactQueryResult * EncodingHandlerImpl_QueryEKey(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, const Key24 * ekey, uint64_t content_size);

TactQueryResult * EncodingHandlerImpl_QueryOwnerFiltered(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, const TactRequestDesc * request, uint32_t flags);

TactQueryResult * EncodingHandlerImpl_QueryOwnerRead(EncodingHandlerImpl * self, TactQueryResult * result_out, const Key24 * ekey, uint32_t flags, uint8_t * data_buf, uint64_t offset, uint64_t async_token, uint64_t * length_io, uint64_t * encoded_size_io);

TactQueryResult * EncodingHandlerImpl_ReadBlteHeader(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, bool * decoded_out, uint64_t content_size, uint64_t async_token);

TactQueryResult * EncodingHandlerImpl_ReadDecodeSpan(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint64_t chunk_limit, uint32_t flags, uint64_t async_token, uint8_t * dst, uint64_t * produced_io);

TactQueryResult * EncodingHandlerImpl_ReadEKey(EncodingHandlerImpl * self, TactQueryResult * result_out, const TactRequestDesc * request, uint64_t * content_size_io, const Key24 * ekey);

TactQueryResult * EncodingHandlerImpl_ReadEncoded(EncodingHandlerImpl * self, TactQueryResult * result_out, EncodingFileReadState * state, uint32_t flags, uint64_t async_token, uint64_t offset, uint64_t length, uint64_t * transferred_out);

int32_t EncodingHandlerImpl_ScanAndRepairEKey(EncodingHandlerImpl * self, const TactSpan * span, uint64_t content_size, const Key24 * ekey, uint32_t flags);

void EncodingHandlerImpl_SetCKeyHint(EncodingHandlerImpl * self, const Key24 * ckey, uint64_t ekey_index);

EncodingHandler ** EncodingHandler_Create(EncodingHandler ** out, const EncodingHandlerParams * params, int32_t * status);

int32_t EncodingHandler_GetCKeys(EncodingHandler * self, const Key24 * ekeys, Key24 * ckeys_out, size_t count);

int32_t EncodingHandler_GetEKeys(EncodingHandler * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);

int32_t EncodingHandler_GetESpan(EncodingHandler * self, const Key24 * ekey, const TactSpan * in_span, TactSpan * out_span, uint32_t flags, tactRequestContext * ctx);

int32_t EncodingHandler_GetESpec(EncodingHandler * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);

int32_t EncodingHandler_GetInfo(const EncodingHandler * self, EncodingInfo * info_out);

EncodingTableRef * EncodingHandler_GetTableRef(const EncodingHandler * self);

TactQueryResult * EncodingHandler_Query(EncodingHandler * self, TactQueryResult * result_out, const TactRequestDesc * request);

EncodingHandler * EncodingHandler_ctor(EncodingHandler * self, tactIQueryHandler * const* owner, const Key24 * ckey, const Key24 * ekey, tactKeyService * key_service);

EncodingHandler * EncodingHandler_deleting_dtor(EncodingHandler * self, uint32_t flags);

void EncodingOverride_ctor(EncodingOverride * self);

void EncodingOverride_dtor(EncodingOverride * self);

void EncodingReadSlot_ctor(EncodingReadSlot * self);

void EncodingReadSlot_dtor(EncodingReadSlot * self);

bool EncodingTableRef_AddOverride(EncodingTableRef * self, const Key24 * ckey, const Key24 * ekey, uint64_t content_size, uint64_t encoded_size, const char * espec);

void EncodingTableRef_Destroy(EncodingTableRef * self);

int32_t EncodingTableRef_GetEKeys(EncodingTableRef * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);

int32_t EncodingTableRef_GetESpec(EncodingTableRef * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);

int32_t EncodingTableRef_GetEncodedSize(EncodingTableRef * self, const Key24 * ekey, uint64_t * encoded_size_out);

uint64_t EncodingTableRef_GetTotalSize(EncodingTableRef * self);

const char * EncodingTableRef_GetTrailingESpec(EncodingTableRef * self);

tactRequestContext * EncodingTable_AcquireReadContext(EncodingTable * self, tactRequestContext ** overflow_out, TactSrwLockGuard * guard);

bool EncodingTable_AddOverride(EncodingTable * self, const Key24 * ckey, const Key24 * ekey, uint64_t content_size, uint64_t encoded_size, const char * espec);

int32_t EncodingTable_Create(EncodingTableRef ** out_ref, tactIQueryHandler * handler, const Key24 * ckey, const Key24 * ekey, uint32_t flags, uint64_t total_size, uint64_t encoded_size);

int32_t EncodingTable_GetCKeys(EncodingTable * self, const Key24 * ekeys, Key24 * ckeys_out, size_t count);

/** Verified 2026-12-10: output capacity counts Key24 elements; normal lookup reports full available count and copies min(capacity,count). Zero capacity supports a null output/count-only query. Element-count bounds do not replace per-key byte-width validation. Caller allocation capacities not assessed here. */
int32_t EncodingTable_GetEKeys(EncodingTable * self, const Key24 * ckey, uint64_t * content_size_out, Key24 * ekeys_out, size_t ekeys_cap, size_t * ekey_count_out);

int32_t EncodingTable_GetESpec(EncodingTable * self, const Key24 * ekey, char * espec_out, size_t espec_cap, size_t * espec_len_out, uint64_t * encoded_size_out);

int32_t EncodingTable_LoadCEPages(EncodingTable * self);

int32_t EncodingTable_LoadESpecAndEKeyPages(EncodingTable * self);

int32_t EncodingTable_LoadHeader(EncodingTable * self);

int32_t EncodingTable_LoadTrailingESpec(EncodingTable * self);

int32_t EncodingTable_VerifyHeader(EncodingTable * self);

bool EncodingTable_VerifyPageHash(EncodingTable * self, const uint8_t * page, size_t page_size, const uint8_t * expected_md5, const TactSpan * span);

int32_t HandlerFactory_FetchConfigFile(const char * name, const Key24 * key, char ** buf_out, size_t * size_out, tactIQueryHandler * handler, const tactConfigValidator * validator, uint32_t flags);

void TactIQueryHandler_dtor(tactIQueryHandler * self);

Key24 * Key24_CopyFrom(Key24 * dst, const ByteSlice * src);

Key24 * Key24_FromSlice(Key24 * out, const ByteSlice * slice);

/** Verified 2026-12-10: KeyRing key lookup: search 48-byte key-id/value records; on miss delegate virtual-method table+8 to fallback service at KeyRing+0x20. Game startup supplies singleton (virtual-method table ) as fallback, not as the direct decoder key-service object. */
uint64_t KeyRing_GetKey(tactKeyRing * self, const void * key_id, uint64_t key_id_len, void * out, uint64_t out_cap, tactRequestContext * request_ctx);

TactFormatContext * TactLog_AppendErrorName(TactFormatContext * msg, int32_t error);

TactFormatContext * TactLog_AppendKey24Hex(TactFormatContext * msg, const Key24 * key);

TactFormatContext * TactLog_AppendKey24HexFromSlice(TactFormatContext * msg, const ByteSlice * slice);

TactFormatContext * TactLog_AppendNamedSlice(TactFormatContext * ctx, const TactNamedSlice * item);

void BlteLz4Stream_FreeContext(tactLz4StreamDecode ** owner_slot, tactLz4StreamDecode * ctx);

tactLz4Stream * BlteLz4Stream_ctor(tactLz4Stream * self);

void PatchConfig_ClearEntryList(PatchConfigEntryList * list);

bool PatchConfig_Parse(PatchConfig * out, const char * buf, size_t size, const Key24 * config_key);

PatchConfigEntry * PatchConfigEntry_Assign(PatchConfigEntry * dst, const PatchConfigEntry * src);

void PatchConfigEntry_Init(PatchConfigEntry * entry);

char * TactPath_Join(char * out, const char * base, const char * rel);

char * TactPath_Normalize(char * path, bool allow_leading_dotdot);

void TactQueryState_DeleteThis(TactQueryState * self);

TactQueryState * TactQueryState_deleting_dtor(TactQueryState * self, uint32_t flags);

void TactQueryState_dtor(TactQueryState * self);

int32_t TactReadDecodeAndHash(const Key24 * ekey, uint64_t encoded_size, Key24 * hash_out, uint64_t * decoded_size_out, tactIQueryHandler * reader, uint32_t flags);

void RepairMarker_PostEvent(const char * name, int32_t marker);

int32_t StorageComponent_CreateMemoryHandlers(tactStorageComponent * self);

tactStorageComponent * StorageComponent_ctor(tactStorageComponent * self);

void StorageComponent_dtor(tactStorageComponent * self);

tactStreamingComponent * StreamingComponent_ctor(tactStreamingComponent * self);

void StreamingComponent_dtor(tactStreamingComponent * self);

char * TactTime_FormatIso8601Utc(char * out, time64_t t, bool compact);

bool TactTime_IsLeapYear(uint32_t year);

}  // namespace sc2
