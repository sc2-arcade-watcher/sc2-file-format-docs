# SC2 DocumentHeader Binary Format Specification

This document describes the binary format of `DocumentHeader` files found inside StarCraft 2 map (`.SC2Map`) and mod (`.SC2Mod`) archives. The format stores metadata: document version, dependencies, and localized key-value attributes (name, description, patch notes, player names, etc.).

All multi-byte integer values are **little-endian**. All strings are **UTF-8** encoded.

## Overview

```
┌─────────────────────────┐
│  Fixed Header (48 bytes) │
├─────────────────────────┤
│  Dependency Strings      │  dep_count × null-terminated strings
├─────────────────────────┤
│  Attribute Count (u32)   │
├─────────────────────────┤
│  Attribute Entries       │  attr_count × {key_len, key, locale, val_len, val}
└─────────────────────────┘
```

## FourCC Convention

The file uses standard **little-endian FourCC** encoding, common across SC2/Blizzard formats. The 4-byte magic is stored with the bytes reversed relative to the logical identifier:

| Bytes (hex)      | Stored as | FourCC | Meaning                 |
|------------------|-----------|--------|-------------------------|
| `48 32 43 53`    | `H2CS`    | `SC2H` | StarCraft 2 Header      |
| `6F 72 65 48`    | `oreH`    | `Hero` | Heroes of the Storm     |

The game tag at offset 0x08 follows the same convention:

| Bytes (hex)      | FourCC       | Notes             |
|------------------|--------------|-------------------|
| `32 53 00 00`    | `S2\0\0`     | StarCraft 2       |
| `6F 72 65 48`    | `Hero`       | Heroes of the Storm |

## Fixed Header (48 bytes)

| Offset | Size | Type   | Field          | Description |
|--------|------|--------|----------------|-------------|
| 0x00   | 4    | char[4]| `magic`        | FourCC identifier. `H2CS` (SC2H) or `oreH` (Hero). |
| 0x04   | 4    | u32    | `header_const` | Always `8`. Purpose unknown (possibly sub-header size or format revision). |
| 0x08   | 4    | char[4]| `game_tag`     | Game identifier FourCC. `2S\0\0` for SC2, `oreH` for Heroes. |
| 0x0C   | 1    | u8     | `ver_major`    | Version major. Observed range: 1 (SC2H). |
| 0x0D   | 1    | u8     | `ver_minor`    | Version minor. Observed: 3–5. |
| 0x0E   | 1    | u8     | `ver_patch`    | Version patch. Observed: 0–13. |
| 0x0F   | 1    | u8     | `ver_extra`    | Version extra. Observed: 0–15. |
| 0x10   | 4    | u32    | `build_a`      | Build/revision number. Observed range: ~30,000–100,000. |
| 0x14   | 4    | u32    | `build_b`      | Secondary build number. Usually identical to `build_a` (270/372 files). When different, typically lower by a small amount. |
| 0x18   | 4    | u32    | `flags`        | Bit flags. Observed values: `0` (233 files), `2` (139 files). |
| 0x1C   | 4    | u32    | `hash_a`       | Content hash or checksum. |
| 0x20   | 4    | u32    | `hash_b`       | Secondary hash. Usually identical to `hash_a` (346/372 files). |
| 0x24   | 4    | u32    | `field_0x24`   | Unknown. Values 0–15 observed across 372 files. Most common: 0 (140), 1 (84), 10 (45). |
| 0x28   | 4    | u32    | `reserved`     | Always `0` in all observed files. |
| 0x2C   | 4    | u32    | `dep_count`    | Number of dependency strings that follow. |

### Version String

The four version bytes at 0x0C–0x0F form a dotted version string: `{ver_major}.{ver_minor}.{ver_patch}.{ver_extra}`. 94 distinct versions observed across 372 files. Most common: `1.5.0.15` (19), `1.4.3.0` (19), `1.4.4.0` (17).

## Dependency Strings

Immediately after the 48-byte header, `dep_count` null-terminated UTF-8 strings appear sequentially. Each string describes a dependency in one of two formats:

### Format 1: Battle.net hosted dependency
```
bnet:<name>/<major>.<minor>/<build_id>,file:<path>
```
Example: `bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod`

### Format 2: Local file reference
```
file:<path>
```
Example: `file:Mods\ThoughtsInChaos.SC2Mod`

