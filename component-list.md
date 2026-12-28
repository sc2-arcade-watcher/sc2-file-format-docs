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
| `<Optimized>` | `<Components>` | Optional, empty. Its presence sets the document's optimized flag. |

### Attributes (on `<DataComponent>`)

| Attribute | Required | Description |
|-----------|----------|-------------|
| `Type` | yes | 4-character FourCC identifying the component type (see enum below). |
| `Locale` | no | 4-character locale code (e.g. `enUS`, `frFR`). Only meaningful for `text` (GameText) components. |

### Legacy Tag Names

The parser registers both PascalCase and lowercase variants for backwards compatibility (`Type` and `Locale` are attributes, the other two are elements):

| PascalCase | Lowercase |
|-----------|-----------|
| `DataComponent` | `component` |
| `Type` | `type` |
| `Locale` | `locale` |
| `Optimized` | `optimized` |

## ComponentType Enum

15 component types, stored as `uint32_t`. The switch in both reader and writer maps an internal index (0-14) to a big-endian FourCC integer.

<!-- generated: enum:ComponentType -->
```c
enum ComponentType : uint32_t {
    COMP_INFO = 0,
    COMP_TEXT = 1,
    COMP_GADA = 2,
    COMP_ATTR = 3,
    COMP_AIAI = 4,
    COMP_UIUI = 5,
    COMP_CUTS = 6,
    COMP_FONT = 7,
    COMP_MAPI = 8,
    COMP_TERR = 9,
    COMP_PLOB = 0xa,
    COMP_REGI = 0xb,
    COMP_TRIG = 0xc,
    COMP_CINE = 0xd,
    COMP_STDI = 0xe,
    COMP_COUNT = 0xf,
};
```
<!-- /generated: enum:ComponentType -->

### Component Name Defaults

Each type has a default file name; the component type name lookup maps index to name. The number is the FourCC as a big-endian integer.

| Index | FourCC | Number | Default Name |
|-------|--------|--------|-------------|
| 0 | `info` | `0x696E666F` | `DocumentInfo` |
| 1 | `text` | `0x74657874` | `GameText` |
| 2 | `gada` | `0x67616461` | `GameData` |
| 3 | `attr` | `0x61747472` | `Attributes` |
| 4 | `aiai` | `0x61696169` | `CustomAI` |
| 5 | `uiui` | `0x75697569` | *(dynamic)* |
| 6 | `cuts` | `0x63757473` | `Cutscenes/Index` |
| 7 | `font` | `0x666F6E74` | *(dynamic)* |
| 8 | `mapi` | `0x6D617069` | `MapInfo` |
| 9 | `terr` | `0x74657272` | `t3Terrain.xml` |
| 10 | `plob` | `0x706C6F62` | `Objects` |
| 11 | `regi` | `0x72656769` | `Regions` |
| 12 | `trig` | `0x74726967` | `Triggers` |
| 13 | `cine` | `0x63696E65` | `Cinematics` |
| 14 | `stdi` | `0x73746469` | `StandardInfo.xml` |

Types 5 (`uiui`) and 7 (`font`) get their names at runtime from the product configuration (path root singleton, offset +840).

### Write Filter

When bit 1 of the document flags field (document +16, mask 2) is set, the types `attr` (3), `aiai` (4), and `trig` (12) are left out when the list is written. Reading has no filter.

## Entry Model

Each entry in the document's component array holds:

| Field | Description |
|-------|-------------|
| `type_index` | `ComponentType` value (0-14) |
| `locale_fourcc` | Locale FourCC (e.g. `enUS`); 0 for non-text components |
| `name` | Component file name, a path record that starts with an [SSOString](sso-string.md) |
| `component_obj` | Loaded component object, NULL if not loaded |
| `loaded_flag` | 1 if the component is loaded/verified |

The array grows by at least its growth step. The document also holds a `default_locale` (document +0x52C) used as a fallback for `text` components whose locale is 0.

### In-Memory Structures

#### ComponentEntry

