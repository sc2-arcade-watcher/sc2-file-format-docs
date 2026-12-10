// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
#pragma once
#include <cstddef>
#include <cstdint>

namespace sc2 {

struct NGDPVersionHandle;
struct VFSArchiveReadervtbl;
struct VFSCFileHandleMPQDirvtbl;
struct VFSCFileHandleNGDPvtbl;
struct RTL_CRITICAL_SECTION_DEBUG;
struct ArchiveDatabase;
struct ArchiveSubSlot;
struct ReaderSlot;
struct ModArchiveHandle;
struct CDependencyManager;
struct PathMeta16;
struct SSOString260;
struct CFileHandleBase;
struct CFrameCurveSample;
struct RTL_CRITICAL_SECTION_2;
struct DynArray;
struct Grid2D;
struct SSOString40;
struct SSOString8;
struct SSOString80;
struct CTerrain3;
struct CUIEditorLayer;
struct SSOString16;
struct CVariable;
struct CVariableT_string;
struct Cache_Handle;
struct CampaignMapEntry;
struct DepEntryBase;
struct DepExpansionUnloadEntry;
struct DepLoadEntry;
struct DepNGDPEntry;
struct DependencyEntry;
struct DescNode;
struct DescPropEntry;
struct SSOString256;
struct DocHeaderDep;
struct SSOString24;
struct DocHeaderLocale;
struct DocumentHeader;
struct LocaleString;
struct SSOString300;
struct DocumentInfo;
struct DynBuffer;
struct EraEntry;
struct ExpansionBaseMod;
struct FMOD_REVERB_PROPERTIES;
struct BlteChunkEntry;
struct BlteHeader;
struct EncodingCEKeyEntryHead;
struct EncodingEKeySpecEntry;
struct EncodingHeader;
struct EncodingPageIndexEntry;
struct MndxHeader;
struct MndxMarEntry;
struct GFX_ShaderCacheHeader;
struct GFX_ShaderCacheIndexRec;
struct GameEditorCommand;
struct LaunchCtx;
struct LauncherLocaleResult;
struct LocaleModEntry;
struct MapInfoPlayerEntry;
struct ModDescriptor;
struct MultiModEntry;
struct NGDPBuildConfigData;
struct SSOString32;
struct NGDPCdnConfig;
struct SSOPath288;
struct NGDPDownloadRequest;
struct NGDPCoordGlobals;
struct NGDPInitGlobals;
struct MarBaseValue;
struct NGDPMarBaseValueArray;
struct NGDPMarDwordArray;
struct NGDPMarBitEntryArray;
struct NGDPMarByteArray;
struct MarConfig;
struct NGDPMarHashArray;
struct NGDPMarMapView;
struct NGDPMarSparseArray;
struct NGDPMarPathFragTable;
struct MarDatabase;
struct MarHashEntry;
struct MarSearchHistory;
struct NGDPMndxContentRef;
struct MndxRecord;
struct NGDPVersionEntry;
struct NamedSharedMem;
struct PathRoot;
struct PlacedObjCmd;
struct PointEntityCmd;
struct ProductEntry;
struct ReverbSlot;
struct ArchiveHandle;
struct StrView;
struct SubArchiveNode;
struct TerrainPatchCell;
struct TerrainVertex;
struct TerrainZone;
struct TextMarkupConstant;
struct TextTagAttr;
struct ArchiveReader;
struct CFileHandleMPQDir;
struct CFileHandleNGDP;
struct MPQDirReader;
struct NGDPEntry;
struct VersionInfo;
struct XmlEntityPair;
struct t3CellFlagsHeader;
struct t3FluffDoodadEntry;
struct t3HardTileGroup;
struct t3HardTileTileEntry;
struct t3HeightMap;
struct t3HeightMapCell;
struct t3HeightMapHeader;
struct t3SyncCliffLevelGrid;
struct t3SyncCliffLevelState;
struct t3SyncTextureInfoCell;
struct t3SyncTextureInfoState;
struct t3VertColArray;
struct t3VertColEntry;
struct t3VertColHeader;
struct t3WaterHeader;
struct t3WaterWaveRecord;
struct Key24;
struct EncodingCEEntry;
struct EncodingEEntry;

#pragma pack(push, 1)

// domain: engine
struct PathMeta16 {  // 16 bytes (0x10)
    uint32_t len;
    uint32_t dirEnd;
    uint32_t fileStart;
    uint32_t extStart;
};
static_assert(sizeof(PathMeta16) == 16, "PathMeta16");
static_assert(offsetof(PathMeta16, len) == 0x0, "PathMeta16.len");
static_assert(offsetof(PathMeta16, dirEnd) == 0x4, "PathMeta16.dirEnd");
static_assert(offsetof(PathMeta16, fileStart) == 0x8, "PathMeta16.fileStart");
static_assert(offsetof(PathMeta16, extStart) == 0xC, "PathMeta16.extStart");

// domain: platform
typedef int32_t LONG;

// domain: platform
typedef uint64_t ULONG_PTR;

// domain: platform
struct RTL_CRITICAL_SECTION_2 {  // 40 bytes (0x28)
    uint8_t DebugInfo[8];  // PRTL_CRITICAL_SECTION_DEBUG
    LONG LockCount;
    LONG RecursionCount;
    uint8_t OwningThread[8];  // HANDLE
    uint8_t LockSemaphore[8];  // HANDLE
    ULONG_PTR SpinCount;
};
static_assert(sizeof(RTL_CRITICAL_SECTION_2) == 40, "RTL_CRITICAL_SECTION_2");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, DebugInfo) == 0x0, "RTL_CRITICAL_SECTION_2.DebugInfo");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, LockCount) == 0x8, "RTL_CRITICAL_SECTION_2.LockCount");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, RecursionCount) == 0xC, "RTL_CRITICAL_SECTION_2.RecursionCount");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, OwningThread) == 0x10, "RTL_CRITICAL_SECTION_2.OwningThread");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, LockSemaphore) == 0x18, "RTL_CRITICAL_SECTION_2.LockSemaphore");
static_assert(offsetof(RTL_CRITICAL_SECTION_2, SpinCount) == 0x20, "RTL_CRITICAL_SECTION_2.SpinCount");

