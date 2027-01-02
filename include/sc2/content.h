// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: content (673 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: content
struct ArchiveDatabase {  // 32 bytes (0x20)
    int32_t base_tier_offset;
    int32_t _pad_4;
    uint32_t count;  // number of loaded archive handles
    int32_t _pad_C;
    uint32_t capacity;  // allocated handle slots
    int32_t growth_flags;  // low 31 bits: minimum growth step; bit 31: use the alternate allocator
    ModArchiveHandle ** handles;  // array of archive handle pointers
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
    int64_t next;  // list link to the first numbered variant; points back to the slot, bit 0 set, when there is none
    void * reader;  // primary reader of this slot
    int32_t open_count;  // open-file count of the primary reader
    int32_t _pad_14;
    SubArchiveNode * sub_list;  // tail of the circular list of numbered variants; points at the slot itself when empty
};
static_assert(sizeof(ArchiveSubSlot) == 32, "ArchiveSubSlot");
static_assert(offsetof(ArchiveSubSlot, next) == 0x0, "ArchiveSubSlot.next");
static_assert(offsetof(ArchiveSubSlot, reader) == 0x8, "ArchiveSubSlot.reader");
static_assert(offsetof(ArchiveSubSlot, open_count) == 0x10, "ArchiveSubSlot.open_count");
static_assert(offsetof(ArchiveSubSlot, _pad_14) == 0x14, "ArchiveSubSlot._pad_14");
static_assert(offsetof(ArchiveSubSlot, sub_list) == 0x18, "ArchiveSubSlot.sub_list");

// domain: content
struct ReaderSlot {  // 16 bytes (0x10)
    void * reader;  // reader pointer (null = empty slot)
    int32_t open_count;  // open-file count; above 0 the reader is in use
    int32_t _pad_C;
};
static_assert(sizeof(ReaderSlot) == 16, "ReaderSlot");
static_assert(offsetof(ReaderSlot, reader) == 0x0, "ReaderSlot.reader");
static_assert(offsetof(ReaderSlot, open_count) == 0x8, "ReaderSlot.open_count");
static_assert(offsetof(ReaderSlot, _pad_C) == 0xC, "ReaderSlot._pad_C");

