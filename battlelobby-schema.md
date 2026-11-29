# Replay battle lobby schema (`replay.server.battlelobby`)

Every Battle.net replay since HotS stores the server's game-start message in the MPQ member
`replay.server.battlelobby`. It is one BSN-encoded value of
**`Battlenet::Event::S2GameEngine::OnlineStartGameRequest`** (Battlenet namespace), written with the bit-packed
encoding that s2protocol's `BitPackedDecoder` reads. That message is the lobby as the server saw it: the dependency
chain and per-map info (ids, versions, upload times, authors), cache handles, attribute definitions, and one
`ClientInfo` per client (toon handle and name, BattleTag, clan, leagues).

The wire schema is published as typings that a replay parser can use directly:

| File | Content |
|---|---|
| [`data/battlelobby/battlelobby_types.py`](data/battlelobby/battlelobby_types.py) | Python typeinfo tables for `BitPackedDecoder`, one per distinct schema, plus roots, aliases and type names. No imports; meant to be copied verbatim into a consumer |
| [`data/battlelobby/battlelobby94137.json`](data/battlelobby/battlelobby94137.json) | the same tree in s2protocol's `json/protocolNNNNN.json` format, build 94137 |
| [`data/battlelobby/battlelobby96883.json`](data/battlelobby/battlelobby96883.json) | the same, build 96883 (also valid for 96921) |

The wire format of the primitives (type codes, bit widths, string length rule) is in
[bsn-bytecode-grammar.md](bsn-bytecode-grammar.md) and [bsn-codeinfo-types.md](bsn-codeinfo-types.md).
The schemas were taken from the client's compiled BSN type tables of the three builds. Related upstream discussion:
[Blizzard/s2protocol#137](https://github.com/Blizzard/s2protocol/issues/137).

## Shape

Abridged type tree (member names as in the typings):

```
OnlineStartGameRequest            Struct[23 fields]
  StartGameRequest                Struct[6 fields]
    StartRequest                  Struct[5]  m_map, m_mapCacheHandles, m_definitionList, m_workingSet, m_debugFlags
    m_mapLink                     Struct     m_variantIndex, m_speed, m_extraEntries[]{m_handle, m_type}
    m_mapInfoList[]               S2MapInfo  m_handle{m_id, m_version}, m_mapVersion, m_authorToonName, ...
    m_headerCacheHandles[], m_resourceMap[], m_accessMatrix[]
  m_randomSeed, m_clientId, m_voiceSessionId, m_ammHandle, m_isCompetitive, ...
  m_instanceHandle                {m_instanceId, m_serverLabel, m_serverEpoch}
  m_clientInfoList[]              ClientInfo
  ..., m_tournamentInfo, m_brutalPlusRetryData
```

The type graph reachable from the root has 516 types in 94137 and 518 in 96883 / 96921.

| Build | Root typeId | Wire schema |
|---|---|---|
| 94137 | 8108 | distinct |
| 96883 | 8162 | distinct: adds `S2MapInfo.m_isApproved` and `m_isUnderModeration` (two Bools) |
| 96921 | 8167 | identical to 96883 after typeId remapping; an alias in the typings |

The root typeId differs per build because native typeIds shift; the wire shape does not. Comparing builds by field
path (not by typeId) shows only the two added Bools.

## Typings layout

`battlelobby_types.py` has no imports and defines:

- `ROOT_NAME`: the root type name above.
- `PROTOCOL_ROOTS`: build -> root typeId, for the distinct schemas (`{94137: 8108, 96883: 8162}`).
- `PROTOCOL_ALIASES`: build -> the build whose schema it decodes identically (`{96921: 96883}`).
- `PROTOCOL_TYPES`: build -> `{typeId: typeinfo}`, where each typeinfo is a tuple in the form s2protocol's
  `BitPackedDecoder` takes. 357 types for 94137 and 359 for 96883:
  - `('_int', [(min, bits)])`, e.g. `(0, 32)` for a u32;
  - `('_blob', [(min, bits)])`: the length bound; strings are blobs and carry their own length rule (below);
  - `('_bool', [])`, `('_fourcc', [])`, `('_null', [])`, `('_real32', [])`, `('_real64', [])`;
  - `('_bitarray', [(min, bits)])`;
  - `('_array', [(min, bits), element_typeId])`;
  - `('_optional', [typeId])`;
  - `('_choice', [(min, bits), {tag: (name, typeId)}])`;
  - `('_struct', [[(member, typeId, tag), ...]])`, members in declaration order with their field tag.
- `TYPE_NAMES`: build -> `{typeId: 'Battlenet::...'}`, the schema's type name for each id (several ids can share a
  name).
- `PROTOCOL_SOURCE_HASHES`: the SHA-256 of each source schema dump, for traceability.

The JSON files carry the same graph as s2protocol `Module` / `TypeDecl` / `StructType` / `ChoiceType` / `ArrayType`
declarations with the Battlenet namespace nested into modules (`Battlenet.Attribute`, `Battlenet.S2Map`, ...). Each
declaration has a `bsn` extension with the native `typeId` and the wire `bits`. The top-level `bsn` object names the
namespace, build, root, root typeId, source hash and any aliases. Declaration kinds in the 96883 file: 60 structs, 31
arrays, 12 ints, 6 FourCCs, 6 enums, 6 strings, 6 choices, 2 bit arrays, 2 blobs, 1 ASCII string, 1 null, 1 real64,
and 42 type references.

## Wire facts

- **String length is `bitCount + 2` bits** (see the grammar). For example, `StartRequest.m_map`'s `Cache::LocalPath`
  has 8 bytecode bits and is read with 10. The typings already include the 2 extra bits.
- **DynArray is transparent.** It wraps an Array, String or other type and adds no bits; the typings keep the
  wrapper's own id and carry the wrapped type.
- **The trailing padding is fewer than 8 bits and is zero.** This holds for all 53 replay fixtures, across SC2 builds
  84643 to 97563.
- **Members are in plain declaration order.** Every fixture decodes in declaration order, with no member permutation
  and no filler. The field values are cross-checked against independent replay members (cache handles and author handle
  in `replay.details`, participants in `replay.initData`). Compare the live connection, where some types are permuted;
  this member is written differently and how is not known.
- **Not every FourCC-typed field is ASCII.** `S2MapInfo.m_authorToonHandle.m_programId` decodes as `\0\0S2`, but the
  program id in `ClientInfo.m_talkerInfo`, `Locale::Id`, `m_speed` and `m_labels` hold values that are not printable.

## Using the typings

- Pick the schema with `PROTOCOL_ALIASES.get(build, build)`, then read `PROTOCOL_TYPES[...]` and
  `PROTOCOL_ROOTS[...]`. Only builds 94137, 96883 and 96921 are covered.
- Decode `replay.server.battlelobby` with `BitPackedDecoder` starting at the root typeId.
- A new build's schema is dumped from the client's Battlenet namespace; if its wire signature matches an earlier build
  it becomes an alias, otherwise a new table, and a field-path comparison shows what changed.