// domain: platform
typedef RTL_CRITICAL_SECTION_2 RTL_CRITICAL_SECTION;

// domain: platform
typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;

// domain: unknown
struct DynArray {  // 24 bytes (0x18)
    uint32_t count;
    uint32_t _pad_4;
    uint32_t capacity;
    uint32_t grow_factor;
    void * data;
};
static_assert(sizeof(DynArray) == 24, "DynArray");
static_assert(offsetof(DynArray, count) == 0x0, "DynArray.count");
static_assert(offsetof(DynArray, _pad_4) == 0x4, "DynArray._pad_4");
static_assert(offsetof(DynArray, capacity) == 0x8, "DynArray.capacity");
static_assert(offsetof(DynArray, grow_factor) == 0xC, "DynArray.grow_factor");
static_assert(offsetof(DynArray, data) == 0x10, "DynArray.data");

// domain: engine
struct SSOString40 {  // 48 bytes (0x30)
    uint32_t size_x4;
    uint32_t cap_flags;
    char data[40];
};
static_assert(sizeof(SSOString40) == 48, "SSOString40");
static_assert(offsetof(SSOString40, size_x4) == 0x0, "SSOString40.size_x4");
static_assert(offsetof(SSOString40, cap_flags) == 0x4, "SSOString40.cap_flags");
static_assert(offsetof(SSOString40, data) == 0x8, "SSOString40.data");

// domain: engine
struct SSOString80 {  // 88 bytes (0x58)
    uint32_t size_x4;
    uint32_t cap_flags;
    char data[80];
};
static_assert(sizeof(SSOString80) == 88, "SSOString80");
static_assert(offsetof(SSOString80, size_x4) == 0x0, "SSOString80.size_x4");
static_assert(offsetof(SSOString80, cap_flags) == 0x4, "SSOString80.cap_flags");
static_assert(offsetof(SSOString80, data) == 0x8, "SSOString80.data");

// domain: engine
struct SSOString300 {  // 312 bytes (0x138)
    uint32_t size_x4;
    uint32_t cap_flags;
    char data[304];
};
static_assert(sizeof(SSOString300) == 312, "SSOString300");
static_assert(offsetof(SSOString300, size_x4) == 0x0, "SSOString300.size_x4");
static_assert(offsetof(SSOString300, cap_flags) == 0x4, "SSOString300.cap_flags");
static_assert(offsetof(SSOString300, data) == 0x8, "SSOString300.data");