// domain: content
struct ModArchiveHandle {  // 912 bytes (0x390)
    char path_header[16];  // mod archive path
    ReaderSlot root_slot;  // reader for the outer container archive; opened only when the caller passes a container path
    ArchiveSubSlot sub_archives[27];  // 27 sub-archive slots, index 9*tier+type
    int32_t slot_index;  // index of this handle in the archive database; selects the priority band
    char is_new;  // if set, the next open that reuses the handle reassigns the slot index to the database count and clears it
    char _pad_385[3];
    int64_t hash_next;  // cleared when the handle is created; no other use found (unverified)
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
    DependencyEntry * entries;  // array of loaded mod entries, 352 bytes each
    char field_20;
    char ngdp_flag;  // when nonzero, a non-empty testmod setting is applied during dependency refresh
    char _pad_22[6];
    char dep_notif[16];  // two listener lists, notified before a mod is loaded and before it is unloaded
    char load_notif[16];  // two listener lists, notified after a mod is loaded and after it is unloaded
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
    char usage[4];  // FourCC read as a big-endian number, leading zero bytes skipped: "xml" is stored as 00 78 6D 6C
    char region[4];  // FourCC read as a big-endian number, leading zero bytes skipped: "US" is stored as 00 00 55 53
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
struct SSOPath288 {  // 288 bytes (0x120)
    SSOString260 str;  // the path itself, at most 259 characters
    uint32_t byte_len;  // cached byte length of the path
    int32_t root_end;  // cached offset of the end of the drive or network-share prefix (0 = none); -1 = not computed yet
    int32_t file_start;  // cached offset of the file name; -1 = not computed yet
    int32_t ext_start;  // cached offset of the last '.' of the file name, or the path length if there is none; -1 = not computed yet
};
static_assert(sizeof(SSOPath288) == 288, "SSOPath288");
static_assert(offsetof(SSOPath288, str) == 0x0, "SSOPath288.str");
static_assert(offsetof(SSOPath288, byte_len) == 0x110, "SSOPath288.byte_len");
static_assert(offsetof(SSOPath288, root_end) == 0x114, "SSOPath288.root_end");
static_assert(offsetof(SSOPath288, file_start) == 0x118, "SSOPath288.file_start");
static_assert(offsetof(SSOPath288, ext_start) == 0x11C, "SSOPath288.ext_start");

// domain: content
struct ComponentEntry {  // 312 bytes (0x138)
    int32_t type_index;  // 0..14
    int32_t locale_fourcc;  // locale FourCC, for example enUS; 0 for components without a locale
    SSOPath288 name;  // file name inside the archive, from the element text
    void * component_obj;  // destroyed and cleared when the entry gets a new name
    uint8_t loaded_flag;  // cleared when the entry is added or gets a new name
    uint8_t _pad_131[7];
};
static_assert(sizeof(ComponentEntry) == 312, "ComponentEntry");
static_assert(offsetof(ComponentEntry, type_index) == 0x0, "ComponentEntry.type_index");
static_assert(offsetof(ComponentEntry, locale_fourcc) == 0x4, "ComponentEntry.locale_fourcc");
static_assert(offsetof(ComponentEntry, name) == 0x8, "ComponentEntry.name");
static_assert(offsetof(ComponentEntry, component_obj) == 0x128, "ComponentEntry.component_obj");
static_assert(offsetof(ComponentEntry, loaded_flag) == 0x130, "ComponentEntry.loaded_flag");
static_assert(offsetof(ComponentEntry, _pad_131) == 0x131, "ComponentEntry._pad_131");

// domain: content
struct ComponentEntryArray {  // 24 bytes (0x18)
    int32_t count;  // number of entries in use
    uint32_t _pad_4;
    uint32_t capacity;  // number of entries the array can hold (unverified)
    uint32_t grow_step;  // minimum number of entries added when the array grows (unverified)
    ComponentEntry * data;  // count entries of 312 bytes
};
static_assert(sizeof(ComponentEntryArray) == 24, "ComponentEntryArray");
static_assert(offsetof(ComponentEntryArray, count) == 0x0, "ComponentEntryArray.count");
static_assert(offsetof(ComponentEntryArray, _pad_4) == 0x4, "ComponentEntryArray._pad_4");
static_assert(offsetof(ComponentEntryArray, capacity) == 0x8, "ComponentEntryArray.capacity");
static_assert(offsetof(ComponentEntryArray, grow_step) == 0xC, "ComponentEntryArray.grow_step");
static_assert(offsetof(ComponentEntryArray, data) == 0x10, "ComponentEntryArray.data");

// domain: content
struct ComponentListXmlHandler {  // 1048 bytes (0x418)
    uint8_t base[752];
    void * document;  // the component list that receives the entries
    uint8_t optimized;  // 1 after an Optimized element was seen
    uint8_t _pad_2F9[3];
    int32_t type_fourcc;  // type attribute of the current DataComponent element
    int32_t locale_fourcc;  // locale attribute of the current element, 0 when missing; text components then get the default locale
    uint32_t _pad_304;
    SSOString260 name;  // text of the current element
};
static_assert(sizeof(ComponentListXmlHandler) == 1048, "ComponentListXmlHandler");
static_assert(offsetof(ComponentListXmlHandler, base) == 0x0, "ComponentListXmlHandler.base");
static_assert(offsetof(ComponentListXmlHandler, document) == 0x2F0, "ComponentListXmlHandler.document");
static_assert(offsetof(ComponentListXmlHandler, optimized) == 0x2F8, "ComponentListXmlHandler.optimized");
static_assert(offsetof(ComponentListXmlHandler, _pad_2F9) == 0x2F9, "ComponentListXmlHandler._pad_2F9");
static_assert(offsetof(ComponentListXmlHandler, type_fourcc) == 0x2FC, "ComponentListXmlHandler.type_fourcc");
static_assert(offsetof(ComponentListXmlHandler, locale_fourcc) == 0x300, "ComponentListXmlHandler.locale_fourcc");
static_assert(offsetof(ComponentListXmlHandler, _pad_304) == 0x304, "ComponentListXmlHandler._pad_304");
static_assert(offsetof(ComponentListXmlHandler, name) == 0x308, "ComponentListXmlHandler.name");

// domain: content
struct DepEntryBase {  // 32 bytes (0x20)
    uint8_t object_header[8];  // object header
    int64_t link_next;  // next link of the task list; bit 0 set on the link back to the list head
    int64_t link_prev;  // previous link of the task list; bit 0 set when it refers to the list head
    int64_t list_head;  // list this entry is queued on
};
static_assert(sizeof(DepEntryBase) == 32, "DepEntryBase");
static_assert(offsetof(DepEntryBase, object_header) == 0x0, "DepEntryBase.object_header");
static_assert(offsetof(DepEntryBase, link_next) == 0x8, "DepEntryBase.link_next");
static_assert(offsetof(DepEntryBase, link_prev) == 0x10, "DepEntryBase.link_prev");
static_assert(offsetof(DepEntryBase, list_head) == 0x18, "DepEntryBase.list_head");

// domain: content
struct DepExpansionUnloadEntry {  // 384 bytes (0x180)
    uint8_t object_header[8];  // object header: entry interface table; the first 32 bytes are the common queue-entry header
    int64_t link_next;
    int64_t link_prev;
    int64_t list_head;
    SSOString260 path;  // copy of the mod archive path
    uint32_t path_byte_len;
    int32_t path_dir_end;
    int32_t path_file_start;
    int32_t path_ext_start;
    int32_t load_flags;  // copied from the dependency entry's flags
    char _pad_144[4];
    int32_t field_148;  // copied from the dependency entry's chain flag
    char ngdp_key[16];  // copied from the dependency entry's NGDP root key
    char _pad_15C[4];
    int64_t field_160;  // copied from the dependency entry's archive handle
    int32_t num_sub_entries;  // number of copied sub-entries
    char _pad_16C[4];
    int32_t sub_capacity;  // allocated sub-entry slots, set to the source count
    int32_t sub_flags;  // copied from the source array's flags word
    void * sub_entries;  // heap array of sub-entries, 296 bytes each: 8-byte value and a path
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
    uint8_t object_header[8];  // object header: entry interface table; the first 32 bytes are the common queue-entry header
    int64_t link_next;
    int64_t link_prev;
    int64_t list_head;
    SSOString260 path;  // copy of the mod archive path
    uint32_t path_byte_len;
    int32_t path_dir_end;  // copied from the source entry: length of the path's root prefix
    int32_t path_file_start;  // copied from the source entry: offset of the file name
    int32_t path_ext_start;  // copied from the source entry: offset of the extension dot
    int32_t load_flags;  // copied from the dependency entry's flags
    char _pad_144[4];
    int32_t mode;  // chain argument given when the load task was created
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
    uint8_t object_header[8];  // object header: entry interface table; the first 32 bytes are the common queue-entry header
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
    SSOString260 path;  // mod archive path
    uint32_t path_byte_len;  // path length in bytes
    int32_t path_dir_end;  // length of the path's root prefix; -1 = not computed
    int32_t path_file_start;  // offset of the file name within the path
    int32_t path_ext_start;  // offset of the extension dot, or the path length
    int64_t field_120;  // flags from the requested dependency; bit 0 marks a chain member; passed to the load task
    int32_t chain_flag;  // nonzero when this mod and the next requested one are both chain members
    char ngdp_key[16];  // NGDP root key of the mod (16 bytes)
    char _pad_13C[4];
    uint64_t archive_handle;  // mod archive handle returned by open-by-path
    char post_data[24];  // array of sub-entries (count, capacity, flags, pointer), filled after the archive loads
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
    SSOString256 name;  // name part of the bnet: reference, at most 255 characters
    int64_t id;  // low half: major and minor version (16 bits each); high half: Battle.net ID, 999 when it is missing
    SSOString260 path;  // path part of the file: reference, at most 259 characters
    uint32_t path_byte_len;  // length of the path in bytes
    int32_t root_end;  // cached offset of the end of the drive or network-share prefix (0 = none); -1 = not computed yet
    int32_t file_start;  // cached offset of the file name; -1 = not computed yet
    int32_t ext_start;  // cached offset of the file extension; -1 = not computed yet
};
static_assert(sizeof(DocHeaderDep) == 560, "DocHeaderDep");
static_assert(offsetof(DocHeaderDep, name) == 0x0, "DocHeaderDep.name");
static_assert(offsetof(DocHeaderDep, id) == 0x108, "DocHeaderDep.id");
static_assert(offsetof(DocHeaderDep, path) == 0x110, "DocHeaderDep.path");
static_assert(offsetof(DocHeaderDep, path_byte_len) == 0x220, "DocHeaderDep.path_byte_len");
static_assert(offsetof(DocHeaderDep, root_end) == 0x224, "DocHeaderDep.root_end");
static_assert(offsetof(DocHeaderDep, file_start) == 0x228, "DocHeaderDep.file_start");
static_assert(offsetof(DocHeaderDep, ext_start) == 0x22C, "DocHeaderDep.ext_start");

// domain: content
struct DocHeaderLocale {  // 48 bytes (0x30)
    SSOString24 key;  // string key, for example DocInfo/Name; length-prefixed in the file
    uint32_t locale_id;  // locale FourCC, for example enUS; an entry of the same language is accepted when the exact locale is missing
    char _pad_1C[4];
    SSOString8 value;  // text for this key and locale; length-prefixed in the file
};
static_assert(sizeof(DocHeaderLocale) == 48, "DocHeaderLocale");
static_assert(offsetof(DocHeaderLocale, key) == 0x0, "DocHeaderLocale.key");
static_assert(offsetof(DocHeaderLocale, locale_id) == 0x18, "DocHeaderLocale.locale_id");
static_assert(offsetof(DocHeaderLocale, _pad_1C) == 0x1C, "DocHeaderLocale._pad_1C");
static_assert(offsetof(DocHeaderLocale, value) == 0x20, "DocHeaderLocale.value");

// domain: content
struct DocumentBuildId {  // 12 bytes (0xC)
    uint8_t build_major;  // same member names as in DocumentHeader; their meaning is unverified
    uint8_t build_minor;
    uint8_t build_revision;
    uint8_t build_flag;
    uint32_t build_lo;
    uint32_t build_hi;
};
static_assert(sizeof(DocumentBuildId) == 12, "DocumentBuildId");
static_assert(offsetof(DocumentBuildId, build_major) == 0x0, "DocumentBuildId.build_major");
static_assert(offsetof(DocumentBuildId, build_minor) == 0x1, "DocumentBuildId.build_minor");
static_assert(offsetof(DocumentBuildId, build_revision) == 0x2, "DocumentBuildId.build_revision");
static_assert(offsetof(DocumentBuildId, build_flag) == 0x3, "DocumentBuildId.build_flag");
static_assert(offsetof(DocumentBuildId, build_lo) == 0x4, "DocumentBuildId.build_lo");
static_assert(offsetof(DocumentBuildId, build_hi) == 0x8, "DocumentBuildId.build_hi");

// domain: content
struct DocumentBuildIdV1 {  // 8 bytes (0x8)
    uint8_t build_major;
    uint8_t build_minor;
    uint8_t build_revision;
    uint8_t build_flag;
    uint32_t build;
};
static_assert(sizeof(DocumentBuildIdV1) == 8, "DocumentBuildIdV1");
static_assert(offsetof(DocumentBuildIdV1, build_major) == 0x0, "DocumentBuildIdV1.build_major");
static_assert(offsetof(DocumentBuildIdV1, build_minor) == 0x1, "DocumentBuildIdV1.build_minor");
static_assert(offsetof(DocumentBuildIdV1, build_revision) == 0x2, "DocumentBuildIdV1.build_revision");
static_assert(offsetof(DocumentBuildIdV1, build_flag) == 0x3, "DocumentBuildIdV1.build_flag");
static_assert(offsetof(DocumentBuildIdV1, build) == 0x4, "DocumentBuildIdV1.build");

// domain: content
struct DocumentInfo {  // 1640 bytes (0x668)
    int32_t flags;  // 1 section required, 2 arcade cluster, 4 no trigger preload, 8 extension mod, 0x10 include override, 0x20 private, 0x40 game description
    uint8_t _pad_4[4];
    SSOString80 name;  // DocInfo/Name, localized, at most 79 characters; the archive's file name when the document cannot be parsed
    SSOString80 desc_short;  // DocInfo/DescShort, localized, at most 79 characters
    SSOString300 desc_long;  // DocInfo/DescLong, localized
    int32_t mod_type;  // DocInfo/ModType: 0 Interface, 1 Gameplay; 1 for any other text
    uint8_t _pad_1F4[4];
    SSOString256 website_url;  // DocInfo/Website, localized
    SSOString260 icon_path;  // DocInfo/Icon, at most 259 characters
    PathMeta16 icon_path_meta;  // length of icon_path and its cached offsets, -1 = not computed yet
    int32_t tutorial_type;  // DocInfo/Tutorial/Type: 0 None, 1 Self, 2 Other
    uint8_t _pad_424[4];
    SSOString256 tutorial_file;  // name part of the dependency string in DocInfo/Tutorial/File
    int16_t tutorial_file_major;  // major version from the DocInfo/Tutorial/File reference
    int16_t tutorial_file_minor;  // minor version from the DocInfo/Tutorial/File reference
    char tutorial_variant_index;  // DocInfo/Tutorial/VariantIndex
    uint8_t _pad_535[3];
    int32_t tutorial_game_speed;  // DocInfo/Tutorial/GameSpeed: 0 Slower, 1 Slow, 2 Normal (default), 3 Fast, 4 Faster
    int32_t tutorial_variant_category;  // DocInfo/Tutorial/VariantCategory
    int32_t tutorial_variant_mode;  // DocInfo/Tutorial/VariantMode
    uint8_t _pad_544[4];
    SSOString256 cluster_parent;  // DocInfo/ClusterParent
    uint32_t matchmaker_tag_count;  // number of DocInfo/MatchMakerTag values
    uint8_t _pad_654[4];
    uint32_t matchmaker_tag_capacity;
    int32_t matchmaker_tag_grow;  // low 31 bits: minimum number of elements added when the array grows (default 64); bit 31: always use the general heap
    int32_t * matchmaker_tags;  // DocInfo/MatchMakerTag values
};
static_assert(sizeof(DocumentInfo) == 1640, "DocumentInfo");
static_assert(offsetof(DocumentInfo, flags) == 0x0, "DocumentInfo.flags");
static_assert(offsetof(DocumentInfo, _pad_4) == 0x4, "DocumentInfo._pad_4");
static_assert(offsetof(DocumentInfo, name) == 0x8, "DocumentInfo.name");
static_assert(offsetof(DocumentInfo, desc_short) == 0x60, "DocumentInfo.desc_short");
static_assert(offsetof(DocumentInfo, desc_long) == 0xB8, "DocumentInfo.desc_long");
static_assert(offsetof(DocumentInfo, mod_type) == 0x1F0, "DocumentInfo.mod_type");
static_assert(offsetof(DocumentInfo, _pad_1F4) == 0x1F4, "DocumentInfo._pad_1F4");
static_assert(offsetof(DocumentInfo, website_url) == 0x1F8, "DocumentInfo.website_url");
static_assert(offsetof(DocumentInfo, icon_path) == 0x300, "DocumentInfo.icon_path");
static_assert(offsetof(DocumentInfo, icon_path_meta) == 0x410, "DocumentInfo.icon_path_meta");
static_assert(offsetof(DocumentInfo, tutorial_type) == 0x420, "DocumentInfo.tutorial_type");
static_assert(offsetof(DocumentInfo, _pad_424) == 0x424, "DocumentInfo._pad_424");
static_assert(offsetof(DocumentInfo, tutorial_file) == 0x428, "DocumentInfo.tutorial_file");
static_assert(offsetof(DocumentInfo, tutorial_file_major) == 0x530, "DocumentInfo.tutorial_file_major");
static_assert(offsetof(DocumentInfo, tutorial_file_minor) == 0x532, "DocumentInfo.tutorial_file_minor");
static_assert(offsetof(DocumentInfo, tutorial_variant_index) == 0x534, "DocumentInfo.tutorial_variant_index");
static_assert(offsetof(DocumentInfo, _pad_535) == 0x535, "DocumentInfo._pad_535");
static_assert(offsetof(DocumentInfo, tutorial_game_speed) == 0x538, "DocumentInfo.tutorial_game_speed");
static_assert(offsetof(DocumentInfo, tutorial_variant_category) == 0x53C, "DocumentInfo.tutorial_variant_category");
static_assert(offsetof(DocumentInfo, tutorial_variant_mode) == 0x540, "DocumentInfo.tutorial_variant_mode");
static_assert(offsetof(DocumentInfo, _pad_544) == 0x544, "DocumentInfo._pad_544");
static_assert(offsetof(DocumentInfo, cluster_parent) == 0x548, "DocumentInfo.cluster_parent");
static_assert(offsetof(DocumentInfo, matchmaker_tag_count) == 0x650, "DocumentInfo.matchmaker_tag_count");
static_assert(offsetof(DocumentInfo, _pad_654) == 0x654, "DocumentInfo._pad_654");
static_assert(offsetof(DocumentInfo, matchmaker_tag_capacity) == 0x658, "DocumentInfo.matchmaker_tag_capacity");
static_assert(offsetof(DocumentInfo, matchmaker_tag_grow) == 0x65C, "DocumentInfo.matchmaker_tag_grow");
static_assert(offsetof(DocumentInfo, matchmaker_tags) == 0x660, "DocumentInfo.matchmaker_tags");

// domain: content
struct EraEntry {  // 16 bytes (0x10)
    const char * name;  // era name string
    uint64_t era_id;  // era identifier in the low 32 bits; the high 32 bits are 1 on the Nova records and 0 on the others
};
static_assert(sizeof(EraEntry) == 16, "EraEntry");
static_assert(offsetof(EraEntry, name) == 0x0, "EraEntry.name");
static_assert(offsetof(EraEntry, era_id) == 0x8, "EraEntry.era_id");

// domain: content
struct ExpansionBaseMod {  // 16 bytes (0x10)
    const char * path;  // mod path
    uint64_t skip_check;  // 0 = look for the mod on disk; non-zero = normally reported absent without looking
};
static_assert(sizeof(ExpansionBaseMod) == 16, "ExpansionBaseMod");
static_assert(offsetof(ExpansionBaseMod, path) == 0x0, "ExpansionBaseMod.path");
static_assert(offsetof(ExpansionBaseMod, skip_check) == 0x8, "ExpansionBaseMod.skip_check");

// domain: content
struct BlteChunkEntry {  // 24 bytes (0x18)
    uint8_t compressed_size_be[4];  // big-endian; encoded size of the chunk, mode byte included
    uint8_t decompressed_size_be[4];  // big-endian; decoded size of the chunk
    uint8_t md5[16];  // MD5 of the chunk's encoded bytes
};
static_assert(sizeof(BlteChunkEntry) == 24, "BlteChunkEntry");
static_assert(offsetof(BlteChunkEntry, compressed_size_be) == 0x0, "BlteChunkEntry.compressed_size_be");
static_assert(offsetof(BlteChunkEntry, decompressed_size_be) == 0x4, "BlteChunkEntry.decompressed_size_be");
static_assert(offsetof(BlteChunkEntry, md5) == 0x8, "BlteChunkEntry.md5");

// domain: content
struct BlteHeader {  // 12 bytes (0xC)
    uint32_t magic;  // "BLTE" (0x45544C42 read little-endian; the other fields are big-endian)
    uint8_t header_size_be[4];  // big-endian; 24 * chunk_count + 12, or 0 when there is no chunk table and the data starts at offset 8
    uint8_t table_format;  // must be 0x0F; not read when header_size is 0
    uint8_t chunk_count_be[3];  // big-endian; not 0
};
static_assert(sizeof(BlteHeader) == 12, "BlteHeader");
static_assert(offsetof(BlteHeader, magic) == 0x0, "BlteHeader.magic");
static_assert(offsetof(BlteHeader, header_size_be) == 0x4, "BlteHeader.header_size_be");
static_assert(offsetof(BlteHeader, table_format) == 0x8, "BlteHeader.table_format");
static_assert(offsetof(BlteHeader, chunk_count_be) == 0x9, "BlteHeader.chunk_count_be");

// domain: content
struct EncodingCEKeyEntryHead {  // 6 bytes (0x6)
    uint8_t ekey_count;  // 0 ends the page
    uint8_t content_size_be[5];  // big-endian; decoded size of the file
};
static_assert(sizeof(EncodingCEKeyEntryHead) == 6, "EncodingCEKeyEntryHead");
static_assert(offsetof(EncodingCEKeyEntryHead, ekey_count) == 0x0, "EncodingCEKeyEntryHead.ekey_count");
static_assert(offsetof(EncodingCEKeyEntryHead, content_size_be) == 0x1, "EncodingCEKeyEntryHead.content_size_be");

// domain: content
struct EncodingEKeySpecEntry {  // 25 bytes (0x19)
    uint8_t ekey[16];  // must be the next EKey of the CE table in sorted order
    uint8_t espec_index_be[4];  // big-endian; index of a string in the ESpec block; 0xFFFFFFFF ends the page
    uint8_t enc_size_be[5];  // big-endian; encoded (BLTE) size
};
static_assert(sizeof(EncodingEKeySpecEntry) == 25, "EncodingEKeySpecEntry");
static_assert(offsetof(EncodingEKeySpecEntry, ekey) == 0x0, "EncodingEKeySpecEntry.ekey");
static_assert(offsetof(EncodingEKeySpecEntry, espec_index_be) == 0x10, "EncodingEKeySpecEntry.espec_index_be");
static_assert(offsetof(EncodingEKeySpecEntry, enc_size_be) == 0x14, "EncodingEKeySpecEntry.enc_size_be");

// domain: content
struct EncodingHeader {  // 22 bytes (0x16)
    char magic[2];  // "EN"
    uint8_t version;  // must be 1
    uint8_t ckey_size;  // CKey length in bytes, 1..32
    uint8_t ekey_size;  // EKey length in bytes, 1..32
    uint8_t ce_page_kb_be[2];  // big-endian; CE page size in KiB, not 0
    uint8_t e_page_kb_be[2];  // big-endian; E page size in KiB, not 0
    uint8_t ce_page_count_be[4];  // big-endian; not 0
    uint8_t e_page_count_be[4];  // big-endian; not 0
    uint8_t reserved;  // must be 0
    uint8_t espec_size_be[4];  // big-endian; size of the ESpec block in bytes, not 0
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
    uint8_t first_key[16];  // key of the page; must increase strictly from page to page
    uint8_t page_md5[16];  // MD5 of the whole page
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
    char magic[4];  // "MNDX"; anything else fails with 0x2001002C
    uint32_t header_version;  // 0..2; 0 and 1 mean a 40-byte header without the two build ids
    uint32_t format_version;  // must not be 0; no upper limit
    uint32_t build_id;  // present only when header_version is 2, otherwise taken as 0
    uint32_t build_id2;  // data build number the client reports; present only when header_version is 2, otherwise 0
    uint32_t mar_table_offset;  // absolute offset of the MAR table in the root blob
    uint32_t mar_count;  // at most 3; all three kinds must be present, so 3 in a valid file
    uint32_t mar_entry_size;  // must be 20
    uint32_t record_table_offset;  // absolute offset of the records in the root blob
    uint32_t record_count;
    uint32_t group_count;  // must equal the item count of the file-path MAR (kind 1)
    uint32_t record_size;  // must be 24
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
    uint32_t kind;  // 0 packages, 1 file paths, 2 full names; any other value fails
    uint64_t size;  // bytes of the MAR, which is read whole
    uint64_t offset;  // absolute offset of the MAR in the root blob
};
static_assert(sizeof(MndxMarEntry) == 20, "MndxMarEntry");
static_assert(offsetof(MndxMarEntry, kind) == 0x0, "MndxMarEntry.kind");
static_assert(offsetof(MndxMarEntry, size) == 0x4, "MndxMarEntry.size");
static_assert(offsetof(MndxMarEntry, offset) == 0xC, "MndxMarEntry.offset");

// domain: content
struct LocaleModEntry {  // 40 bytes (0x28)
    const char * mod;  // this mod's path
    const char * parent[4];  // paths of up to 4 direct dependencies; the list ends at the first NULL or empty one
};
static_assert(sizeof(LocaleModEntry) == 40, "LocaleModEntry");
static_assert(offsetof(LocaleModEntry, mod) == 0x0, "LocaleModEntry.mod");
static_assert(offsetof(LocaleModEntry, parent) == 0x8, "LocaleModEntry.parent");

// domain: content
struct MapInfoCoreFields {  // 2112 bytes (0x840)
    uint32_t map_width;  // cells, 1..256; stored from version 4, but checked in every version
    uint32_t map_height;  // cells, 1..256; stored from version 4, but checked in every version
    int32_t small_preview_type;  // 0..2, default 1; the path follows only for 2; any value but 1 is a changed map preview
    uint32_t _pad_C;
    SSOPath288 small_preview_path;  // stored only when small_preview_type is 2
    uint32_t preview_image_type;  // 0..2, default 1; stored from version 22; the path follows only for 2
    uint32_t _pad_134;
    SSOPath288 preview_image_path;  // stored from version 22, only when preview_image_type is 2
    SSOPath288 minimap_image_path;  // stored from version 28
    SSOPath288 hover_image_path;  // stored from version 37
    uint32_t minimap_res;  // 1..4, default 1; stored from version 29
    uint32_t user_difficulty;  // 0..2, default 0; stored from version 11; any other value than 0 is a changed user difficulty
    SSOString80 tile_set;  // terrain tile set ID, default Aiur; version 1 stores one FourCC. Its length enters the integrity value
    SSOString80 fog_mask_style;  // default Dark; stored from version 3
    int32_t playable_bounds[4];  // left, bottom, right, top; each at most 256; stored from version 8, versions 8 to 11 without the margins of the tile set
    int32_t base_height;  // height above the base height of the tile set, times 4096; stored from version 19
    uint32_t _pad_564;
    uint32_t loading_screen_type;  // 0 melee, 1 custom; stored from version 14
    uint32_t _pad_56C;
    SSOPath288 loading_image_path;  // stored from version 14
    uint32_t loading_image_scale;  // 0..2, default 0; stored from version 20
    int32_t loading_text_anchor;  // -1..8, default -1; the Editor stores its menu position minus 1; stored from version 20
    int32_t loading_text_offset_x;  // -1600..1600, default 0; stored from version 20
    int32_t loading_text_offset_y;  // -1200..1200, default 0; stored from version 20
    int32_t loading_text_size_x;  // 0..1600, default 800; stored from version 20
    int32_t loading_text_size_y;  // 0..1200, default 600; stored from version 20
    SSOString8 loading_bar_name;  // length-prefixed in the file; stored from version 23
    SSOPath288 custom_layout_path;  // stored from version 35
    SSOString8 custom_layout_locale_key;  // length-prefixed in the file; stored from version 35
    SSOString8 loading_music_path;  // length-prefixed in the file, after the tag entries; stored from version 38
    SSOString8 str_27;  // length-prefixed in the file; stored from version 39
    uint32_t game_options_flags;  // stored from version 18; the number of set bits enters the integrity value
    int32_t field_80C;  // map type computed by the Editor: 0 = Melee, 1 = Custom; -1..1, default 1; stored from version 21. Files before version 30 derive publish_mode from it: 0 gives 1, else 2
    uint32_t publish_mode;  // 0 passes the melee check, 1 fixed melee, 2 arcade (default); stored from version 30
    int32_t light_scale;  // light scale times 4096, default 2.0; stored from version 32
    uint32_t field_818;  // Unix time in seconds: lighting last generated (Editor); default 0; stored from version 25
    uint32_t field_81C;  // Unix time in seconds: a lighting setting last changed (Editor); default 0; stored from version 25
    uint8_t default_observed_player;  // player shown first to observers, 16 = none (default); stored from version 31 (unverified)
    uint8_t _pad_821[7];
    uint32_t tag_count;  // at most 999; stored from version 26
    uint32_t _pad_82C;
    uint32_t tag_capacity;
    uint32_t tag_grow;  // minimum number of entries added when the array grows; default 8
    MapInfoTagEntry * tag_entries;
};
static_assert(sizeof(MapInfoCoreFields) == 2112, "MapInfoCoreFields");
static_assert(offsetof(MapInfoCoreFields, map_width) == 0x0, "MapInfoCoreFields.map_width");
static_assert(offsetof(MapInfoCoreFields, map_height) == 0x4, "MapInfoCoreFields.map_height");
static_assert(offsetof(MapInfoCoreFields, small_preview_type) == 0x8, "MapInfoCoreFields.small_preview_type");
static_assert(offsetof(MapInfoCoreFields, _pad_C) == 0xC, "MapInfoCoreFields._pad_C");
static_assert(offsetof(MapInfoCoreFields, small_preview_path) == 0x10, "MapInfoCoreFields.small_preview_path");
static_assert(offsetof(MapInfoCoreFields, preview_image_type) == 0x130, "MapInfoCoreFields.preview_image_type");
static_assert(offsetof(MapInfoCoreFields, _pad_134) == 0x134, "MapInfoCoreFields._pad_134");
static_assert(offsetof(MapInfoCoreFields, preview_image_path) == 0x138, "MapInfoCoreFields.preview_image_path");
static_assert(offsetof(MapInfoCoreFields, minimap_image_path) == 0x258, "MapInfoCoreFields.minimap_image_path");
static_assert(offsetof(MapInfoCoreFields, hover_image_path) == 0x378, "MapInfoCoreFields.hover_image_path");
static_assert(offsetof(MapInfoCoreFields, minimap_res) == 0x498, "MapInfoCoreFields.minimap_res");
static_assert(offsetof(MapInfoCoreFields, user_difficulty) == 0x49C, "MapInfoCoreFields.user_difficulty");
static_assert(offsetof(MapInfoCoreFields, tile_set) == 0x4A0, "MapInfoCoreFields.tile_set");
static_assert(offsetof(MapInfoCoreFields, fog_mask_style) == 0x4F8, "MapInfoCoreFields.fog_mask_style");
static_assert(offsetof(MapInfoCoreFields, playable_bounds) == 0x550, "MapInfoCoreFields.playable_bounds");
static_assert(offsetof(MapInfoCoreFields, base_height) == 0x560, "MapInfoCoreFields.base_height");
static_assert(offsetof(MapInfoCoreFields, _pad_564) == 0x564, "MapInfoCoreFields._pad_564");
static_assert(offsetof(MapInfoCoreFields, loading_screen_type) == 0x568, "MapInfoCoreFields.loading_screen_type");
static_assert(offsetof(MapInfoCoreFields, _pad_56C) == 0x56C, "MapInfoCoreFields._pad_56C");
static_assert(offsetof(MapInfoCoreFields, loading_image_path) == 0x570, "MapInfoCoreFields.loading_image_path");
static_assert(offsetof(MapInfoCoreFields, loading_image_scale) == 0x690, "MapInfoCoreFields.loading_image_scale");
static_assert(offsetof(MapInfoCoreFields, loading_text_anchor) == 0x694, "MapInfoCoreFields.loading_text_anchor");
static_assert(offsetof(MapInfoCoreFields, loading_text_offset_x) == 0x698, "MapInfoCoreFields.loading_text_offset_x");
static_assert(offsetof(MapInfoCoreFields, loading_text_offset_y) == 0x69C, "MapInfoCoreFields.loading_text_offset_y");
static_assert(offsetof(MapInfoCoreFields, loading_text_size_x) == 0x6A0, "MapInfoCoreFields.loading_text_size_x");
static_assert(offsetof(MapInfoCoreFields, loading_text_size_y) == 0x6A4, "MapInfoCoreFields.loading_text_size_y");
static_assert(offsetof(MapInfoCoreFields, loading_bar_name) == 0x6A8, "MapInfoCoreFields.loading_bar_name");
static_assert(offsetof(MapInfoCoreFields, custom_layout_path) == 0x6B8, "MapInfoCoreFields.custom_layout_path");
static_assert(offsetof(MapInfoCoreFields, custom_layout_locale_key) == 0x7D8, "MapInfoCoreFields.custom_layout_locale_key");
static_assert(offsetof(MapInfoCoreFields, loading_music_path) == 0x7E8, "MapInfoCoreFields.loading_music_path");
static_assert(offsetof(MapInfoCoreFields, str_27) == 0x7F8, "MapInfoCoreFields.str_27");
static_assert(offsetof(MapInfoCoreFields, game_options_flags) == 0x808, "MapInfoCoreFields.game_options_flags");
static_assert(offsetof(MapInfoCoreFields, field_80C) == 0x80C, "MapInfoCoreFields.field_80C");
static_assert(offsetof(MapInfoCoreFields, publish_mode) == 0x810, "MapInfoCoreFields.publish_mode");
static_assert(offsetof(MapInfoCoreFields, light_scale) == 0x814, "MapInfoCoreFields.light_scale");
static_assert(offsetof(MapInfoCoreFields, field_818) == 0x818, "MapInfoCoreFields.field_818");
static_assert(offsetof(MapInfoCoreFields, field_81C) == 0x81C, "MapInfoCoreFields.field_81C");
static_assert(offsetof(MapInfoCoreFields, default_observed_player) == 0x820, "MapInfoCoreFields.default_observed_player");
static_assert(offsetof(MapInfoCoreFields, _pad_821) == 0x821, "MapInfoCoreFields._pad_821");
static_assert(offsetof(MapInfoCoreFields, tag_count) == 0x828, "MapInfoCoreFields.tag_count");
static_assert(offsetof(MapInfoCoreFields, _pad_82C) == 0x82C, "MapInfoCoreFields._pad_82C");
static_assert(offsetof(MapInfoCoreFields, tag_capacity) == 0x830, "MapInfoCoreFields.tag_capacity");
static_assert(offsetof(MapInfoCoreFields, tag_grow) == 0x834, "MapInfoCoreFields.tag_grow");
static_assert(offsetof(MapInfoCoreFields, tag_entries) == 0x838, "MapInfoCoreFields.tag_entries");

// domain: content
struct MapInfo_LightingCamera {  // 44 bytes (0x2C)
    uint32_t lighting_type;  // 0..3; decides which of the next members are stored: 1 the two params, 2 the preset, 3 mode and value
    int32_t lighting_param1;  // 0..2; stored only for type 1
    int32_t lighting_param2;  // 0..2; stored only for type 1
    uint32_t lighting_preset;  // 0..3; stored only for type 2; default -1
    uint32_t lighting_mode;  // 0..1; stored only for type 3; default -1
    uint32_t lighting_value;  // 0..8; stored only for type 3
    uint32_t camera_type;  // 0..2, stored from version 34 for every type; version 33 derives 2 for a non-empty rectangle and 1 otherwise
    int32_t camera_left;  // -512..512
    int32_t camera_bottom;  // -512..512
    int32_t camera_right;  // -512..512
    int32_t camera_top;  // -512..512
};
static_assert(sizeof(MapInfo_LightingCamera) == 44, "MapInfo_LightingCamera");
static_assert(offsetof(MapInfo_LightingCamera, lighting_type) == 0x0, "MapInfo_LightingCamera.lighting_type");
static_assert(offsetof(MapInfo_LightingCamera, lighting_param1) == 0x4, "MapInfo_LightingCamera.lighting_param1");
static_assert(offsetof(MapInfo_LightingCamera, lighting_param2) == 0x8, "MapInfo_LightingCamera.lighting_param2");
static_assert(offsetof(MapInfo_LightingCamera, lighting_preset) == 0xC, "MapInfo_LightingCamera.lighting_preset");
static_assert(offsetof(MapInfo_LightingCamera, lighting_mode) == 0x10, "MapInfo_LightingCamera.lighting_mode");
static_assert(offsetof(MapInfo_LightingCamera, lighting_value) == 0x14, "MapInfo_LightingCamera.lighting_value");
static_assert(offsetof(MapInfo_LightingCamera, camera_type) == 0x18, "MapInfo_LightingCamera.camera_type");
static_assert(offsetof(MapInfo_LightingCamera, camera_left) == 0x1C, "MapInfo_LightingCamera.camera_left");
static_assert(offsetof(MapInfo_LightingCamera, camera_bottom) == 0x20, "MapInfo_LightingCamera.camera_bottom");
static_assert(offsetof(MapInfo_LightingCamera, camera_right) == 0x24, "MapInfo_LightingCamera.camera_right");
static_assert(offsetof(MapInfo_LightingCamera, camera_top) == 0x28, "MapInfo_LightingCamera.camera_top");

// domain: content
struct MapInfoObject {  // 2344 bytes (0x928)
    uint32_t version;  // file format version 0..39
    uint32_t _pad_4;
    MapInfoCoreFields core;
    uint32_t player_count;  // at most 16
    uint32_t _pad_84C;
    uint32_t player_capacity;  // number of entries the array can hold; default 0
    uint32_t player_grow;  // minimum number of entries added when the array grows; 0 = the capacity is fixed; default 8
    MapInfoPlayerEntry * players;  // null until entries are added
    VarArray32 start_loc_ids;
    VarBitSet alliance_flags;
    VarArray32 team_slot_ids;
    uint32_t team_count;  // at most 255
    uint32_t _pad_8BC;
    uint32_t team_capacity;
    uint32_t team_grow;
    MapInfoTeamEntry * teams;  // team_count entries
    VarBitSet enemy_flags;
    MapInfo_LightingCamera lighting;
    uint32_t _pad_924;
};
static_assert(sizeof(MapInfoObject) == 2344, "MapInfoObject");
static_assert(offsetof(MapInfoObject, version) == 0x0, "MapInfoObject.version");
static_assert(offsetof(MapInfoObject, _pad_4) == 0x4, "MapInfoObject._pad_4");
static_assert(offsetof(MapInfoObject, core) == 0x8, "MapInfoObject.core");
static_assert(offsetof(MapInfoObject, player_count) == 0x848, "MapInfoObject.player_count");
static_assert(offsetof(MapInfoObject, _pad_84C) == 0x84C, "MapInfoObject._pad_84C");
static_assert(offsetof(MapInfoObject, player_capacity) == 0x850, "MapInfoObject.player_capacity");
static_assert(offsetof(MapInfoObject, player_grow) == 0x854, "MapInfoObject.player_grow");
static_assert(offsetof(MapInfoObject, players) == 0x858, "MapInfoObject.players");
static_assert(offsetof(MapInfoObject, start_loc_ids) == 0x860, "MapInfoObject.start_loc_ids");
static_assert(offsetof(MapInfoObject, alliance_flags) == 0x878, "MapInfoObject.alliance_flags");
static_assert(offsetof(MapInfoObject, team_slot_ids) == 0x8A0, "MapInfoObject.team_slot_ids");
static_assert(offsetof(MapInfoObject, team_count) == 0x8B8, "MapInfoObject.team_count");
static_assert(offsetof(MapInfoObject, _pad_8BC) == 0x8BC, "MapInfoObject._pad_8BC");
static_assert(offsetof(MapInfoObject, team_capacity) == 0x8C0, "MapInfoObject.team_capacity");
static_assert(offsetof(MapInfoObject, team_grow) == 0x8C4, "MapInfoObject.team_grow");
static_assert(offsetof(MapInfoObject, teams) == 0x8C8, "MapInfoObject.teams");
static_assert(offsetof(MapInfoObject, enemy_flags) == 0x8D0, "MapInfoObject.enemy_flags");
static_assert(offsetof(MapInfoObject, lighting) == 0x8F8, "MapInfoObject.lighting");
static_assert(offsetof(MapInfoObject, _pad_924) == 0x924, "MapInfoObject._pad_924");

// domain: content
enum class MapInfoCameraType : uint32_t {
    CAMERA_UNSET = 0x0,
    CAMERA_DEGENERATE = 0x1,
    CAMERA_VALID = 0x2,
};
static_assert(sizeof(MapInfoCameraType) == 4, "MapInfoCameraType");

// domain: content
enum class MapInfoControlType : uint32_t {
    CTRL_TYPE_NONE = 0x0,
    CTRL_TYPE_USER = 0x1,
    CTRL_TYPE_COMPUTER = 0x2,
    CTRL_TYPE_NEUTRAL = 0x3,
    CTRL_TYPE_HOSTILE = 0x4,
};
static_assert(sizeof(MapInfoControlType) == 4, "MapInfoControlType");

// domain: content
enum class MapInfoGameOptionsFlags : uint32_t {
    GAMEOPTS_DISABLE_REPLAY = 0x1,
    GAMEOPTS_WAIT_FOR_KEY = 0x2,
    GAMEOPTS_DISABLE_TRIGGER_PRELOAD = 0x4,
    GAMEOPTS_CAMERA_HORIZ_FOV = 0x10,
    GAMEOPTS_HIDE_ERRORS_TEST_DOC = 0x20,
    GAMEOPTS_DISABLE_OBSERVERS = 0x40,
    GAMEOPTS_STAGGER_EVENTS = 0x200,
    GAMEOPTS_SHOW_ERRORS_ONLINE = 0x1000,
    GAMEOPTS_SHOW_GAME_COUNTDOWN = 0x2000,
    GAMEOPTS_ALL_UNITS_USE_BASE_HEIGHT = 0x4000,
    GAMEOPTS_DISABLE_VIEW_EVERYONE = 0x8000,
    GAMEOPTS_DISABLE_TAKE_COMMAND = 0x10000,
    GAMEOPTS_DISABLE_RECOVER_GAME = 0x20000,
};
static_assert(sizeof(MapInfoGameOptionsFlags) == 4, "MapInfoGameOptionsFlags");

// domain: content
enum class MapInfoLoadingImageScale : uint32_t {
    IMGSCALE_NORMAL = 0x0,
    IMGSCALE_ASPECT = 0x1,
    IMGSCALE_STRETCH = 0x2,
};
static_assert(sizeof(MapInfoLoadingImageScale) == 4, "MapInfoLoadingImageScale");

// domain: content
enum class MapInfoLoadingScreenType : uint32_t {
    LOADING_MELEE = 0x0,
    LOADING_CUSTOM = 0x1,
};
static_assert(sizeof(MapInfoLoadingScreenType) == 4, "MapInfoLoadingScreenType");

// domain: content
enum class MapInfoLoadingTextAnchor : int32_t {
    ANCHOR_UNSET = -1,
    ANCHOR_TOP_LEFT = 0x0,
    ANCHOR_TOP = 0x1,
    ANCHOR_TOP_RIGHT = 0x2,
    ANCHOR_LEFT = 0x3,
    ANCHOR_CENTER = 0x4,
    ANCHOR_RIGHT = 0x5,
    ANCHOR_BOTTOM_LEFT = 0x6,
    ANCHOR_BOTTOM = 0x7,
    ANCHOR_BOTTOM_RIGHT = 0x8,
};
static_assert(sizeof(MapInfoLoadingTextAnchor) == 4, "MapInfoLoadingTextAnchor");

// domain: content
struct MapInfoPlayerEntry {  // 432 bytes (0x1B0)
    uint8_t player_id;  // player number 0..15; 16 in entries that were never read
    uint8_t _pad_1[3];
    int32_t control_type;  // 0 none, 1 user, 2 computer, 3 neutral, 4 hostile; larger values are an error; -1 in entries that were never read
    SSOString80 name;  // stored in the file only before version 17; later it comes from the map's localized strings
    int32_t color_index;  // player color; -1 = any. Versions 10 to 12 store a one-bit mask, older ones 4 unused bytes
    uint8_t _pad_64[4];
    SSOString256 races;  // allowed race IDs, separated by commas; empty = any. Version 1 and older store one FourCC
    int32_t field_170;  // read in every version, default 0; no use found (unverified)
    int32_t start_loc;  // ID of the assigned start location, 0 = none; stored from version 6
    uint32_t ai_difficulty;  // computer difficulty ID, 0 = any; stored from version 15
    uint8_t _pad_17C[4];
    SSOString40 decal;  // player decal ID, empty = default; stored from version 16
};
static_assert(sizeof(MapInfoPlayerEntry) == 432, "MapInfoPlayerEntry");
static_assert(offsetof(MapInfoPlayerEntry, player_id) == 0x0, "MapInfoPlayerEntry.player_id");
static_assert(offsetof(MapInfoPlayerEntry, _pad_1) == 0x1, "MapInfoPlayerEntry._pad_1");
static_assert(offsetof(MapInfoPlayerEntry, control_type) == 0x4, "MapInfoPlayerEntry.control_type");
static_assert(offsetof(MapInfoPlayerEntry, name) == 0x8, "MapInfoPlayerEntry.name");
static_assert(offsetof(MapInfoPlayerEntry, color_index) == 0x60, "MapInfoPlayerEntry.color_index");
static_assert(offsetof(MapInfoPlayerEntry, _pad_64) == 0x64, "MapInfoPlayerEntry._pad_64");
static_assert(offsetof(MapInfoPlayerEntry, races) == 0x68, "MapInfoPlayerEntry.races");
static_assert(offsetof(MapInfoPlayerEntry, field_170) == 0x170, "MapInfoPlayerEntry.field_170");
static_assert(offsetof(MapInfoPlayerEntry, start_loc) == 0x174, "MapInfoPlayerEntry.start_loc");
static_assert(offsetof(MapInfoPlayerEntry, ai_difficulty) == 0x178, "MapInfoPlayerEntry.ai_difficulty");
static_assert(offsetof(MapInfoPlayerEntry, _pad_17C) == 0x17C, "MapInfoPlayerEntry._pad_17C");
static_assert(offsetof(MapInfoPlayerEntry, decal) == 0x180, "MapInfoPlayerEntry.decal");

// domain: content
enum class MapInfoPlayerId : uint8_t {
    PLAYER_ID_NEUTRAL = 0x0,
    PLAYER_ID_1 = 0x1,
    PLAYER_ID_2 = 0x2,
    PLAYER_ID_3 = 0x3,
    PLAYER_ID_4 = 0x4,
    PLAYER_ID_5 = 0x5,
    PLAYER_ID_6 = 0x6,
    PLAYER_ID_7 = 0x7,
    PLAYER_ID_8 = 0x8,
    PLAYER_ID_9 = 0x9,
    PLAYER_ID_10 = 0xA,
    PLAYER_ID_11 = 0xB,
    PLAYER_ID_12 = 0xC,
    PLAYER_ID_13 = 0xD,
    PLAYER_ID_14 = 0xE,
    PLAYER_ID_HOSTILE = 0xF,
    PLAYER_ID_NONE = 0x10,
};
static_assert(sizeof(MapInfoPlayerId) == 1, "MapInfoPlayerId");

// domain: content
enum class MapInfoPreviewImageType : uint32_t {
    PREVIEW_HIDDEN = 0x0,
    PREVIEW_USE_MAP_IMAGE = 0x1,
    PREVIEW_CUSTOM = 0x2,
};
static_assert(sizeof(MapInfoPreviewImageType) == 4, "MapInfoPreviewImageType");

// domain: content
enum class MapInfoPublishMode : uint32_t {
    PUBLISH_MELEE_EXPANSION = 0x0,
    PUBLISH_MELEE_STRICT = 0x1,
    PUBLISH_ARCADE = 0x2,
};
static_assert(sizeof(MapInfoPublishMode) == 4, "MapInfoPublishMode");

// domain: content
enum class MapInfoSmallPreviewType : uint32_t {
    SMALL_PREVIEW_HIDDEN = 0x0,
    SMALL_PREVIEW_USE_MAP_IMAGE = 0x1,
    SMALL_PREVIEW_CUSTOM = 0x2,
};
static_assert(sizeof(MapInfoSmallPreviewType) == 4, "MapInfoSmallPreviewType");

// domain: content
struct MapInfoTagEntry {  // 104 bytes (0x68)
    SSOString80 name;  // tag name; the Editor finds an entry by comparing it, at most 79 characters
    uint32_t field_58;  // read for every entry (the array exists from version 26); default 0
    uint32_t flags;  // read from version 27, default 0; the Editor sets and clears bit 0 of a single entry
    uint32_t field_60;  // read from version 36; default 100
    uint8_t _pad_64[4];  // alignment only, not stored in the file
};
static_assert(sizeof(MapInfoTagEntry) == 104, "MapInfoTagEntry");
static_assert(offsetof(MapInfoTagEntry, name) == 0x0, "MapInfoTagEntry.name");
static_assert(offsetof(MapInfoTagEntry, field_58) == 0x58, "MapInfoTagEntry.field_58");
static_assert(offsetof(MapInfoTagEntry, flags) == 0x5C, "MapInfoTagEntry.flags");
static_assert(offsetof(MapInfoTagEntry, field_60) == 0x60, "MapInfoTagEntry.field_60");
static_assert(offsetof(MapInfoTagEntry, _pad_64) == 0x64, "MapInfoTagEntry._pad_64");

// domain: content
struct MapInfoTeamEntry {  // 96 bytes (0x60)
    SSOString80 name;  // stored in the file only before version 17; later it comes from the map's localized strings
    uint32_t member_mask;  // bit i = the start location in entry i of team_slot_ids belongs to the team
    uint8_t _pad_5C[4];
};
static_assert(sizeof(MapInfoTeamEntry) == 96, "MapInfoTeamEntry");
static_assert(offsetof(MapInfoTeamEntry, name) == 0x0, "MapInfoTeamEntry.name");
static_assert(offsetof(MapInfoTeamEntry, member_mask) == 0x58, "MapInfoTeamEntry.member_mask");
static_assert(offsetof(MapInfoTeamEntry, _pad_5C) == 0x5C, "MapInfoTeamEntry._pad_5C");

// domain: content
enum class MapInfoUserDifficulty : uint32_t {
    USER_DIFFICULTY_0 = 0x0,
    USER_DIFFICULTY_1 = 0x1,
    USER_DIFFICULTY_2 = 0x2,
};
static_assert(sizeof(MapInfoUserDifficulty) == 4, "MapInfoUserDifficulty");

// domain: content
struct MapInfo_VariantBlock {  // 152 bytes (0x98)
    VarArray32 start_loc_ids;  // IDs of the map's start locations, at most 256; a player entry refers to one of them
    VarBitSet alliance_flags;  // one bit per pair of start locations; indexes are positions in start_loc_ids
    VarArray32 team_slot_ids;  // start location IDs used by the teams, at most 256; bit i of a team's mask refers to entry i
    uint32_t team_count;  // at most 255
    uint32_t _pad_5C;
    uint32_t team_capacity;
    uint32_t team_grow;  // minimum number of entries added when the array grows; default 8
    MapInfoTeamEntry * teams;  // team_count entries
    VarBitSet enemy_flags;  // one bit per pair of teams; the Editor clears it when the two teams no longer have the same number of start locations
};
static_assert(sizeof(MapInfo_VariantBlock) == 152, "MapInfo_VariantBlock");
static_assert(offsetof(MapInfo_VariantBlock, start_loc_ids) == 0x0, "MapInfo_VariantBlock.start_loc_ids");
static_assert(offsetof(MapInfo_VariantBlock, alliance_flags) == 0x18, "MapInfo_VariantBlock.alliance_flags");
static_assert(offsetof(MapInfo_VariantBlock, team_slot_ids) == 0x40, "MapInfo_VariantBlock.team_slot_ids");
static_assert(offsetof(MapInfo_VariantBlock, team_count) == 0x58, "MapInfo_VariantBlock.team_count");
static_assert(offsetof(MapInfo_VariantBlock, _pad_5C) == 0x5C, "MapInfo_VariantBlock._pad_5C");
static_assert(offsetof(MapInfo_VariantBlock, team_capacity) == 0x60, "MapInfo_VariantBlock.team_capacity");
static_assert(offsetof(MapInfo_VariantBlock, team_grow) == 0x64, "MapInfo_VariantBlock.team_grow");
static_assert(offsetof(MapInfo_VariantBlock, teams) == 0x68, "MapInfo_VariantBlock.teams");
static_assert(offsetof(MapInfo_VariantBlock, enemy_flags) == 0x70, "MapInfo_VariantBlock.enemy_flags");

// domain: content
struct ModDescriptor {  // 32 bytes (0x20)
    const char * name;  // short key: "Core", "LibertyMod", ...
    const char * path;  // archive path: "Mods/Core.SC2Mod", ...
    uint32_t era_idx;  // era index: 0 = Wings of Liberty or none, 1 = Heart of the Swarm, 2 = Legacy of the Void
    uint32_t type_flags;  // bits: 0x01 mod, 0x02 multiplayer mod, 0x04 campaign, 0x08 story campaign; 0x10, 0x20, 0x40 also occur (unverified)
    uint32_t fourcc;  // multi-character code, first character in the most significant byte; 0 = none
    uint32_t _pad_1C;
};
static_assert(sizeof(ModDescriptor) == 32, "ModDescriptor");
static_assert(offsetof(ModDescriptor, name) == 0x0, "ModDescriptor.name");
static_assert(offsetof(ModDescriptor, path) == 0x8, "ModDescriptor.path");
static_assert(offsetof(ModDescriptor, era_idx) == 0x10, "ModDescriptor.era_idx");
static_assert(offsetof(ModDescriptor, type_flags) == 0x14, "ModDescriptor.type_flags");
static_assert(offsetof(ModDescriptor, fourcc) == 0x18, "ModDescriptor.fourcc");
static_assert(offsetof(ModDescriptor, _pad_1C) == 0x1C, "ModDescriptor._pad_1C");

// domain: content
struct MultiModEntry {  // 16 bytes (0x10)
    const char * path;  // mod path
    uint64_t requires_prev;  // 0=standalone, 1=stacks on previous (unverified)
};
static_assert(sizeof(MultiModEntry) == 16, "MultiModEntry");
static_assert(offsetof(MultiModEntry, path) == 0x0, "MultiModEntry.path");
static_assert(offsetof(MultiModEntry, requires_prev) == 0x8, "MultiModEntry.requires_prev");

// domain: content
struct NGDPBuildConfigData {  // 80 bytes (0x50)
    uint8_t root_hash[16];  // key "root": content key of the root manifest; the line must hold exactly one 16-byte value
    uint8_t install_hash[16];  // key "install": one 16-byte hex value; the reader rejects a line with any other number of tokens
    uint8_t build_fixed_hash[16];  // key "build-fixed-hash": equal together with "install" means two builds are the same
    uint8_t build_replay_hash[16];  // key "build-replay-hash": replay compatibility hash
    uint32_t build_number;  // number after the leading "B" of "build-name"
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
    SSOString32 product_str;  // .build.info column "Product"
    SSOString32 branch_str;  // .build.info column "Branch" of the active row, e.g. "eu"
    uint8_t active_flag;  // .build.info column "Active"; the client takes the first row where it is non-zero
    char build_key_lo[16];  // "Build Key" key object, bytes 0-15: byte 0 is the key length (must be 16), the key data follows
    char build_key_hi[8];  // "Build Key" key object, bytes 16-23: rest of the key data and padding
    char bgdl_key_lo[16];  // "BGDL Key" key object, bytes 0-15: byte 0 is the key length, the key data follows
    char bgdl_key_hi[8];  // "BGDL Key" key object, bytes 16-23: rest of the key data and padding
    char cdn_key_lo[16];  // "CDN Key" key object, bytes 0-15: byte 0 is the key length (must be 16), the key data follows
    char cdn_key_hi[8];  // "CDN Key" key object, bytes 16-23: rest of the key data and padding
    char install_key_lo[16];  // "Install Key" key object, bytes 0-15: byte 0 is the key length, the key data follows
    char install_key_hi[8];  // "Install Key" key object, bytes 16-23: rest of the key data and padding
    char keyring_lo[16];  // "KeyRing" key object, bytes 0-15: byte 0 is the key length, the key data follows
    char keyring_hi[8];  // "KeyRing" key object, bytes 16-23: rest of the key data and padding
    char _pad_C9[7];
    SSOString32 cdn_path_str;  // .build.info column "CDN Path", e.g. "tpr/sc2"
    char cdn_hosts_vec[24];  // .build.info column "CDN Hosts", as a string vector
    char cdn_servers_vec[24];  // .build.info column "CDN Servers", as a string vector
    SSOString32 tags_str;  // .build.info column "Tags"
    SSOString32 armadillo_str;  // .build.info column "Armadillo": names the key file looked up for content decryption
    SSOString32 last_activated_str;  // .build.info column "Last Activated"
    SSOString32 version_str;  // .build.info column "Version"
    uint32_t init_flag;  // bit 0 is set once this cache is filled; the copy from .build.info happens only the first time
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
struct NGDPDownloadRequest {  // 848 bytes (0x350)
    uint8_t object_header[8];  // object header
    uint32_t refcount;  // reference count
    char _pad_C[4];
    int64_t pending_left;  // left child in the pending tree (a left-leaning red-black tree)
    int64_t pending_right;  // right child in the pending tree
    uint32_t pending_red;  // pending tree node colour: 1 = red, 0 = black
    char _pad_24[4];
    int64_t list2_fwd;  // queue link toward older entries, used by the incoming queue and later by the completed queue; a set low bit tags a list end
    int64_t list2_bwd;
    int64_t link_offset;  // initialised to 40, the byte offset of the queue link inside the request
    int64_t group_link_next;  // link to the next entry of the request group's request list
    int64_t group_link_prev;  // second word of the request group list link
    uint8_t group_link_offset[8];  // signed int64; initialised to 64, the byte offset of the group list link inside the request
    uint32_t request_id;  // sequential request id, pre-incremented from a global counter
    char _pad_5C[4];
    SSOPath288 path;  // local file path (unverified)
    SSOPath288 file_path;  // path of the requested file (not a CDN key); passed to the completion callback
    uint8_t content_key[16];  // content key of the requested file (16 bytes)
    uint8_t content_size_tier[16];  // content size (u64, 0 = unknown) followed by the tier byte (-1 = none)
    int64_t ngdp_handle;  // NNGDP session handle; acquired when the download starts if none is held
    int64_t file_offset;  // start offset of the requested range
    int64_t range_length;  // requested byte count, clamped to content size minus offset (0 if the offset is past the end)
    uint32_t priority_packed;  // priority: int8 byte 0 << 24 | byte 1 << 16 | u16 at bytes 2-3; a lower value is more urgent
    char _pad_2DC[4];
    int64_t group;  // reference-counted request group that collects byte totals and the first error of its requests
    int64_t callback_fn;  // completion callback (file path, success, user data)
    int64_t callback_userdata;  // user data passed to the completion callback
    int64_t bytes_fetched;  // value read from the async fetch right after it starts; not updated later, so not a progress counter; meaning unknown
    NGDPDownloadState state;  // request state; 3 = fetch succeeded, 4 = fetch failed, both until the coordinator processes the result
    uint16_t cancel_flag;  // low byte: cancel requested. High byte: 1 until the first queue pass has done the size accounting (initial value 0x0100)
    char _pad_306[2];
    int64_t total_bytes;  // byte count of the request, rescaled when the content size reported by the client library differs
    int64_t local_bytes;  // part of the byte count that is already present locally
    uint32_t result_size_x4;  // error message string (inline capacity 32): length word, byte length << 2
    uint32_t result_cap_flags;  // error message string: capacity and flags word (flag 2 = data is a heap pointer)
    char result_data[32];  // error message string: inline bytes, or the heap pointer
    uint32_t errcode_size_x4;  // error code string (inline capacity 8): length word, byte length << 2; the initial value 1 is an empty string
    uint32_t errcode_cap_flags;  // error code string: capacity and flags word (initial 0x21 = capacity 8)
    uint32_t errcode_data_lo;  // error code string: inline bytes 0-3
    uint32_t errcode_data_hi;  // error code string: inline bytes 4-7
};
static_assert(sizeof(NGDPDownloadRequest) == 848, "NGDPDownloadRequest");
static_assert(offsetof(NGDPDownloadRequest, object_header) == 0x0, "NGDPDownloadRequest.object_header");
static_assert(offsetof(NGDPDownloadRequest, refcount) == 0x8, "NGDPDownloadRequest.refcount");
static_assert(offsetof(NGDPDownloadRequest, _pad_C) == 0xC, "NGDPDownloadRequest._pad_C");
static_assert(offsetof(NGDPDownloadRequest, pending_left) == 0x10, "NGDPDownloadRequest.pending_left");
static_assert(offsetof(NGDPDownloadRequest, pending_right) == 0x18, "NGDPDownloadRequest.pending_right");
static_assert(offsetof(NGDPDownloadRequest, pending_red) == 0x20, "NGDPDownloadRequest.pending_red");
static_assert(offsetof(NGDPDownloadRequest, _pad_24) == 0x24, "NGDPDownloadRequest._pad_24");
static_assert(offsetof(NGDPDownloadRequest, list2_fwd) == 0x28, "NGDPDownloadRequest.list2_fwd");
static_assert(offsetof(NGDPDownloadRequest, list2_bwd) == 0x30, "NGDPDownloadRequest.list2_bwd");
static_assert(offsetof(NGDPDownloadRequest, link_offset) == 0x38, "NGDPDownloadRequest.link_offset");
static_assert(offsetof(NGDPDownloadRequest, group_link_next) == 0x40, "NGDPDownloadRequest.group_link_next");
static_assert(offsetof(NGDPDownloadRequest, group_link_prev) == 0x48, "NGDPDownloadRequest.group_link_prev");
static_assert(offsetof(NGDPDownloadRequest, group_link_offset) == 0x50, "NGDPDownloadRequest.group_link_offset");
static_assert(offsetof(NGDPDownloadRequest, request_id) == 0x58, "NGDPDownloadRequest.request_id");
static_assert(offsetof(NGDPDownloadRequest, _pad_5C) == 0x5C, "NGDPDownloadRequest._pad_5C");
static_assert(offsetof(NGDPDownloadRequest, path) == 0x60, "NGDPDownloadRequest.path");
static_assert(offsetof(NGDPDownloadRequest, file_path) == 0x180, "NGDPDownloadRequest.file_path");
static_assert(offsetof(NGDPDownloadRequest, content_key) == 0x2A0, "NGDPDownloadRequest.content_key");
static_assert(offsetof(NGDPDownloadRequest, content_size_tier) == 0x2B0, "NGDPDownloadRequest.content_size_tier");
static_assert(offsetof(NGDPDownloadRequest, ngdp_handle) == 0x2C0, "NGDPDownloadRequest.ngdp_handle");
static_assert(offsetof(NGDPDownloadRequest, file_offset) == 0x2C8, "NGDPDownloadRequest.file_offset");
static_assert(offsetof(NGDPDownloadRequest, range_length) == 0x2D0, "NGDPDownloadRequest.range_length");
static_assert(offsetof(NGDPDownloadRequest, priority_packed) == 0x2D8, "NGDPDownloadRequest.priority_packed");
static_assert(offsetof(NGDPDownloadRequest, _pad_2DC) == 0x2DC, "NGDPDownloadRequest._pad_2DC");
static_assert(offsetof(NGDPDownloadRequest, group) == 0x2E0, "NGDPDownloadRequest.group");
static_assert(offsetof(NGDPDownloadRequest, callback_fn) == 0x2E8, "NGDPDownloadRequest.callback_fn");
static_assert(offsetof(NGDPDownloadRequest, callback_userdata) == 0x2F0, "NGDPDownloadRequest.callback_userdata");
static_assert(offsetof(NGDPDownloadRequest, bytes_fetched) == 0x2F8, "NGDPDownloadRequest.bytes_fetched");
static_assert(offsetof(NGDPDownloadRequest, state) == 0x300, "NGDPDownloadRequest.state");
static_assert(offsetof(NGDPDownloadRequest, cancel_flag) == 0x304, "NGDPDownloadRequest.cancel_flag");
static_assert(offsetof(NGDPDownloadRequest, _pad_306) == 0x306, "NGDPDownloadRequest._pad_306");
static_assert(offsetof(NGDPDownloadRequest, total_bytes) == 0x308, "NGDPDownloadRequest.total_bytes");
static_assert(offsetof(NGDPDownloadRequest, local_bytes) == 0x310, "NGDPDownloadRequest.local_bytes");
static_assert(offsetof(NGDPDownloadRequest, result_size_x4) == 0x318, "NGDPDownloadRequest.result_size_x4");
static_assert(offsetof(NGDPDownloadRequest, result_cap_flags) == 0x31C, "NGDPDownloadRequest.result_cap_flags");
static_assert(offsetof(NGDPDownloadRequest, result_data) == 0x320, "NGDPDownloadRequest.result_data");
static_assert(offsetof(NGDPDownloadRequest, errcode_size_x4) == 0x340, "NGDPDownloadRequest.errcode_size_x4");
static_assert(offsetof(NGDPDownloadRequest, errcode_cap_flags) == 0x344, "NGDPDownloadRequest.errcode_cap_flags");
static_assert(offsetof(NGDPDownloadRequest, errcode_data_lo) == 0x348, "NGDPDownloadRequest.errcode_data_lo");
static_assert(offsetof(NGDPDownloadRequest, errcode_data_hi) == 0x34C, "NGDPDownloadRequest.errcode_data_hi");

// domain: content
struct NGDPCoordGlobals {  // 280 bytes (0x118)
    uint64_t pending_version_entry;  // staged version entry (slot 1 of 3); released and cleared when the session activates it
    uint64_t version_slot2;  // third version entry slot; searched by key and released with the other two
    uint32_t request_id_counter;  // last request id handed out; incremented for each new request
    uint8_t streaming_active;  // 1 from thread start until the stop routine clears it
    char _pad_15[3];
    uint8_t pause_event[8];  // HANDLE; event reset when a download starts and set when it ends; Pause() callers wait on it
    NGDPDownloadRequest * incoming_queue_head;  // incoming queue: newest entry
    NGDPDownloadRequest * incoming_queue_tail;  // incoming queue: oldest entry, processed first
    CRITICAL_SECTION queue_lock;  // critical section protecting the queues
    uint64_t cancel_handle;  // handle of the async fetch in progress, used to cancel it
    NGDPDownloadRequest * pending_queue_head;  // root of the pending tree, ordered by priority
    uint32_t pending_count;  // number of requests in the pending tree
    char _pad_6C[4];
    NGDPDownloadRequest * completed_queue_head;  // completed queue (callbacks not yet fired): newest entry
    NGDPDownloadRequest * completed_queue_tail;  // completed queue: oldest entry
    uint8_t resume_event[8];  // HANDLE; event that wakes the coordinator thread
    CRITICAL_SECTION callback_lock;  // critical section held while a completion callback runs
    uint64_t thread_context;  // handle of the coordinator thread; waited on and closed by the stop routine
    char _pad_B8[16];
    uint32_t idle_start_tick;  // tick count when the coordinator became idle (-1 stands for a tick of 0); also set at thread start
    uint32_t pause_count;  // nesting depth of Pause(); no new download starts while non-zero
    NGDPDownloadRequest * active_request;  // request whose completion callback is running
    uint32_t enqueued_count;  // current number of requests in the incoming queue
    uint32_t download_state;  // atomic download phase: 0 none, 1 starting, 2 running, 3 stop requested, 4 stopped (the request is queued again)
    NGDPDownloadRequest * current_request;  // request currently being downloaded
    uint32_t completed_count;  // current number of requests in the completed queue
    uint32_t success_count;
    uint64_t bytes_inflight;  // bytes still to download over all queued and active requests
    uint64_t success_bytes;
    uint32_t canceled_count;
    uint32_t failed_count;
    uint64_t canceled_bytes;
    uint64_t failed_bytes;
};
static_assert(sizeof(NGDPCoordGlobals) == 280, "NGDPCoordGlobals");
static_assert(offsetof(NGDPCoordGlobals, pending_version_entry) == 0x0, "NGDPCoordGlobals.pending_version_entry");
static_assert(offsetof(NGDPCoordGlobals, version_slot2) == 0x8, "NGDPCoordGlobals.version_slot2");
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
    uint64_t init_lock;  // reader/writer spin lock over this block: 1 = exclusive holder, bit 1 = exclusive waiter, shared holders count in fours
    CRITICAL_SECTION log_lock;  // critical section (40 bytes) that guards the NGDP log path string
    uint64_t nngdp_session;  // NNGDP client handler object, stored by the initialization thread; null after teardown
    uint32_t session_mode;  // session mode, written atomically; 3 and 4 mean a session is active
    uint8_t init_in_progress;  // 1 once initialization has started; cleared at teardown
    uint8_t cancel_requested;  // set by a cancel request while the session mode is 1; checked by the initialization thread
    uint16_t _pad_3E;
    uint32_t build_info_path_size_x4;  // .build.info path string: length word, byte length << 2
    uint32_t build_info_path_cap_flags;  // .build.info path string: capacity and flags word (flag 2 = heap pointer)
    uint64_t build_info_path_data;  // .build.info path string: inline bytes (8), or the heap pointer
};
static_assert(sizeof(NGDPInitGlobals) == 80, "NGDPInitGlobals");
static_assert(offsetof(NGDPInitGlobals, init_lock) == 0x0, "NGDPInitGlobals.init_lock");
static_assert(offsetof(NGDPInitGlobals, log_lock) == 0x8, "NGDPInitGlobals.log_lock");
static_assert(offsetof(NGDPInitGlobals, nngdp_session) == 0x30, "NGDPInitGlobals.nngdp_session");
static_assert(offsetof(NGDPInitGlobals, session_mode) == 0x38, "NGDPInitGlobals.session_mode");
static_assert(offsetof(NGDPInitGlobals, init_in_progress) == 0x3C, "NGDPInitGlobals.init_in_progress");
static_assert(offsetof(NGDPInitGlobals, cancel_requested) == 0x3D, "NGDPInitGlobals.cancel_requested");
static_assert(offsetof(NGDPInitGlobals, _pad_3E) == 0x3E, "NGDPInitGlobals._pad_3E");
static_assert(offsetof(NGDPInitGlobals, build_info_path_size_x4) == 0x40, "NGDPInitGlobals.build_info_path_size_x4");
static_assert(offsetof(NGDPInitGlobals, build_info_path_cap_flags) == 0x44, "NGDPInitGlobals.build_info_path_cap_flags");
static_assert(offsetof(NGDPInitGlobals, build_info_path_data) == 0x48, "NGDPInitGlobals.build_info_path_data");

// domain: content
struct MarBaseValue {  // 12 bytes (0xC)
    uint32_t base;  // number of ones before this 512-bit block
    uint32_t packed[2];  // ones in the block before its 64-bit part k = 1..7: [0] bits 0-6, 7-14, 15-22, 23-31; [1] bits 0-8, 9-17, 18-26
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
    char * data_dup;  // set to the same pointer as data on every reallocation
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
    uint64_t num_tries;  // config word & 0x7F; 0 means 3
    uint32_t cache_level;  // config word & 0xF80: 128, 256, 512, 1024 or 2048; 0 means 512
    uint32_t tail_mode;  // config word & 0xF000: 0x1000 or 0x2000; 0 means 0x1000
    uint32_t node_order;  // config word & 0xF0000: 0x10000 or 0x20000; 0 means 0x20000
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
    void * mapped_view;  // base of a mapped file, unmapped by the destructor; null when the view is set on memory
    uint64_t remaining;
    uint64_t unused_18;  // zeroed by the constructor and SetBuffer; otherwise only swapped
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
    MarSparseArray collision_table;  // trie shape as LOUDS bits: a node's children are the run of ones after its zero bit (louds_ in marisa-trie)
    MarSparseArray file_name_indexes;  // bit set = the node ends a name; ones before it = item id; valid_count = number of names (terminal_flags_ in marisa-trie)
    MarSparseArray collision_hibits_indexes;  // bit set = the node's label is a link, not a single byte (link_flags_ in marisa-trie)
    MarByteArray lobits_table;  // one byte per node: the label, or the low 8 bits of its link (bases_ in marisa-trie)
    MarBitEntryArray hibits_table;  // per link node: the link's bits above the low 8, packed in entries of at most 32 bits (extras_ in marisa-trie)
    MarPathFragTable path_fragments;  // label strings, each ended by a NUL or, when path_marks is not empty, by a set mark bit (tail_ in marisa-trie)
    MarDatabase * child_db;  // next trie, which holds the link strings; read only when there are links and no fragments (next_trie_ in marisa-trie)
    MarHashArray hash_table;  // edge cache; slot = (node ^ node << 5 ^ char) & mask, in a next trie node & mask (cache_ in marisa-trie)
    uint64_t hash_table_mask;  // hash_table entry count - 1
    uint64_t num_l1_nodes;  // highest node id directly under the root; the walk from a node up to the root stops there
    MarConfig config;  // decoded config word; defaults: 3 tries, cache 512, tail 4096, order 0x20000
    MarMapView map_view;  // read position in the MAR image, taken over from the loader; filled only in the top-level database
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
    uint32_t link;  // 0xFFFFFFxx = the single character xx; otherwise a node id in the next trie, or an offset into the fragments when there is none
};
static_assert(sizeof(MarHashEntry) == 12, "MarHashEntry");
static_assert(offsetof(MarHashEntry, parent_node) == 0x0, "MarHashEntry.parent_node");
static_assert(offsetof(MarHashEntry, child_node) == 0x4, "MarHashEntry.child_node");
static_assert(offsetof(MarHashEntry, link) == 0x8, "MarHashEntry.link");

// domain: content
struct MarPathStopVec {  // 48 bytes (0x30)
    MarSearchHistory * owned_buf;
    MarSearchHistory * data;
    MarSearchHistory * data_dup;  // set to the same pointer as data on every reallocation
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
    uint8_t * buffer;  // MAR image, 16-byte aligned; the database points into it, so it must outlive the database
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
    uint32_t package_index : 24;  // item id of the package in the packages MAR (kind 0)
    uint32_t tier : 6;  // one value, 0..63; the download pass queues files whose tier is below its threshold
    uint32_t unused : 1;  // not part of the tier (mask 0x3F) or of the group-end test (sign bit)
    uint32_t last_in_group : 1;  // set on the last record of a group
    uint8_t ckey[16];
    uint32_t content_size;  // decoded file size in bytes; reads of the opened file end there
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
    PathStr288 prefix;  // path of the package being listed; the string is followed by 16 bytes of path metadata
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
    char name[264];  // current package path; longer names are cut to 259 bytes plus NUL
    uint64_t lookahead_len;
    char lookahead[264];  // next package path, copied to name on the next step; cut to 259 bytes plus NUL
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
    uint32_t refcount;  // reference count
    uint32_t _pad_C;
    uint32_t data_build_id;  // second build id of the MNDX root header (0 before header version 2); reported as the active build number; -1 = root not loaded
    uint32_t build_id;  // first build id of the MNDX root header (0 before header version 2); returned by the version handle's build-id getter
    uint8_t root_content_key[16];  // content key of the MNDX root; the version slots are searched by it
    uint8_t build_config_key[16];  // build config key (not the root key); used to fetch the build config of the active version
    NGDPVersionHandle * handle;  // reference-counted handle (24 bytes) of the parsed MNDX root (136 bytes)
};
static_assert(sizeof(NGDPVersionEntry) == 64, "NGDPVersionEntry");
static_assert(offsetof(NGDPVersionEntry, object_header) == 0x0, "NGDPVersionEntry.object_header");
static_assert(offsetof(NGDPVersionEntry, refcount) == 0x8, "NGDPVersionEntry.refcount");
static_assert(offsetof(NGDPVersionEntry, _pad_C) == 0xC, "NGDPVersionEntry._pad_C");
static_assert(offsetof(NGDPVersionEntry, data_build_id) == 0x10, "NGDPVersionEntry.data_build_id");
static_assert(offsetof(NGDPVersionEntry, build_id) == 0x14, "NGDPVersionEntry.build_id");
static_assert(offsetof(NGDPVersionEntry, root_content_key) == 0x18, "NGDPVersionEntry.root_content_key");
static_assert(offsetof(NGDPVersionEntry, build_config_key) == 0x28, "NGDPVersionEntry.build_config_key");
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
    uint16_t field_10;  // 101; resource ID of the window icon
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
    LocaleModEntry * locale_mod_table;  // -> 21 LocaleModEntry records: a mod path and the mods it depends on
    uint32_t locale_mod_count;  // 21
    char _pad_DC[4];
    const char * dev_mod_path;  // "Mods/Dev.SC2Mod"
    const char * core_mod_path;  // "Mods/Core.SC2Mod"; default of CVar "sharedPath"
    const char * protocol_name;  // "starcraft"
    const char * url_protocol;  // "URL:StarCraft Protocol"
    const char * locale_index;  // "Index.SC2Locale"
    uint8_t cvar_default_camerafollow;  // default of CVar "camerafollow"; 0 for SC2 (not written by the init routine), 1 for Heroes
    char _pad_109[3];
    uint32_t cvar_default_controlgroupmode;  // default of CVar "controlgroupmode"; 0 for SC2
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
    uint32_t cvar_default_displayunitstatus;  // default of CVar "displayunitstatus"; 0 for SC2
    const void * unit_status_extra;  // -> one uint32 per unit-status option, parallel to unit_status_table: the value of that option
    const char ** unit_status_table;  // -> unit_status_count string keys, "@UI/UnitStatusNormal" ... "@UI/UnitStatusAlways"
    uint32_t unit_status_count;  // 5
    uint16_t field_15C;  // 256; low byte is the default of CVar "voicechat" (false)
    char _pad_15E[2];
    uint32_t product_fourcc_short;  // 0x5332, the multi-character code 'S2'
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
    ModDescriptor * expansion_table;  // -> expansion_count ModDescriptor records
    uint32_t expansion_count;  // 22
    char _pad_24C[4];
    const char ** extra_mod_list;  // -> extra_mod_list_count mod paths
    uint32_t extra_mod_list_count;  // 9
    char _pad_25C[4];
    const char ** race_fourcc_table;  // -> {"Terr","Prot","Zerg"}
    uint32_t race_fourcc_count;  // 3
    char _pad_26C[4];
    const void * expansion_era_table;  // -> expansion_era_count EraEntry records
    uint32_t expansion_era_count;  // 6, the number of EraEntry records
    char _pad_27C[4];
    const char * cheat_codes[25];  // 25 cheat-code strings indexed by debug command slot; slot 1 is NULL, the other 24 are set
    const char * desc_index_layout;  // "UI/Layout/DescIndex.SC2Layout"
    const char * font_styles;  // "UI/FontStyles.SC2Style"
    const char * font_styles_localized;  // "LocalizedData/FontStyles.SC2Style"
    const char * base_data_dir;  // "Base.SC2Data"
    const char * game_strings;  // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
    const char * logos_mod;  // "Logos.SC2Mod"
    const char * editor_shared_mem;  // "StarCraft II Editor Shared Memory"
    const char * game_shared_mem;  // "StarCraft II Game Shared Memory"
    const void * cursor_name_table;  // -> 12 cursor name strings, "Arrow" ... "GripClosed"
    uint32_t product_fourcc;  // 0x53433248, the multi-character code 'SC2H'
    uint8_t field_394;  // 1
    char _pad_395[3];
    const char * fourcc_short_1;  // "SC2"
    uint32_t field_3A0;  // 1
    char _pad_3A4[4];
    const char * fourcc_short_2;  // "SC2"
    const char * url_scheme;  // "starcraft:"
    ExpansionBaseMod * expansion_base_mods;  // -> 4 ExpansionBaseMod records: Liberty, Swarm, Void, VoidMulti
    uint32_t expansion_base_mod_count;  // 4
    char _pad_3C4[4];
    const char * latest_expansion_name;  // "Void"; default of CVar "meleeMod"
    const void * multi_expansion_mods;  // -> names "Liberty", "Swarm", "Void", "Balance", parallel to multi_mod_pairs
    const void * multi_mod_pairs;  // -> multi_mod_pair_count MultiModEntry records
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
    const void * table_1_ptr;  // -> uint32 values {0,1,2} (first copy), walked when storage paths are set up
    uint32_t table_2_count;  // 3
    char _pad_424[4];
    const void * table_2_ptr;  // -> uint32 values {0,1,2} (second copy), walked when storage paths are set up
    const char * campaign_first_map;  // "Campaign/Void/PStory01.SC2Map"
    uint32_t campaign_first_map_flags;  // 1
    char _pad_43C[4];
    const char * ipc_mem_name;  // "StarCraft II IPC Mem"
    const char * replay_magic;  // "StarCraft II replay\x1B"
    const char * save_magic;  // "StarCraft II save\x1B"
    const char * dev_mod_path_2;  // "Mods/Dev.SC2Mod"
    const char * base_data_dir_2;  // "Base.SC2Data"
    const char * liberty_mod;  // "Mods/Liberty.SC2Mod"; default of CVar "CachePath"
    const char * shader_archive;  // "Shaders.SC2Archive"
    const void * campaign_map_table;  // -> campaign_map_count CampaignMapEntry records
    uint32_t campaign_map_count;  // 6
    char _pad_484[4];
    int64_t field_488;  // 0
    uint32_t field_490;  // 0
    uint32_t config_flags;  // 0x01010101: four byte flags, each tested on its own
    uint32_t field_498;  // 225
    uint32_t field_49C;  // 150
    uint32_t field_4A0;  // 6
    uint32_t field_4A4;  // 0x01010001: four byte flags, each tested on its own
    uint8_t field_4A8;  // 1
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
static_assert(offsetof(PathRoot, cheat_codes) == 0x280, "PathRoot.cheat_codes");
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
struct UnitStatusValues {  // 20 bytes (0x14)
    uint32_t option_values[5];  // value of each unit-status option, in string-table order; {0,1,2,3,4} for SC2
};
static_assert(sizeof(UnitStatusValues) == 20, "UnitStatusValues");
static_assert(offsetof(UnitStatusValues, option_values) == 0x0, "UnitStatusValues.option_values");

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
    char cs_main[40];  // main lock of the handle; held by the table loader
    uint64_t handle_id;  // opaque handle value; its low 10 bits index the handle table
    void * file_stream;  // file stream object; absent for a folder archive
    uint32_t priority;  // search priority, from the open call
    uint32_t serial;  // counter value assigned at open
    uint64_t parent_handle_id;  // for a view of a sub-path: handle of the containing archive, whose tables it uses; 0 otherwise
    uint32_t hdr_magic;  // 0x1A51504D ("MPQ\x1A")
    uint32_t hdr_size;  // header size in bytes
    uint32_t hdr_archive_size32;  // 32-bit archive size, used by versions 0-1
    uint16_t hdr_format_version;  // format version; 2 is rewritten to 1; 3 and later need a header of 208 bytes or more
    uint16_t hdr_block_size_shift;  // sector size = 512 << low byte
    uint32_t hdr_hash_table_pos;  // low 32 bits of the hash table offset
    uint32_t hdr_block_table_pos;  // low 32 bits of the block table offset
    uint32_t hdr_hash_table_count;  // hash table entry count (16-byte entries)
    uint32_t hdr_block_table_count;  // block table entry count (16-byte entries in the file)
    uint64_t hdr_hi_block_table_pos;  // 64-bit hi-block table offset, 0 if absent; zeroed for version 0
    uint16_t hdr_hash_table_pos_hi;  // high 16 bits of the hash table offset; zeroed for version 0
    uint16_t hdr_block_table_pos_hi;  // high 16 bits of the block table offset; zeroed for version 0
    uint64_t hdr_archive_size64;  // 64-bit archive size; computed for versions 0 and 1
    uint64_t hdr_bet_table_pos;  // BET table offset (version 3 and later)
    uint64_t hdr_het_table_pos;  // HET table offset (version 3 and later)
    uint64_t hash_table_size;  // hash table size in bytes; computed for versions 0-1, read from the header for 3 and later
    uint64_t block_table_size;  // block table size in bytes; computed for versions 0-1, read from the header for 3 and later
    uint64_t hi_block_table_size;  // hi-block table size in bytes; 2 per block entry, computed for versions 0-1
    uint32_t hdr_het_table_size;  // HET table size in bytes, from the header
    uint32_t _pad_A8;
    uint32_t hdr_bet_table_size;  // BET table size in bytes, from the header
    uint32_t _pad_B0;
    int32_t hdr_raw_chunk_size;  // raw chunk size from the header; above 0 the table digests are checked and every stored file is followed by one MD5 per chunk
    char _hdr_tail[96];  // rest of the version 3 header, including the MD5 digests of the block, hash, hi-block, BET and HET tables
    uint64_t header_scan_offset;  // file position where the header search is looking; steps by 512
    uint64_t archive_end_pos;  // file position where the archive ends: header position plus archive size
    uint64_t userdata_offset;  // file position of the user data itself, 12 bytes past the user-data block start
    uint32_t userdata_size;  // second field of the user-data block header (user data size)
    uint32_t open_flags;  // flags passed to the archive-open call
    uint32_t sector_size;  // sector size in bytes; 0x4000 until a header is read, then 512 << shift
    uint32_t _pad_13C;
    uint8_t compress_tables;  // 1: a table of the archive was stored compressed; tables are then written compressed too
    uint8_t extended_header;  // from the create parameters: write format version 3
    uint16_t _pad_142;
    int32_t create_raw_chunk_size;  // from the create parameters; copied to the raw chunk size of the header
    uint8_t trim_on_close;  // 1 (default): the file is cut or grown to its archive size after changes are written
    char _pad_149[7];
    uint64_t min_file_size;  // smallest file size when trimming
    char path_buf[260];  // NUL-terminated archive path
    uint32_t _pad_25C;
    char * name_ptr;  // sub-path string of an archive view; points to the inline buffer or the heap
    uint64_t name_len;
    uint64_t name_cap_flags;
    char name_inline[16];  // inline buffer of the sub-path string (15 characters and NUL)
    uint32_t attribute_parts;  // parts found in (attributes): 1 CRC32, 2 file time, 4 MD5, 8 delta bits
    uint32_t _pad_28C;
    SFileBetTable * bet_table;  // BET table, read from the file or built from the classic tables
    SFileHetTable * het_table;  // HET table; when present and the hash table is empty, names are looked up here
    SFileFileEntry * file_entries;  // one 58-byte entry per block; the 16-byte block table is widened on load
    uint64_t file_entry_count;  // number of file entries
    uint64_t file_entry_cap_flags;
    MPQHashEntry * hash_table_data;  // classic hash table, 16 bytes per entry
    uint64_t hash_table_count;
    uint64_t hash_table_cap_flags;
    void * tree_2D0_root;  // root of a binary tree that is emptied when the tables are reset; no code that fills it was found
    void * tree_2D0_first;  // first node of the tree, or its own head
    void * tree_2D0_last;  // last node of the tree, or its own head
    uint64_t tree_2D0_count;  // number of nodes
    uint8_t tables_modified;  // 1 after empty tables are created in memory; 0 after tables are loaded from the file
    char _pad_2F1[7];
    char unk_array2[24];  // growable array (pointer, count, capacity) (unverified)
    uint8_t tables_loaded;  // 1 once the file tables are loaded
    char _pad_311;
    uint16_t locale;  // locale used to match and write hash entries; 0 = neutral, no code that sets another value was found
    uint8_t platform;  // platform used to match and write hash entries; 0 = neutral
    char _pad_315[3];
    uint32_t new_file_attributes;  // attributes computed for new files: 1 CRC32, 4 MD5; 5 by default
    char _pad_31C[4];
    char codec_list[24];  // growable array of 16-bit values: codecs tried for new files, the codec byte is the low byte; zlib (2) by default
    void * user_ptr;  // pointer of the owner; the archive reader stores its reader slot here
    void * close_callback;  // set when the archive becomes writable; writes the changes when the last reference goes
    int32_t disable_count;  // above 0 the archive is left out of searches
    uint32_t _pad_34C;
    SFileNameList * name_list;  // lines of (listfile)
    char name_entries[24];  // growable array of 16-byte entries: name pointer, block index (-1 = internal file), gap
    uint8_t names_complete;  // 1 if every file of the archive has a name in the list
    char _pad_371[3];
    int32_t name_list_users;  // number of users of the name list; it is emptied when none is left
    uint64_t _pad_378;
    void * unk_380_ptr;
    uint8_t _pad_388;
    char _pad_389[7];
    char cs_files[40];  // 40-byte lock; only its creation and deletion were found (unverified)
    int64_t next_write_pos;  // next free write position; -1 until computed
    int64_t reserved_size;  // bytes promised to files that are being created
    char cs_space[40];  // lock of the free-space functions
    void * free_space_root;  // root of a binary tree of unused gaps in the file, ordered by size; a node holds the size and the block index
    void * free_space_first;  // smallest gap, or the head of the tree
    void * free_space_last;  // largest gap, or the head of the tree
    uint64_t free_space_count;  // number of gaps
    int32_t ref_count;  // reference count, changed with interlocked operations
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
static_assert(offsetof(ArchiveHandle, hash_table_size) == 0x8C, "ArchiveHandle.hash_table_size");
static_assert(offsetof(ArchiveHandle, block_table_size) == 0x94, "ArchiveHandle.block_table_size");
static_assert(offsetof(ArchiveHandle, hi_block_table_size) == 0x9C, "ArchiveHandle.hi_block_table_size");
static_assert(offsetof(ArchiveHandle, hdr_het_table_size) == 0xA4, "ArchiveHandle.hdr_het_table_size");
static_assert(offsetof(ArchiveHandle, _pad_A8) == 0xA8, "ArchiveHandle._pad_A8");
static_assert(offsetof(ArchiveHandle, hdr_bet_table_size) == 0xAC, "ArchiveHandle.hdr_bet_table_size");
static_assert(offsetof(ArchiveHandle, _pad_B0) == 0xB0, "ArchiveHandle._pad_B0");
static_assert(offsetof(ArchiveHandle, hdr_raw_chunk_size) == 0xB4, "ArchiveHandle.hdr_raw_chunk_size");
static_assert(offsetof(ArchiveHandle, _hdr_tail) == 0xB8, "ArchiveHandle._hdr_tail");
static_assert(offsetof(ArchiveHandle, header_scan_offset) == 0x118, "ArchiveHandle.header_scan_offset");
static_assert(offsetof(ArchiveHandle, archive_end_pos) == 0x120, "ArchiveHandle.archive_end_pos");
static_assert(offsetof(ArchiveHandle, userdata_offset) == 0x128, "ArchiveHandle.userdata_offset");
static_assert(offsetof(ArchiveHandle, userdata_size) == 0x130, "ArchiveHandle.userdata_size");
static_assert(offsetof(ArchiveHandle, open_flags) == 0x134, "ArchiveHandle.open_flags");
static_assert(offsetof(ArchiveHandle, sector_size) == 0x138, "ArchiveHandle.sector_size");
static_assert(offsetof(ArchiveHandle, _pad_13C) == 0x13C, "ArchiveHandle._pad_13C");
static_assert(offsetof(ArchiveHandle, compress_tables) == 0x140, "ArchiveHandle.compress_tables");
static_assert(offsetof(ArchiveHandle, extended_header) == 0x141, "ArchiveHandle.extended_header");
static_assert(offsetof(ArchiveHandle, _pad_142) == 0x142, "ArchiveHandle._pad_142");
static_assert(offsetof(ArchiveHandle, create_raw_chunk_size) == 0x144, "ArchiveHandle.create_raw_chunk_size");
static_assert(offsetof(ArchiveHandle, trim_on_close) == 0x148, "ArchiveHandle.trim_on_close");
static_assert(offsetof(ArchiveHandle, _pad_149) == 0x149, "ArchiveHandle._pad_149");
static_assert(offsetof(ArchiveHandle, min_file_size) == 0x150, "ArchiveHandle.min_file_size");
static_assert(offsetof(ArchiveHandle, path_buf) == 0x158, "ArchiveHandle.path_buf");
static_assert(offsetof(ArchiveHandle, _pad_25C) == 0x25C, "ArchiveHandle._pad_25C");
static_assert(offsetof(ArchiveHandle, name_ptr) == 0x260, "ArchiveHandle.name_ptr");
static_assert(offsetof(ArchiveHandle, name_len) == 0x268, "ArchiveHandle.name_len");
static_assert(offsetof(ArchiveHandle, name_cap_flags) == 0x270, "ArchiveHandle.name_cap_flags");
static_assert(offsetof(ArchiveHandle, name_inline) == 0x278, "ArchiveHandle.name_inline");
static_assert(offsetof(ArchiveHandle, attribute_parts) == 0x288, "ArchiveHandle.attribute_parts");
static_assert(offsetof(ArchiveHandle, _pad_28C) == 0x28C, "ArchiveHandle._pad_28C");
static_assert(offsetof(ArchiveHandle, bet_table) == 0x290, "ArchiveHandle.bet_table");
static_assert(offsetof(ArchiveHandle, het_table) == 0x298, "ArchiveHandle.het_table");
static_assert(offsetof(ArchiveHandle, file_entries) == 0x2A0, "ArchiveHandle.file_entries");
static_assert(offsetof(ArchiveHandle, file_entry_count) == 0x2A8, "ArchiveHandle.file_entry_count");
static_assert(offsetof(ArchiveHandle, file_entry_cap_flags) == 0x2B0, "ArchiveHandle.file_entry_cap_flags");
static_assert(offsetof(ArchiveHandle, hash_table_data) == 0x2B8, "ArchiveHandle.hash_table_data");
static_assert(offsetof(ArchiveHandle, hash_table_count) == 0x2C0, "ArchiveHandle.hash_table_count");
static_assert(offsetof(ArchiveHandle, hash_table_cap_flags) == 0x2C8, "ArchiveHandle.hash_table_cap_flags");
static_assert(offsetof(ArchiveHandle, tree_2D0_root) == 0x2D0, "ArchiveHandle.tree_2D0_root");
static_assert(offsetof(ArchiveHandle, tree_2D0_first) == 0x2D8, "ArchiveHandle.tree_2D0_first");
static_assert(offsetof(ArchiveHandle, tree_2D0_last) == 0x2E0, "ArchiveHandle.tree_2D0_last");
static_assert(offsetof(ArchiveHandle, tree_2D0_count) == 0x2E8, "ArchiveHandle.tree_2D0_count");
static_assert(offsetof(ArchiveHandle, tables_modified) == 0x2F0, "ArchiveHandle.tables_modified");
static_assert(offsetof(ArchiveHandle, _pad_2F1) == 0x2F1, "ArchiveHandle._pad_2F1");
static_assert(offsetof(ArchiveHandle, unk_array2) == 0x2F8, "ArchiveHandle.unk_array2");
static_assert(offsetof(ArchiveHandle, tables_loaded) == 0x310, "ArchiveHandle.tables_loaded");
static_assert(offsetof(ArchiveHandle, _pad_311) == 0x311, "ArchiveHandle._pad_311");
static_assert(offsetof(ArchiveHandle, locale) == 0x312, "ArchiveHandle.locale");
static_assert(offsetof(ArchiveHandle, platform) == 0x314, "ArchiveHandle.platform");
static_assert(offsetof(ArchiveHandle, _pad_315) == 0x315, "ArchiveHandle._pad_315");
static_assert(offsetof(ArchiveHandle, new_file_attributes) == 0x318, "ArchiveHandle.new_file_attributes");
static_assert(offsetof(ArchiveHandle, _pad_31C) == 0x31C, "ArchiveHandle._pad_31C");
static_assert(offsetof(ArchiveHandle, codec_list) == 0x320, "ArchiveHandle.codec_list");
static_assert(offsetof(ArchiveHandle, user_ptr) == 0x338, "ArchiveHandle.user_ptr");
static_assert(offsetof(ArchiveHandle, close_callback) == 0x340, "ArchiveHandle.close_callback");
static_assert(offsetof(ArchiveHandle, disable_count) == 0x348, "ArchiveHandle.disable_count");
static_assert(offsetof(ArchiveHandle, _pad_34C) == 0x34C, "ArchiveHandle._pad_34C");
static_assert(offsetof(ArchiveHandle, name_list) == 0x350, "ArchiveHandle.name_list");
static_assert(offsetof(ArchiveHandle, name_entries) == 0x358, "ArchiveHandle.name_entries");
static_assert(offsetof(ArchiveHandle, names_complete) == 0x370, "ArchiveHandle.names_complete");
static_assert(offsetof(ArchiveHandle, _pad_371) == 0x371, "ArchiveHandle._pad_371");
static_assert(offsetof(ArchiveHandle, name_list_users) == 0x374, "ArchiveHandle.name_list_users");
static_assert(offsetof(ArchiveHandle, _pad_378) == 0x378, "ArchiveHandle._pad_378");
static_assert(offsetof(ArchiveHandle, unk_380_ptr) == 0x380, "ArchiveHandle.unk_380_ptr");
static_assert(offsetof(ArchiveHandle, _pad_388) == 0x388, "ArchiveHandle._pad_388");
static_assert(offsetof(ArchiveHandle, _pad_389) == 0x389, "ArchiveHandle._pad_389");
static_assert(offsetof(ArchiveHandle, cs_files) == 0x390, "ArchiveHandle.cs_files");
static_assert(offsetof(ArchiveHandle, next_write_pos) == 0x3B8, "ArchiveHandle.next_write_pos");
static_assert(offsetof(ArchiveHandle, reserved_size) == 0x3C0, "ArchiveHandle.reserved_size");
static_assert(offsetof(ArchiveHandle, cs_space) == 0x3C8, "ArchiveHandle.cs_space");
static_assert(offsetof(ArchiveHandle, free_space_root) == 0x3F0, "ArchiveHandle.free_space_root");
static_assert(offsetof(ArchiveHandle, free_space_first) == 0x3F8, "ArchiveHandle.free_space_first");
static_assert(offsetof(ArchiveHandle, free_space_last) == 0x400, "ArchiveHandle.free_space_last");
static_assert(offsetof(ArchiveHandle, free_space_count) == 0x408, "ArchiveHandle.free_space_count");
static_assert(offsetof(ArchiveHandle, ref_count) == 0x410, "ArchiveHandle.ref_count");
static_assert(offsetof(ArchiveHandle, _pad_414) == 0x414, "ArchiveHandle._pad_414");

// domain: content
struct SFileBetTable {  // 232 bytes (0xE8)
    uint32_t * flag_list;  // different block flags
    uint64_t flag_count;
    uint64_t flag_cap_flags;
    uint32_t entry_bits;  // this and the next ten as in the header of the table
    uint32_t offset_pos;
    uint32_t file_size_pos;
    uint32_t compressed_size_pos;
    uint32_t flag_index_pos;
    uint32_t unused_pos;
    uint32_t offset_bits;
    uint32_t file_size_bits;
    uint32_t compressed_size_bits;
    uint32_t flag_index_bits;
    uint32_t unused_bits;
    uint32_t name_hash_bits_total;
    uint32_t name_hash_bits_extra;
    uint32_t name_hash_bits;
    uint32_t extra_bits_total;  // one more bit per file, only with open flag 0x200; meaning unknown
    uint32_t extra_bit_pos;
    uint32_t extra_bits;
    uint32_t _pad_5C;
    SFileBitArray * extra_array;
    SFileBitArray * name_hash_array;
    SFileBitArray * entries;
    uint32_t entry_count;
    uint32_t _pad_7C;
    uint8_t field_80[24];  // cleared by the constructor
    uint32_t * crc32_list;  // with open flag 0x80
    uint64_t crc32_count;
    uint64_t crc32_cap_flags;
    uint8_t * md5_list;  // 16 bytes per file, with open flag 0x40
    uint64_t md5_count;
    uint64_t md5_cap_flags;
    uint8_t * delta_bits;  // one bit per file, with open flag 0x1000
    uint64_t delta_size;
    uint64_t delta_cap_flags;
    uint32_t open_flags;
    uint32_t _pad_E4;
};
static_assert(sizeof(SFileBetTable) == 232, "SFileBetTable");
static_assert(offsetof(SFileBetTable, flag_list) == 0x0, "SFileBetTable.flag_list");
static_assert(offsetof(SFileBetTable, flag_count) == 0x8, "SFileBetTable.flag_count");
static_assert(offsetof(SFileBetTable, flag_cap_flags) == 0x10, "SFileBetTable.flag_cap_flags");
static_assert(offsetof(SFileBetTable, entry_bits) == 0x18, "SFileBetTable.entry_bits");
static_assert(offsetof(SFileBetTable, offset_pos) == 0x1C, "SFileBetTable.offset_pos");
static_assert(offsetof(SFileBetTable, file_size_pos) == 0x20, "SFileBetTable.file_size_pos");
static_assert(offsetof(SFileBetTable, compressed_size_pos) == 0x24, "SFileBetTable.compressed_size_pos");
static_assert(offsetof(SFileBetTable, flag_index_pos) == 0x28, "SFileBetTable.flag_index_pos");
static_assert(offsetof(SFileBetTable, unused_pos) == 0x2C, "SFileBetTable.unused_pos");
static_assert(offsetof(SFileBetTable, offset_bits) == 0x30, "SFileBetTable.offset_bits");
static_assert(offsetof(SFileBetTable, file_size_bits) == 0x34, "SFileBetTable.file_size_bits");
static_assert(offsetof(SFileBetTable, compressed_size_bits) == 0x38, "SFileBetTable.compressed_size_bits");
static_assert(offsetof(SFileBetTable, flag_index_bits) == 0x3C, "SFileBetTable.flag_index_bits");
static_assert(offsetof(SFileBetTable, unused_bits) == 0x40, "SFileBetTable.unused_bits");
static_assert(offsetof(SFileBetTable, name_hash_bits_total) == 0x44, "SFileBetTable.name_hash_bits_total");
static_assert(offsetof(SFileBetTable, name_hash_bits_extra) == 0x48, "SFileBetTable.name_hash_bits_extra");
static_assert(offsetof(SFileBetTable, name_hash_bits) == 0x4C, "SFileBetTable.name_hash_bits");
static_assert(offsetof(SFileBetTable, extra_bits_total) == 0x50, "SFileBetTable.extra_bits_total");
static_assert(offsetof(SFileBetTable, extra_bit_pos) == 0x54, "SFileBetTable.extra_bit_pos");
static_assert(offsetof(SFileBetTable, extra_bits) == 0x58, "SFileBetTable.extra_bits");
static_assert(offsetof(SFileBetTable, _pad_5C) == 0x5C, "SFileBetTable._pad_5C");
static_assert(offsetof(SFileBetTable, extra_array) == 0x60, "SFileBetTable.extra_array");
static_assert(offsetof(SFileBetTable, name_hash_array) == 0x68, "SFileBetTable.name_hash_array");
static_assert(offsetof(SFileBetTable, entries) == 0x70, "SFileBetTable.entries");
static_assert(offsetof(SFileBetTable, entry_count) == 0x78, "SFileBetTable.entry_count");
static_assert(offsetof(SFileBetTable, _pad_7C) == 0x7C, "SFileBetTable._pad_7C");
static_assert(offsetof(SFileBetTable, field_80) == 0x80, "SFileBetTable.field_80");
static_assert(offsetof(SFileBetTable, crc32_list) == 0x98, "SFileBetTable.crc32_list");
static_assert(offsetof(SFileBetTable, crc32_count) == 0xA0, "SFileBetTable.crc32_count");
static_assert(offsetof(SFileBetTable, crc32_cap_flags) == 0xA8, "SFileBetTable.crc32_cap_flags");
static_assert(offsetof(SFileBetTable, md5_list) == 0xB0, "SFileBetTable.md5_list");
static_assert(offsetof(SFileBetTable, md5_count) == 0xB8, "SFileBetTable.md5_count");
static_assert(offsetof(SFileBetTable, md5_cap_flags) == 0xC0, "SFileBetTable.md5_cap_flags");
static_assert(offsetof(SFileBetTable, delta_bits) == 0xC8, "SFileBetTable.delta_bits");
static_assert(offsetof(SFileBetTable, delta_size) == 0xD0, "SFileBetTable.delta_size");
static_assert(offsetof(SFileBetTable, delta_cap_flags) == 0xD8, "SFileBetTable.delta_cap_flags");
static_assert(offsetof(SFileBetTable, open_flags) == 0xE0, "SFileBetTable.open_flags");
static_assert(offsetof(SFileBetTable, _pad_E4) == 0xE4, "SFileBetTable._pad_E4");

// domain: content
struct SFileBitArray {  // 16 bytes (0x10)
    uint8_t * data;  // bit 0 is the lowest bit of byte 0
    uint32_t bit_count;
    uint32_t _pad_C;
};
static_assert(sizeof(SFileBitArray) == 16, "SFileBitArray");
static_assert(offsetof(SFileBitArray, data) == 0x0, "SFileBitArray.data");
static_assert(offsetof(SFileBitArray, bit_count) == 0x8, "SFileBitArray.bit_count");
static_assert(offsetof(SFileBitArray, _pad_C) == 0xC, "SFileBitArray._pad_C");

// domain: content
struct SFileCreateParams {  // 32 bytes (0x20)
    uint32_t sector_size;  // sector size in bytes; the reader passes 0x4000
    uint32_t _pad_4;
    uint8_t compress_tables;  // non-zero: hash, block, HET and BET tables are stored zlib compressed; the reader passes 0
    uint8_t extended_header;  // non-zero: the archive gets format version 3 and a 208-byte header
    uint8_t _pad_A[2];
    int32_t raw_chunk_size;  // above 0: also format version 3; copied to raw_chunk_size of the header
    uint8_t trim_on_close;  // non-zero: the file is set to its archive size after writing; 1 in the defaults and at the reader
    uint8_t _pad_11[7];
    uint64_t min_file_size;  // smallest file size when trimming; 0 in the defaults and at the reader
};
static_assert(sizeof(SFileCreateParams) == 32, "SFileCreateParams");
static_assert(offsetof(SFileCreateParams, sector_size) == 0x0, "SFileCreateParams.sector_size");
static_assert(offsetof(SFileCreateParams, _pad_4) == 0x4, "SFileCreateParams._pad_4");
static_assert(offsetof(SFileCreateParams, compress_tables) == 0x8, "SFileCreateParams.compress_tables");
static_assert(offsetof(SFileCreateParams, extended_header) == 0x9, "SFileCreateParams.extended_header");
static_assert(offsetof(SFileCreateParams, _pad_A) == 0xA, "SFileCreateParams._pad_A");
static_assert(offsetof(SFileCreateParams, raw_chunk_size) == 0xC, "SFileCreateParams.raw_chunk_size");
static_assert(offsetof(SFileCreateParams, trim_on_close) == 0x10, "SFileCreateParams.trim_on_close");
static_assert(offsetof(SFileCreateParams, _pad_11) == 0x11, "SFileCreateParams._pad_11");
static_assert(offsetof(SFileCreateParams, min_file_size) == 0x18, "SFileCreateParams.min_file_size");

// domain: content
struct SFileDirEnum {  // 128 bytes (0x80)
    uint8_t object_header[8];  // object header
    ArchiveHandle * archive;
    uint32_t flags;
    uint32_t _pad_14;
    char * prefix;
    uint64_t prefix_len;
    uint64_t prefix_cap_flags;
    char prefix_inline[16];
    void ** file_blocks;  // queue of files: blocks of 8 strings, 40 bytes each
    uint64_t file_block_count;
    uint64_t file_first;
    uint64_t file_count;
    void ** dir_blocks;  // queue of folders, same layout
    uint64_t dir_block_count;
    uint64_t dir_first;
    uint64_t dir_count;
};
static_assert(sizeof(SFileDirEnum) == 128, "SFileDirEnum");
static_assert(offsetof(SFileDirEnum, object_header) == 0x0, "SFileDirEnum.object_header");
static_assert(offsetof(SFileDirEnum, archive) == 0x8, "SFileDirEnum.archive");
static_assert(offsetof(SFileDirEnum, flags) == 0x10, "SFileDirEnum.flags");
static_assert(offsetof(SFileDirEnum, _pad_14) == 0x14, "SFileDirEnum._pad_14");
static_assert(offsetof(SFileDirEnum, prefix) == 0x18, "SFileDirEnum.prefix");
static_assert(offsetof(SFileDirEnum, prefix_len) == 0x20, "SFileDirEnum.prefix_len");
static_assert(offsetof(SFileDirEnum, prefix_cap_flags) == 0x28, "SFileDirEnum.prefix_cap_flags");
static_assert(offsetof(SFileDirEnum, prefix_inline) == 0x30, "SFileDirEnum.prefix_inline");
static_assert(offsetof(SFileDirEnum, file_blocks) == 0x40, "SFileDirEnum.file_blocks");
static_assert(offsetof(SFileDirEnum, file_block_count) == 0x48, "SFileDirEnum.file_block_count");
static_assert(offsetof(SFileDirEnum, file_first) == 0x50, "SFileDirEnum.file_first");
static_assert(offsetof(SFileDirEnum, file_count) == 0x58, "SFileDirEnum.file_count");
static_assert(offsetof(SFileDirEnum, dir_blocks) == 0x60, "SFileDirEnum.dir_blocks");
static_assert(offsetof(SFileDirEnum, dir_block_count) == 0x68, "SFileDirEnum.dir_block_count");
static_assert(offsetof(SFileDirEnum, dir_first) == 0x70, "SFileDirEnum.dir_first");
static_assert(offsetof(SFileDirEnum, dir_count) == 0x78, "SFileDirEnum.dir_count");

// domain: content
struct SFileFileEntry {  // 58 bytes (0x3A)
    uint64_t file_offset;  // from the archive header
    uint64_t compressed_size;
    uint64_t file_size;
    uint32_t flags;
    uint64_t file_time;  // from (attributes)
    uint32_t crc32;  // from (attributes); 0 = none
    uint8_t md5[16];  // from (attributes); all zero = none
    uint8_t field_38;  // unknown; cleared on load
    uint8_t is_delta;  // delta bit from (attributes)
};
static_assert(sizeof(SFileFileEntry) == 58, "SFileFileEntry");
static_assert(offsetof(SFileFileEntry, file_offset) == 0x0, "SFileFileEntry.file_offset");
static_assert(offsetof(SFileFileEntry, compressed_size) == 0x8, "SFileFileEntry.compressed_size");
static_assert(offsetof(SFileFileEntry, file_size) == 0x10, "SFileFileEntry.file_size");
static_assert(offsetof(SFileFileEntry, flags) == 0x18, "SFileFileEntry.flags");
static_assert(offsetof(SFileFileEntry, file_time) == 0x1C, "SFileFileEntry.file_time");
static_assert(offsetof(SFileFileEntry, crc32) == 0x24, "SFileFileEntry.crc32");
static_assert(offsetof(SFileFileEntry, md5) == 0x28, "SFileFileEntry.md5");
static_assert(offsetof(SFileFileEntry, field_38) == 0x38, "SFileFileEntry.field_38");
static_assert(offsetof(SFileFileEntry, is_delta) == 0x39, "SFileFileEntry.is_delta");

// domain: content
struct SFileHetTable {  // 64 bytes (0x40)
    uint32_t index_bits_total;
    uint32_t index_bits_extra;
    uint32_t index_bits;
    uint32_t _pad_C;
    uint8_t * name_hashes;  // top 8 bits of the name hash per slot; 0 = never used
    SFileBitArray * file_indexes;
    uint32_t entry_count;
    uint32_t slot_count;
    uint32_t hash_bits;
    uint32_t _pad_2C;
    uint64_t and_mask;  // low hash_bits bits set
    uint64_t or_mask;  // highest of these bits set
};
static_assert(sizeof(SFileHetTable) == 64, "SFileHetTable");
static_assert(offsetof(SFileHetTable, index_bits_total) == 0x0, "SFileHetTable.index_bits_total");
static_assert(offsetof(SFileHetTable, index_bits_extra) == 0x4, "SFileHetTable.index_bits_extra");
static_assert(offsetof(SFileHetTable, index_bits) == 0x8, "SFileHetTable.index_bits");
static_assert(offsetof(SFileHetTable, _pad_C) == 0xC, "SFileHetTable._pad_C");
static_assert(offsetof(SFileHetTable, name_hashes) == 0x10, "SFileHetTable.name_hashes");
static_assert(offsetof(SFileHetTable, file_indexes) == 0x18, "SFileHetTable.file_indexes");
static_assert(offsetof(SFileHetTable, entry_count) == 0x20, "SFileHetTable.entry_count");
static_assert(offsetof(SFileHetTable, slot_count) == 0x24, "SFileHetTable.slot_count");
static_assert(offsetof(SFileHetTable, hash_bits) == 0x28, "SFileHetTable.hash_bits");
static_assert(offsetof(SFileHetTable, _pad_2C) == 0x2C, "SFileHetTable._pad_2C");
static_assert(offsetof(SFileHetTable, and_mask) == 0x30, "SFileHetTable.and_mask");
static_assert(offsetof(SFileHetTable, or_mask) == 0x38, "SFileHetTable.or_mask");

// domain: content
struct MD5VerifyData {  // 104 bytes (0x68)
    uint64_t digests_size;  // 0 until the digests are read
    uint8_t * digests;  // 16 bytes per chunk, stored after the file data
    uint64_t scratch_size;
    uint8_t * scratch;  // whole chunks at the ends of a read
    uint8_t * request_data;  // buffer of the current read
    int32_t request_size;
    int32_t chunk_size;  // raw_chunk_size of the archive
    int64_t data_size;  // stored size of the file; the digests start here
    int32_t chunk_count;
    uint32_t _pad_3C;
    int64_t file_offset;
    uint8_t starts_inside;  // the read starts inside a chunk
    uint8_t ends_inside;
    uint8_t in_last_chunk;  // the read reaches the short last chunk
    uint8_t _pad_4B[5];
    void * file;
    uint8_t for_writing;  // then a digest of zero is accepted
    uint8_t _pad_59[7];
    int64_t written_size;
};
static_assert(sizeof(MD5VerifyData) == 104, "MD5VerifyData");
static_assert(offsetof(MD5VerifyData, digests_size) == 0x0, "MD5VerifyData.digests_size");
static_assert(offsetof(MD5VerifyData, digests) == 0x8, "MD5VerifyData.digests");
static_assert(offsetof(MD5VerifyData, scratch_size) == 0x10, "MD5VerifyData.scratch_size");
static_assert(offsetof(MD5VerifyData, scratch) == 0x18, "MD5VerifyData.scratch");
static_assert(offsetof(MD5VerifyData, request_data) == 0x20, "MD5VerifyData.request_data");
static_assert(offsetof(MD5VerifyData, request_size) == 0x28, "MD5VerifyData.request_size");
static_assert(offsetof(MD5VerifyData, chunk_size) == 0x2C, "MD5VerifyData.chunk_size");
static_assert(offsetof(MD5VerifyData, data_size) == 0x30, "MD5VerifyData.data_size");
static_assert(offsetof(MD5VerifyData, chunk_count) == 0x38, "MD5VerifyData.chunk_count");
static_assert(offsetof(MD5VerifyData, _pad_3C) == 0x3C, "MD5VerifyData._pad_3C");
static_assert(offsetof(MD5VerifyData, file_offset) == 0x40, "MD5VerifyData.file_offset");
static_assert(offsetof(MD5VerifyData, starts_inside) == 0x48, "MD5VerifyData.starts_inside");
static_assert(offsetof(MD5VerifyData, ends_inside) == 0x49, "MD5VerifyData.ends_inside");
static_assert(offsetof(MD5VerifyData, in_last_chunk) == 0x4A, "MD5VerifyData.in_last_chunk");
static_assert(offsetof(MD5VerifyData, _pad_4B) == 0x4B, "MD5VerifyData._pad_4B");
static_assert(offsetof(MD5VerifyData, file) == 0x50, "MD5VerifyData.file");
static_assert(offsetof(MD5VerifyData, for_writing) == 0x58, "MD5VerifyData.for_writing");
static_assert(offsetof(MD5VerifyData, _pad_59) == 0x59, "MD5VerifyData._pad_59");
static_assert(offsetof(MD5VerifyData, written_size) == 0x60, "MD5VerifyData.written_size");

// domain: content
struct SFileMpqEnum {  // 112 bytes (0x70)
    uint8_t object_header[8];  // object header
    ArchiveHandle * archive;
    uint32_t flags;  // 1 subfolders, 2 files, 4 folders, 8 also files with a special block flag, 0x10 sorted
    uint32_t _pad_14;
    char * prefix;  // sub-path of the listing
    uint64_t prefix_len;  // cut from every name returned
    uint64_t prefix_cap_flags;
    char prefix_inline[16];  // inferred from the gap
    uint8_t names_complete;  // 1 if every file of the archive has a name in the list; result of loading the name list
    uint8_t _pad_41[7];
    void * cursor;  // current 16-byte name entry
    uint64_t dir_bucket_count;  // set of folders
    void ** dir_buckets;
    uint64_t dir_count;
    uint64_t field_68;  // unknown
};
static_assert(sizeof(SFileMpqEnum) == 112, "SFileMpqEnum");
static_assert(offsetof(SFileMpqEnum, object_header) == 0x0, "SFileMpqEnum.object_header");
static_assert(offsetof(SFileMpqEnum, archive) == 0x8, "SFileMpqEnum.archive");
static_assert(offsetof(SFileMpqEnum, flags) == 0x10, "SFileMpqEnum.flags");
static_assert(offsetof(SFileMpqEnum, _pad_14) == 0x14, "SFileMpqEnum._pad_14");
static_assert(offsetof(SFileMpqEnum, prefix) == 0x18, "SFileMpqEnum.prefix");
static_assert(offsetof(SFileMpqEnum, prefix_len) == 0x20, "SFileMpqEnum.prefix_len");
static_assert(offsetof(SFileMpqEnum, prefix_cap_flags) == 0x28, "SFileMpqEnum.prefix_cap_flags");
static_assert(offsetof(SFileMpqEnum, prefix_inline) == 0x30, "SFileMpqEnum.prefix_inline");
static_assert(offsetof(SFileMpqEnum, names_complete) == 0x40, "SFileMpqEnum.names_complete");
static_assert(offsetof(SFileMpqEnum, _pad_41) == 0x41, "SFileMpqEnum._pad_41");
static_assert(offsetof(SFileMpqEnum, cursor) == 0x48, "SFileMpqEnum.cursor");
static_assert(offsetof(SFileMpqEnum, dir_bucket_count) == 0x50, "SFileMpqEnum.dir_bucket_count");
static_assert(offsetof(SFileMpqEnum, dir_buckets) == 0x58, "SFileMpqEnum.dir_buckets");
static_assert(offsetof(SFileMpqEnum, dir_count) == 0x60, "SFileMpqEnum.dir_count");
static_assert(offsetof(SFileMpqEnum, field_68) == 0x68, "SFileMpqEnum.field_68");

// domain: content
struct SFileMpqSortedEnum {  // 144 bytes (0x90)
    SFileMpqEnum base;
    void * entries;  // 16-byte entries: block index (4 bytes), gap, name pointer
    uint64_t entry_count;
    uint64_t entry_cap_flags;
    void * entry_cursor;
};
static_assert(sizeof(SFileMpqSortedEnum) == 144, "SFileMpqSortedEnum");
static_assert(offsetof(SFileMpqSortedEnum, base) == 0x0, "SFileMpqSortedEnum.base");
static_assert(offsetof(SFileMpqSortedEnum, entries) == 0x70, "SFileMpqSortedEnum.entries");
static_assert(offsetof(SFileMpqSortedEnum, entry_count) == 0x78, "SFileMpqSortedEnum.entry_count");
static_assert(offsetof(SFileMpqSortedEnum, entry_cap_flags) == 0x80, "SFileMpqSortedEnum.entry_cap_flags");
static_assert(offsetof(SFileMpqSortedEnum, entry_cursor) == 0x88, "SFileMpqSortedEnum.entry_cursor");

// domain: content
struct SFileNameList {  // 32 bytes (0x20)
    char ** names;
    uint64_t name_count;
    uint64_t name_cap_flags;
    void * text_buffers;  // linked list of the texts that the names point into
};
static_assert(sizeof(SFileNameList) == 32, "SFileNameList");
static_assert(offsetof(SFileNameList, names) == 0x0, "SFileNameList.names");
static_assert(offsetof(SFileNameList, name_count) == 0x8, "SFileNameList.name_count");
static_assert(offsetof(SFileNameList, name_cap_flags) == 0x10, "SFileNameList.name_cap_flags");
static_assert(offsetof(SFileNameList, text_buffers) == 0x18, "SFileNameList.text_buffers");

// domain: content
struct SFileSearchResult {  // 32 bytes (0x20)
    uint8_t disk_checked;  // 1 = the name was already looked for on disk
    uint8_t _pad_1[7];
    ArchiveHandle * archive;  // where the file was found
    int32_t file_index;  // -1 = none
    uint32_t _pad_14;
    char * out_path;  // receives the path of a file on disk; may be null
};
static_assert(sizeof(SFileSearchResult) == 32, "SFileSearchResult");
static_assert(offsetof(SFileSearchResult, disk_checked) == 0x0, "SFileSearchResult.disk_checked");
static_assert(offsetof(SFileSearchResult, _pad_1) == 0x1, "SFileSearchResult._pad_1");
static_assert(offsetof(SFileSearchResult, archive) == 0x8, "SFileSearchResult.archive");
static_assert(offsetof(SFileSearchResult, file_index) == 0x10, "SFileSearchResult.file_index");
static_assert(offsetof(SFileSearchResult, _pad_14) == 0x14, "SFileSearchResult._pad_14");
static_assert(offsetof(SFileSearchResult, out_path) == 0x18, "SFileSearchResult.out_path");

// domain: content
struct SFileSectorRange {  // 8 bytes (0x8)
    uint32_t offset;  // in the unpacked file, on a sector border
    uint32_t size;
};
static_assert(sizeof(SFileSectorRange) == 8, "SFileSectorRange");
static_assert(offsetof(SFileSectorRange, offset) == 0x0, "SFileSectorRange.offset");
static_assert(offsetof(SFileSectorRange, size) == 0x4, "SFileSectorRange.size");

// domain: content
struct SectorReadHandler {  // 144 bytes (0x90)
    uint8_t object_header[8];  // object header
    void * file;  // open file; it starts with its SFileFileEntry
    void * stream;  // archive file
    int64_t data_offset;  // offset of the stored file from the archive header
    uint32_t sector_size;  // for a single-unit file: the file size
    uint32_t file_key;  // 0 if not encrypted
    uint32_t * sector_table;  // offsets of the sectors in the stored file
    uint32_t * checksums;  // one per sector, or null
    uint32_t first_sector;  // of the current read
    uint32_t last_sector;
    uint32_t sector_count;
    uint32_t _pad_44;
    void * sector_cache;  // one unpacked sector and its index, for reads inside a sector
    void * transform;  // sector function: with or without decryption and checksum
    void * decode;  // codec function: SComp or implode
    int32_t table_state;  // 1 = to be allocated, 0 = allocated, 2 = memory of the caller
    uint32_t _pad_64;
    uint8_t lock[40];
};
static_assert(sizeof(SectorReadHandler) == 144, "SectorReadHandler");
static_assert(offsetof(SectorReadHandler, object_header) == 0x0, "SectorReadHandler.object_header");
static_assert(offsetof(SectorReadHandler, file) == 0x8, "SectorReadHandler.file");
static_assert(offsetof(SectorReadHandler, stream) == 0x10, "SectorReadHandler.stream");
static_assert(offsetof(SectorReadHandler, data_offset) == 0x18, "SectorReadHandler.data_offset");
static_assert(offsetof(SectorReadHandler, sector_size) == 0x20, "SectorReadHandler.sector_size");
static_assert(offsetof(SectorReadHandler, file_key) == 0x24, "SectorReadHandler.file_key");
static_assert(offsetof(SectorReadHandler, sector_table) == 0x28, "SectorReadHandler.sector_table");
static_assert(offsetof(SectorReadHandler, checksums) == 0x30, "SectorReadHandler.checksums");
static_assert(offsetof(SectorReadHandler, first_sector) == 0x38, "SectorReadHandler.first_sector");
static_assert(offsetof(SectorReadHandler, last_sector) == 0x3C, "SectorReadHandler.last_sector");
static_assert(offsetof(SectorReadHandler, sector_count) == 0x40, "SectorReadHandler.sector_count");
static_assert(offsetof(SectorReadHandler, _pad_44) == 0x44, "SectorReadHandler._pad_44");
static_assert(offsetof(SectorReadHandler, sector_cache) == 0x48, "SectorReadHandler.sector_cache");
static_assert(offsetof(SectorReadHandler, transform) == 0x50, "SectorReadHandler.transform");
static_assert(offsetof(SectorReadHandler, decode) == 0x58, "SectorReadHandler.decode");
static_assert(offsetof(SectorReadHandler, table_state) == 0x60, "SectorReadHandler.table_state");
static_assert(offsetof(SectorReadHandler, _pad_64) == 0x64, "SectorReadHandler._pad_64");
static_assert(offsetof(SectorReadHandler, lock) == 0x68, "SectorReadHandler.lock");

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
    SubArchiveNode * next;  // next variant in a circular list; bit 0 set marks the link back to the owning slot
    void * reader;  // reader of this numbered variant
    int32_t open_count;  // open-file count of this variant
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
    int64_t owner_slot;  // reader slot that owns this reader
    int32_t flags;  // serial number from an interlocked increment at open; breaks priority ties
    int32_t _pad_14;
    char inner_path[288];  // path as passed to the open call, relative to the parent archive for a view
    char archive_path[288];  // full path: the parent's path or the data root, then the path passed
    char fs_path[288];  // file system path: the parent's, or the path passed when there is no parent
    int32_t open_flags2;  // open flags; bit 0: create the archive, bit 1: writable
    int32_t priority;  // search order across archives; higher values are searched first
    int64_t parent_handle;  // parent reader slot when opened as a view inside another archive; an NGDP parent is refused
};
static_assert(sizeof(ArchiveReader) == 904, "ArchiveReader");
static_assert(offsetof(ArchiveReader, object_header) == 0x0, "ArchiveReader.object_header");
static_assert(offsetof(ArchiveReader, owner_slot) == 0x8, "ArchiveReader.owner_slot");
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
    uint8_t object_header[8];  // object header
    void * owner_out;
    char path[272];
    uint32_t path_byte_len;
    int32_t path_dir_end;
    int32_t path_file_start;
    int32_t path_ext_start;
    CFileOpenFlags open_flags;
    int32_t _pad_134;
    int64_t sfile_handle;
    char is_writable;
    char _pad_141[7];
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
    int64_t sfile_handle;  // storm archive handle
    int32_t sfile_state;  // bit 0 = disabled
    uint8_t is_mpq;  // 1 = the handle has a packed file stream (MPQ); 0 = folder
    char _pad_395[3];
    int32_t buf_size;  // element count of the read buffer array (unverified)
    char _pad_39C[4];
    uint32_t buf_capacity;  // allocated capacity of the read buffer
    uint32_t buf_grow;  // low 31 bits: minimum number of elements added when the array grows (default 256); bit 31: the buffer is on the general heap
    int64_t * read_buf;  // optional buffer, freed with the reader (unverified)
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
static_assert(offsetof(MPQDirReader, _pad_39C) == 0x39C, "MPQDirReader._pad_39C");
static_assert(offsetof(MPQDirReader, buf_capacity) == 0x3A0, "MPQDirReader.buf_capacity");
static_assert(offsetof(MPQDirReader, buf_grow) == 0x3A4, "MPQDirReader.buf_grow");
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
    int32_t package_index;  // package index of the path in the content index; -1 = none
    int32_t state_flags;  // bit 0: registered in the reader list; bit 1: enabled
    int64_t file_entry_ptr;  // reference-counted record linking this reader to its package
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
static_assert(offsetof(NGDPEntry, package_index) == 0x388, "NGDPEntry.package_index");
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
    uint8_t flags;  // set to 1; when bit 0 is clear the version string gets the suffix " (Dev)"
    uint8_t major;  // version major (e.g. 5)
    uint8_t minor;  // version minor (e.g. 0)
    uint8_t patch;  // version patch (e.g. 15)
    uint32_t build_number;  // compile-time build constant
    uint32_t data_build_number;  // data build number, a second constant built into the executable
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
    uint32_t type;  // 1 zlib (mode byte Z), 2 LZ4 stream (mode byte 4)
    uint32_t _pad_4;
    uint8_t zstream[88];  // zlib z_stream, used by type 1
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
    uint8_t zstream[88];  // zlib z_stream, used by modes 1 and 2
    tactBlteLz4HcStream * lz4hc;
    int32_t mode;  // 1 zlib, 2 zlib with window bits taken from the input size, 3 LZ4 HC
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
    uint64_t block_index;  // chunk index, mixed into the cipher setup; -1 until it is set
    uint32_t selector;  // 0 Salsa20 (cipher byte S), 1 RC4 (cipher byte A)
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
    uint64_t output_bytes;  // single chunk: encoded bytes so far; chunk table: bytes of the last staged encode call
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
    uint64_t header_len;  // size of the chunk header: mode byte, key name and IV with their length bytes, cipher byte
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
    uint64_t total_encoded;  // encoded size of the chunks plus the frame header; 0 when there is no chunk table
    uint64_t total_decoded;
    uint64_t enc_pos;
    uint64_t dec_pos;
    uint64_t cache_index;
    uint64_t cache_enc_start;
    uint64_t cache_dec_start;
    tactKeyService * key_service;
    tactRequestContext * request_ctx;
    uint8_t nested_frame;  // 1 for a frame that follows an F mode byte; its encoded bytes are hashed as one stream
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
    bool verify_active;  // set by BlteDecoder_Verify; BlteDecoder_Decode fails with status 2 while it is set; cleared by BlteDecoder_Seek
    uint8_t _pad_25[3];
    uint8_t * hdr_buf;
    uint64_t hdr_len;
    uint64_t hdr_cap;
    uint32_t mode;  // 0 stored (also a chunk whose mode byte is not read yet), 1 frame, 2 Z or 4, 3 encrypted
    uint32_t _pad_44;
    BlteDecoderInner inner;
    uint8_t allow_short_ekey;  // lets BlteDecoder_SetEKey accept an EKey shorter than 16 bytes
    uint8_t ekey_data[23];  // 23 bytes of storage; BlteDecoder_SetEKey accepts at most 16
    uint64_t ekey_len;
    uint64_t enc_size;
    uint64_t dec_size;
    bool hash_enabled;
    bool sizes_known;
    bool hash_disabled;
    bool keep_state_cur;
    bool keep_state_base;
    bool has_mode_byte;  // 1 for a chunk decoder, whose data starts with a mode byte; 0 for a decoder that starts at a frame header
    bool md5_active;
    uint8_t _pad_87;
    Md5Context md5;
    uint64_t md5_bytes;
    tactKeyService * key_service;
    tactRequestContext * request_ctx;
    uint64_t enc_param;  // index of the chunk in its frame; used by encrypted chunks
    uint64_t hash_cmp_len;  // bytes of the hash to compare, at most ekey_len; 0 = all ekey_len bytes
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
    uint32_t kind;  // 0 stored, 1 frame, 2 zlib or LZ4, 3 encrypted
    uint32_t _pad_4;
    BlteEncoderInner inner;
    uint64_t total_in;
    uint64_t consumed;
    uint64_t produced;
    tactKeyService * key_service;  // set for kinds 1 and 3, null for 0 and 2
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
    uint64_t refcount;  // 64-bit; AddRef returns the count before the increment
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
    uint32_t refcount;  // 32-bit; the state is deleted when it reaches 0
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
    uint64_t content_size;  // decoded size of the file being written
    uint64_t encoded_size;  // expected encoded size from the table; writing more fails with status 16
    uint64_t write_offset;  // decoded bytes consumed so far
    uint64_t encoded_offset;  // storage offset of the next encoded write; starts after the header
    uint64_t header_size;  // size of the encoder's header
    BlteEncoder * encoder;
    uint8_t allocated;  // set with the first storage write, the one that also allocates
    uint8_t _pad_A9[7];
};
static_assert(sizeof(EncodingFileWriteState) == 176, "EncodingFileWriteState");
static_assert(offsetof(EncodingFileWriteState, base) == 0x0, "EncodingFileWriteState.base");
static_assert(offsetof(EncodingFileWriteState, content_size) == 0x78, "EncodingFileWriteState.content_size");
static_assert(offsetof(EncodingFileWriteState, encoded_size) == 0x80, "EncodingFileWriteState.encoded_size");
static_assert(offsetof(EncodingFileWriteState, write_offset) == 0x88, "EncodingFileWriteState.write_offset");
static_assert(offsetof(EncodingFileWriteState, encoded_offset) == 0x90, "EncodingFileWriteState.encoded_offset");
static_assert(offsetof(EncodingFileWriteState, header_size) == 0x98, "EncodingFileWriteState.header_size");
static_assert(offsetof(EncodingFileWriteState, encoder) == 0xA0, "EncodingFileWriteState.encoder");
static_assert(offsetof(EncodingFileWriteState, allocated) == 0xA8, "EncodingFileWriteState.allocated");
static_assert(offsetof(EncodingFileWriteState, _pad_A9) == 0xA9, "EncodingFileWriteState._pad_A9");