### Notes
- File paths use either `/` or `\` as separators (not normalized).
- Extensions observed: `.SC2Mod`, `.SC2Campaign`, `.SC2Map`.
- Dependency count ranges from 0 to 12 in the sample set.
- 178 unique dependency strings observed across 372 files.
- Most files (191) have exactly 1 dependency; 44 have none.

## Attribute Section

Immediately after the last dependency string (or after the header if `dep_count` is 0):

### Attribute Count

| Size | Type | Description |
|------|------|-------------|
| 4    | u32  | Number of attribute entries that follow. |

Observed range: 0–1886 attributes per file, median 7.

### Attribute Entry (repeated `attr_count` times)

Each entry has the following layout:

| Size     | Type    | Field        | Description |
|----------|---------|--------------|-------------|
| 2        | u16     | `key_len`    | Byte length of the key string. |
| key_len  | char[]  | `key`        | UTF-8 key string. **Not** null-terminated. |
| 4        | char[4] | `locale_tag` | Locale identifier (see Locale Tags below). |
| 2        | u16     | `val_len`    | Byte length of the value string. |
| val_len  | char[]  | `value`      | UTF-8 value string. **Not** null-terminated. May be empty (`val_len` = 0). |

## Locale Tags

The 4-byte locale tag encodes an SC2 locale code using byte-pair reversal. Given a locale like `enUS`, split into language (`en`) and region (`US`), then the tag is:

```
tag = reverse(region) + reverse(language) = "SU" + "ne" = "SUne"
```

To decode: `locale = tag[1] + tag[0] + tag[3] + tag[2]`

### Observed Locale Tags

| Tag (ASCII) | Decoded | Language                  | Count  |
|-------------|---------|---------------------------|--------|
| `SUne`      | USen    | English (US)              | 11,405 |
| `RKok`      | KRko    | Korean                    | 1,771  |
| `NChz`      | CNzh    | Chinese (Simplified)      | 1,465  |
| `WThz`      | TWzh    | Chinese (Traditional)     | 1,269  |
| `TIti`      | ITit    | Italian                   | 691    |
| `SEse`      | ESes    | Spanish (Spain)           | 687    |
| `XMse`      | MXes    | Spanish (Latin America)   | 620    |
| `EDed`      | DEde    | German                    | 586    |
| `LPlp`      | PLpl    | Polish                    | 579    |
| `RFrf`      | FRfr    | French                    | 573    |
| `URur`      | RUru    | Russian                   | 573    |
| `RBtp`      | BRpt    | Portuguese (Brazil)       | 573    |
| `BGne`      | GBen    | English (UK)              | 426    |

## Attribute Key Namespaces

All observed keys fall into three top-level namespaces:

### `DocInfo/` (1,133 unique keys)

| Key Pattern               | Description                        |
|---------------------------|------------------------------------|
| `DocInfo/Name`            | Document display name              |
| `DocInfo/DescShort`       | Short description                  |
| `DocInfo/DescLong`        | Long description                   |
| `DocInfo/Author`          | Author name                        |
| `DocInfo/Website`         | Author website                     |
| `DocInfo/PatchNote###`    | Patch notes (numbered 001–1637)    |
| `DocInfo/Screenshot##`    | Screenshot references (01–05)      |
| `DocInfo/ScreenshotHowToPlay##` | How-to-play screenshots (01–05) |
| `DocInfo/HowToPlayBasic##`      | Basic how-to-play text (00–02) |
| `DocInfo/HowToPlayAdvanced##`   | Advanced how-to-play text (00–04) |
| `DocInfo/HowToPlayWinning00`    | Winning strategy text         |
| `DocInfo/HowToPlaySummaryHeaderTitle` | Summary header title   |
| `DocInfo/HowToPlaySummary00`    | Summary text                  |
| `DocInfo/HowToPlayMapObjective00` | Map objective text          |
| `DocInfo/HowToPlayMapMechanic01`  | Map mechanic text           |
| `DocInfo/HowToPlayAdditionalInfo##` | Additional info (00–04)   |

### `MapInfo/` (24 unique keys)

| Key Pattern               | Description                        |
|---------------------------|------------------------------------|
| `MapInfo/Player##/Name`   | Player slot names (00–15)          |
| `MapInfo/Team##/Name`     | Team names (00–07)                 |

### `LoadingScreen/` (123 unique keys)

| Key Pattern                  | Description                     |
|------------------------------|---------------------------------|
| `LoadingScreen/Title`        | Loading screen title            |
| `LoadingScreen/Subtitle`     | Loading screen subtitle         |
| `LoadingScreen/TextBody`     | Loading screen body text        |
| `LoadingScreen/Tip`          | General tip text                |
| `LoadingScreen/TipRestart`   | Restart tip text                |
| `LoadingScreen/Help##`       | Help text entries (00–50)       |
| `LoadingScreen/HelpIntro##`  | Intro help text (00+)           |
| `LoadingScreen/Empty`        | Empty placeholder                |
| `LoadingScreen/ArcadiaHelp##`| Arcadia-specific help (00–11)   |
| `LoadingScreen/KoboldsHint###`| Kobolds & Catacombs hints (001–036) |
| `LoadingScreen/<MapName>/Help#` | Map-specific help text       |