// domain: content
struct NGDPMarBaseValueArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    MarBaseValue * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(NGDPMarBaseValueArray) == 48, "NGDPMarBaseValueArray");
static_assert(offsetof(NGDPMarBaseValueArray, owned_buf) == 0x0, "NGDPMarBaseValueArray.owned_buf");
static_assert(offsetof(NGDPMarBaseValueArray, owned_aux) == 0x8, "NGDPMarBaseValueArray.owned_aux");
static_assert(offsetof(NGDPMarBaseValueArray, data) == 0x10, "NGDPMarBaseValueArray.data");
static_assert(offsetof(NGDPMarBaseValueArray, count) == 0x18, "NGDPMarBaseValueArray.count");
static_assert(offsetof(NGDPMarBaseValueArray, capacity) == 0x20, "NGDPMarBaseValueArray.capacity");
static_assert(offsetof(NGDPMarBaseValueArray, borrowed) == 0x28, "NGDPMarBaseValueArray.borrowed");
static_assert(offsetof(NGDPMarBaseValueArray, _pad_29) == 0x29, "NGDPMarBaseValueArray._pad_29");

// domain: content
struct NGDPMarDwordArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    uint32_t * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(NGDPMarDwordArray) == 48, "NGDPMarDwordArray");
static_assert(offsetof(NGDPMarDwordArray, owned_buf) == 0x0, "NGDPMarDwordArray.owned_buf");
static_assert(offsetof(NGDPMarDwordArray, owned_aux) == 0x8, "NGDPMarDwordArray.owned_aux");
static_assert(offsetof(NGDPMarDwordArray, data) == 0x10, "NGDPMarDwordArray.data");
static_assert(offsetof(NGDPMarDwordArray, count) == 0x18, "NGDPMarDwordArray.count");
static_assert(offsetof(NGDPMarDwordArray, capacity) == 0x20, "NGDPMarDwordArray.capacity");
static_assert(offsetof(NGDPMarDwordArray, borrowed) == 0x28, "NGDPMarDwordArray.borrowed");
static_assert(offsetof(NGDPMarDwordArray, _pad_29) == 0x29, "NGDPMarDwordArray._pad_29");

// domain: content
struct NGDPMarBitEntryArray {  // 72 bytes (0x48)
    NGDPMarDwordArray data;
    uint64_t bits_per_entry;
    uint32_t mask;
    uint32_t _pad_3C;
    uint64_t entry_count;
};
static_assert(sizeof(NGDPMarBitEntryArray) == 72, "NGDPMarBitEntryArray");
static_assert(offsetof(NGDPMarBitEntryArray, data) == 0x0, "NGDPMarBitEntryArray.data");
static_assert(offsetof(NGDPMarBitEntryArray, bits_per_entry) == 0x30, "NGDPMarBitEntryArray.bits_per_entry");
static_assert(offsetof(NGDPMarBitEntryArray, mask) == 0x38, "NGDPMarBitEntryArray.mask");
static_assert(offsetof(NGDPMarBitEntryArray, _pad_3C) == 0x3C, "NGDPMarBitEntryArray._pad_3C");
static_assert(offsetof(NGDPMarBitEntryArray, entry_count) == 0x40, "NGDPMarBitEntryArray.entry_count");

// domain: content
struct NGDPMarByteArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    uint8_t * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(NGDPMarByteArray) == 48, "NGDPMarByteArray");
static_assert(offsetof(NGDPMarByteArray, owned_buf) == 0x0, "NGDPMarByteArray.owned_buf");
static_assert(offsetof(NGDPMarByteArray, owned_aux) == 0x8, "NGDPMarByteArray.owned_aux");
static_assert(offsetof(NGDPMarByteArray, data) == 0x10, "NGDPMarByteArray.data");
static_assert(offsetof(NGDPMarByteArray, count) == 0x18, "NGDPMarByteArray.count");
static_assert(offsetof(NGDPMarByteArray, capacity) == 0x20, "NGDPMarByteArray.capacity");
static_assert(offsetof(NGDPMarByteArray, borrowed) == 0x28, "NGDPMarByteArray.borrowed");
static_assert(offsetof(NGDPMarByteArray, _pad_29) == 0x29, "NGDPMarByteArray._pad_29");

