# DocumentInfo — Document Metadata File

Structured data file stored as `DocumentInfo` inside SC2Map/SC2Mod archives. Contains document-level metadata: mod type, icon, dependencies, screenshots, preload lists, patch notes, and tutorial settings. Uses XML format with a `<DocInfo>` root element. Parsed by a generic structured-data XML reader.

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

## Parsing

The parser is a generic XML element reader that dispatches on element/field names and fills the document metadata field by field.

## In-Memory Structure

The DocumentInfo struct is approximately **1640 bytes** (0x668). It is stored within the parent MapDocument object at offset +0x2C0. Layout inferred from the struct's copy and destroy routines:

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
    /* +0x1F8 */ SSOString256     editor_cmd0; // capacity 256, 264 bytes (string block, copied as a unit)

    // --- Session state path ---
    /* +0x300 */ SSOString260     session_path; // capacity 260, 272 bytes (SessionState entry)
    /* +0x410 */ unsigned int     path_byte_len;
    /* +0x414 */ int64_t          path_dir_ext_cache; // -1,-1 (dir_sep + ext_sep packed)
    /* +0x41C */ int              path_ext_sep;       // -1

    // --- Additional fields ---
    /* +0x420 */ int              field_420;
    /* +0x428 */ SSOString256     editor_cmd1; // capacity 256, 264 bytes (string block, copied as a unit)

    /* +0x530 */ short            field_530;
    /* +0x532 */ short            field_532;
    /* +0x534 */ char             field_534;
    /* +0x538 */ int              field_538;
    /* +0x53C */ int              field_53C;
    /* +0x540 */ int              field_540;

    /* +0x548 */ SSOString256     editor_cmd2; // capacity 256, 264 bytes (string block, copied as a unit)

    // --- Dynamic descriptor array ---
    /* +0x650 */ unsigned int     desc_count;
    /* +0x658 */ unsigned int     desc_capacity;
    /* +0x65C */ int              desc_flags;   // bit 31: heap flag; init 64
    /* +0x660 */ int             *desc_array;   // heap pointer to int32 array
};
```

### LocaleString

88-byte composite type used at +0x008 and +0x060. Contains a short SSOString header plus 72 bytes of locale metadata. A copy assigns the SSOString, then byte-copies the 72-byte metadata tail.

```c
struct LocaleString {                         // 88 bytes (0x58)
    /* +0x00 */ SSOString8       str;          // 16 bytes — short string or heap ptr
    /* +0x10 */ char             locale_data[72]; // locale/translation metadata
};
```

### Default Values

When the archive loader constructs the struct, fields are initialized to:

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

A deep copy duplicates 7 SSOStrings, 2 LocaleStrings, 3 SSOString256 string blocks, 1 SessionState entry, the scalar fields, and the dynamic int32 array. Destruction frees the heap buffers of the 7 SSOStrings (at +0x008, +0x060, +0x0B8, +0x1F8, +0x300, +0x428, +0x548) and the array at +0x660.

## Load Pipeline

A single archive loader reads **both** DocumentInfo and MapInfo from the same archive, in sequence:

1. **DocumentInfo**: parsed with the generic structured (XML-like) parser; the file extension is extracted from the archive path, and the result is copied into the document object.
2. **MapInfo**: read by the [MapInfo](mapinfo.md) reader, then the map dimensions are converted to world space: `width = MapInfo.width << 12`, `height = MapInfo.height << 12`, and float forms `(float)width * (1/4096)` (`0.00024414062`) and `(float)height * (1/4096)`.

The x4096 shift and x(1/4096) float conversion map tile coordinates to world-space units. The parent object receives the DocumentInfo at +0x2C0 and the MapInfo reader output at +0x9E0.

## Parent MapDocument Layout (Partial)

```c
struct MapDocument {                          // large struct, partial
    // ...
    /* +0x018 */ SSOString        archive_path;  // used for extension extraction
    /* +0x2C0 */ DocumentInfo     doc_info;       // 1640 bytes
    /* +0x9E0 */ MapInfoObject    map_info;       // MapInfo reader output (large)
    // ...
    /* +0x1308 */ int             world_width;    // tile_width << 12
    /* +0x130C */ int             world_height;   // tile_height << 12
    /* +0x1310 */ float           world_width_f;  // (float)world_width × (1/4096)
    /* +0x1314 */ float           world_height_f; // (float)world_height × (1/4096)
};
```

## Relationship to Other Files

- **[document-header.md](document-header.md)**: Both are files within SC2 archives. DocumentHeader is binary; DocumentInfo is structured/XML. DocumentHeader handles dependency chains; DocumentInfo holds document metadata.
- **[mapinfo.md](mapinfo.md)**: Loaded by the same archive loader. DocumentInfo is read first, then MapInfo. Map dimensions from MapInfo are converted to world-space coordinates.
- **[sso-string.md](sso-string.md)**: Uses SSOString8 (16B), SSOString256 (264B), SSOString260 (272B), and a custom SSOString300 (312B, capacity 300).
- **String blocks**: three SSOString256 blocks at +0x1F8, +0x428, +0x548 are copied as a unit when the DocumentInfo is copied (their role is not confirmed; an earlier reading as editor command headers is unverified).