// domain: content
struct EncodingHandlerImpl {  // 2088 bytes (0x828)
    SRWLOCK lock;
    tactIQueryHandler * owner;  // storage handler: encoded data is read from it and written to it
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
    tactKeyService * key_service;  // key source for encrypted chunks, passed to decoders and encoders; see blte.md
    tactIEKeyFilter * ekey_filter;  // optional; may remove EKeys from the candidate list before they are tried
    uint64_t owner_id;
    EncodingCKeyHint hints[16];
    uint64_t hint_count;
    SRWLOCK hint_lock;
    uint32_t decoder_param;
    uint8_t _pad_81C[4];
    uint64_t block_cache_limit;  // largest rest of a decoded block to keep, in bytes; default 512 KiB, 0 disables this cache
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
    uint8_t size_checked;  // 1 once encoded_size matched the stored size, or storage could not report a size (status 3)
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
static_assert(offsetof(EncodingFileReadState, size_checked) == 0x80, "EncodingFileReadState.size_checked");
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
    uint64_t ckey_size_copy;  // taken from the table before its header is read, so always 0; EncodingHandler_GetInfo returns it
    uint64_t ekey_size_copy;  // taken from the table before its header is read, so always 0; EncodingHandler_GetInfo returns it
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
    uint64_t transferred;  // bytes read; decoded bytes when the encoding layer answers
    uint64_t size;  // object size, given when the request type includes 8: decoded size from the encoding layer, encoded size from storage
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
    uint32_t type;  // operation bits: 1 allocate, 2 write (without data: invalidate), 4 read, 8 size query
    Key24 key;
    uint32_t _pad_1C;
    uint64_t offset;
    uint64_t length;
    uint64_t alloc_size;  // object size for an allocate request, otherwise 0: decoded size from the caller, encoded size toward storage
    uint8_t * data_buf;
    uint64_t async_token;  // opaque to this layer; passed on unchanged to the storage query
    uint32_t flags;
    uint32_t _pad_4C;
    tactRequestContext * ctx;  // optional request context; its own read or write state is tried before the shared ones
};
static_assert(sizeof(TactRequestDesc) == 88, "TactRequestDesc");
static_assert(offsetof(TactRequestDesc, type) == 0x0, "TactRequestDesc.type");
static_assert(offsetof(TactRequestDesc, key) == 0x4, "TactRequestDesc.key");
static_assert(offsetof(TactRequestDesc, _pad_1C) == 0x1C, "TactRequestDesc._pad_1C");
static_assert(offsetof(TactRequestDesc, offset) == 0x20, "TactRequestDesc.offset");
static_assert(offsetof(TactRequestDesc, length) == 0x28, "TactRequestDesc.length");
static_assert(offsetof(TactRequestDesc, alloc_size) == 0x30, "TactRequestDesc.alloc_size");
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