// domain: content
struct NGDPMarHashArray {  // 48 bytes (0x30)
    void * owned_buf;
    void * owned_aux;
    MarHashEntry * data;
    uint64_t count;
    uint64_t capacity;
    uint8_t borrowed;
    uint8_t _pad_29[7];
};
static_assert(sizeof(NGDPMarHashArray) == 48, "NGDPMarHashArray");
static_assert(offsetof(NGDPMarHashArray, owned_buf) == 0x0, "NGDPMarHashArray.owned_buf");
static_assert(offsetof(NGDPMarHashArray, owned_aux) == 0x8, "NGDPMarHashArray.owned_aux");
static_assert(offsetof(NGDPMarHashArray, data) == 0x10, "NGDPMarHashArray.data");
static_assert(offsetof(NGDPMarHashArray, count) == 0x18, "NGDPMarHashArray.count");
static_assert(offsetof(NGDPMarHashArray, capacity) == 0x20, "NGDPMarHashArray.capacity");
static_assert(offsetof(NGDPMarHashArray, borrowed) == 0x28, "NGDPMarHashArray.borrowed");
static_assert(offsetof(NGDPMarHashArray, _pad_29) == 0x29, "NGDPMarHashArray._pad_29");

// domain: content
struct NGDPMarMapView {  // 48 bytes (0x30)
    const uint8_t * cursor;
    void * mapped_view;
    uint64_t remaining;
    uint64_t field_18;
    void * mapping_handle;
    void * file_handle;
};
static_assert(sizeof(NGDPMarMapView) == 48, "NGDPMarMapView");
static_assert(offsetof(NGDPMarMapView, cursor) == 0x0, "NGDPMarMapView.cursor");
static_assert(offsetof(NGDPMarMapView, mapped_view) == 0x8, "NGDPMarMapView.mapped_view");
static_assert(offsetof(NGDPMarMapView, remaining) == 0x10, "NGDPMarMapView.remaining");
static_assert(offsetof(NGDPMarMapView, field_18) == 0x18, "NGDPMarMapView.field_18");
static_assert(offsetof(NGDPMarMapView, mapping_handle) == 0x20, "NGDPMarMapView.mapping_handle");
static_assert(offsetof(NGDPMarMapView, file_handle) == 0x28, "NGDPMarMapView.file_handle");

// domain: content
struct NGDPMarSparseArray {  // 208 bytes (0xD0)
    NGDPMarDwordArray item_bits;
    uint64_t total_count;
    uint64_t valid_count;
    NGDPMarBaseValueArray base_values;
    NGDPMarDwordArray select_index0;
    NGDPMarDwordArray select_index1;
};
static_assert(sizeof(NGDPMarSparseArray) == 208, "NGDPMarSparseArray");
static_assert(offsetof(NGDPMarSparseArray, item_bits) == 0x0, "NGDPMarSparseArray.item_bits");
static_assert(offsetof(NGDPMarSparseArray, total_count) == 0x30, "NGDPMarSparseArray.total_count");
static_assert(offsetof(NGDPMarSparseArray, valid_count) == 0x38, "NGDPMarSparseArray.valid_count");
static_assert(offsetof(NGDPMarSparseArray, base_values) == 0x40, "NGDPMarSparseArray.base_values");
static_assert(offsetof(NGDPMarSparseArray, select_index0) == 0x70, "NGDPMarSparseArray.select_index0");
static_assert(offsetof(NGDPMarSparseArray, select_index1) == 0xA0, "NGDPMarSparseArray.select_index1");

// domain: content
struct NGDPMarPathFragTable {  // 256 bytes (0x100)
    NGDPMarByteArray fragments;
    NGDPMarSparseArray path_marks;
};
static_assert(sizeof(NGDPMarPathFragTable) == 256, "NGDPMarPathFragTable");
static_assert(offsetof(NGDPMarPathFragTable, fragments) == 0x0, "NGDPMarPathFragTable.fragments");
static_assert(offsetof(NGDPMarPathFragTable, path_marks) == 0x30, "NGDPMarPathFragTable.path_marks");

#pragma pack(pop)

}  // namespace sc2