<!-- generated: struct:ComponentEntry -->
```c
struct ComponentEntry {                 // 312 bytes (0x138)
    /* +0x000 */ int32_t          type_index;     // 0..14
    /* +0x004 */ int32_t          locale_fourcc;  // locale FourCC, for example enUS; 0 for components without a locale
    /* +0x008 */ SSOPath288       name;           // file name inside the archive, from the element text
    /* +0x128 */ void *           component_obj;  // destroyed and cleared when the entry gets a new name
    /* +0x130 */ uint8_t          loaded_flag;    // cleared when the entry is added or gets a new name
    /* +0x131 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:ComponentEntry -->

The name at +0x08 is a 288-byte path record: an [SSOString](sso-string.md) with capacity 260, followed by its length and three cached offsets.

#### Document Component Array (at document +0x828)

<!-- generated: struct:ComponentEntryArray -->
```c
struct ComponentEntryArray {            // 24 bytes (0x18)
    /* +0x00 */ int32_t          count;      // number of entries in use
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ uint32_t         capacity;   // number of entries the array can hold (unverified)
    /* +0x0C */ uint32_t         grow_step;  // minimum number of entries added when the array grows (unverified)
    /* +0x10 */ ComponentEntry * data;       // count entries of 312 bytes
};
```
<!-- /generated: struct:ComponentEntryArray -->

#### XML Handler Object

The first 752 bytes belong to the general XML handler.

<!-- generated: struct:ComponentListXmlHandler -->
```c
struct ComponentListXmlHandler {        // 1048 bytes (0x418)
    /* +0x000 */ uint8_t          base[752];
    /* +0x2F0 */ void *           document;       // the component list that receives the entries
    /* +0x2F8 */ uint8_t          optimized;      // 1 after an Optimized element was seen
    /* +0x2F9 */ uint8_t          _pad_2F9[3];
    /* +0x2FC */ int32_t          type_fourcc;    // type attribute of the current DataComponent element
    /* +0x300 */ int32_t          locale_fourcc;  // locale attribute of the current element, 0 when missing; text components then get the default locale
    /* +0x304 */ uint32_t         _pad_304;
    /* +0x308 */ SSOString260     name;           // text of the current element
};
```
<!-- /generated: struct:ComponentListXmlHandler -->

The offsets 0x2F0, 0x2F8, 0x2FC, 0x300 and 0x308 (752, 760, 764, 768, 776 decimal) are those used by the per-element callback.

## Parsing Logic

### Read Path

Matches the `<Components>` root element and iterates its children. Each `<DataComponent>` is handled by a per-element callback with three event types:
- **Start**: reads the `Type` FourCC and `Locale`, and detects the `<Optimized>` element.
- **End**: maps the FourCC to a `ComponentType` index via a 15-way switch and adds or updates the entry.
- **Text**: stores the element text (component name).

Reading applies no filter; every element with a known `Type` is added.

### Entry Management

- **Add or update**: searches the array for a matching (type, locale) pair. If found, destroys the loaded component object, stores the new name and clears `loaded_flag`; if not, appends a new entry.
- **Find**: searches for a (type, locale) match. For `COMP_TEXT` with locale 0, falls back to `default_locale`. Returns whether there is such an entry.

### Component Lifecycle

Loading a component creates its object via a factory and sets `loaded_flag`. Unloading destroys the object, clears the pointer and resets `loaded_flag`. Destroying the entry array destroys all objects and name strings and frees the array.

### Write Path

Writes an empty `<Optimized>` element if the flag is set, then iterates the component entries, maps each `type_index` to its FourCC, and writes `<DataComponent>` elements with `Type`/`Locale` attributes (subject to the write filter above).

### File Load

Loading builds the path from the file name `ComponentList`, opens it from the archive, parses the XML and records the `Optimized` flag.

## Functions

Editor functions, build 5.0.15.96921. `document` is the Editor's component list document, whose class layout is not published.

<!-- generated: functions:component-list -->
| Prototype | Purpose |
|---|---|
| `void ComponentType_GetDefaultName(ComponentType type, SSOStringHeader * out)` | Editor: Copies the default file name of a component type; leaves `out` unchanged for other values. |
| `bool ComponentList_Load(void * document, const PathView * archive_path)` | Editor: Opens the archive, reads its component list into the document and keeps the Optimized flag; true on success. |
| `void ComponentListXmlHandler_OnEvent(ComponentListXmlHandler * self, int32_t event, const void * data)` | Editor: XML callback: event 0 = start of an element, 1 = end, 2 = text; `data` holds the attributes at `+0x08` and the text view at `+0x10`. |
| `void ComponentList_AddOrUpdate(void * document, ComponentType type, const int32_t * locale, const PathView * name)` | Editor: Renames the entry with this type and locale, or adds one. |
| `bool ComponentList_Contains(const void * document, ComponentType type, const int32_t * locale)` | Editor: True if the list has an entry with this type and locale. |
| `uint32_t ComponentListXmlHandler_WriteDocument(ComponentListXmlHandler * self, void * unknown_target)` | Editor: Writes the component list of the document; returns 0 or an error code. The meaning of the second parameter is unknown. |
<!-- /generated: functions:component-list -->