/** Opens one sub-archive and, if asked, its numbered variants 1 to 999 until the first one that fails. */
int32_t ModArchiveHandle_LoadSubArchive(ArchiveSubSlot * slot, PathView * path, const int32_t * flags, int32_t priority, ReaderSlot * parent, bool numbered_variants);

/** Opens a mod, campaign or map with all its sub-archives: three tiers of nine types, each with its priority. */
int32_t ArchiveManager_OpenByPath(ArchiveDatabase * db, PathView * path, ModArchiveHandle ** io_handle, const uint32_t * flags, PathView * container_path);

/** Widens the 8-byte form: the single build number fills both build fields. */
void DocumentBuildId_FromV1(DocumentBuildId * dst, const DocumentBuildIdV1 * src);

/** Reads the 8-byte build ID of header versions 1 to 4. */
void DocumentBuildIdV1_Read(StreamContext ** stream, DocumentBuildIdV1 * build_id);

/** Reads the 12-byte build ID of header versions 5 to 8. */
void DocumentBuildId_Read(StreamContext ** stream, DocumentBuildId * build_id);

/** Editor: Renames the entry with this type and locale, or adds one. */
void ComponentList_AddOrUpdate(void * document, ComponentType type, const int32_t * locale, const PathView * name);

/** Editor: True if the list has an entry with this type and locale. */
bool ComponentList_Contains(const void * document, ComponentType type, const int32_t * locale);

