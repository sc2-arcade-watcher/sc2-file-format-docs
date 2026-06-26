# DocumentInfo — Document Metadata File

Structured data file stored as `DocumentInfo` inside SC2Map/SC2Mod archives. Contains document-level metadata: mod type, icon, dependencies, screenshots, preload lists, patch notes, and tutorial settings. Uses XML format with a `<DocInfo>` root element. Parsed by a generic structured-data reader (`sub_140A36D60` at `0x140A36D60`).

Build: S2C 96921 (imagebase `0x140000000`).

## XML Format

The file is XML with a `<DocInfo>` root element. All leaf values are wrapped in `<Value>` elements. List fields use multiple `<Value>` children; compound fields use named sub-elements.

### Schema

```xml
<DocInfo>
    <!-- Document type -->
    <ModType>
        <Value>{type}</Value>          <!-- "Interface" | "Campaign" | "Melee" | ... -->
    </ModType>

    <!-- Icon asset path -->
    <Icon>
        <Value>{path}</Value>          <!-- e.g. "Assets\Textures\icon.tga" -->
    </Icon>

    <!-- Tutorial/game launch settings (optional) -->
    <Tutorial>
        <Type>
            <Value>{type}</Value>      <!-- "Self" | ... -->
        </Type>
        <VariantIndex>
            <Value>{int}</Value>
        </VariantIndex>
        <VariantCategory>
            <Value>{int}</Value>
        </VariantCategory>
        <VariantMode>
            <Value>{int}</Value>
        </VariantMode>
        <GameSpeed>
            <Value>{speed}</Value>     <!-- "Slower" | "Slow" | "Normal" | "Fast" | "Faster" -->
        </GameSpeed>
    </Tutorial>

    <!-- Mod dependencies (repeatable) -->
    <Dependencies>
        <Value>{dep_spec}</Value>      <!-- see §Dependency Format -->
        ...
    </Dependencies>

    <!-- Screenshot gallery (parallel arrays) -->
    <Screenshot>
        <File>
            <Value>{path}</Value>      <!-- asset path to screenshot image -->
            ...
        </File>
        <CaptionId>
            <Value>{int}</Value>       <!-- locale string ID for caption -->
            ...
        </CaptionId>
        <Flags>
            <Value>{flags}</Value>     <!-- space = no flags -->
            ...
        </Flags>
    </Screenshot>

    <!-- Patch notes (optional) -->
    <PatchNote>
        <Version>
            <Value>{major.minor}</Value>
        </Version>
        <Date>
            <Value>{M/D/YYYY}</Value>
        </Date>
        <Notes>
            <Value>{comma-separated locale string IDs}</Value>
        </Notes>
    </PatchNote>

    <!-- Asset preload list (repeatable) -->
    <Preload>
        <Value>{preload_spec}</Value>  <!-- see §Preload Format -->
        ...
    </Preload>
</DocInfo>
```

### Dependency Format

Each `<Dependencies>/<Value>` entry specifies both a Battle.net catalog reference and a local filesystem path:

```
bnet:{Name}/{Version}/{CatalogId},file:{LocalPath}
```

| Component | Example | Description |
|-----------|---------|-------------|
| `bnet:` prefix | `bnet:Liberty (Mod)/0.0/999` | Battle.net catalog: name, version, numeric ID |
| `file:` prefix | `file:Mods/Liberty.SC2Mod` | Local archive path (forward or backslash) |

Examples:
```
bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod
bnet:SBR-Data-01/0.0/249810,file:Mods\SBR\Data-01.SC2Mod
```

### Preload Format

Each `<Preload>/<Value>` entry specifies an asset to preload at map load time. Three prefix types:

| Prefix | Format | Example | Description |
|--------|--------|---------|-------------|
| `GameLink:` | `GameLink:{DataType};{EntryName}` | `GameLink:Unit;Viking` | Preload a game data catalog entry |
| `AssetFile;` | `AssetFile;{Path}` | `AssetFile;Assets\Textures\icons.dds` | Preload a texture/asset file |
| `Bank;` | `Bank;{BankName}` | `Bank;SBMaps` | Preload a player bank (persistent save data) |

**GameLink data types** observed: `Unit`, `Sound`, `User`.

### Screenshot Parallel Arrays

The `<Screenshot>` element contains three parallel arrays that must have matching element counts:
- `File/Value[]` — asset paths to screenshot images
- `CaptionId/Value[]` — locale string IDs for captions (integer)
- `Flags/Value[]` — per-screenshot flags (space = none)

## Parser Implementation

