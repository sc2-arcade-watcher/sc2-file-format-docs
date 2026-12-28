# DocumentHeader — Archive Metadata File Format

Binary file stored as `DocumentHeader` inside SC2Map/SC2Mod/SC2Campaign archives. Contains product identification, build version, dependency list, and localized texts (document name, descriptions). Read by the mod-loading pipeline during archive validation and dependency resolution.

## Binary Format

The file uses a versioned sequential binary layout. All multi-byte integers are little-endian. The current format version is **8**; the reader supports versions 0–8.

### Read order

Fields follow each other without padding. A field exists in the file only in the versions given; otherwise it keeps the value after "otherwise", or stays empty.

<!-- generated: stream:document_header -->
**DocumentHeader**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `fourcc` | `u32` |  | all |  |
| `format_version` | `u32` |  | all |  |
| `flags` | `u32` |  | all |  |
|  | `bytes[8]` |  | up to 0 | read and ignored |
| `build_major` | `u8` |  | 1+ | otherwise `0` |
| `build_minor` | `u8` |  | 1+ | otherwise `0` |
| `build_revision` | `u8` |  | 1+ | otherwise `0` |
| `build_flag` | `u8` |  | 1+ | otherwise `0` |
| `build_lo` | `u32` |  | 1–4 | otherwise `0`; also sets `build_hi` |
| `build_lo` | `u32` |  | 5+ | otherwise `0` |
| `build_hi` | `u32` |  | 5+ | otherwise `0` |
| `field_18` | `i32` |  | all | meaning unknown |
| `field_1c` | `u32` |  | 2+ | otherwise `0`; meaning unknown |
| `field_20` | `u32` |  | 3+ | otherwise `0`; meaning unknown |
|  | `strz` |  | up to 7 | capped at `256`; read and ignored |
| `field_24` | `u32` |  | all | meaning unknown |
| `field_28` | `u32` |  | all | meaning unknown |
| `dep_count` | `u32` |  | 7+ | otherwise `0` |
| `dependencies` | `strz` | dep_count | 7+ | capped at `1024`; bnet:<name>/<major>.<minor>/<id> or file:<path>, or both with a comma between them; the client leaves out entries that it cannot parse |
| `locale_count` | `u32` |  | 4+ | otherwise `0` |
| `texts` | `DocumentText` | locale_count | 4+ |  |
|  | `u32` |  | 4–5 | read and ignored |
|  | `bytes[14]` |  | 4–5 | read and ignored |

**DocumentText**

| Field | Type | Count | Versions | Notes |
|---|---|---|---|---|
| `key` | `str16` |  | all | for example DocInfo/Name |
| `locale_id` | `u32` |  | all | locale FourCC; the bytes SUne are enUS |
| `value` | `str16` |  | all |  |
<!-- /generated: stream:document_header -->

Checked on real files: version 8; other versions follow the client's reader.

**Dependencies.** Each dependency is a single NUL-terminated string: `bnet:<Name>/<major>.<minor>/<id>`, `file:<path>`, or both, separated by a comma. Real files hold `bnet:...,file:...` and `file:...` alone. The in-memory `DocHeaderDep` (name, ID, path) is made from it:

1. The reader splits the string on `,`; one part is enough.
2. A part that starts with `bnet:` gives the name, two 16-bit version numbers and the numeric ID. When the text does not hold exactly two `/`, its first part is skipped. A missing version counts as 0.0 and a missing ID as 999.
3. A part that starts with `file:` gives the path, which the engine's path validator checks. Without a `bnet:` part, name and ID stay empty (0).
4. A string that cannot be parsed is dropped silently, so the client may keep fewer entries than `dep_count`.

**Localized texts.** Keys and values have a u16 length in front and no NUL, for example `0c 00` followed by `DocInfo/Name`.

**Example** (version 8, a user map): fourcc `H2CS`, flags `0x5332`, build `01 04 0a 04` / `0x12C0B` / `0x12C0B`, field_18 0, field_1C = field_20, field_24 3, field_28 0, one dependency `bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod`, 13 locale entries. The four build bytes look like flags, major, minor and revision of game version 4.10.4 with build 76811 = `0x12C0B`, which does not fit the field names (unverified). modkit's `writeDocumentHeader` writes this layout.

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
| 0 | Base: fourcc, version, flags, 8 unused bytes, field_18, one unused string, field_24, field_28 |
| 1 | The 8 unused bytes became the build_id (4 bytes + 1 DWORD) |
| 2 | Added: field_1C |
| 3 | Added: field_20 |
| 4 | Added: locale entries array, one unused DWORD, 5 legacy fields (14 bytes total: DWORD+BYTE+BYTE+DWORD+DWORD) |
| 5 | Expanded: build_id to 12 bytes (added build_hi DWORD) |
| 6 | Removed: v4-5 legacy fields (14 bytes), extra DWORD after locale entries |
| 7 | Added: dependency entries array |
| 8 | Removed: deprecated name string (was read and discarded in v<8) |

## In-Memory Structures

### DocumentHeader