/** Editor: Opens the archive, reads its component list into the document and keeps the Optimized flag; true on success. */
bool ComponentList_Load(void * document, const PathView * archive_path);

/** Editor: XML callback: event 0 = start of an element, 1 = end, 2 = text; `data` holds the attributes at `+0x08` and the text view at `+0x10`. */
void ComponentListXmlHandler_OnEvent(ComponentListXmlHandler * self, int32_t event, const void * data);

/** Editor: Writes the component list of the document; returns 0 or an error code. The meaning of the second parameter is unknown. */
uint32_t ComponentListXmlHandler_WriteDocument(ComponentListXmlHandler * self, void * unknown_target);

/** Editor: Copies the default file name of a component type; leaves `out` unchanged for other values. */
void ComponentType_GetDefaultName(ComponentType type, SSOStringHeader * out);

/** Parses one dependency string: at most two parts separated by a comma; false if a part is not valid. */
bool DocHeaderDep_Parse(DocHeaderDep * out, const StrView * text);

/** Parses one part: `bnet:` gives the name, the version pair and the ID (999 when missing), `file:` gives the path. */
bool DocHeaderDep_ParsePart(const StrView * part, DocHeaderDep * out);

/** Finds the localized text of a key such as DocInfo/Name by locale rank; without a match it copies the key and returns false. */
bool DocumentHeader_FindLocaleText(const DocumentHeader * hdr, const StrView * key, SSOStringHeader * out, const uint32_t * locale);

