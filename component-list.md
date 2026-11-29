# ComponentList.SC2Components

The ComponentList file declares which data component files exist within an SC2 archive (`.SC2Map`, `.SC2Mod`, `.SC2Campaign`). Each component has a FourCC type code, an optional locale, and a file name that the engine uses to locate the corresponding data file inside the archive.

Archive path: `ComponentList.SC2Components`  
Editor file type string: `EDSTR_FILETYPEOS_COMPONENTLIST`  
Product path template: `<product>.ComponentList`

## XML Format

```xml
<?xml version="1.0" encoding="utf-8"?>
<Components>
    <DataComponent Type="gada">GameData</DataComponent>
    <DataComponent Type="text" Locale="enUS">GameText</DataComponent>
    <DataComponent Type="info">DocumentInfo</DataComponent>
    <DataComponent Type="mapi">MapInfo</DataComponent>
    <DataComponent Type="trig">Triggers</DataComponent>
    <DataComponent Type="terr">t3Terrain.xml</DataComponent>
    <DataComponent Type="plob">Objects</DataComponent>
    <DataComponent Type="regi">Regions</DataComponent>
    <DataComponent Type="aiai">CustomAI</DataComponent>
    <DataComponent Type="text" Locale="frFR">GameText</DataComponent>
</Components>
```

### Elements

| Element | Parent | Description |
|---------|--------|-------------|
| `<Components>` | root | Container element. Matched as the root element. |
| `<DataComponent>` | `<Components>` | One per component file. Text content is the file name within the archive. |

### Attributes (on `<DataComponent>`)

| Attribute | Required | Description |
|-----------|----------|-------------|
| `Type` | yes | 4-character FourCC identifying the component type (see enum below). |
| `Locale` | no | 4-character locale code (e.g. `enUS`, `frFR`). Only meaningful for `text` (GameText) components. |
| `Optimized` | no | Presence indicates optimized mode. Written as empty value; sets the document's optimized flag. |

### Legacy Tag Names

The parser registers both PascalCase and lowercase tag/attribute variants for backwards compatibility:

| PascalCase | Lowercase |
|-----------|-----------|
| `DataComponent` | `component` |
| `Type` | `type` |
| `Locale` | `locale` |
| `Optimized` | `optimized` |

## ComponentType Enum

15 component types, stored as `uint32_t`. The switch in both reader and writer maps an internal index (0-14) to a big-endian FourCC integer.

```cpp
enum ComponentType : uint32_t {
    COMP_INFO = 0,   // 'info' (0x696E666F) -> DocumentInfo
    COMP_TEXT = 1,   // 'text' (0x74657874) -> GameText
    COMP_GADA = 2,   // 'gada' (0x67616461) -> GameData
    COMP_ATTR = 3,   // 'attr' (0x61747472) -> Attributes
    COMP_AIAI = 4,   // 'aiai' (0x61696169) -> CustomAI
    COMP_UIUI = 5,   // 'uiui' (0x75697569) -> (product-specific)
    COMP_CUTS = 6,   // 'cuts' (0x63757473) -> Cutscenes/Index
    COMP_FONT = 7,   // 'font' (0x666F6E74) -> (product-specific)
    COMP_MAPI = 8,   // 'mapi' (0x6D617069) -> MapInfo
    COMP_TERR = 9,   // 'terr' (0x74657272) -> t3Terrain.xml
    COMP_PLOB = 10,  // 'plob' (0x706C6F62) -> Objects
    COMP_REGI = 11,  // 'regi' (0x72656769) -> Regions
    COMP_TRIG = 12,  // 'trig' (0x74726967) -> Triggers
    COMP_CINE = 13,  // 'cine' (0x63696E65) -> Cinematics
    COMP_STDI = 14,  // 'stdi' (0x73746469) -> StandardInfo.xml
    COMP_COUNT = 15
};
```

### Component Name Defaults

Each type has a default file name; the component type name lookup maps index to name.

| Index | FourCC | Default Name |
|-------|--------|-------------|
| 0 | `info` | `DocumentInfo` |
| 1 | `text` | `GameText` |
| 2 | `gada` | `GameData` |
| 3 | `attr` | `Attributes` |
| 4 | `aiai` | `CustomAI` |
| 5 | `uiui` | *(dynamic)* |
| 6 | `cuts` | `Cutscenes/Index` |
| 7 | `font` | *(dynamic)* |
| 8 | `mapi` | `MapInfo` |
| 9 | `terr` | `t3Terrain.xml` |
| 10 | `plob` | `Objects` |
| 11 | `regi` | `Regions` |
| 12 | `trig` | `Triggers` |
| 13 | `cine` | `Cinematics` |
| 14 | `stdi` | `StandardInfo.xml` |

Types 5 (`uiui`) and 7 (`font`) get their names from the product configuration at runtime.

### Read Filter

When bit 1 of the document flags field (offset +16) is set, types `attr` (3), `aiai` (4), and `trig` (12) are excluded during read. This filters out editor-only component types when loading in a non-editor context.

## Entry Model

Each entry in the document's component array holds:

| Field | Description |
|-------|-------------|
| `type_index` | `ComponentType` value (0-14) |
| `locale_fourcc` | Locale FourCC (e.g. `enUS`); 0 for non-text components |
| `name_path` | Component file name, stored as an [SSOString](sso-string.md) |
| `component_obj` | Loaded component object, NULL if not loaded |
| `loaded_flag` | 1 if the component is loaded/verified |

The array grows in steps of at least 8 entries. The document also holds a `default_locale` used as a fallback for `text` components whose locale is 0.

## Parsing Logic

### Read Path

Matches the `<Components>` root element and iterates its children. Each `<DataComponent>` is handled by a per-element callback with three event types:
- **Start**: reads the `Type` FourCC and `Locale`, and detects the `Optimized` flag.
- **End**: maps the FourCC to a `ComponentType` index via a 15-way switch and adds or updates the entry.
- **Text**: stores the element text (component name).

The read filter described above excludes `attr`/`aiai`/`trig` when document flag bit 1 is set.

### Entry Management

- **Add or update**: searches the array for a matching (type, locale) pair. If found, updates `name_path` and `component_obj`; if not, appends a new entry.
- **Find**: searches for a (type, locale) match. For `COMP_TEXT` with locale 0, falls back to `default_locale`. Returns the entry index or -1.

### Component Lifecycle

Loading a component creates its object via a factory and sets `loaded_flag`. Unloading destroys the object, clears the pointer and resets `loaded_flag`. Destroying the entry array destroys all objects and name strings and frees the array.

### Write Path

Iterates the component entries, maps each `type_index` to its FourCC, and writes `<DataComponent>` elements with `Type`/`Locale` attributes.

### File Load

Loading builds the path from the file name `ComponentList`, opens it from the archive, parses the XML and records the `Optimized` flag.