<!-- generated: struct:DocumentHeader -->
```c
struct DocumentHeader {                 // 96 bytes (0x60)
    /* +0x00 */ uint32_t         fourcc;        // must equal the document FourCC of the running product
    /* +0x04 */ uint32_t         version;       // file format version 0..8
    /* +0x08 */ uint32_t         flags;         // stored in every version
    /* +0x0C */ uint8_t          build_major;
    /* +0x0D */ uint8_t          build_minor;
    /* +0x0E */ uint8_t          build_revision;
    /* +0x0F */ uint8_t          build_flag;
    /* +0x10 */ uint32_t         build_lo;      // versions 1 to 4 store one build number, which fills both members
    /* +0x14 */ uint32_t         build_hi;      // stored from version 5; before that a copy of build_lo
    /* +0x18 */ int32_t          field_18;      // stored in every version; -1 when nothing was read
    /* +0x1C */ uint32_t         field_1C;      // stored from version 2
    /* +0x20 */ uint32_t         field_20;      // stored from version 3
    /* +0x24 */ uint32_t         field_24;
    /* +0x28 */ uint32_t         field_28;
    /* +0x2C */ char             _pad_2C[4];
    /* +0x30 */ uint32_t         dep_count;     // stored from version 7; dependencies that cannot be parsed are left out
    /* +0x34 */ char             _pad_34[4];
    /* +0x38 */ uint32_t         dep_capacity;
    /* +0x3C */ uint32_t         dep_grow;      // minimum number of entries added when the array grows; default 8
    /* +0x40 */ DocHeaderDep *   dep_entries;
    /* +0x48 */ uint32_t         locale_count;  // stored from version 4
    /* +0x4C */ char             _pad_4C[4];
    /* +0x50 */ uint32_t         locale_capacity;
    /* +0x54 */ uint32_t         locale_grow;   // minimum number of entries added when the array grows; default 8
    /* +0x58 */ DocHeaderLocale * locale_entries;
};
```
<!-- /generated: struct:DocumentHeader -->

### DocHeaderDep

Each dependency entry in the DocumentHeader. Contains the dependency archive name, an ID, and the archive path with lazy-computed parse cache metadata.

<!-- generated: struct:DocHeaderDep -->
```c
struct DocHeaderDep {                   // 560 bytes (0x230)
    /* +0x000 */ SSOString256     name;           // name part of the bnet: reference, at most 255 characters
    /* +0x108 */ int64_t          id;             // low half: major and minor version (16 bits each); high half: Battle.net ID, 999 when it is missing
    /* +0x110 */ SSOString260     path;           // path part of the file: reference, at most 259 characters
    /* +0x220 */ uint32_t         path_byte_len;  // length of the path in bytes
    /* +0x224 */ int32_t          root_end;       // cached offset of the end of the drive or network-share prefix (0 = none); -1 = not computed yet
    /* +0x228 */ int32_t          file_start;     // cached offset of the file name; -1 = not computed yet
    /* +0x22C */ int32_t          ext_start;      // cached offset of the file extension; -1 = not computed yet
};
```
<!-- /generated: struct:DocHeaderDep -->

The four values behind `path` are its length and three cached offsets (end of the drive or share prefix, file name, extension). `-1` (0xFFFFFFFF) means not computed yet; they are filled on first use.

### DocHeaderLocale

Localized texts of the document, <!-- generated: size:DocHeaderLocale -->48<!-- /generated: size:DocHeaderLocale --> bytes per entry in memory. An entry holds the text of one string key (for example `DocInfo/Name`) in one locale.

<!-- generated: struct:DocHeaderLocale -->
```c
struct DocHeaderLocale {                // 48 bytes (0x30)
    /* +0x00 */ SSOString24      key;        // string key, for example DocInfo/Name; length-prefixed in the file
    /* +0x18 */ uint32_t         locale_id;  // locale FourCC, for example enUS; an entry of the same language is accepted when the exact locale is missing
    /* +0x1C */ char             _pad[4];
    /* +0x20 */ SSOString8       value;      // text for this key and locale; length-prefixed in the file
};
```
<!-- /generated: struct:DocHeaderLocale -->

### SSOString256

SSOString variant for 256-char capacity (used by DocHeaderDep names).

<!-- generated: struct:SSOString256 -->
```c
struct SSOString256 {                   // 264 bytes (0x108)
    /* +0x000 */ uint32_t         size_x4;
    /* +0x004 */ uint32_t         cap_flags;
    /* +0x008 */ char             data[256];
};
```
<!-- /generated: struct:SSOString256 -->

## Read Pipeline

The file is read from the archive (via the archive reader, resolving the CDN cache path for NGDP-backed archives) and deserialized sequentially with the primitive reads of the layout above: raw bytes, strings (NUL-terminated for dependencies, u16-length-prefixed for locale entries), DWORD runs and the build ID (12-byte native form for v5+, 8-byte legacy form for v1-4 upgraded to 12 bytes by duplicating the DWORD). A primary path builds the dependency list for locale mods; a fallback path opens the DocumentHeader directly, and has an alternative variant that tries the NGDP read first and falls back to a raw stream read.

