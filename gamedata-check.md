# Game Data Check

[scripts/gamedata_check.py](scripts/gamedata_check.py) checks the game data (`GameData/*.xml`) of a map or mod: names that the game does not know,
values that do not fit, and slips that the editor or a text editor leaves behind. It needs Python 3.10 or later and
[gamedata-schema-96921.json](data/gamedata-schema-96921.json) from this repository, nothing else, and never writes a file.

The schema is from client 5.0.15.96921. Names that a later build added are reported as unknown.

## Use

Save the map as a **StarCraft II Component Folder** in the editor (a packed `.SC2Map` is refused), then:

```
python scripts/gamedata_check.py MyMap.SC2Map
```

```
MyMap.SC2Map/Base.SC2Data/GameData/UnitData.xml:4: error: CUnit/Marine2 LifeMx: CUnit has no field LifeMx in client build 96921; did you mean LifeMax? [name]
1 files: 1 errors, 0 notes. Schema: client build 96921; names that a later build added are reported as unknown.
```

| Option | Effect |
|---|---|
| `--deps FOLDER...` | mods that the map depends on, as folders. Their names become known, and each `parent` must exist |
| `--links` | with `--deps`: also notes links to entries that exist nowhere. Off by default, see [below](#false-alarms) |
| `--ignore FILE` | hides known findings. FILE has lines `KIND ENTRY PATH TEXT` with `*` and `?`, or is the output of an earlier `--json` run |
| `--json` | the findings as JSON |
| `--errors-only` | leaves out the notes |

The exit code is 0 without errors, 1 with errors, 2 if the check could not run.

## Findings

| Kind | Severity | Meaning |
|---|---|---|
| `xml` | error | broken XML, or the outermost element is not `Catalog`. The rest of that file is not checked |
| `class`, `name`, `attribute` | error | unknown class; unknown field; an attribute that a field does not take |
| `enum`, `index` | error | no member of the enum; no such index name, or an index on a single value |
| `number` | error | not a number. A note for a fraction in a whole number and for a switch that is not 0 or 1 |
| `limit` | error | outside `min` and `max`, too large for the type, or an index beyond the array |
| `count` | error | more elements than a fixed array has |
| `duplicate` | error | the same id twice in one file. A note for a second set of class defaults |
| `parent` | error | only with `--deps`: no such entry |
| `unused` | note | an attribute of an entry that is no field and that no `##name##` uses. The format allows it; often it is a typing error (`Parent`, `defaul`) |
| `parameter` | note | `##name##` that nothing declares or gives |
| `const` | note, error without `id` | a `<const>` whose path names no field, or whose value does not fit there |
| `shape` | note | no `value`, a single value given twice, a missing index, or text between the tags |
| `include` | note | `GameData.xml` names a file that is not there |
| `link` | note | only with `--links` |

Constants (`<const>`) are replaced before a value or an index is checked. The names that the game's own mods declare are built in: 56 parameters such
as `unitName`, and 18 names for `CUnit.Collide` such as `Burrow`. So a map can be checked without `--deps`.

Not checked: the inner syntax of text values (filters, terms, expressions), limits that are names of constants, whether the class of a parent fits,
and what a field does in the game.

## False alarms

Measured on the XML files of the game itself (client 5.0.16.97364, 3,780 files, all mods and campaigns together):

| | Findings |
|---|---|
| errors | 21 |
| notes | 114 |

All were looked at. The 21 errors are:

| Finding | Uses |
|---|---|
| `CUnit.Collide` with `Flying0`, `Burrow3`, `Flying3`, `Flying2`: no member of the enum, and no `<const>` declares them | 7, 6, 3, 2 |
| light parameter `SSAONoOcclusion`; this client has `AONoOcclusion` | 1 |
| the same id twice in a file: actor `VespeneGeyser`, model `VespeneGeyserHigh` | 1, 1 |

Of the notes, 102 are attributes that nothing uses, among them `Parent` for `parent` (17), `defaul` for `default` (2) and `normalD` for `normalID` (1).
The others are 5 parameters that nothing gives, 4 constants with a value that does not fit, and 3 missing include files.

- **Parents.** 140,400 uses, 4 without an entry: `CUnit` (2) and `War3_Passive` (2). So the check is on with `--deps`.
- **Links.** About 247,000 uses, 10,760 notes. Most are entries that are not in these files, such as sounds and terrain types. So the check is off by default.
- **Maps by other authors.** 885 maps with game data, without `--deps`: no crash; 583 maps without any finding. The most frequent are light parameters and
  `CUnit.Collide` names as in the first table, and `CUnit.Sight` above 32.

## What it finds

Errors were planted in the files of 16 mods, 25 of each kind, and searched with this script and with `xmllint --schema` and
[Catalog.xsd](https://github.com/sc2-arcade-watcher/sc2-xsd), one error per file for `xmllint`. The XSD was corrected with the same schema in December 2026.

| Planted, 25 of each kind | This script | XSD before | XSD corrected |
|---|---|---|---|
| broken XML, unknown class, duplicate id, unknown field as attribute, unknown attribute, index name, index on a single value (175) | 175 | 175 | 175 |
| unknown field as element | 25 | 23 | 25 |
| enum value | 25 | 24 | 25 |
| not a number | 25 | 24 | 25 |
| above the maximum, below the minimum (50) | 50 | 0 | 50 |
| index beyond the array | 25 | 0 | 25 |
| too many elements for a fixed array | 25 | 0 | 0 |
| attribute of an entry that nothing uses | 25 | 0 | 0 |
| `##name##` that nothing declares | 25 | 0 | 0 |
| missing parent (`--deps`) | 25 | 0 | 0 |
| missing link (`--links`) | 25 | 0 | 0 |
| **all 450** | **450** | **246** | **325** |

This script also gave each of them the right line. A typing error that happens to be another valid name is found by neither. An XSD cannot express the last
five kinds, and it reports a name that a map declares itself with `<const>` as an error. It is the better choice inside an XML editor, where it completes
names while typing.
