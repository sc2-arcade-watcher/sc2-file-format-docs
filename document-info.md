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

## Load Pipeline

A single archive loader reads **both** DocumentInfo and MapInfo from the same archive, in sequence:

1. **DocumentInfo**: parsed with the generic structured (XML-like) parser; the file extension is extracted from the archive path, and the result is copied into the document object.
2. **MapInfo**: read by the [MapInfo](mapinfo.md) reader, then the map dimensions are converted to world space: `width = MapInfo.width << 12`, `height = MapInfo.height << 12`, and float forms `(float)width * (1/4096)` (`0.00024414062`) and `(float)height * (1/4096)`.

The x4096 shift and x(1/4096) float conversion map tile coordinates to world-space units.

## Relationship to Other Files

- **[document-header.md](document-header.md)**: Both are files within SC2 archives. DocumentHeader is binary; DocumentInfo is structured/XML. DocumentHeader handles dependency chains; DocumentInfo holds document metadata.
- **[mapinfo.md](mapinfo.md)**: Loaded by the same archive loader. DocumentInfo is read first, then MapInfo. Map dimensions from MapInfo are converted to world-space coordinates.