After reading, the caller validates:
1. `fourcc` equals the expected product FourCC (the product FourCC is cached once from the path root).
2. `version <= 8` - format version supported.

The validator then recursively processes `dep_entries` (<!-- generated: size:DocHeaderDep -->560<!-- /generated: size:DocHeaderDep --> bytes each) to validate the full dependency chain. The `locale_entries` serve text lookups such as the localized document name.

No writer exists in the game client; the format is read-only from its perspective. Writing is handled by the Galaxy Editor toolchain.

## Locale Resolution

The locale resolver searches the entries with the wanted string key and ranks them by locale:

| Priority | Condition | Meaning |
|----------|-----------|---------|
| 0 | First match found | Any entry with the key |
| 1 | `locale_id` equals a second locale that the client keeps | Fallback locale (unverified) |
| 2 | Same language as the client's locale | Language match: the first two letters are equal |
| 3 | `locale_id` equals the client's locale | Exact locale match; ends the search |
| 4 | `locale_id` equals the caller-specified locale | Caller-specified preferred locale |

Higher priority wins. The search stops at the first exact match (priority 3), so a later entry with the caller's locale is not seen. The resolver reports whether an entry was found.

Locale entries are deep-copied (strings duplicated) or moved (ownership transferred) when a header is copied.

## Functions

Client functions, build 5.0.15.96921. The stream type and its read functions are described in [archive-system.md](archive-system.md#stream-functions).

<!-- generated: functions:document-header -->
| Prototype | Purpose |
|---|---|
| `void DocumentHeader_Read(StreamContext ** stream, DocumentHeader * hdr)` | Reads a whole DocumentHeader file; on a wrong FourCC or a version above 8 it stops after the first 8 bytes. |
| `void DocumentBuildId_Read(StreamContext ** stream, DocumentBuildId * build_id)` | Reads the 12-byte build ID of header versions 5 to 8. |
| `void DocumentBuildIdV1_Read(StreamContext ** stream, DocumentBuildIdV1 * build_id)` | Reads the 8-byte build ID of header versions 1 to 4. |
| `void DocumentBuildId_FromV1(DocumentBuildId * dst, const DocumentBuildIdV1 * src)` | Widens the 8-byte form: the single build number fills both build fields. |
| `bool DocumentHeader_FindLocaleText(const DocumentHeader * hdr, const StrView * key, SSOStringHeader * out, const uint32_t * locale)` | Finds the localized text of a key such as DocInfo/Name by locale rank; without a match it copies the key and returns false. |
| `uint32_t DocumentHeader_ReadFromPath(const PathView * path, DocumentHeader * hdr)` | Opens the archive at a path, reads its DocumentHeader and checks FourCC and version; returns 0 or an error code. |
| `uint32_t DocumentHeader_ReadFromArchive(ReaderSlot * archive, DocumentHeader * hdr)` | Reads and checks the DocumentHeader of an archive that is already open; if the file does not open by name, it reads a memory block obtained from the archive. |
| `bool DocHeaderDep_Parse(DocHeaderDep * out, const StrView * text)` | Parses one dependency string: at most two parts separated by a comma; false if a part is not valid. |
| `bool DocHeaderDep_ParsePart(const StrView * part, DocHeaderDep * out)` | Parses one part: `bnet:` gives the name, the version pair and the ID (999 when missing), `file:` gives the path. |
<!-- /generated: functions:document-header -->

<!-- generated: struct:DocumentBuildId -->
```c
struct DocumentBuildId {                // 12 bytes (0xC)
    /* +0x00 */ uint8_t          build_major;  // same member names as in DocumentHeader; their meaning is unverified
    /* +0x01 */ uint8_t          build_minor;
    /* +0x02 */ uint8_t          build_revision;
    /* +0x03 */ uint8_t          build_flag;
    /* +0x04 */ uint32_t         build_lo;
    /* +0x08 */ uint32_t         build_hi;
};
```
<!-- /generated: struct:DocumentBuildId -->

<!-- generated: struct:DocumentBuildIdV1 -->
```c
struct DocumentBuildIdV1 {              // 8 bytes (0x8)
    /* +0x00 */ uint8_t          build_major;
    /* +0x01 */ uint8_t          build_minor;
    /* +0x02 */ uint8_t          build_revision;
    /* +0x03 */ uint8_t          build_flag;
    /* +0x04 */ uint32_t         build;
};
```
<!-- /generated: struct:DocumentBuildIdV1 -->

## Relationship to Other Systems

- **Dependency manager**: The DocumentHeader's `dep_entries` drive recursive mod validation. The dependency manager's own runtime `DependencyEntry` (352 bytes) is a different struct that represents loaded mods, not serialized archive dependencies.
- **VFS Reader Framework**: DocumentHeader files are read through the standard virtual file system layer.
- **Path root**: The product FourCC identifies the document type and is cached from the path root for FourCC validation.
- **SSOString**: The structs use `SSOString256` (264B), `SSOString260` (272B), `SSOString24` (24 bytes, capacity 16), and `SSOString8` (16B) containers.