## Hero Variant Differences

One file in the sample set uses the `Hero` FourCC instead of `SC2H`. The header layout is the same 48 bytes, but the post-header structure has **2 extra bytes** (observed as `00 00`) between the dependency section and the attribute count:

```
SC2H: [48-byte header] [dep strings] [u32 attr_count] [attributes]
Hero: [48-byte header] [dep strings] [2 bytes padding] [u32 attr_count] [attributes]
```

The attribute entry format (key/locale/value) is identical to SC2H. Reader implementations should check the FourCC at offset 0x00 and add a 2-byte skip before the attribute count when reading `Hero` files.

### Hero Header Field Differences

- `game_tag` at 0x08: `oreH` (FourCC `Hero`) instead of `2S\0\0`.
- Version and build fields at 0x0C–0x17 may use a different encoding scheme (only 1 sample available; insufficient data to fully characterize).

## Reading Pseudocode

```python
def read_document_header(data: bytes) -> dict:
    # 1. Fixed header
    magic = data[0:4]  # b"H2CS" or b"oreH"
    fourcc = magic[::-1].decode("ascii")
    
    header_const = u32(data, 0x04)   # always 8
    game_tag     = data[0x08:0x0C]
    version      = (data[0x0C], data[0x0D], data[0x0E], data[0x0F])
    build_a      = u32(data, 0x10)
    build_b      = u32(data, 0x14)
    flags        = u32(data, 0x18)
    hash_a       = u32(data, 0x1C)
    hash_b       = u32(data, 0x20)
    field_0x24   = u32(data, 0x24)
    reserved     = u32(data, 0x28)
    dep_count    = u32(data, 0x2C)
    
    pos = 48  # 0x30
    
    # 2. Dependency strings (null-terminated)
    dependencies = []
    for _ in range(dep_count):
        end = data.index(b"\x00", pos)
        dependencies.append(data[pos:end].decode("utf-8"))
        pos = end + 1
    
    # 3. Hero variant: skip 2 extra bytes
    if fourcc == "Hero":
        pos += 2
    
    # 4. Attribute count
    attr_count = u32(data, pos)
    pos += 4
    
    # 5. Attribute entries
    attributes = []
    for _ in range(attr_count):
        key_len = u16(data, pos); pos += 2
        key = data[pos:pos+key_len].decode("utf-8"); pos += key_len
        locale_tag = data[pos:pos+4].decode("ascii"); pos += 4
        val_len = u16(data, pos); pos += 2
        value = data[pos:pos+val_len].decode("utf-8"); pos += val_len
        attributes.append((key, locale_tag, value))
    
    assert pos == len(data), f"Trailing bytes: {len(data) - pos}"
    return { "fourcc": fourcc, "version": version, ... }
```

## Writing Pseudocode

```python
def write_document_header(header: dict, deps: list[str], attrs: list[tuple]) -> bytes:
    buf = bytearray()
    
    # 1. Fixed header
    fourcc = header["fourcc"]  # "SC2H" or "Hero"
    buf += fourcc[::-1].encode("ascii")               # magic
    buf += pack_u32(8)                                  # header_const
    buf += header["game_tag"]                           # 4 bytes
    buf += bytes(header["version"])                     # 4 × u8
    buf += pack_u32(header["build_a"])
    buf += pack_u32(header["build_b"])
    buf += pack_u32(header["flags"])
    buf += pack_u32(header["hash_a"])
    buf += pack_u32(header["hash_b"])
    buf += pack_u32(header["field_0x24"])
    buf += pack_u32(0)                                  # reserved
    buf += pack_u32(len(deps))                          # dep_count
    
    # 2. Dependency strings
    for dep in deps:
        buf += dep.encode("utf-8") + b"\x00"
    
    # 3. Hero variant: add 2-byte padding
    if fourcc == "Hero":
        buf += b"\x00\x00"
    
    # 4. Attribute count + entries
    buf += pack_u32(len(attrs))
    for key, locale_tag, value in attrs:
        key_bytes = key.encode("utf-8")
        val_bytes = value.encode("utf-8")
        buf += pack_u16(len(key_bytes))
        buf += key_bytes
        buf += locale_tag.encode("ascii")               # 4 bytes
        buf += pack_u16(len(val_bytes))
        buf += val_bytes
    
    return bytes(buf)
```

## Validation Checklist

A correct reader/writer should verify:

1. Magic is `H2CS` or `oreH` at offset 0x00.
2. `header_const` at 0x04 equals `8`.
3. Total bytes consumed equals file size (no trailing bytes).
4. All locale tags are exactly 4 ASCII bytes.
5. `key_len` and `val_len` do not exceed remaining file size.
6. Dependency strings contain no embedded nulls (single `\x00` terminator each).
