# BSN Versioned Format: Battle.net Depot Files (s2mh, s2mi, s2gs, s2qh)

The self-describing ("versioned") BSN serialization used for depot/cache files. It is not the bit-packed
`BSN::Hard` wire format. Codec: [`scripts/bsn_versioned.py`](scripts/bsn_versioned.py) (decode to named JSON, encode
back, schema export, `--selftest`). The type schema it needs is bundled as
[`data/bsn-versioned-schema-96921.json`](data/bsn-versioned-schema-96921.json) (see section 4).

For the type-code grammar that the compiled schemas use, see [bsn-bytecode-grammar.md](bsn-bytecode-grammar.md) and
[bsn-codeinfo-types.md](bsn-codeinfo-types.md).

**Builds:** observed on Editor `SC2Editor_x64` 96921 and client `SC2_x64` 96921 (S2C). The format and field tags are
identical in the Global 96883 schema: both corpora decode the same way with either build's schema.

**Corpora checked** (all values byte-identical after decode, named JSON, encode):

| Corpus | s2mh | s2mi | s2gs | s2qh |
|---|---|---|---|---|
| CN depot | 1226 | 412 | 2 | none |
| Global Battle.net cache | 5715 | 759 | 48 | 58 |

Field-by-field cross-check against an independent s2mh / s2mi decoder (all files in both corpora): no
disagreements. The only exception: that decoder sometimes strips the leading NUL of a label FourCC such as `\0WoL`.

---

## 1. Wire grammar

Each value starts with a tag byte. The decoder is type-driven: it walks the compiled type in step with the stream and
rejects a tag that does not match the expected kind. Only the skip routine reads tags generically.