/** Reads a whole DocumentHeader file; on a wrong FourCC or a version above 8 it stops after the first 8 bytes. */
void DocumentHeader_Read(StreamContext ** stream, DocumentHeader * hdr);

/** Reads and checks the DocumentHeader of an archive that is already open; if the file does not open by name, it reads a memory block obtained from the archive. */
uint32_t DocumentHeader_ReadFromArchive(ReaderSlot * archive, DocumentHeader * hdr);

/** Opens the archive at a path, reads its DocumentHeader and checks FourCC and version; returns 0 or an error code. */
uint32_t DocumentHeader_ReadFromPath(const PathView * path, DocumentHeader * hdr);

/** Parses the DocumentInfo file into the structure; returns 0 or the error of the XML loader. It also fills lists that lie directly behind the 1640 bytes of DocumentInfo, so `info` must be the part inside a MapDocument. */
uint32_t DocumentInfo_ParseXml(DocumentInfo * info, const PathView * path, MapDocument * doc);

/** Editor: Returns 1 if a melee check fails. `reasons` may be null, else it receives one string ID per failed check. `component` is the Editor's MapInfo component, which holds a MapInfoObject at `+0xA8`. */
uint32_t MapInfo_IsNonMelee(void * component, void * reasons);

/** Computes the integrity value (32-bit arithmetic, stored as 8 bytes). */
uint64_t MapInfo_ComputeIntegrity(const MapInfoCoreFields * core);