The parser (`sub_140A36D60` at `0x140A36D60`) is a generic XML element reader. It uses string dispatch with field-name lookups from `.rdata` tables (`0x143BBA990`, `0x143BBA9A0`, `0x143BBAC68`), builds SSOStrings via `SSOString__AppendRange`, and populates the in-memory DocumentInfo struct field by field.

## In-Memory Structure

The DocumentInfo struct is approximately **1640 bytes** (0x668). It is stored within the parent MapDocument object at offset +0x2C0.

Layout inferred from `DocumentInfo__Copy` (`0x140971F70`) and `DocumentInfo__Destroy` (`0x140971A10`):

```c
struct DocumentInfo {                         // ~1640 bytes (0x668)
    /* +0x000 */ int              mode;        // type/mode field

    // --- Two 88-byte locale strings ---
    /* +0x008 */ LocaleString     locale0;     // 88 bytes (SSOString8 + 72B metadata)
    /* +0x060 */ LocaleString     locale1;     // 88 bytes

    // --- Description / name ---
    /* +0x0B8 */ SSOString300     description; // capacity 300, 312 bytes (0x138)

    // --- Editor state ---
    /* +0x1F0 */ int              field_1F0;
    /* +0x1F8 */ SSOString256     editor_cmd0; // capacity 256, 264 bytes (GameEditorCommand header)

    // --- Session state path ---
    /* +0x300 */ SSOString260     session_path; // capacity 260, 272 bytes (SessionState entry)
    /* +0x410 */ unsigned int     path_byte_len;
    /* +0x414 */ __int64          path_dir_ext_cache; // -1,-1 (dir_sep + ext_sep packed)
    /* +0x41C */ int              path_ext_sep;       // -1

    // --- Additional fields ---
    /* +0x420 */ int              field_420;
    /* +0x428 */ SSOString256     editor_cmd1; // capacity 256, 264 bytes (GameEditorCommand header)

    /* +0x530 */ short            field_530;
    /* +0x532 */ short            field_532;
    /* +0x534 */ char             field_534;
    /* +0x538 */ int              field_538;
    /* +0x53C */ int              field_53C;
    /* +0x540 */ int              field_540;

    /* +0x548 */ SSOString256     editor_cmd2; // capacity 256, 264 bytes (GameEditorCommand header)

    // --- Dynamic descriptor array ---
    /* +0x650 */ unsigned int     desc_count;
    /* +0x654 */ char             _pad_654[4];
    /* +0x658 */ unsigned int     desc_capacity;
    /* +0x65C */ int              desc_flags;   // bit 31: heap flag; init 64
    /* +0x660 */ int             *desc_array;   // heap pointer to int32 array
};
```

### LocaleString

88-byte composite type used at +0x008 and +0x060. Contains a short SSOString header plus 72 bytes of locale metadata.

```c
struct LocaleString {                         // 88 bytes (0x58)
    /* +0x00 */ SSOString8       str;          // 16 bytes — short string or heap ptr
    /* +0x10 */ char             locale_data[72]; // locale/translation metadata
};
```

Copied by `LocaleString__Copy` (`0x14029BDF0`): assigns the SSOString via `SSOString__Assign`, then byte-copies the 72-byte metadata tail.

### Default Values

When constructed by `DocumentInfo__LoadFromArchive`, fields are initialized to:

| Field | Default |
|-------|---------|
| `mode` | 0 |
| `locale0`, `locale1` | SSOString80 empty |
| `description` | SSOString(300), case_flag=1 |
| `field_1F0` | 0 |
| `editor_cmd0` | SSOString256 empty |
| `session_path` | SSOString260 empty |
| `path_dir_ext_cache` | -1 (not computed) |
| `path_ext_sep` | -1 (not computed) |
| `field_420` | 0 |
| `editor_cmd1` | SSOString256 empty |
| `field_530` | 0 |
| `field_534` | 0 |
| `field_538..field_53C` | 2 (as int64) |
| `field_540` | 0 |
| `editor_cmd2` | SSOString256 empty |
| `desc_count` | 0 |
| `desc_capacity` | 0 |
| `desc_flags` | 64 |
| `desc_array` | NULL |

## Load Pipeline

`DocumentInfo__LoadFromArchive` (`0x140973940`) loads **both** DocumentInfo and MapInfo from the same archive in sequence:

