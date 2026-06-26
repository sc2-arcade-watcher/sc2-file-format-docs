# DocumentHeader — Archive Metadata File Format

Binary file stored as `DocumentHeader` inside SC2Map/SC2Mod/SC2Campaign archives. Contains product identification, build version, dependency list, and locale path mappings. Read by the mod-loading pipeline during archive validation and dependency resolution.

Build: S2C 96921 (imagebase `0x140000000`).

## Binary Format

The file uses a versioned sequential binary layout. All multi-byte integers are little-endian. The current format version is **8**; the reader supports versions 0–8.

### On-Disk Layout

```
Offset  Size  Field               Version  Notes
─────────────────────────────────────────────────────────────────
0x00    4     fourcc               all      Product FourCC (PathRoot+0x390)
0x04    4     version              all      Format version (0–8)
0x08    4     flags                >= 1     (v0: skip 8 bytes instead)
0x0C    12    build_id             >= 1     See §Build ID
  .0C   1      major
  .0D   1      minor
  .0E   1      revision
  .0F   1      build_flag
  .10   4      build_lo                    (v1-4: read 8B, duplicate DWORD)
  .14   4      build_hi            >= 5
---     4     field_18             all      Default -1 (read-preserve pattern)
---     4     field_1C             >= 2
---     4     field_20             >= 3
---     var   deprecated_name      < 8     Null-terminated string (read & discarded)
---     4     field_24             all
---     4     field_28             all
---     4     dep_count            >= 7     Dependency entry count
  per dep:
    ---  var   dep_name                    Null-terminated string → SSOString256
    ---  var   dep_path_name               Null-terminated string → SSOString256 (validated)
    ---  8     dep_id                      uint64 identifier
    ---  var   dep_path                    Null-terminated string → SSOString260
    ---  16    dep_path_meta               4× uint32 (byte_len, dir_sep, reserved, ext_sep)
---     4     locale_count         >= 4    Locale entry count
  per locale:
    ---  var   locale_key                  Null-terminated string → SSOString16
    ---  4     locale_id                   uint32 (region/locale identifier)
    ---  var   locale_value                Null-terminated string → SSOString8
---     4     (extra dword)        < 6     Skipped in v6+
---     14    (v4-5 legacy)        4–5     5 fields: DWORD, BYTE, BYTE, DWORD, DWORD
```

### Build ID Sub-Format

Three encoding variants depending on version:

| Version | Bytes Read | Layout |
|---------|-----------|--------|
| 0 | 8 (discarded) | Two DWORDs skipped, no build_id stored |
| 1–4 | 8 | 4 individual bytes + 1 DWORD → `BuildId__Convert_v1_to_v5` duplicates the DWORD into both `build_lo` and `build_hi` |
| 5–8 | 12 | 4 individual bytes + 2 DWORDs (native 12-byte format) |

### Error Codes

| Code | Hex | Condition |
|------|-----|-----------|
| `536936462` | `0x2001000E` | FourCC mismatch — document type doesn't match `g_DocumentHeader_Fourcc` |
| `536936463` | `0x2001000F` | Version > 8 — unsupported format version |
| `537067531` | `0x2003000B` | Not found — archive does not contain a DocumentHeader file |

### Version History

| Version | Changes |
|---------|---------|
| 0 | Base: fourcc, version, skip 8B legacy build, field_18, field_24, field_28 |
| 1 | Added: 8-byte build_id (4 bytes + 1 DWORD), flags field |
| 2 | Added: field_1C |
| 3 | Added: field_20 |
| 4 | Added: locale entries array, 5 legacy fields (14 bytes total: DWORD+BYTE+BYTE+DWORD+DWORD) |
| 5 | Expanded: build_id to 12 bytes (added build_hi DWORD) |
| 6 | Removed: v4-5 legacy fields (14 bytes), extra DWORD after locale entries |
| 7 | Added: dependency entries array |
| 8 | Removed: deprecated name string (was read and discarded in v<8) |

## In-Memory Structures

### DocumentHeader

```c
struct DocumentHeader {                     // 96 bytes (0x60)
    /* +0x00 */ unsigned int    fourcc;      // product FourCC, validated against g_DocumentHeader_Fourcc
    /* +0x04 */ unsigned int    version;     // format version (max 8)
    /* +0x08 */ unsigned int    flags;       // (version > 0; v0 skips 8 bytes)
    /* +0x0C */ unsigned char   build_major;
    /* +0x0D */ unsigned char   build_minor;
    /* +0x0E */ unsigned char   build_revision;
    /* +0x0F */ unsigned char   build_flag;
    /* +0x10 */ unsigned int    build_lo;    // (v<5: duplicated from single source)
    /* +0x14 */ unsigned int    build_hi;    // (v>=5: separate field)
    /* +0x18 */ int             field_18;    // default -1 (sentinel)
    /* +0x1C */ unsigned int    field_1C;    // (v>=2)
    /* +0x20 */ unsigned int    field_20;    // (v>=3)
    /* +0x24 */ unsigned int    field_24;
    /* +0x28 */ unsigned int    field_28;
    /* +0x2C */ char            _pad_2C[4];
    /* +0x30 */ unsigned int    dep_count;   // (v>=7)
    /* +0x34 */ char            _pad_34[4];
    /* +0x38 */ unsigned int    dep_capacity;
    /* +0x3C */ unsigned int    dep_grow;    // init 8
    /* +0x40 */ DocHeaderDep   *dep_entries;
    /* +0x48 */ unsigned int    locale_count; // (v>=4)
    /* +0x4C */ char            _pad_4C[4];
    /* +0x50 */ unsigned int    locale_capacity;
    /* +0x54 */ unsigned int    locale_grow; // init 8
    /* +0x58 */ DocHeaderLocale *locale_entries;
};
```