/** Returns the playable rectangle as left, bottom, right, top: the whole map when it is empty, else clamped to the map. */
void MapInfo_GetPlayableRect(void * unused, const MapInfoCoreFields * core, int32_t * rect);

/** Sets the default of every member before a read; returns info. */
MapInfoObject * MapInfo_Init(MapInfoObject * info);

/** Sets the defaults of the core fields, which are the values of fields that an older file does not store; returns core. */
MapInfoCoreFields * MapInfoCoreFields_Init(MapInfoCoreFields * core);

/** Opens the map archive at a path and reads its MapInfo; true on success. */
bool MapInfo_ReadFromMap(const SSOPath288 * map_path, MapInfoObject * info);

/** Reads a whole MapInfo file and then the localized names; returns 0 or an error code. */
uint32_t MapInfo_Read(MapInfoObject * info, const PathView * path, ReaderSlot * archive);

/** Reads or writes the core fields for a file version and checks the integrity value; false on a bad value or a short file. `info` is not used. */
bool MapInfo_SerializeCoreFields(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfoCoreFields * core);

/** Reads or writes the lighting mode and the camera rectangle (version 33 and later). `info` is not used. */
bool MapInfo_SerializeLightingCamera(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfo_LightingCamera * block);

/** Reads or writes one player entry for a file version. `info` is not used. */
bool MapInfo_SerializePlayerEntry(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfoPlayerEntry * player);

