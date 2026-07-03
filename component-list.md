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
| `<Components>` | root | Container element. Matched by `XmlHandler__MatchRootElement`. |
| `<DataComponent>` | `<Components>` | One per component file. Text content is the file name within the archive. |

### Attributes (on `<DataComponent>`)

| Attribute | Required | Description |
|-----------|----------|-------------|
| `Type` | yes | 4-character FourCC identifying the component type (see enum below). |
| `Locale` | no | 4-character locale code (e.g. `enUS`, `frFR`). Only meaningful for `text` (GameText) components. |
| `Optimized` | no | Presence indicates optimized mode. Written as empty value; sets byte flag at document+2136. |

### Legacy Tag Names

The parser registers both PascalCase and lowercase tag/attribute variants for backwards compatibility:

| PascalCase | Lowercase |
|-----------|-----------|
| `DataComponent` | `component` |
| `Type` | `type` |
| `Locale` | `locale` |
| `Optimized` | `optimized` |

Tag registration is performed by `ComponentList__XmlHandler__RegisterTags`.

## ComponentType Enum

15 component types, stored as `unsigned __int32`. The switch in both reader and writer maps an internal index (0-14) to a big-endian FourCC integer.

```cpp
enum ComponentType : unsigned __int32 {
    COMP_INFO = 0,   // 'info' (0x696E666F) -> DocumentInfo
    COMP_TEXT = 1,   // 'text' (0x74657874) -> GameText
    COMP_GADA = 2,   // 'gada' (0x67616461) -> GameData
    COMP_ATTR = 3,   // 'attr' (0x61747472) -> Attributes
    COMP_AIAI = 4,   // 'aiai' (0x61696169) -> CustomAI
    COMP_UIUI = 5,   // 'uiui' (0x75697569) -> (product-specific, from PathRoot+840)
    COMP_CUTS = 6,   // 'cuts' (0x63757473) -> Cutscenes/Index
    COMP_FONT = 7,   // 'font' (0x666F6E74) -> (product-specific, from PathRoot+840)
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

Each type's default file name is stored in an SSOString global initialized at CRT startup. `ComponentType__GetNameString` maps index to name.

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

Types 5 (`uiui`) and 7 (`font`) get their names dynamically from the PathRoot product configuration singleton at runtime offset +840.

### Read Filter

When the document flags field (`*(doc + 16) & 2`) is set, types `attr` (3), `aiai` (4), and `trig` (12) are excluded during read. This filters out editor-only component types when loading in a non-editor context.

## In-Memory Structures

### ComponentEntry (312 bytes, stride 0x138)

```c
struct ComponentEntry {                // 312 bytes (0x138)
    /* +0x000 */ int             type_index;       // ComponentType enum (0-14)
    /* +0x004 */ int             locale_fourcc;     // FourCC locale (e.g. 'enUS'), 0 for non-text
    /* +0x008 */ unsigned int    sso_len_flags;     // SSOString length << 2 | control flags
    /* +0x00C */ unsigned int    sso_heap_flags;    // bit 1: heap-allocated, bit 0: heap-owned
    /* +0x010 */ char            name_path[280];    // inline SSOString buffer (component file name)
    /* +0x128 */ void           *component_obj;     // loaded component object (vtable-based), NULL if not loaded
    /* +0x130 */ unsigned __int8 loaded_flag;       // 1 = component loaded/verified, 0 = not loaded
    /* +0x131 */ char            _pad[7];
};
```

The SSOString at +0x08 uses the standard engine SSO layout: when `sso_heap_flags & 2 == 0`, `name_path` contains the inline string; when set, `name_path[0:8]` is a `char*` to heap-allocated data.

### Document Component Array (at document+0x828)

```c
struct ComponentEntryArray {           // base: document + 0x828
    /* +0x00 */ int32_t         count;            // active entry count
    /* +0x08 */ int32_t         capacity;         // allocated slot count
    /* +0x0C */ int32_t         grow_step;        // minimum growth (init: 8)
    /* +0x10 */ ComponentEntry *data;              // pointer to entry array
};
// document + 0x52C: int32_t default_locale — fallback locale for text components with locale_fourcc==0
```

### XML Handler Object (1048 bytes)

```c
struct ComponentList__XmlHandler {     // ~1048 bytes
    /* +0x000 */ void           *vtable;
    // ... base XmlHandler fields (0x008 - 0x2EF) ...
    /* +0x2F0 */ void           *document;        // pointer to ComponentList document object
    /* +0x2F8 */ unsigned __int8 optimized_flag;  // 1 if <Optimized> attribute was present
    /* +0x2FC */ int             current_fourcc;   // FourCC of current <DataComponent> Type attribute
    /* +0x300 */ int             current_locale;   // locale FourCC of current element
    /* +0x308 */ SSOString       current_name;     // text content of current element (component name)
};
```

Offsets 0x2F0, 0x2F8, 0x2FC, 0x300 derived from `ComponentList__XmlHandler__OnElement`: stores document at +752, optimized at +760, fourcc at +764, locale at +768, name SSOString at +776.

## Parsing Logic

### Read Path (`ComponentList__XmlHandler__Read`)

Matches the `<Components>` root element, iterates children. Each child element is mapped to a `ComponentType` via a 15-way FourCC switch, then components are written as XML elements with `Type`/`Locale` attributes. Applies doc flags filter (excludes `attr`/`aiai`/`trig` when `doc+16 & 2`).

### Element Callback (`ComponentList__XmlHandler__OnElement`)

Per-element callback with three event types:
- **Start**: reads `Type` FourCC into handler+764, reads `Locale` into handler+768, detects `Optimized` flag into handler+760.
- **End**: maps FourCC to `ComponentType` index via 15-way switch, calls `AddOrUpdateEntry`.
- **Text**: stores element text content (component name) into handler+776.

### Entry Management

- `ComponentList__Document__AddOrUpdateEntry`: searches array at doc+2088 for matching (type, locale) pair. If found, updates name_path and component_obj. If not found, appends new 312-byte entry.
- `ComponentList__Document__FindEntry`: searches for (type, locale) match. For `COMP_TEXT` with locale==0, falls back to `default_locale` at doc+0x52C. Returns entry index or -1.

### Write Path (`ComponentList__XmlHandler__Write`)

Iterates `ComponentEntryArray` entries, maps each `type_index` to FourCC, writes `<DataComponent>` elements.

## Key Functions

### Document Operations

```c
bool __fastcall ComponentList__Document__LoadFile(
    void *doc,          // ComponentList document object
    __int64 a2          // load context
);
// Loads ComponentList.SC2Components from archive. Builds file path from
// global file name ("ComponentList"), opens via VFS, parses XML through
// XmlHandler__ParseDocument, stores optimized flag at doc+2136.
// Returns true on success.
```

```c
void __fastcall ComponentList__Document__AddOrUpdateEntry(
    void *doc,              // ComponentList document object
    int type_index,         // ComponentType enum value (0-14)
    int *locale_ptr,        // pointer to locale FourCC int
    char **name_path_sv     // string-view {ptr, ptr+len} of component name
);
// Searches array at doc+2088 for matching (type, locale) pair.
// If found: updates name_path and component_obj.
// If not found: appends new 312-byte entry via AppendEntry.
```

```c
int __fastcall ComponentList__Document__FindEntry(
    void *doc,
    int type_index,
    int locale_fourcc
);
// Searches for (type, locale) match. For COMP_TEXT with locale==0,
// falls back to default_locale at doc+0x52C. Returns entry index or -1.
```

```c
void __fastcall ComponentList__Document__GetEntryNamePath(
    void *doc,
    unsigned int index,     // entry index (0-based)
    void *out_ssostring     // receives SSOString name_path copy
);
// Returns the SSOString name_path from entry at data[index] + 8.
```

```c
void* __fastcall ComponentList__Document__GetComponentObj(
    void *doc,
    int type_index,
    int locale_fourcc
);
// Returns the component_obj pointer for a given (type, locale) pair.
```

```c
void __fastcall ComponentList__Document__LoadComponent(
    void *doc,
    int type_index,
    int locale_fourcc
);
// Loads a single component: creates component_obj via factory, calls vtable
// load/verify slot, sets loaded_flag=1.
```

```c
void __fastcall ComponentList__Document__UnloadComponent(
    void *doc,
    int type_index,
    int locale_fourcc
);
// Unloads: calls component_obj dtor, NULLs pointer, resets loaded_flag=0.
```

```c
void __fastcall ComponentList__Document__UnloadAllComponents(void *doc);
// Iterates all entries and calls UnloadComponent for each.
```

```c
void __fastcall ComponentList__Document__DestroyEntries(void *doc);
// Destroys all entries: dtors component_obj, destroys SSOString name_path,
// frees the dynamic array.
```

```c
void __fastcall ComponentList__Document__AppendEntry(
    void *entry_array,      // pointer to ComponentEntryArray at doc+0x828
    void *src_entry         // source ComponentEntry to copy
);
// Appends a new 312-byte entry. Grows array if count >= capacity.
```

### XML Handler

```c
void __fastcall ComponentList__XmlHandler__ctor(
    void *handler,          // 1048-byte allocation
    void *doc,              // ComponentList document object
    void *stream_in,        // XML input stream
    __int64 a4
);
// Sets vtable, stores doc at +752, calls RegisterTags.
```

```c
void __fastcall ComponentList__XmlHandler__RegisterTags(void *handler);
// Registers 4 tag/attribute pairs in both lowercase and PascalCase:
// {component/DataComponent, type/Type, locale/Locale, optimized/Optimized}
// Sets handler+408 = 0.
```

```c
void __fastcall ComponentList__XmlHandler__OnElement(
    void *handler,
    int event_type,         // 0=start, 1=end, 2=text
    void *element_data
);
// Per-element callback. On start: reads Type FourCC -> handler+764,
// reads Locale -> handler+768, detects optimized flag -> handler+760.
// On end: maps FourCC to ComponentType index via 15-way switch,
// calls AddOrUpdateEntry. On text: stores name in handler+776.
```

```c
unsigned int __fastcall ComponentList__XmlHandler__Read(
    void *handler,
    void *stream
);
// Reads ComponentList XML. Matches <Components> root, iterates children.
// Each child is mapped to ComponentType via FourCC switch.
// Applies doc flags filter (excludes attr/aiai/trig when doc+16 & 2).
```

```c
unsigned int __fastcall ComponentList__XmlHandler__Write(
    void *handler,
    void *stream,
    int *component_array    // ComponentEntryArray: {count, padding, data_ptr}
);
// Writes ComponentList XML. Iterates component_array entries,
// maps each type_index to FourCC, writes <DataComponent> elements.
```

### Type Utilities

```c
void __fastcall ComponentType__GetNameString(
    int type_index,         // ComponentType enum value (0-14)
    void *out_ssostring     // receives SSOString with component name
);
// Maps type index to default component name string (e.g. 0 -> "DocumentInfo").
// Reads from per-type SSOString globals initialized at CRT startup.
```
