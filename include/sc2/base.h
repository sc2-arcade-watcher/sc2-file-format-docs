// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
#pragma once
#include <cstddef>
#include <cstdint>

namespace sc2 {

struct CTerrain3HeightMap;
struct FilesystemDirWatcher;
struct GFX_ShaderCache;
struct GameSummaryContext;
struct TaggedListHead;
struct VFSArchiveReadervtbl;
struct VFSCFileHandleBase;
struct VFSCFileHandleMPQDirvtbl;
struct VFSCFileHandleNGDPvtbl;
struct VFSNGDPPackageRef;
struct VFSNGDPReadArg8;
struct VFSStreamReader;
struct RTL_CRITICAL_SECTION_DEBUG;
struct tactAccessComponent;
struct tactArchiveComponent;
struct tactBlteLz4HcStream;
struct tactBlteStore;
struct tactConfigValidator;
struct tactDownloadComponent;
struct tactIEKeyFilter;
struct tactIQueryHandler;
struct tactKeyRing;
struct tactKeyService;
struct tactLz4HcState;
struct tactLz4Stream;
struct tactLz4StreamDecode;
struct tactRequestContext;
struct tactStorageComponent;
struct tactStreamingComponent;
struct ArchiveDatabase;
struct ArchiveSubSlot;
struct ReaderSlot;
struct ModArchiveHandle;
struct BSNResultMapVector;
struct ResultMap;
struct ResultInstance;
struct GameResultHolder;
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
struct CapabilityEntry;
struct SSOPath288;
struct ComponentEntry;
struct ComponentEntryArray;
struct ComponentListXmlHandler;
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
struct DocumentBuildId;
struct DocumentBuildIdV1;
struct DocumentHeader;
struct SSOString300;
struct DocumentInfo;
struct DynBuffer;
struct EraEntry;
struct ExpansionBaseMod;
struct FMOD_REVERB_PROPERTIES;
struct FileDescRegistryEntry;
struct BlteChunkEntry;
struct BlteHeader;
struct LocalHeader;
struct EncodingCEKeyEntryHead;
struct EncodingEKeySpecEntry;
struct EncodingHeader;
struct EncodingPageIndexEntry;
struct MndxHeaderV1;
struct MndxHeader;
struct MndxMarEntry;
struct MPQAttributesHeader;
struct MPQBetHeader;
struct MPQBlockEntry;
struct MPQExtTableHeader;
struct MPQHashEntry;
struct MPQHeader;
struct MPQHeaderV4;
struct MPQHetHeader;
struct MPQUserDataHeader;
struct PaintedLayerHeader;
struct ZpmC_Header;
struct t3FluffDoodadHeader;
struct t3HardTileHeader;
struct t3TextureMasksHeader;
struct HuffmanTable;
struct ShaderArenaBlock;
struct GFX_ShaderCacheHeader;
struct GFX_ShaderCacheIndexRec;
struct ShaderCacheKey;
struct ShaderCode;
struct ShaderCodeTables;
struct ScenePresentFields;
struct GalaxyNativeEntry;
struct ReverbSlotWire;
struct GameEditorCommand;
struct SlotNode;
struct GameEditorShm;
struct Md5Context;
struct LaunchCtx;
struct LauncherIPC_SharedMemHeader;
struct LauncherIPC_Payload;
struct LauncherLocaleResult;
struct LocaleModEntry;
struct MapInfoCoreFields;
struct MapInfo_LightingCamera;
struct VarArray32;
struct VarBitSet;
struct MapInfoObject;
struct MapDocument;
struct MapInfoPlayerEntry;
struct MapInfoTagEntry;
struct MapInfoTeamEntry;
struct MapInfo_VariantBlock;
struct ModDescriptor;
struct MultiModEntry;
struct NGDPBuildConfigData;
struct SSOString32;
struct NGDPCdnConfig;
struct NGDPDownloadRequest;
struct NGDPCoordGlobals;
struct NGDPInitGlobals;
struct MarBaseValue;
struct MarBaseValueArray;
struct MarDwordArray;
struct MarBitEntryArray;
struct MarByteArray;
struct MarCharVec;
struct MarConfig;
struct MarHashArray;
struct MarMapView;
struct MarSparseArray;
struct MarPathFragTable;
struct MarDatabase;
struct MarDbPtr;
struct MarHashEntry;
struct MarPathStopVec;
struct MarSearchHistory;
struct MarSearchState;
struct MarSearcher;
struct NGDPMndxContentRef;
struct MndxMar;
struct MndxPathRange;
struct MndxRecord;
struct MndxRoot;
struct PathStr288;
struct MndxFolderIterator;
struct MndxPackageIterator;
struct MndxSearcherLease;
struct NGDPVersionEntry;
struct NGDPVersionHandle;
struct NGDPVersionHandleVtbl;
struct NamedSharedMem;
struct PathRoot;
struct UnitStatusValues;
struct SlowOpBucket;
struct TelemetryMetricSlot;
struct TelemetryContext;
struct PlacedObjCmd;
struct PointEntityCmd;
struct ProductEntry;
struct RTL_SRWLOCK_2;
struct ReverbSlot;
struct ArchiveHandle;
struct SFileBetTable;
struct SFileBitArray;
struct SFileCreateParams;
struct SFileDirEnum;
struct SFileFileEntry;
struct SFileHetTable;
struct MD5VerifyData;
struct SFileMpqEnum;
struct SFileMpqSortedEnum;
struct SFileNameList;
struct SFileSearchResult;
struct SFileSectorRange;
struct SectorReadHandler;
struct Sha256Ctx;
struct SSOStringHeader;
struct SSOStringN;
struct StrView;
struct StreamContext;
struct SubArchiveNode;
struct TerrainLayers;
struct TerrainLayerMask;
struct PaintedLayerLookupEntry;
struct TerrainPatchCell;
struct TerrainVertex;
struct TerrainZone;
struct TextMarkupConstant;
struct TextMarkupSink;
struct TextTagAttr;
struct ThreadStartDesc;
struct ArchiveReader;
struct CFileHandleMPQDir;
struct CFileHandleNGDP;
struct MPQDirReader;
struct NGDPEntry;
struct PathEntry312;
struct PathEntryArray;
struct PathView;
struct VersionFileData;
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
struct t3SyncHeightMapByteGrid;
struct t3SyncHeightMapGrid;
struct t3SyncHeightMapState;
struct t3SyncTextureInfoCell;
struct t3SyncTextureInfoState;
struct BlockTextureSetsEntry;
struct t3CliffCell;
struct t3CliffDoodad;
struct t3CliffSet;
struct t3HeightMapDesc;
struct t3TerrainTileSet;
struct t3Ramp;
struct t3TerrainXmlHandler;
struct t3TextureMasksDescriptor;
struct t3VertColArray;
struct t3VertColEntry;
struct t3VertColHeader;
struct t3WaterHeader;
struct t3WaterWaveRecord;
struct Arc4State;
struct ArmadilloKey;
struct BlteChunkRec;
struct BlteCodec;
struct BlteCodecEncoder;
struct BlteCryptState;
struct BlteEncoderChunk;
struct BlteEncoderFrame;
struct BlteEncrypted;
struct BlteFrame;
struct BlteStoreEncoder;
struct Key24;
struct BuildConfig;
struct CdnConfig;
struct BlteCryptEncoderState;
union BlteDecoderInner;
struct BlteDecoder;
union BlteEncoderInner;
struct BlteEncoder;
struct EncodingCEEntry;
struct EncodingCKeyHint;
struct EncodingEEntry;
struct EncodingHandler;
struct TactQueryState;
struct EncodingFileState;
struct EncodingFileWriteState;
struct EncodingHandlerImpl;
struct EncodingFileReadState;
struct EncodingHandlerParams;
struct EncodingHandlerVtbl;
struct EncodingInfo;
struct EncodingOverride;
struct EncodingReadSlot;
struct EncodingTable;
struct EncodingTableRef;
struct TactFormatContext;
struct Key24Vec;
struct ByteSlice;
struct TactNamedSlice;
struct PatchConfig;
struct PatchConfigEntry;
struct PatchConfigEntryList;
struct PatchConfigEntryNode;
struct PatchConfigRecord;
struct TactQueryResult;
struct TactQueryStateVtbl;
struct TactRequestDesc;
struct TactSpan;
struct TactSrwLockGuard;
struct TactString;
struct U64Vec;

#pragma pack(push, 1)

// domain: battlenet
struct BSNResultMapVector {  // 24 bytes (0x18)
    void * data;
    uint64_t count;
    uint64_t capacity;
};
static_assert(sizeof(BSNResultMapVector) == 24, "BSNResultMapVector");
static_assert(offsetof(BSNResultMapVector, data) == 0x0, "BSNResultMapVector.data");
static_assert(offsetof(BSNResultMapVector, count) == 0x8, "BSNResultMapVector.count");
static_assert(offsetof(BSNResultMapVector, capacity) == 0x10, "BSNResultMapVector.capacity");

// domain: engine
struct PathMeta16 {  // 16 bytes (0x10)
    uint32_t len;
    int32_t root_end;
    int32_t file_start;
    int32_t ext_start;
};
static_assert(sizeof(PathMeta16) == 16, "PathMeta16");
static_assert(offsetof(PathMeta16, len) == 0x0, "PathMeta16.len");
static_assert(offsetof(PathMeta16, root_end) == 0x4, "PathMeta16.root_end");
static_assert(offsetof(PathMeta16, file_start) == 0x8, "PathMeta16.file_start");
static_assert(offsetof(PathMeta16, ext_start) == 0xC, "PathMeta16.ext_start");

// domain: engine
struct SSOString260 {  // 272 bytes (0x110)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x410 (capacity 260), or 0x411 when growth to the heap is allowed
    char data[264];
};
static_assert(sizeof(SSOString260) == 272, "SSOString260");
static_assert(offsetof(SSOString260, size_x4) == 0x0, "SSOString260.size_x4");
static_assert(offsetof(SSOString260, cap_flags) == 0x4, "SSOString260.cap_flags");
static_assert(offsetof(SSOString260, data) == 0x8, "SSOString260.data");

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

// domain: terrain
struct DynArray {  // 24 bytes (0x18)
    uint32_t count;  // number of elements
    uint32_t _pad_4;
    uint32_t capacity;  // allocated element capacity
    uint32_t grow_factor;  // minimum growth step when the array is enlarged
    void * data;  // element buffer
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
struct SSOString8 {  // 16 bytes (0x10)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x21: capacity 8, may grow to the heap
    char data[8];
};
static_assert(sizeof(SSOString8) == 16, "SSOString8");
static_assert(offsetof(SSOString8, size_x4) == 0x0, "SSOString8.size_x4");
static_assert(offsetof(SSOString8, cap_flags) == 0x4, "SSOString8.cap_flags");
static_assert(offsetof(SSOString8, data) == 0x8, "SSOString8.data");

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
struct SSOString16 {  // 16 bytes (0x10)
    uint32_t size_x4;
    uint32_t cap_flags;
    uint64_t inline_or_heap;
};
static_assert(sizeof(SSOString16) == 16, "SSOString16");
static_assert(offsetof(SSOString16, size_x4) == 0x0, "SSOString16.size_x4");
static_assert(offsetof(SSOString16, cap_flags) == 0x4, "SSOString16.cap_flags");
static_assert(offsetof(SSOString16, inline_or_heap) == 0x8, "SSOString16.inline_or_heap");

// domain: content
enum class ComponentType : uint32_t {
    COMP_INFO = 0x0,
    COMP_TEXT = 0x1,
    COMP_GADA = 0x2,
    COMP_ATTR = 0x3,
    COMP_AIAI = 0x4,
    COMP_UIUI = 0x5,
    COMP_CUTS = 0x6,
    COMP_FONT = 0x7,
    COMP_MAPI = 0x8,
    COMP_TERR = 0x9,
    COMP_PLOB = 0xA,
    COMP_REGI = 0xB,
    COMP_TRIG = 0xC,
    COMP_CINE = 0xD,
    COMP_STDI = 0xE,
    COMP_COUNT = 0xF,
};
static_assert(sizeof(ComponentType) == 4, "ComponentType");

// domain: engine
struct SSOString256 {  // 264 bytes (0x108)
    uint32_t size_x4;
    uint32_t cap_flags;
    char data[256];
};
static_assert(sizeof(SSOString256) == 264, "SSOString256");
static_assert(offsetof(SSOString256, size_x4) == 0x0, "SSOString256.size_x4");
static_assert(offsetof(SSOString256, cap_flags) == 0x4, "SSOString256.cap_flags");
static_assert(offsetof(SSOString256, data) == 0x8, "SSOString256.data");

// domain: engine
struct SSOString24 {  // 24 bytes (0x18)
    uint32_t len_x4;
    uint32_t flags;
    char inline_or_ptr[16];
};
static_assert(sizeof(SSOString24) == 24, "SSOString24");
static_assert(offsetof(SSOString24, len_x4) == 0x0, "SSOString24.len_x4");
static_assert(offsetof(SSOString24, flags) == 0x4, "SSOString24.flags");
static_assert(offsetof(SSOString24, inline_or_ptr) == 0x8, "SSOString24.inline_or_ptr");

// domain: content
struct DocumentHeader {  // 96 bytes (0x60)
    uint32_t fourcc;  // must equal the document FourCC of the running product
    uint32_t version;  // file format version 0..8
    uint32_t flags;  // stored in every version
    uint8_t build_major;
    uint8_t build_minor;
    uint8_t build_revision;
    uint8_t build_flag;
    uint32_t build_lo;  // versions 1 to 4 store one build number, which fills both members
    uint32_t build_hi;  // stored from version 5; before that a copy of build_lo
    int32_t field_18;  // stored in every version; -1 when nothing was read
    uint32_t field_1C;  // stored from version 2
    uint32_t field_20;  // stored from version 3
    uint32_t field_24;
    uint32_t field_28;
    char _pad_2C[4];
    uint32_t dep_count;  // stored from version 7; dependencies that cannot be parsed are left out
    char _pad_34[4];
    uint32_t dep_capacity;
    uint32_t dep_grow;  // minimum number of entries added when the array grows; default 8
    DocHeaderDep * dep_entries;
    uint32_t locale_count;  // stored from version 4
    char _pad_4C[4];
    uint32_t locale_capacity;
    uint32_t locale_grow;  // minimum number of entries added when the array grows; default 8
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

// domain: audio
struct ReverbSlotWire {  // 88 bytes (0x58)
    int32_t Room;
    int32_t RoomHF;
    int32_t RoomLF;
    float DecayTime;
    float DecayHFRatio;
    int32_t Reflections;
    float ReflectionsDelay;
    int32_t Reverb;
    float ReverbDelay;
    float HFReference;
    float LFReference;
    int32_t _pad_2C;
    float Diffusion;
    float Density;
    float reverb_weight[8];
};
static_assert(sizeof(ReverbSlotWire) == 88, "ReverbSlotWire");
static_assert(offsetof(ReverbSlotWire, Room) == 0x0, "ReverbSlotWire.Room");
static_assert(offsetof(ReverbSlotWire, RoomHF) == 0x4, "ReverbSlotWire.RoomHF");
static_assert(offsetof(ReverbSlotWire, RoomLF) == 0x8, "ReverbSlotWire.RoomLF");
static_assert(offsetof(ReverbSlotWire, DecayTime) == 0xC, "ReverbSlotWire.DecayTime");
static_assert(offsetof(ReverbSlotWire, DecayHFRatio) == 0x10, "ReverbSlotWire.DecayHFRatio");
static_assert(offsetof(ReverbSlotWire, Reflections) == 0x14, "ReverbSlotWire.Reflections");
static_assert(offsetof(ReverbSlotWire, ReflectionsDelay) == 0x18, "ReverbSlotWire.ReflectionsDelay");
static_assert(offsetof(ReverbSlotWire, Reverb) == 0x1C, "ReverbSlotWire.Reverb");
static_assert(offsetof(ReverbSlotWire, ReverbDelay) == 0x20, "ReverbSlotWire.ReverbDelay");
static_assert(offsetof(ReverbSlotWire, HFReference) == 0x24, "ReverbSlotWire.HFReference");
static_assert(offsetof(ReverbSlotWire, LFReference) == 0x28, "ReverbSlotWire.LFReference");
static_assert(offsetof(ReverbSlotWire, _pad_2C) == 0x2C, "ReverbSlotWire._pad_2C");
static_assert(offsetof(ReverbSlotWire, Diffusion) == 0x30, "ReverbSlotWire.Diffusion");
static_assert(offsetof(ReverbSlotWire, Density) == 0x34, "ReverbSlotWire.Density");
static_assert(offsetof(ReverbSlotWire, reverb_weight) == 0x38, "ReverbSlotWire.reverb_weight");

// domain: engine
struct Md5Context {  // 88 bytes (0x58)
    uint64_t bit_count;
    uint32_t state[4];
    uint8_t buffer[64];
};
static_assert(sizeof(Md5Context) == 88, "Md5Context");
static_assert(offsetof(Md5Context, bit_count) == 0x0, "Md5Context.bit_count");
static_assert(offsetof(Md5Context, state) == 0x8, "Md5Context.state");
static_assert(offsetof(Md5Context, buffer) == 0x18, "Md5Context.buffer");

// domain: data
struct VarArray32 {  // 24 bytes (0x18)
    uint32_t count;  // number of elements in use; in a file it precedes the elements
    uint32_t _pad_4;
    uint32_t capacity;  // number of elements the buffer can hold
    int32_t grow;  // low 31 bits: minimum number of elements added when the buffer grows; bit 31: always use the general heap
    uint32_t * data;  // null until the first growth
};
static_assert(sizeof(VarArray32) == 24, "VarArray32");
static_assert(offsetof(VarArray32, count) == 0x0, "VarArray32.count");
static_assert(offsetof(VarArray32, _pad_4) == 0x4, "VarArray32._pad_4");
static_assert(offsetof(VarArray32, capacity) == 0x8, "VarArray32.capacity");
static_assert(offsetof(VarArray32, grow) == 0xC, "VarArray32.grow");
static_assert(offsetof(VarArray32, data) == 0x10, "VarArray32.data");

// domain: data
struct VarBitSet {  // 40 bytes (0x28)
    uint32_t size;  // number of elements n; the set holds one bit per unordered pair, n*(n+1)/2 in total
    uint32_t _pad_4;
    uint32_t byte_count;  // bytes in use, (bit_count + 7) / 8
    uint32_t _pad_C;
    uint32_t byte_cap;  // number of bytes the buffer can hold
    int32_t grow;  // low 31 bits: minimum number of bytes added when the buffer grows (default 4); bit 31: always use the general heap
    uint8_t * data;  // null until the first growth
    uint32_t bit_count;  // number of bits, n*(n+1)/2; stored in files after the element count
    uint32_t _pad_24;
};
static_assert(sizeof(VarBitSet) == 40, "VarBitSet");
static_assert(offsetof(VarBitSet, size) == 0x0, "VarBitSet.size");
static_assert(offsetof(VarBitSet, _pad_4) == 0x4, "VarBitSet._pad_4");
static_assert(offsetof(VarBitSet, byte_count) == 0x8, "VarBitSet.byte_count");
static_assert(offsetof(VarBitSet, _pad_C) == 0xC, "VarBitSet._pad_C");
static_assert(offsetof(VarBitSet, byte_cap) == 0x10, "VarBitSet.byte_cap");
static_assert(offsetof(VarBitSet, grow) == 0x14, "VarBitSet.grow");
static_assert(offsetof(VarBitSet, data) == 0x18, "VarBitSet.data");
static_assert(offsetof(VarBitSet, bit_count) == 0x20, "VarBitSet.bit_count");
static_assert(offsetof(VarBitSet, _pad_24) == 0x24, "VarBitSet._pad_24");

// domain: engine
struct SSOString32 {  // 40 bytes (0x28)
    uint32_t size_x4;
    uint32_t cap_flags;  // initialized to 0x80 (capacity 32), or 0x81 when growth to the heap is allowed
    char data[32];
};
static_assert(sizeof(SSOString32) == 40, "SSOString32");
static_assert(offsetof(SSOString32, size_x4) == 0x0, "SSOString32.size_x4");
static_assert(offsetof(SSOString32, cap_flags) == 0x4, "SSOString32.cap_flags");
static_assert(offsetof(SSOString32, data) == 0x8, "SSOString32.data");

// domain: unknown
typedef uint64_t size_t;

// domain: engine
struct PathStr288 {  // 288 bytes (0x120)
    SSOString260 str;
    PathMeta16 meta;
};
static_assert(sizeof(PathStr288) == 288, "PathStr288");
static_assert(offsetof(PathStr288, str) == 0x0, "PathStr288.str");
static_assert(offsetof(PathStr288, meta) == 0x110, "PathStr288.meta");

// domain: platform
struct RTL_SRWLOCK_2 {  // 8 bytes (0x8)
    uint8_t Ptr[8];  // PVOID
};
static_assert(sizeof(RTL_SRWLOCK_2) == 8, "RTL_SRWLOCK_2");
static_assert(offsetof(RTL_SRWLOCK_2, Ptr) == 0x0, "RTL_SRWLOCK_2.Ptr");

// domain: platform
typedef RTL_SRWLOCK_2 RTL_SRWLOCK;

// domain: platform
typedef RTL_SRWLOCK SRWLOCK;

// domain: ui
struct StrView {  // 16 bytes (0x10)
    const char * begin;
    const char * end;
};
static_assert(sizeof(StrView) == 16, "StrView");
static_assert(offsetof(StrView, begin) == 0x0, "StrView.begin");
static_assert(offsetof(StrView, end) == 0x8, "StrView.end");

// domain: unknown
struct VersionFileData {  // 32 bytes (0x20)
    uint32_t entry_count;  // number of data entries; the totals of all components are added up
    uint32_t build_number;  // first number after the format version; the main key when versions are compared
    uint32_t build_number_2;  // stored from format version 2; compared when the first build numbers are equal
    uint32_t major_version;  // follows the first build number in the file
    uint32_t minor_version;  // follows the major version in the file
    uint32_t patch_version;  // stored from format version 1
    uint32_t terminal;  // last value of the file; must lie in the range that the reading component accepts
    uint32_t timestamp;  // readers of several components keep the largest value
};
static_assert(sizeof(VersionFileData) == 32, "VersionFileData");
static_assert(offsetof(VersionFileData, entry_count) == 0x0, "VersionFileData.entry_count");
static_assert(offsetof(VersionFileData, build_number) == 0x4, "VersionFileData.build_number");
static_assert(offsetof(VersionFileData, build_number_2) == 0x8, "VersionFileData.build_number_2");
static_assert(offsetof(VersionFileData, major_version) == 0xC, "VersionFileData.major_version");
static_assert(offsetof(VersionFileData, minor_version) == 0x10, "VersionFileData.minor_version");
static_assert(offsetof(VersionFileData, patch_version) == 0x14, "VersionFileData.patch_version");
static_assert(offsetof(VersionFileData, terminal) == 0x18, "VersionFileData.terminal");
static_assert(offsetof(VersionFileData, timestamp) == 0x1C, "VersionFileData.timestamp");

// domain: unknown
typedef int64_t time64_t;

// domain: terrain
struct t3TerrainTileSet {  // 32 bytes (0x20)
    float u[2];
    float r[2];
    float c[2];
    float w;
    float h;
};
static_assert(sizeof(t3TerrainTileSet) == 32, "t3TerrainTileSet");
static_assert(offsetof(t3TerrainTileSet, u) == 0x0, "t3TerrainTileSet.u");
static_assert(offsetof(t3TerrainTileSet, r) == 0x8, "t3TerrainTileSet.r");
static_assert(offsetof(t3TerrainTileSet, c) == 0x10, "t3TerrainTileSet.c");
static_assert(offsetof(t3TerrainTileSet, w) == 0x18, "t3TerrainTileSet.w");
static_assert(offsetof(t3TerrainTileSet, h) == 0x1C, "t3TerrainTileSet.h");

#pragma pack(pop)

/** Editor: Maps a component type to its FourCC; 0 for other values. */
uint32_t ComponentType_ToFourCC(ComponentType type);

/** SHA-256 Init - Sets initial hash values H0..H7 per FIPS 180-4. H0=0x6A09E667, H1=0xBB67AE85, H2=0x3C6EF372, H3=0xA54FF53A, H4=0x510E527F, H5=0x9B05688C, H6=0x1F83D9AB, H7=0x5BE0CD19. State layout: [0] = bit count (u64), [8..39] = H0..H7, [40..103] = block buffer. */
void SHA256_Init(Sha256Ctx * ctx);

void SHA256_Update(Sha256Ctx * ctx, const uint8_t * data, size_t len);

void SHA256_UpdateCStr(Sha256Ctx * ctx, const char * s);

void TaggedList_Clear(TaggedListHead * head);

/** Editor: Reads a .version file with any type tag; the terminal must be 0 to 1000000. `out_type` may be null and receives the ComponentType or -1. */
uint32_t VersionFile_Read(const PathView * path, VersionFileData * data, ReaderSlot * archive, int32_t * out_type);

/** Editor: Reads the .version files of all 15 component types and skips missing ones. `totals` receives 7 values: the sum of the entry counts, the version numbers of the file with the highest build pair, and the highest timestamp. */
uint32_t VersionFile_ReadTotals(ReaderSlot * archive, uint32_t * totals);

/** Editor: Reads or writes a whole .version file. A `type_tag` of -1 accepts every tag; `out_tag` may be null; a writer stores `terminal_max` as the terminal. */
bool VersionFile_Serialize(StreamContext * stream, int32_t type_tag, VersionFileData * data, uint32_t terminal_max, uint32_t terminal_min, uint32_t * out_tag);

/** Editor: Reads or writes the last value; true if it lies between `min` and `max`, both included. The value is kept in the stream object of .version files. */
bool VersionFile_SerializeTerminal(StreamContext * stream, uint32_t max, uint32_t min);

/** Editor: Reads or writes the format version and the version numbers; writes format 2. `build_number` points at that member of VersionFileData, and the function uses the five members from there on. */
void VersionFile_SerializeVersion(StreamContext * stream, uint32_t * build_number);

/** Editor: Writes a .version file for a component type from a copy of `data`, with 0 as the terminal. */
bool VersionFile_SerializeForType(StreamContext * stream, ComponentType type, const VersionFileData * data);

}  // namespace sc2
