// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: content (61 definitions).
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
struct MndxHeader {  // 48 bytes (0x30)
    char magic[4];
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
    uint32_t kind;
    uint64_t size;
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
    int32_t dot_pos;  // position of '.' in the name (-1 = not found)
    int32_t field_118;  // role TBD (init -1)
    int32_t field_11C;  // role TBD (init -1)
};
static_assert(sizeof(SSOPath288) == 288, "SSOPath288");
static_assert(offsetof(SSOPath288, str) == 0x0, "SSOPath288.str");
static_assert(offsetof(SSOPath288, byte_len) == 0x110, "SSOPath288.byte_len");
static_assert(offsetof(SSOPath288, dot_pos) == 0x114, "SSOPath288.dot_pos");
static_assert(offsetof(SSOPath288, field_118) == 0x118, "SSOPath288.field_118");
static_assert(offsetof(SSOPath288, field_11C) == 0x11C, "SSOPath288.field_11C");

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
    uint32_t base;
    uint32_t packed[2];
};
static_assert(sizeof(MarBaseValue) == 12, "MarBaseValue");
static_assert(offsetof(MarBaseValue, base) == 0x0, "MarBaseValue.base");
static_assert(offsetof(MarBaseValue, packed) == 0x4, "MarBaseValue.packed");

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
struct MarDatabase {  // 1144 bytes (0x478)
    NGDPMarSparseArray collision_table;
    NGDPMarSparseArray file_name_indexes;
    NGDPMarSparseArray collision_hibits_indexes;
    NGDPMarByteArray lobits_table;
    NGDPMarBitEntryArray hibits_table;
    NGDPMarPathFragTable path_fragments;
    MarDatabase * child_db;
    NGDPMarHashArray hash_table;
    uint64_t hash_table_mask;
    uint64_t num_l1_nodes;
    MarConfig config;
    NGDPMarMapView map_view;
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
struct MarHashEntry {  // 12 bytes (0xC)
    uint32_t parent_node;
    uint32_t child_node;
    uint32_t link;
};
static_assert(sizeof(MarHashEntry) == 12, "MarHashEntry");
static_assert(offsetof(MarHashEntry, parent_node) == 0x0, "MarHashEntry.parent_node");
static_assert(offsetof(MarHashEntry, child_node) == 0x4, "MarHashEntry.child_node");
static_assert(offsetof(MarHashEntry, link) == 0x8, "MarHashEntry.link");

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
struct MndxRecord {  // 24 bytes (0x18)
    uint32_t package_index : 24;
    uint32_t tier : 6;
    uint32_t unused : 1;
    uint32_t last_in_group : 1;
    uint8_t ckey[16];
    uint32_t content_size;
};
static_assert(sizeof(MndxRecord) == 24, "MndxRecord");
static_assert(offsetof(MndxRecord, ckey) == 0x4, "MndxRecord.ckey");
static_assert(offsetof(MndxRecord, content_size) == 0x14, "MndxRecord.content_size");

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
struct Key24 {  // 24 bytes (0x18)
    uint8_t len;
    uint8_t data[23];
};
static_assert(sizeof(Key24) == 24, "Key24");
static_assert(offsetof(Key24, len) == 0x0, "Key24.len");
static_assert(offsetof(Key24, data) == 0x1, "Key24.data");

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
struct EncodingEEntry {  // 40 bytes (0x28)
    Key24 ekey;
    char * espec;
    uint64_t enc_size;
};
static_assert(sizeof(EncodingEEntry) == 40, "EncodingEEntry");
static_assert(offsetof(EncodingEEntry, ekey) == 0x0, "EncodingEEntry.ekey");
static_assert(offsetof(EncodingEEntry, espec) == 0x18, "EncodingEEntry.espec");
static_assert(offsetof(EncodingEEntry, enc_size) == 0x20, "EncodingEEntry.enc_size");

#pragma pack(pop)

}  // namespace sc2