/** Reads or writes the start locations, alliances and teams (version 7 and later). `info` is not used. */
bool MapInfo_SerializeVariantBlock(MapInfoObject * info, StreamContext * stream, uint32_t version, MapInfo_VariantBlock * block);

/** Fills player and team names from the map's localized strings. */
void MapInfo_SyncNames(MapInfoObject * info);

/** Editor: Writes a MapInfo file, always as version 39 (it also sets the version in `info`); returns 0 or an error code. */
uint32_t MapInfo_Write(MapInfoObject * info, const PathView * path);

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

/** Appends the name of a sub-archive for a tier and a type, with the locale and an optional four-character tag filled in. */
void PathRoot_BuildArchiveNameFromTemplate(SSOStringHeader * out, int32_t tier, int32_t type, const uint32_t * variant_tag);

/** Tries a list of codecs, keeps the smallest result and puts its codec byte in front; LZMA cannot be written. */
bool SComp_Compress(void * out, uint32_t * io_size, bool * out_needs_checksum, const void * in, uint32_t size, uint32_t codec_count, const uint8_t * codecs);

/** Unpacks a block: the first byte names the codec. A block of full size is copied as it is. */
bool SComp_Decompress(void * out, uint32_t * io_size, const void * in, uint32_t size);

/** Unpacks a sector of a file with block flag 0x100 (PKWARE implode): no codec byte, a sector of full size is copied. */
bool SComp_DecompressImplode(void * out, uint32_t * io_size, const void * in, uint32_t size);

/** Unpacks the sparse codec: runs of zeros and copied bytes, after a big-endian size. */
bool SComp_DecompressSparse(void * out, uint32_t * out_size, const uint8_t * in, uint32_t size);

/** Loads the name list of an archive from `(listfile)` and gives every name its file index; false if the archive has files without a name. */
bool SFile_AcquireNameList(ArchiveHandle * archive);

/** Closes an archive handle; the archive is freed when the last reference is gone. */
bool SFile_CloseArchive(uint64_t archive);

/** Closes a file opened in an archive or on disk; a null file is a success. */
bool SFile_CloseFile(void * file);

/** Opens the reserved user-data block for writing; in a folder or a view it creates the file `(user data)`. */
bool SFile_CreateArchiveUserData(uint64_t archive, uint32_t size, void ** out_file);

/** Creates an archive file on disk, writes the user-data block if asked, and returns the handle value. */
bool SFile_CreateArchiveByPath(const char * path, int32_t priority, uint32_t user_data_size, uint64_t * out_archive, const SFileCreateParams * params);

/** Creates a file in an archive (adds the name and a block entry) or on disk, and returns the open file. */
bool SFile_CreateFile(uint64_t archive, const char * name, uint32_t size, uint32_t flags, void ** out_file);

/** Next entry of a listing of a folder; reads a folder on disk when the queue of files is empty. */
int32_t SFileDirEnum_GetNext(SFileDirEnum * self, char * out_name, uint64_t out_size);

/** Decrypts whole 32-bit words in place; one to three bytes at the end stay as they are. */
void SFile_DecryptBlock(void * data, uint32_t size, uint32_t key);

/** Short form of the file search: says whether and in which archive a file exists. */
int32_t SFile_FindFile(uint64_t archive, const char * name, uint32_t flags, uint64_t * out_archive);

/** The file search across archives: in one archive, in every open archive, or in the archives after a given one. A file only counts if it has the required MD5 (zeros = any) and the required compressed size (-1 = any). */
int32_t SFile_FindFileEntry(uint64_t archive, const char * name, const uint8_t * required_md5, uint32_t flags, uint64_t * out_archive, ArchiveHandle ** out_handle, int32_t * file_index, char * out_path, int64_t required_compressed_size);

/** The search in one archive or folder: 0 = not found, 1 = in the archive, 2 = in the folder on disk, 3 = on disk instead of the archive, 4 = the entry is a delete marker. */
int32_t SFile_FindFileInArchive(ArchiveHandle * archive, const char * name, const uint64_t * name_hash, const uint8_t * required_md5, int32_t unused_index, int64_t required_compressed_size, char flags, SFileSearchResult * result);

/** Searches the classic hash table for a name with the locale and platform of the archive; returns the hash table index or -1. */
int32_t SFile_FindHashEntry(ArchiveHandle * archive, const char * name, bool allow_neutral);

/** Searches the HET table for a 64-bit name hash and confirms the hit with the rest of the hash in the BET table; returns the file index or -1. */
int32_t SFile_FindHetEntry(const SFileHetTable * het, const uint64_t * name_hash, const SFileBetTable * bet);

/** Writes `path`, or `path#view` for a view, into a buffer. */
bool SFile_GetArchiveName(uint64_t archive, char * out_name, uint32_t out_size);

/** Turns a handle value into the archive object; null if the handle is stale. */
ArchiveHandle * SFile_GetArchivePtr(uint64_t archive, bool add_reference);

/** Copies a file entry out of the block table, or puts it together from the bit fields of the BET table. */
SFileFileEntry * SFile_GetFileEntry(ArchiveHandle * archive, SFileFileEntry * out, uint32_t file_index);

/** Size of an open file, or -1. */
int64_t SFile_GetFileSize(void ** file);

/** Both stored name hashes as one 64-bit value: hash A low, hash B high. */
uint64_t SFile_HashName(const char * name);

/** 64-bit name hash of the HET and BET tables: the name in lower case with backslashes, then Jenkins lookup3 (hashlittle2) with the start values 1 and 2. */
uint64_t SFile_HashName64(const char * name);

/** Classic name hash. `type`: 0 = position in the hash table, 1 and 2 = the two stored hashes, 3 = key. */
uint32_t SFile_HashString(const char * name, int32_t type);

/** Tells a packed archive (1) from a folder opened as an archive (0). Always returns true. */
bool SFile_IsArchiveMPQ(uint64_t archive, bool * out_is_mpq);

/** Lists all open archives in search order: descending handle value, that is by priority, then the one opened later. */
int64_t SFile_ListArchives(uint64_t * out_archives, int64_t max_count);

/** Reads the file `(attributes)` and copies CRC32, time, MD5 and delta bits into the file entries. A missing file is a success. */
bool SFile_LoadAttributes(ArchiveHandle * archive);

/** Loads HET and BET, or the hash, block and extended block tables, and then the attributes. */
bool SFile_LoadTables(ArchiveHandle * archive);

/** Checks one chunk against its digest; the last chunk of a file may be shorter. */
bool MD5VerifyData_ValidateBlock(MD5VerifyData * self, const void * data, int32_t chunk, uint32_t size, bool * out_repaired);

/** Checks several whole chunks against their digests. */
bool MD5VerifyData_ValidateBlocks(MD5VerifyData * self, const void * data, int64_t offset, int64_t size);

/** Checks a finished read against the raw chunk digests; reads the digests on first use from behind the stored file. */
bool MD5VerifyData_ValidateRead(MD5VerifyData * self, int32_t read_kind, int64_t offset);

/** Next entry of a plain listing of a packed archive, taken from the archive's name list, not from the hash table. */
int32_t SFileMpqEnum_GetNext(SFileMpqEnum * self, char * out_name, uint64_t out_size);

/** Next entry of a sorted listing of a packed archive, from the enumerator's own sorted copy of the name list. */
int32_t SFileMpqSortedEnum_GetNext(SFileMpqSortedEnum * self, char * out_name, uint64_t out_size);

/** Looks up every name of `(listfile)` in the classic hash table and notes whether all entries got a name. */
void SFile_MatchNamesToEntries(ArchiveHandle * archive);

/** MD5 of a buffer, used for the header, the tables and the raw chunks. */
uint8_t * SFile_Md5(uint8_t * out_md5, const void * data, uint32_t size);

/** Opens an MPQ file, or a folder as an archive, from disk; returns an archive handle value. */
bool SFile_OpenArchive(const char * path, int32_t priority, uint32_t flags, uint64_t * out_archive);

/** Creates and starts a file listing: plain (112 bytes) or sorted (144 bytes) for a packed archive, 128 bytes for a folder. */
bool SFile_OpenArchiveEnumerator(uint64_t archive, const char * sub_path, uint32_t flags, void ** out_enumerator);

/** Opens the user-data block of a packed archive as a file; in a folder or a view it opens the file `(user data)`. */
bool SFile_OpenArchiveUserData(uint64_t archive, void ** out_file);

/** Opens a view of a folder inside an open archive; the view shares the parent's file and header. */
bool SFile_OpenArchiveView(uint64_t parent_archive, const char * sub_path, int32_t priority, uint64_t * out_archive);

/** Header search: steps through the file in 512-byte steps, skips a user-data block, checks the version 3 header digest, copies the header and, if asked, loads the tables. */
bool SFile_OpenArchiveBody(ArchiveHandle * archive, uint32_t flags, uint64_t * out_archive);

/** Builds the open file for an entry; adds the check of the raw chunk digests when the archive has them. */
void SFile_OpenArchivedFile(const char * name, uint64_t archive, ArchiveHandle * archive_ptr, const SFileFileEntry * entry, int32_t file_index, uint32_t flags, void ** out_file);

/** Opens a file by name; short form without conditions. */
int32_t SFile_OpenFile(uint64_t archive, const char * name, uint32_t flags, void ** out_file);

/** Finds a file and opens it: 1 = in an archive, 2 = on disk, 0 = failed. */
int32_t SFile_OpenFileEx(uint64_t archive, const char * name, const uint8_t * required_md5, uint32_t flags, void ** out_file, int32_t * file_index, int64_t required_compressed_size);

/** Splits the text of `(listfile)` into lines. CR, LF and CR LF end a line; a last line without an end is lost. */
void SFile_ParseNameList(SFileNameList * list, char * text, int64_t size);

/** Copies a bit field to whole bytes; the lowest bit comes first. Bytes of the output beyond the field are not touched. */
void SFile_ReadBits(const SFileBitArray * array, uint32_t bit_offset, uint32_t bit_count, void * out, uint32_t out_size);

/** Reads a stored table and compares its MD5, as stored in the file; without a raw chunk size nothing is compared. */
bool SFile_ReadChecked(ArchiveHandle * archive, void * out, int64_t offset, uint32_t size, const uint8_t * md5);

/** Reads the hash or block table: checks the digest, decrypts, and unpacks if the stored size differs from the real size. */
bool SFile_ReadEncryptedTable(ArchiveHandle * archive, void * out, void * scratch, uint32_t stored_size, uint32_t size, int64_t offset, uint32_t key, const uint8_t * md5);

/** Reads from the current position of an open file and moves it; sets error 38 at the end of the file. */
bool SFile_ReadFile(void ** file, void * buffer, uint32_t size, uint32_t * out_read);

/** Reads raw bytes of the archive file at a position; used by the header search. No table, key or codec is involved. */
bool SFile_ReadStream(void ** stream, void * buffer, int64_t offset, uint32_t size, uint32_t * out_read);

/** Takes a free slot of the 1024-entry handle table and makes the handle value from slot, serial number and priority. */
bool SFile_RegisterArchive(void * handle_table, ArchiveHandle * archive, int32_t * out_slot);

/** Prepares reading of a compressed file: sector size, file key, codec, and a one-sector table for a single-unit file. */
SectorReadHandler * SectorReadHandler_Ctor(SectorReadHandler * self, void ** file, uint32_t * sector_table, bool allocate_table);

/** Sector function with checksums: decrypts, compares the checksum, then unpacks; a stored checksum of 0 means none. */
bool SectorReadHandler_DecryptCheckedSector(SectorReadHandler * self, void * stored, void * out, uint32_t stored_size, uint32_t size, uint32_t sector);

/** Sector function without checksums: decrypts a sector with the file key plus its number, then unpacks it. */
bool SectorReadHandler_DecryptSector(SectorReadHandler * self, void * stored, void * out, uint32_t stored_size, uint32_t size, uint32_t sector);

/** Reads and unpacks the sector checksums if the sector table has room for one more offset; true if there are none. */
bool SectorReadHandler_InitChecksumTable(SectorReadHandler * self);

/** Reads the sector offset table, decrypts it with the file key minus 1 and checks that the offsets rise and stay inside the stored file. */
bool SectorReadHandler_InitSectorTable(SectorReadHandler * self);

/** Reads any range of the unpacked file; whole sectors go straight to the buffer, the rest through a one-sector cache. */
bool SectorReadHandler_ReadData(SectorReadHandler * self, void * out, int64_t offset, const uint32_t * size);

/** Reads whole sectors in one piece to the end of the buffer and unpacks them one by one to its start. */
bool SectorReadHandler_ReadSectors(SectorReadHandler * self, void * out, const SFileSectorRange * range);

/** Moves the position of an open file: method 0 from the start, 1 from the position, 2 from the end; returns the new position. */
int64_t SFile_SetFilePointer(void ** file, int64_t distance, int32_t method);

/** Checks magic, header size per version and the order of the tables; turns version 2 into 1 and fills in the table sizes for versions 0 and 1. */
bool SFile_ValidateArchiveHeader(ArchiveHandle * archive, int64_t max_offset);

/** Writes the file `(attributes)`, version 100, with the parts that at least one file uses. */
bool SFile_WriteAttributes(ArchiveHandle * archive, bool ok_so_far);

/** Writes the BET table: header, flag list, entries, name hashes; then packed, encrypted and followed by its chunk digests. */
bool SFile_WriteBetTable(ArchiveHandle * archive);

/** Writes the HET table: header, name hash array, file index array; then as for the BET table. */
bool SFile_WriteHetTable(ArchiveHandle * archive);

/** Closes the reader in a slot and opens a new one: an NGDP reader if the path is in the content index, otherwise an MPQ / folder reader. */
int32_t ArchiveManager_OpenReader(ReaderSlot * slot, PathView * path, const int32_t * flags, int32_t priority, ReaderSlot * parent);

/** Search order of two readers: higher priority first, then the one opened later. */
int32_t ArchiveReader_SortCompare(const ArchiveReader * a, const ArchiveReader * b);

/** Copies the full name of the open file into a path string and normalizes it. Nothing is closed. */
SSOPath288 * CFileHandleMPQDir_GetNormalizedPath(CFileHandleMPQDir * self, SSOPath288 * out);

/** Returns the slot of the reader that the file came from, or null for a loose file. */
ReaderSlot * CFileHandleMPQDir_GetOwnerSlot(CFileHandleMPQDir * self);

/** Returns the writable flag of the handle. */
bool CFileHandleMPQDir_IsWritable(CFileHandleMPQDir * self);

/** Opens the file through Storm for reading, or creates it (with its folders on disk) for writing. */
int32_t CFileHandleMPQDir_Open(CFileHandleMPQDir * self, ReaderSlot * reader);

/** Read method of the MPQ / folder handle; only the low 32 bits of the size are used. */
bool CFileHandleMPQDir_Read(CFileHandleMPQDir * self, uint8_t * dest, uint64_t * io_size, uint8_t flags, SSOStringHeader * log_str, SSOStringHeader * err_str);

/** Sets the absolute position; 0 or an error code. There is no origin argument. */
int32_t CFileHandleMPQDir_Seek(CFileHandleMPQDir * self, uint64_t pos);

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

/** Opens a file by path, in one reader or in all archives, and creates the NGDP or the MPQ / folder file handle. */
int32_t CFile_Open(VFSCFileHandleBase ** out_handle, PathView * path, const CFileOpenFlags * flags, ReaderSlot * reader);

/** Reads from the current position; on a failure builds the error text and records it. */
int32_t CFile_Read(VFSCFileHandleBase ** file, void * buffer, uint64_t * io_size, uint32_t flags);

/** Opens a file, reads all of it into a buffer and closes it. */
int32_t CFile_ReadAll(PathView * path, DynBuffer * out, const CFileOpenFlags * flags, ReaderSlot * reader);

/** Storm's half of the lookup: the MPQ or folder reader that holds the file. */
bool Vfs_FindArchiveForPath(ReaderSlot ** out_slot, PathView * path, CFileOpenFlags open_flags);

/** The lookup across all archives: asks Storm and the content index, and takes the hit that sorts first. */
bool Vfs_LookupReaderByPath(ReaderSlot ** out_slot, NGDPMndxContentRef * out_content, PathView * path, CFileOpenFlags open_flags);

int32_t MPQDirReader_AddFileFromCFile(MPQDirReader * this_, const char ** name, VFSCFileHandleBase ** cfile, int64_t unused, uint8_t extra_flags);

/** Says whether this archive or folder holds a file. */
bool MPQDirReader_FindFile(MPQDirReader * self, const MndxPathRange * path);

/** Opens the archive of a reader through Storm: create, view inside the parent, or open from disk; then sets `is_mpq`. */
int32_t MPQDirReader_Open(MPQDirReader * self, uint32_t user_data_size);

/** Turns a Storm error into the result code that file and archive calls return, e.g. 2 and 111 to 537067531 (not found), 108 (no archive header) to 537067538. */
int32_t Vfs_MapStormErrorToResult(int32_t storm_error);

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

/** Says whether a file can be opened, with an optional cache: 0 no, 1 yes, 2 found without a reader, 3 indexed but its data is not local. */
int32_t Vfs_ResolveFileWithCache(PathView * path, const uint32_t * flags, ReaderSlot * reader, bool use_cache);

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