| Kind (TypeInfo code) | Tag | Payload |
|---|---|---|
| Array (1) | `0x00` | vint count (unsigned), elements |
| BitArray (3) | `0x01` | vint nbits, `ceil(nbits/8)` bytes |
| AsciiString (2), Blob (4), String (0xF) | `0x02` | vint length, bytes (no terminator) |
| Choice (6) | `0x03` | vint variant `tagValue` (signed), value |
| Optional (0xB) | `0x04` | u8 present (0/1), value if present |
| Struct (0xE) | `0x05` | vint count, count x (vint field tag (signed), value) |
| Bool (5) | `0x06` | 1 byte |
| FourCC (8), Real32 (0xC) | `0x07` | 4 bytes, **big-endian** (a FourCC's characters in order; IEEE bits for Real32) |
| Real64 (0xD) | `0x08` | 8 bytes, big-endian |
| Int (9), Enum (7) | `0x09` | vint, raw value (the schema bound `base` is **not** subtracted) |
| Null (0xA) | none | **no bytes** |
| Indirection (0x10, "DynArray" in the JSON) | none | recurses into the inner type, no bytes |

**vint:** byte 0 = sign (bit 0) + magnitude bits 0-5 (bits 1-6) + continuation (bit 7); each following byte carries 7
more magnitude bits plus continuation. Unsigned contexts (counts, lengths) reject the sign bit. Values are
range-checked against the TypeInfo bounds.

**Client bounds checks** (client 96921). The vints read for Array and BitArray counts go through a bounds check; out
of range fails the whole decode. The same check applies to Choice tags, Int / Enum values and the String code-point
count. `bsn_versioned.py` does **not** enforce bounds: it decodes leniently.
- Consequence: a file whose count exceeds the schema bound cannot be read by the client. Example (Global cache): an
  s2mh (`0222f2d6...6518e`) has 1704 entries in `m_definitions[8].m_table`, bound `0..1024` in 94137 / 96883 / 96921
  alike. INFERRED: the client fails that header's decode.
- **BitArray bytes are copied raw.** After the bit count, the decoder copies `ceil(n/8)` bytes into the value's buffer
  unchanged. The in-memory convention is **LSB-first**: bit i = `(byte[i >> 3] >> (i & 7)) & 1`. CONFIRMED for the
  in-memory buffer (the client's text rendering of a BitArray starts its mask at 1 and rotates left); INFERRED for the
  Hard wire (bytes stored raw).

**Struct rules:**
- The field key is the TypeInfo field tag (the `tag` of the field in the protocol schema). That holds for obfuscated
  structs too (407 of 407 fields cross-checked against an independent schema).
- The encoder writes every field in ascending tag order. Absent Optionals are written as `04 00`.
- The decoder requires strictly ascending keys.
- Unknown keys are skipped generically, so the format tolerates newer fields.
- A schema field missing from the stream gets its per-field default.

**Null has no wire bytes.** A Choice whose selected variant is of kind Null is just `03 <vint>`. A schema-less walk
misreads the next byte, so decoders must follow the schema. 3 of 48 Global s2gs files trip over this. The common case
is an observer slot: `PlayerData.m_role = Watcher`, a Null variant, written as the choice tag alone. A schema-less
walk in a third-party ladder service misread it in 55 production s2gs files; the schema-driven decoder read them
correctly (reported 2026-11-08).

The client and the editor each carry their own decoder, size pre-pass and encoder with the same type-tag switch; the
size pre-pass accumulates a byte count and the encoder is a recursive binary writer, not a JSON writer.

## 2. Root types

| File | Root (catalog) | typeId | Notes |
|---|---|---|---|
| s2mh | `Battlenet::S2Map::Header` (Battlenet) | 7100 | |
| s2mi | `Battlenet::S2Map::Info` (Battlenet_Client) | 3679 | the Battlenet catalog also has `S2Map::Info` (4667); both share the field tags |
| s2gs | `S2Game::Summary::Data`, `Result::DefinitionListContainer`, `Result::PlayerListContainer`, then `Result::InstanceListContainer` x N (Battlenet_Client) | 3508, 3297, 3326, 3324 | the client decodes them in sequence from one decoder. All 50 corpus files fit, with 14-20 roots each |
| s2qh | `Battlenet::MatchMaker::Header` (Battlenet_Client) | 2756 | All 58 Global files fit exactly |

s2gs notes (one CN arcade summary). The full model (score-screen templates, build order, graphs, co-op) and the tool
are in [s2gs.md](s2gs.md):
- Root 0 `Summary::Data`: map link, instance handle, end time, `m_playerList` (16 slots: `m_playerObject`, `m_role`
  {`Participant` {`m_resultCode`, ...}}, `m_actualRace`, `m_game`), `m_definitionList` (101 lobby-attribute
  definitions) and `m_workingSet`. `m_workingSet.m_locales` = 13 locales x `m_stringFileTable`: 40-byte Cache::Handles
  of usage `s2ml` (string files on the depot).
- Root 1 `DefinitionListContainer`: 771 result definitions `{m_handle {m_nameSpace 999, m_id}, m_visual {m_text
  {m_fileIndex, m_id}, m_tip, m_art}, m_containers, m_form (e.g. EVENT), ...}`. The summary carries its **own stat
  catalog**. The display name is a string reference into the `s2ml` file at
  `m_locales[<locale>].m_stringFileTable[m_fileIndex]`, entry `<e id="m_id">`. **CONFIRMED by value:** with the 54
  enUS / zhCN `s2ml` files of the 101 CN summaries (fetched from the CDN, [depot-cache.md](depot-cache.md)), every
  definition with an `m_text` resolves to a meaningful name (e.g. `{999, 20}` "Resource Collection Rate", `{999,
  16777260}` "Missile Turret"), and `m_workingSet.m_name` resolves to the map title in 101 / 101. The other 87 of 771
  definitions (`m_form` VALUE) carry no text. A zeroed handle in one locale's table (enUS indexes 8, 9, 11, 12 here)
  falls back to another locale.
- Roots 3+ `InstanceListContainer`: per stat handle `m_values[slot]` = `[{m_value, m_maxValue, m_time}]` (16 slots).
- Score-screen stat names (the namespace-999 catalog) come from here without the game's own data: definitions + s2ml
  strings + instance values. [`scripts/s2gs_summary.py`](scripts/s2gs_summary.py) prints map, players (toon, race,
  result) and the named final stat values.

The file-usage index maps to FourCCs as: 0 = s2mh, 2 = s2ml, 9 = s2gs, 0x14 = s2mi (the full usage list is in
[depot-cache.md](depot-cache.md)).

**Not versioned** (corpus survey):

| Files | Format |
|---|---|
| s2ml, s2ql | XML locale string tables |
| s2mv | DDS or other images |
| s2ma, s2cs | MPQ |
| ldpl, ldpt, unlk | Concatenated JSON objects |
| cata, achv, xp | Single JSON documents |
| clfl, wafl | PNG / JPEG / DDS |
| s2hk | INI |

## 3. Containers and quirks

**`ZpmC` container** (s2gs, some pfty): a 16-byte header then a zlib stream (see also [depot-cache.md](depot-cache.md#4-zpmc-container)):

<!-- generated: struct:ZpmC_Header -->
```c
struct ZpmC_Header {                    // 16 bytes (0x10)
    /* +0x00 */ char             magic[4];          // bytes "ZpmC" (little-endian u32 0x436D705A)
    /* +0x04 */ uint32_t         version;           // must be 0
    /* +0x08 */ uint64_t         uncompressedSize;  // size of the inflated data, little-endian; sizes the output buffer and must not be 0
};
```
<!-- /generated: struct:ZpmC_Header -->

<!-- generated: bytes:ZpmC_Header -->
<img src="img/bytes/ZpmC_Header.svg" alt="Byte map of ZpmC_Header">

<!-- /generated: bytes:ZpmC_Header -->

`uncompressedSize` equals the inflated length in all 50 corpus files.

**Trailing byte on 2012-era s2mi.** 219 s2mi files carry one byte after the root value: usually `00`, sometimes
arbitrary (`69`, `74`, `21`, `72`, ... leftover buffer contents rather than data).

The byte is part of the depot artifact, not a local cache quirk:
- The same 219 files sit in both corpora, with identical content-hash names and the same trailing byte. The file name
  is the sha256 of the content, trailing byte included.
- All of them are `blizzmaps#1` maps with `m_uploadTime` from Jul-Dec 2012 (median 2012-08-01).
- They were written by the pre-2013 encoder. That encoder still emits the retired `InfoBase` tag 10 and lacks six
  later fields: `m_isExtensionMod`, `m_transitionId`, `m_lastPublishTime`, `m_firstPublicPublishTime`,
  `m_isApproved` and `m_isUnderModeration`.
- Every s2mi uploaded from 2016 on (Global 540, CN 193) ends exactly at the root value.
- The current editor writer truncates its buffer to the encoder position, so it can't produce the byte.

The codec warns on the trailing byte, and `--strict` rejects it.

**Retired fields** (tags absent from the current schema but present in older files):

| Field | s2mh files (CN / Global) | Content |
|---|---|---|
| `BnetHeader` tag 6 | 215 / 1720 | Array of `{id, version}` (shaped like `m_extraDependencies`); usually empty |
| `BnetHeader` tag 11 | same files | Always an absent Optional |
| `InfoBase` tag 10 | the 219 trailing-byte (2012) s2mi | Always an absent Optional |

**Byte-level facts** (s2mh, 6,053,904 structs):
- Struct keys are always ascending with no duplicates.
- Varints are always minimal.
- Each schema kind always uses its tag from section 1.
- `m_game` is always `{m_dummy}`.
- `Cache::Handle` blobs are `usage FourCC + 00 00 + 2-letter region + sha256`. The sha256 equals the file content
  hash in 300 of 300 sampled files. Regions seen: cn, eu, kr, sg, us.

## 4. Codec usage

```
python scripts/bsn_versioned.py decode FILE [--type [Catalog:]T] [--build N] [--raw] [--offsets] [--strict]
python scripts/bsn_versioned.py encode JSON --type [Catalog:]T -o OUT
python scripts/bsn_versioned.py roundtrip FILE...
python scripts/bsn_versioned.py schema [Catalog:]T          # JSON type tree for external tooling
python scripts/bsn_versioned.py --selftest
```

The named JSON uses schema member names:
- Enums are `{"$enum", "value"}`.
- FourCCs are 4-character strings.
- Blobs are `{"$hex"}`.
- Unknown fields are `"#<tag>"` with a raw value.
- A choice is `{variantName: value}`.
- s2gs decodes to `{"$roots": [...]}`.

`data/bsn-versioned-schema-96921.json` is the bundled build-96921 schema the codec reads for the root types of
section 2. `scripts/bsn_versioned.py` loads it by default (`../data/` relative to the script); `--schema PATH` selects another schema file.

## 5. s2qh and its s2ql string files (what the codec leaves to the caller)

Checked on the 58 Global s2qh files. `bsn_versioned.py` decodes and re-encodes the header fully; these steps are not
in the script.

- **String handles are left as raw blobs.** `HeaderBase.m_locales[]` = `{m_locale FourCC, m_stringFileTable[]}`. Each
  table entry is a 40-byte `Cache::Handle` emitted as `{"$hex"}`: `'s2ql'`, `00 00`, 2-letter region, sha256. The
  cache file is `Cache/<h[0:2]>/<h[2:4]>/<sha256>.s2ql`.
  - All 58 files: 13 locales, 1 table per locale. 754 handles in total: 702 region `EU`, 52 `US`.
- **Locale strings are references.** `m_name`, `m_shortName` and `m_description` are `{m_colorHint, m_fileIndex,
  m_id}`. `m_fileIndex` indexes the locale's `m_stringFileTable`; it is 0 in every corpus file. `m_id` is the `<e
  id>` in that file.
- **s2ql is plain XML** (UTF-8; not versioned, not compressed). Example (4v4, enUS): `<locale locale="enUS" ...><e
  id="0">Four Versus Four</e><e id="1">4V4</e><e id="2">Play in a 4 versus 4 match.</e></locale>`.
- **Locales are fetched lazily.** Only 174 of the 754 referenced s2ql files are in the local cache. INFERRED: the
  client downloads only the locales it displays. A reader must handle a missing handle.
- **Unused here:** `m_visualFiles` is empty in all 58 files, so `m_icon.m_visualFileIndex` resolves to nothing.
- How a queue's `m_cacheHandle` leads to its s2qh is in [depot-cache.md](depot-cache.md). China has no s2qh in the CN
  depot corpus.