```
DocumentInfo__LoadFromArchive (0x140973940)
  │
  ├─ Phase 1: DocumentInfo
  │    ├─ sub_140A36D60(parent+0x2C0, "DocumentInfo", parent, 0)
  │    │    └─ Generic structured parser (XML-like)
  │    ├─ Extract file extension from archive path
  │    │    └─ SSOString__FindDirSeparator / SSOString__FindExtSeparator
  │    ├─ DocumentInfo__Copy(parent+0x2C0, &local_struct)
  │    └─ DocumentInfo__Destroy(&local_struct)
  │
  └─ Phase 2: MapInfo
       ├─ MapInfo__Read(parent+0x9E0, "MapInfo", 0)
       └─ Post-process: extract map dimensions
            ├─ parent+0x1308 = width  = MapInfo[+8] << 12  (world-space)
            ├─ parent+0x130C = height = MapInfo[+12] << 12
            ├─ parent+0x1310 = width_f  = (float)(width) × 0.00024414062
            └─ parent+0x1314 = height_f = (float)(height) × 0.00024414062
```

The ×4096 shift and ×(1/4096) float conversion map tile coordinates to world-space units. The constant `0.00024414062` is `1.0 / 4096.0`.

## Parent MapDocument Layout (Partial)

```c
struct MapDocument {                          // large struct, partial
    // ...
    /* +0x018 */ SSOString        archive_path;  // a1+24, used for extension extraction
    /* +0x2C0 */ DocumentInfo     doc_info;       // 1640 bytes
    /* +0x9E0 */ MapInfoObject    map_info;       // MapInfo reader output (large)
    // ...
    /* +0x1308 */ int             world_width;    // tile_width << 12
    /* +0x130C */ int             world_height;   // tile_height << 12
    /* +0x1310 */ float           world_width_f;  // (float)world_width × (1/4096)
    /* +0x1314 */ float           world_height_f; // (float)world_height × (1/4096)
};
```

## Function Catalog

```c
// DocumentInfo__StaticInit @ 0x140019CE0
void DocumentInfo__StaticInit();
// Registers "DocumentInfo" type name in serialization catalog.
// Initializes g_DocumentInfo_TypeName (SSOString260 at 0x14436BE80).
// Registers atexit(DocumentInfo__StaticDtor).
```

```c
// DocumentInfo__LoadFromArchive @ 0x140973940
unsigned int __fastcall DocumentInfo__LoadFromArchive(__int64 parent);
// Combined loader: reads DocumentInfo (structured format) + MapInfo (binary).
// DocumentInfo → parent+0x2C0, MapInfo → parent+0x9E0.
// Post-MapInfo: extracts tile dimensions, converts to world-space.
// Returns 0 on success.
```

```c
// DocumentInfo__Copy @ 0x140971F70
void __fastcall DocumentInfo__Copy(
    __int64  dst,  // destination DocumentInfo struct
    __int64  src   // source DocumentInfo struct
);
// Deep-copies all fields: 7 SSOStrings (via Assign), 2 LocaleStrings (via
// LocaleString__Copy), 3 GameEditorCommand headers (via CopyHeader),
// 1 SessionState entry, scalar fields, dynamic int32 array (with realloc).
```

```c
// DocumentInfo__Destroy @ 0x140971A10
void __fastcall DocumentInfo__Destroy(__int64 doc_info);
// Frees all SSOString heap buffers (7 strings at offsets +0x008, +0x060,
// +0x0B8, +0x1F8, +0x300, +0x428, +0x548) with poison sentinels.
// Frees dynamic array at +0x660 (heap or pool allocator).
```

```c
// LocaleString__Copy @ 0x14029BDF0
void __fastcall LocaleString__Copy(void *dst, void *src);
// Copies 88-byte locale string: SSOString__Assign for the 16-byte header,
// then byte-copies 72 bytes of locale metadata (offsets 16–87).
```

## Globals

| Address | Name | Type | Purpose |
|---------|------|------|---------|
| `0x14436BE80` | `g_DocumentInfo_TypeName` | `SSOString260` | Holds `"DocumentInfo"` for serialization catalog |
| `0x14436BF90` | `g_DocumentInfo_TypeId` | `uint32` | Derived: `g_DocumentInfo_TypeName.size_x4 >> 2` |

## Relationship to Other Systems

- **DocumentHeader** ([document-header.md](document-header.md)): Both are files within SC2 archives. DocumentHeader is binary; DocumentInfo is structured/XML. DocumentHeader handles dependency chains; DocumentInfo holds document metadata.
- **MapInfo** ([mapinfo.md](mapinfo.md)): Loaded in the same call (`DocumentInfo__LoadFromArchive`). DocumentInfo is read first, then MapInfo. Map dimensions from MapInfo are converted to world-space coordinates.
- **SSOString** ([../sso-string.md](../sso-string.md)): Uses SSOString8 (16B), SSOString256 (264B), SSOString260 (272B), and a custom SSOString300 (312B, capacity 300).
- **GameEditorCommand**: Three SSOString-based command headers at +0x1F8, +0x428, +0x548 are copied by `GameEditorCommand__CopyHeader` (`0x140918EE0`).
