# DocumentHeader — Archive Metadata File Format

Binary file stored as `DocumentHeader` inside SC2Map/SC2Mod/SC2Campaign archives. Contains product identification, build version, dependency list, and locale path mappings. Read by the mod-loading pipeline during archive validation and dependency resolution.

## Binary Format

The file uses a versioned sequential binary layout. All multi-byte integers are little-endian. The current format version is **8**; the reader supports versions 0–8.

### On-Disk Layout

```
Offset  Size  Field               Version  Notes
─────────────────────────────────────────────────────────────────
0x00    4     fourcc               all      Product FourCC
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
    ---  var   dep_string                  ONE NUL-terminated string, `bnet:<Name>/<maj>.<min>/<id>[,file:<path>]`
                                            (parsed in memory into DocHeaderDep name / id / path, see below)
---     4     locale_count         >= 4    Locale entry count
  per locale:
    ---  2+n   locale_key                  u16 length + chars, no NUL (e.g. `0c00` "DocInfo/Name")
    ---  4     locale_id                   uint32 locale FourCC (bytes `SUne` = enUS)
    ---  2+n   locale_value                u16 length + chars, no NUL
---     4     (extra dword)        < 6     Skipped in v6+
---     14    (v4-5 legacy)        4–5     5 fields: DWORD, BYTE, BYTE, DWORD, DWORD
```

**Corrected 2026-12-20** (C, the DocumentHeader reader, checked against a real v8 file): each dependency is a single
NUL-terminated string. The former `dep_name` / `dep_path_name` / `dep_id` / `dep_path` / `dep_path_meta` rows described the
in-memory `DocHeaderDep`, not the file. The reader splits the string on `,`; the first part is matched against the `bnet:` prefix
(then name / `maj.min` u16 pair / numeric id, default 999) and the second against the `file:` prefix (path checked by the
engine's path validator); a string that fails to parse is dropped silently. The locale strings are u16-length-prefixed (the
length-prefixed branch of the string read primitive; the construction of the target SSOStrings was not checked, the bytes show
it). Real v8 example (user map): fourcc `H2CS`, version 8, flags `0x5332`, build `01 04 0a 04` / `0x12C0B` / `0x12C0B`,
field_18 0, field_1C = field_20, field_24 3, field_28 0, one dependency `bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod`,
13 locale entries. modkit's `writeDocumentHeader` writes this layout.

### Build ID Sub-Format

Three encoding variants depending on version:

| Version | Bytes Read | Layout |
|---------|-----------|--------|
| 0 | 8 (discarded) | Two DWORDs skipped, no build_id stored |
| 1–4 | 8 | 4 individual bytes + 1 DWORD → the reader duplicates the DWORD into both `build_lo` and `build_hi` |
| 5–8 | 12 | 4 individual bytes + 2 DWORDs (native 12-byte format) |

### Error Codes

| Code | Hex | Condition |
|------|-----|-----------|
| `536936462` | `0x2001000E` | FourCC mismatch — document type doesn't match expected product FourCC |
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
    /* +0x00 */ unsigned int    fourcc;      // product FourCC, validated against expected product FourCC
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
    /* +0x108 */ int64_t        id;          // dependency identifier
    /* +0x110 */ SSOString260   path;        // dependency archive path (capacity 260, 272 bytes)
    /* +0x220 */ unsigned int   path_byte_len; // plain char count (not size_x4 encoded)
    /* +0x224 */ int            dir_sep_off;  // cached FindDirSeparator result; -1 = not computed
    /* +0x228 */ int            field_228;    // reserved cache slot; -1 initially
    /* +0x22C */ int            ext_sep_off;  // cached FindExtSeparator result; -1 = not computed
};
```

The `path_byte_len` / `dir_sep_off` / `ext_sep_off` fields follow a lazy-cache pattern. Values of `-1` (0xFFFFFFFF) indicate uncomputed cache entries; they are lazily filled by the separator searches on first access during dependency validation.

### DocHeaderLocale

Locale-specific path mapping entries. Used to find the best locale-matched path for a given mod.

```c
struct DocHeaderLocale {                    // 48 bytes (0x30)
    /* +0x00 */ SSOString16    key;          // locale key string (capacity 16, 24 bytes)
    /* +0x18 */ unsigned int   locale_id;    // locale/region identifier
    /* +0x1C */ char           _pad_1C[4];
    /* +0x20 */ SSOString8     value;        // locale-specific path (capacity 8, 16 bytes)
};
```

### SSOString256

SSOString variant for 256-char capacity (used by DocHeaderDep names).

```c
struct SSOString256 {                       // 264 bytes (0x108)
    /* +0x00 */ unsigned int   size_x4;
    /* +0x04 */ unsigned int   cap_flags;
    /* +0x08 */ char           data[256];
};
```

## Read Pipeline

The file is read from the archive (via the archive reader, resolving the CDN cache path for NGDP-backed archives) and deserialized sequentially with the primitive reads of the layout above: raw bytes, strings (NUL-terminated for dependencies, u16-length-prefixed for locale entries), DWORD runs and the build ID (12-byte native form for v5+, 8-byte legacy form for v1-4 upgraded to 12 bytes by duplicating the DWORD). A primary path builds the dependency list for locale mods; a fallback path opens the DocumentHeader directly, and has an alternative variant that tries the NGDP read first and falls back to a raw stream read.

After reading, the caller validates:
1. `fourcc` equals the expected product FourCC (the product FourCC is cached once from the path root).
2. `version <= 8` - format version supported.

The validator then recursively processes `dep_entries` (stride 560 bytes) to validate the full dependency chain, and uses `locale_entries` for locale-specific path resolution.

No writer exists in the game client; the format is read-only from its perspective. Writing is handled by the Galaxy Editor toolchain.

## Locale Resolution

The locale resolver searches the locale entries array with a 4-level priority system:

| Priority | Condition | Meaning |
|----------|-----------|---------|
| 0 | First match found | Any locale entry matches the path |
| 1 | `locale_id` equals the cached locale region | Region-specific match |
| 2 | `locale_id` matches locale archive set | Locale data archive present |
| 3 | `locale_id` equals the cached locale data archive count | Exact locale match |
| 4 | `locale_id` equals the caller-specified locale hint | Caller-specified preferred locale |

Higher priority wins. If no match is found, the original path is returned unchanged. The resolver reports whether a locale-specific path was found.

Locale entries are deep-copied (strings duplicated) or moved (ownership transferred) when a header is copied.

## Relationship to Other Systems

- **Dependency manager**: The DocumentHeader's `dep_entries` drive recursive mod validation. The dependency manager's own runtime `DependencyEntry` (352 bytes) is a different struct that represents loaded mods, not serialized archive dependencies.
- **VFS Reader Framework**: DocumentHeader files are read through the standard virtual file system layer.
- **Path root**: The product FourCC identifies the document type and is cached from the path root for FourCC validation.
- **SSOString**: The structs use `SSOString256` (264B), `SSOString260` (272B), `SSOString16` (24B), and `SSOString8` (16B) containers.