### DocHeaderDep

Each dependency entry in the DocumentHeader. Contains the dependency archive name, an ID, and the archive path with lazy-computed parse cache metadata.

```c
struct DocHeaderDep {                       // 560 bytes (0x230)
    /* +0x000 */ SSOString256   name;        // dependency name (capacity 256, 264 bytes)
    /* +0x108 */ __int64        id;          // dependency identifier
    /* +0x110 */ SSOString260   path;        // dependency archive path (capacity 260, 272 bytes)
    /* +0x220 */ unsigned int   path_byte_len; // plain char count (not size_x4 encoded)
    /* +0x224 */ int            dir_sep_off;  // cached FindDirSeparator result; -1 = not computed
    /* +0x228 */ int            field_228;    // reserved cache slot; -1 initially
    /* +0x22C */ int            ext_sep_off;  // cached FindExtSeparator result; -1 = not computed
};
```

The `path_byte_len` / `dir_sep_off` / `ext_sep_off` fields follow the same lazy-cache pattern as `DependencyEntry` in the CDependencyManager (see [dependency-manager.md](../dependency-manager.md)). Values of `-1` (0xFFFFFFFF) indicate uncomputed cache entries; they are lazily filled by `SSOString__FindDirSeparator` (`0x140185DB0`) and `SSOString__FindExtSeparator` (`0x140185FE0`) on first access in `ModPath__MatchAndValidate`.

### DocHeaderLocale

Locale-specific path mapping entries. Used by `DocumentHeader__ResolveLocalePath` to find the best locale-matched path for a given mod.

```c
struct DocHeaderLocale {                    // 48 bytes (0x30)
    /* +0x00 */ SSOString16    key;          // locale key string (capacity 16, 24 bytes)
    /* +0x18 */ unsigned int   locale_id;    // locale/region identifier
    /* +0x1C */ char           _pad_1C[4];
    /* +0x20 */ SSOString8     value;        // locale-specific path (capacity 8, 16 bytes)
};
```

### SSOString256

New SSOString variant for 256-char capacity (used by DocHeaderDep names).

```c
struct SSOString256 {                       // 264 bytes (0x108)
    /* +0x00 */ unsigned int   size_x4;
    /* +0x04 */ unsigned int   cap_flags;
    /* +0x08 */ char           data[256];
};
```

See [sso-string.md](../sso-string.md) for the SSOString encoding scheme.

## Read Pipeline

```
ModPath__MatchAndValidate (0x140B28C60)
  ├─ LocaleMod__BuildDependencyList (0x140B2ABD0) — primary path
  └─ ModPath__ResolveFallback (0x140B277D0) — fallback path
       ├─ ModPath__OpenArchive (0x140B28590)
       │    ├─ NGDP__KeyToLocalCachePath — resolve CDN cache
       │    └─ VFS__ArchiveManager__OpenReader — open archive
       ├─ VFS__CFileHandle__NGDP__Read — read DocumentHeader file bytes
       └─ DocumentHeader__Read (0x140B27120) — deserialize into struct
            ├─ StreamReader__ReadBytes (0x140123C20) — read N bytes
            ├─ StreamReader__ReadString (0x14018C4E0) — read null-terminated string
            ├─ StreamReader__ReadDwords (0x14018C980) — read N DWORDs
            ├─ BuildId__Read_v5 (0x1401237F0) — 12-byte build ID
            ├─ BuildId__Read_v1 (0x1401238A0) — 8-byte build ID (legacy)
            └─ BuildId__Convert_v1_to_v5 (0x140123B90) — upgrade 8→12 bytes
```

After reading, the caller validates:
1. `hdr->fourcc == g_DocumentHeader_Fourcc` — product type match
2. `hdr->version <= 8` — format version supported

Then `ModPath__MatchAndValidate` recursively processes `dep_entries` (stride 560 bytes) to validate the full dependency chain, and uses `locale_entries` via `DocumentHeader__ResolveLocalePath` for locale-specific path resolution.

**No write function exists** in this binary. The DocumentHeader file format is read-only from the game client's perspective. Writing is handled by the Galaxy Editor toolchain (not present in this build).

## Locale Resolution

`DocumentHeader__ResolveLocalePath` (`0x140B27BC0`) searches the locale entries array with a 4-level priority system:

