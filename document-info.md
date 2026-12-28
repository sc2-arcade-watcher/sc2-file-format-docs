# DocumentInfo — Document Metadata File

Structured data file stored as `DocumentInfo` inside SC2Map/SC2Mod archives. Contains document-level metadata: mod type, icon, dependencies, screenshots, preload lists, patch notes, and tutorial settings. Uses XML format with a `<DocInfo>` root element. Parsed by a generic structured-data XML reader.

## XML Format

The file is XML with a `<DocInfo>` root element. All leaf values are wrapped in `<Value>` elements. List fields use multiple `<Value>` children; compound fields use named sub-elements.

### Schema

```xml
<DocInfo>
    <!-- Also read, not shown below: Name, DescShort, DescLong, Website, Flags, ClusterParent, MatchMakerTag, Sections, SectionFile, SectionLastMerge, ModifiableDependencies, ScreenshotHowToPlay, HowToPlayBasic, HowToPlayWinning, HowToPlayAdvanced, ListType, Players, Tutorial/File -->
    <!-- Document type -->
    <ModType>
        <Value>{type}</Value>          <!-- "Interface" | "Gameplay" (default) -->
    </ModType>

    <!-- Icon asset path -->
    <Icon>
        <Value>{path}</Value>          <!-- e.g. "Assets\Textures\icon.tga" -->
    </Icon>

    <!-- Tutorial/game launch settings (optional) -->
    <Tutorial>
        <Type>
            <Value>{type}</Value>      <!-- "None" | "Self" | "Other" -->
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

Each `<Dependencies>/<Value>` entry specifies both a Battle.net catalog reference and a local filesystem path. The same text form is used in the [DocumentHeader](document-header.md), where real files also have entries with the `file:` part alone.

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

The part of the struct described here is **<!-- generated: size:DocumentInfo -->1640<!-- /generated: size:DocumentInfo --> bytes** (0x668), the part that the copy and destroy routines handle. The parser stores further lists directly behind it (sections, dependencies, screenshots, patch notes, preload entries). It is stored within the parent MapDocument object at offset +0x2C0.

<!-- generated: struct:DocumentInfo -->
```c
struct DocumentInfo {                   // 1640 bytes (0x668)
    /* +0x000 */ int32_t          flags;                      // 1 section required, 2 arcade cluster, 4 no trigger preload, 8 extension mod, 0x10 include override, 0x20 private, 0x40 game description
    /* +0x004 */ uint8_t          _pad_4[4];
    /* +0x008 */ SSOString80      name;                       // DocInfo/Name, localized, at most 79 characters; the archive's file name when the document cannot be parsed
    /* +0x060 */ SSOString80      desc_short;                 // DocInfo/DescShort, localized, at most 79 characters
    /* +0x0B8 */ SSOString300     desc_long;                  // DocInfo/DescLong, localized
    /* +0x1F0 */ int32_t          mod_type;                   // DocInfo/ModType: 0 Interface, 1 Gameplay; 1 for any other text
    /* +0x1F4 */ uint8_t          _pad_1F4[4];
    /* +0x1F8 */ SSOString256     website_url;                // DocInfo/Website, localized
    /* +0x300 */ SSOString260     icon_path;                  // DocInfo/Icon, at most 259 characters
    /* +0x410 */ PathMeta16       icon_path_meta;             // length of icon_path and its cached offsets, -1 = not computed yet
    /* +0x420 */ int32_t          tutorial_type;              // DocInfo/Tutorial/Type: 0 None, 1 Self, 2 Other
    /* +0x424 */ uint8_t          _pad_424[4];
    /* +0x428 */ SSOString256     tutorial_file;              // name part of the dependency string in DocInfo/Tutorial/File
    /* +0x530 */ int16_t          tutorial_file_major;        // major version from the DocInfo/Tutorial/File reference
    /* +0x532 */ int16_t          tutorial_file_minor;        // minor version from the DocInfo/Tutorial/File reference
    /* +0x534 */ char             tutorial_variant_index;     // DocInfo/Tutorial/VariantIndex
    /* +0x535 */ uint8_t          _pad_535[3];
    /* +0x538 */ int32_t          tutorial_game_speed;        // DocInfo/Tutorial/GameSpeed: 0 Slower, 1 Slow, 2 Normal (default), 3 Fast, 4 Faster
    /* +0x53C */ int32_t          tutorial_variant_category;  // DocInfo/Tutorial/VariantCategory
    /* +0x540 */ int32_t          tutorial_variant_mode;      // DocInfo/Tutorial/VariantMode
    /* +0x544 */ uint8_t          _pad_544[4];
    /* +0x548 */ SSOString256     cluster_parent;             // DocInfo/ClusterParent
    /* +0x650 */ uint32_t         matchmaker_tag_count;       // number of DocInfo/MatchMakerTag values
    /* +0x654 */ uint8_t          _pad_654[4];
    /* +0x658 */ uint32_t         matchmaker_tag_capacity;
    /* +0x65C */ int32_t          matchmaker_tag_grow;        // low 31 bits: minimum number of elements added when the array grows (default 64); bit 31: always use the general heap
    /* +0x660 */ int32_t *        matchmaker_tags;            // DocInfo/MatchMakerTag values
};
```
<!-- /generated: struct:DocumentInfo -->

### Localized strings

The two 88-byte members at +0x008 and +0x060 are plain SSOString80 strings (8-byte header, 80 characters in place). There is no locale metadata in them.

<!-- generated: struct:SSOString80 -->
```c
struct SSOString80 {                    // 88 bytes (0x58)
    /* +0x00 */ uint32_t         size_x4;
    /* +0x04 */ uint32_t         cap_flags;
    /* +0x08 */ char             data[80];
};
```
<!-- /generated: struct:SSOString80 -->

The other strings are `SSOString300` (`desc_long`), `SSOString256` (`website_url`, `tutorial_file`, `cluster_parent`) and `SSOString260` (`icon_path`, a path record together with `icon_path_meta`). The number is the capacity including the NUL.

### Default Values

When the file cannot be parsed, the archive loader fills the struct with these defaults and sets the name to the archive's file name without extension:

| Field | Default |
|-------|---------|
| `flags` | 0 |
| `name`, `desc_short` | SSOString80 empty |
| `desc_long` | SSOString(300), length-prefixed mode |
| `mod_type` | 0 (the parser itself defaults to 1, Gameplay) |
| `website_url` | SSOString256 empty |
| `icon_path` | SSOString260 empty |
| `icon_path_meta` | length 0, the three offsets -1 (not computed) |
| `tutorial_type` | 0 |
| `tutorial_file` | SSOString256 empty |
| `tutorial_file_major`, `tutorial_file_minor` | 0 |
| `tutorial_variant_index` | 0 |
| `tutorial_game_speed`, `tutorial_variant_category` | 2, 0 (written as one int64) |
| `tutorial_variant_mode` | 0 |
| `cluster_parent` | SSOString256 empty |
| `matchmaker_tag_count` | 0 |
| `matchmaker_tag_capacity` | 0 |
| `matchmaker_tag_grow` | 64 |
| `matchmaker_tags` | NULL |

A deep copy duplicates 7 strings (name, short and long description, website, icon path, tutorial file, cluster parent), the scalar fields, and the dynamic int32 array. Destruction frees the heap buffers of the same 7 strings (at +0x008, +0x060, +0x0B8, +0x1F8, +0x300, +0x428, +0x548) and the array at +0x660.

## Load Pipeline

A single archive loader reads **both** DocumentInfo and MapInfo from the same archive, in sequence:

1. **DocumentInfo**: parsed with the generic structured (XML-like) parser directly into the document object. Only if this fails, default values are used and the document name is set to the archive's file name without extension.
2. **MapInfo**: read by the [MapInfo](mapinfo.md) reader, then the map dimensions are converted to world space: `width = MapInfo.width << 12`, `height = MapInfo.height << 12`, and float forms `(float)width * (1/4096)` (`0.00024414062`) and `(float)height * (1/4096)`.

The x4096 shift and x(1/4096) float conversion map tile coordinates to world-space units. The parent object receives the DocumentInfo at +0x2C0 and the MapInfo reader output at +0x9E0.

## Functions

Client functions, build 5.0.15.96921.

<!-- generated: functions:document-info -->
| Prototype | Purpose |
|---|---|
| `uint32_t DocumentInfo_ParseXml(DocumentInfo * info, const PathView * path, MapDocument * doc)` | Parses the DocumentInfo file into the structure; returns 0 or the error of the XML loader. It also fills lists that lie directly behind the 1640 bytes of DocumentInfo, so `info` must be the part inside a MapDocument. |
| `uint32_t MapDocument_LoadInfo(MapDocument * doc)` | Reads DocumentInfo, then MapInfo, and computes the world size; returns the MapInfo result, so a broken DocumentInfo is not an error. |
<!-- /generated: functions:document-info -->

## Parent MapDocument Layout (Partial)

The object is larger; only its first <!-- generated: size:MapDocument -->4888<!-- /generated: size:MapDocument --> bytes are shown. The parser looks up localized texts in the locale entries of `header` first.

<!-- generated: struct:MapDocument -->
```c
struct MapDocument {                    // 4888 bytes (0x1318)
    /* +0x0000 */ uint8_t          _pad_0[24];
    /* +0x0018 */ SSOPath288       archive_path;    // path of the archive; its base name is the fallback for the document name
    /* +0x0138 */ uint8_t          _pad_138[296];
    /* +0x0260 */ DocumentHeader   header;
    /* +0x02C0 */ DocumentInfo     doc_info;        // filled from the DocumentInfo file; the parser stores further lists directly behind this part
    /* +0x0928 */ uint8_t          _pad_928[184];
    /* +0x09E0 */ MapInfoObject    map_info;        // filled from the MapInfo file
    /* +0x1308 */ int32_t          world_width;     // map width times 4096
    /* +0x130C */ int32_t          world_height;    // map height times 4096
    /* +0x1310 */ float            world_width_f;   // world_width / 4096, so the width in cells
    /* +0x1314 */ float            world_height_f;  // world_height / 4096, so the height in cells
};
```
<!-- /generated: struct:MapDocument -->

## Relationship to Other Files

- **[document-header.md](document-header.md)**: Both are files within SC2 archives. DocumentHeader is binary; DocumentInfo is structured/XML. Both list the dependencies; localized texts of the DocumentHeader take precedence over DocumentInfo.
- **[mapinfo.md](mapinfo.md)**: Loaded by the same archive loader. DocumentInfo is read first, then MapInfo. Map dimensions from MapInfo are converted to world-space coordinates.
- **[sso-string.md](sso-string.md)**: Uses SSOString8 (16B), SSOString256 (264B), SSOString260 (272B), and a custom SSOString300 (312B, capacity 300).
- **Strings from the XML:** +0x1F8 `Website`, +0x300 `Icon`, +0x428 `Tutorial/File`, +0x548 `ClusterParent`.
