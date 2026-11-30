// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
#pragma once
#include <cstddef>
#include <cstdint>

namespace sc2 {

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

#pragma pack(pop)

}  // namespace sc2