| Priority | Condition | Meaning |
|----------|-----------|---------|
| 0 | First match found | Any locale entry matches the path |
| 1 | `locale_id == g_CachedLocaleRegion` | Region-specific match |
| 2 | `locale_id` matches locale archive set | Locale data archive present |
| 3 | `locale_id == g_CachedLocaleDataArchiveCount` | Exact locale match |
| 4 | `locale_id == *locale_hint` | Caller-specified preferred locale |

Higher priority wins. If no match is found, the original path is returned unchanged.

## Function Catalog

```c
// DocumentHeader__StaticInit @ 0x140019C70
void DocumentHeader__StaticInit();
// Registers "DocumentHeader" type name in serialization catalog.
// Initializes g_DocumentHeader_TypeName (SSOString260 at 0x14436CF60).
// Registers atexit(DocumentHeader__StaticDtor).
```

```c
// DocumentHeader__Read @ 0x140B27120
void __fastcall DocumentHeader__Read(
    void           **stream,  // stream reader context
    DocumentHeader  *hdr      // output struct (96 bytes, caller-allocated)
);
// Core parser. Deserializes binary DocumentHeader file into struct.
// Versioned format (v0–v8). Validates fourcc against g_DocumentHeader_Fourcc.
```

```c
// ModPath__ResolveFallback @ 0x140B277D0
unsigned int __fastcall ModPath__ResolveFallback(
    __int64          a1,      // mod path resolution context
    DocumentHeader  *hdr      // output: parsed DocumentHeader
);
// Opens DocumentHeader from archive via VFS, calls DocumentHeader__Read,
// validates fourcc+version. Returns 0 on success, error code on failure.
```

```c
// ModPath__ResolveFallback__Alt @ 0x140B279B0
unsigned int __fastcall ModPath__ResolveFallback__Alt(
    __int64          a1,      // reader slot
    DocumentHeader  *hdr      // output: parsed DocumentHeader
);
// Alternative read path. Tries NGDP read first; on failure, falls back to
// raw stream read. Same validation as ModPath__ResolveFallback.
```

```c
// DocumentHeader__ResolveLocalePath @ 0x140B27BC0
char __fastcall DocumentHeader__ResolveLocalePath(
    DocumentHeader  *hdr,          // parsed header with locale_entries
    __int64          mod_path,     // path to resolve
    __int64          out_path,     // output: resolved locale path
    unsigned int    *locale_hint   // preferred locale ID
);
// Searches locale_entries for best match using 4-level priority.
// Returns 1 if a locale-specific path was found, 0 if using original.
```

```c
// PathRoot__CacheProductFourcc @ 0x140033910
void PathRoot__CacheProductFourcc();
// Reads PathRoot+0x390 into g_DocumentHeader_Fourcc (0x1447D845C).
```

```c
// ModPath__OpenArchive @ 0x140B28590
unsigned int __fastcall ModPath__OpenArchive(
    __int64          context,   // mod path resolution context
    unsigned int    *path_info, // archive path + metadata
    int              flags      // open flags
);
// Opens an archive for DocumentHeader reading. Resolves NGDP cache path,
// initializes reader slots, calls VFS__ArchiveManager__OpenReader.
```

```c
// DocumentHeader__CopyLocaleEntries @ 0x140B27630
void __fastcall DocumentHeader__CopyLocaleEntries(
    DocHeaderLocale *dst,
    DocHeaderLocale *src,
    int              count
);
// Copies locale entries via SSOString__Init (deep copy of strings).
```

```c
// DocumentHeader__MoveLocaleEntries @ 0x140B276E0
void __fastcall DocumentHeader__MoveLocaleEntries(
    DocHeaderLocale *dst,
    DocHeaderLocale *src,
    int              count
);
// Moves locale entries (transfers ownership, cleans up source strings).
```

## Globals

| Address | Name | Type | Purpose |
|---------|------|------|---------|
| `0x1447D845C` | `g_DocumentHeader_Fourcc` | `uint32` | Expected product FourCC, set from `PathRoot+0x390` |
| `0x14436CF60` | `g_DocumentHeader_TypeName` | `SSOString260` | Holds `"DocumentHeader"` for serialization catalog |
| `0x14436D070` | `g_DocumentHeader_TypeId` | `uint32` | Derived: `g_DocumentHeader_TypeName.size_x4 >> 2` |

## Relationship to Other Systems

- **CDependencyManager** ([dependency-manager.md](../dependency-manager.md)): The DocumentHeader's `dep_entries` drive recursive mod validation in `ModPath__MatchAndValidate`. The CDependencyManager's own `DependencyEntry` (352 bytes) is a *different* struct that represents runtime-loaded mods, not serialized archive dependencies.
- **VFS Reader Framework** ([vfs-readers.md](../vfs-readers.md)): DocumentHeader files are read via `VFS__CFileHandle__NGDP__Read` through the standard VFS layer.
- **PathRoot** ([pathroot-system.md](../pathroot-system.md)): The product FourCC at `PathRoot+0x390` identifies the document type.
- **SSOString** ([sso-string.md](../sso-string.md)): The structs use `SSOString256` (264B), `SSOString260` (272B), `SSOString16` (24B), and `SSOString8` (16B) containers.
