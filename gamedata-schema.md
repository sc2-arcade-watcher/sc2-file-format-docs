# Game Data Schema

Observed on S2C 5.0.15.96921 (`SC2.5.0.c`). Six other S2C clients from 5.0.15.95033 to 5.0.17.98370 have the same schema (95033, 95385, 95556,
96238, 97426, 98370). Global clients were not examined.

The files `GameData/*.xml` of a map or mod hold the game data: units, abilities, effects and the other **catalogs**. This page describes
[gamedata-schema-96921.json](data/gamedata-schema-96921.json), a list of everything that the game client accepts there: classes, fields, types,
enums, limits and defaults. It comes from the client itself, not from the XML files, so it also has the fields that no Blizzard file uses.

| Content | Count |
|---|---|
| Catalogs (`Unit`, `Abil`, ...) | 107 |
| Classes (`CUnit`, `CAbilMorph`, ...) | 642 |
| Structs (`SCost`, `SUnitAbilData`, ...) | 786 |
| Fields | 6,318 |
| Value types | 971 |
| Enums, with their members | 700, 7,949 |

## Reading the file

There is one line per field, enum and type. Classes, structs, enums and types are sorted by name, fields keep the client's order.

| List | One item |
|---|---|
| `classes` | `name`, `catalog`, `base` (if any) and `fields`. A class is the element of an entry: `<CUnit id="Marine">` |
| `structs` | the same without `catalog`. A struct is the content of a field |
| `enums` | `name` and `members` with their numbers. `Unknown` is -1 |
| `types` | `name` and `kind`: `struct`, `enum`, `flags`, `bool`, `signed`, `unsigned`, `fixed`, `real`, `text`, `fourcc`, `link`, `other` |

Fields of a base class are not repeated: the fields of `CAbilArmMagazine` are its own, those of `CAbilQueueable`, and so on up the chain.

| Key of a field | Meaning |
|---|---|
| `type` | a name in `types`; for the kinds `enum` and `struct` also in `enums` and `structs` |
| `array` | absent: one value. `dynamic`: any number. `fixed`: at most `count`. `enum`: one element per member of the enum in `index`. `flags`: one bit per member of `index` |
| `index` | the enum whose names stand in `index="..."`. A few arrays give `count` as well, because it differs from the enum |
| `min`, `max` | limits as text. A few are names of constants instead of numbers |
| `default` | the value of a new entry before any XML is read, as text; a list for flags. One text for an array holds for every element |

`default` is `null` if it is not known (no field of this build). `[]` for a fixed or enum array means that it starts without elements. It is absent for a struct, whose own fields have the defaults, and for a dynamic array, which
starts empty.

## Example

Two fields of `CUnit`:

```json
{"name": "LifeMax", "type": "CFixed", "min": "1", "max": "500000", "default": "0"}
{"name": "CostResource", "type": "int32", "array": "enum", "index": "EResourceType", "default": "0"}
```

and the enum of the second one:

```json
{"name": "EResourceType", "members": {"Unknown": -1, "Minerals": 0, "Vespene": 1, "Terrazine": 2, "Custom": 3}}
```

This matches the entry of the Marine:

```xml
<CUnit id="Marine">
    <LifeMax value="45"/>
    <CostResource index="Minerals" value="50"/>
</CUnit>
```

- `LifeMax` is one fixed-point number from 1 to 500000. Its default 0 is below the minimum. That is common: the limits are for values in the
  XML, not for the default.
- `CostResource` has four numbers. `index` takes a name of `EResourceType` or its number (the client tries the name first), so `index="0"` is the same element.

## Rules of the XML

An entry is an element with the name of its class. `id`, `parent` and `default` are attributes of the entry and not fields. A field is a child
element with its value in `value`, or an attribute of its owner, as in `<LayoutButtons Face="Move" Type="AbilCmd" Row="0" Column="0"/>`. An element
of an array can also have `removed="1"`, which takes that element out of the array. The client reads it on all dynamic arrays and on
the 58 of 303 fixed and enum arrays that have `removable: true`; elsewhere it has no effect. Three rules are easy to miss. Without them a check reports thousands of false errors.

1. **Parameters.** An entry can have attributes of its own invention, used in its values as `##name##`. Most are declared with
   `<?token id="name"?>`, some are only used. `##id##` is the id of the entry.
2. **Defaults of a struct.** A struct element directly below the root, such as `<SCost>`, sets the defaults of that struct for all its uses.
3. **Other names.** `<const path="CUnit.Collide.index" id="RoachBurrow" value="Land7"/>` makes `RoachBurrow` another name for the member `Land7` in
   that place. A path without `.index` does the same for values: `<const path="CModel.SquibTypeDefault" id="Stone" value="Rock"/>`. Only `id` is required:
   without `path` the name holds everywhere, and `type` limits it to values of one type. The declaration can be in another file than its use. The client
   replaces the name in `index` and `value` before it converts or checks the text.

Two smaller ones:

- Structs whose name starts with `SAccumulated` hold a number of their own, so they take `value` next to their fields. No other struct does. `min`,
  `max` and `default` of such a field are for that number.
- An array of enum values without `index` takes the names of its own type as index. The only case is `PlayerIdObserverColorMap` in `CGameUI`.

The game's own data sets further defaults: an entry with `default="1"`, such as `<CUnit default="1">`, changes the start values of its class.
They come on top of the defaults in this file.

## What the client does with wrong data

Read from the client's code. In all these cases it records an error and goes on with the next element. What later happens to the recorded errors
was not examined.

| In the XML | Effect |
|---|---|
| Unknown class, field or index name | the element is skipped |
| Unknown enum member | the old value stays. Names are case-sensitive, and a number is not accepted instead of a name |
| Number below `min` or above `max` | the value is set to the limit |
| Text after a number | the old value stays |
| Attribute that a field without fields of its own does not know | **the whole element is skipped**, also its correct `value` |
| `parent` that does not exist | an error |

An unknown attribute of an entry is not an error, because it can be a parameter (rule 1).

## What the data confirms

The schema was compared with the XML of 16 mods that ship with the game (1,315 files).

| Checked | Uses | Not in the schema |
|---|---|---|
| Names of classes, fields and attributes | 742,764 | 0 |
| Enum values | 32,937 | 0 |
| Index names | 80,244 | 1 (`Flying2` for `CUnit.Collide`) |
| Numbers against `min`, `max` and array size | 106,350 | 0 |

The same check finds all of 100 errors that were planted in these files on purpose. [gamedata_check.py](scripts/gamedata_check.py) checks your own map or
mod in this way, see [gamedata-check.md](gamedata-check.md).

Not confirmed by data:

- **Unused parts.** These files use 567 of the 642 classes and 3,844 of the 6,318 fields. The map editor's text files have a label for all 642
  classes and for 6,310 of the fields, so nearly all unused names have a second source. Their types and limits do not.
- **Defaults.** No file states them. The map editor of the same version is a separate program and sets the same 5,213 defaults, but it shares its
  source code with the client.
- **Text.** The syntax inside text values (filters, terms, expressions) and the targets of links are neither described nor checked.
- **Meaning.** The file has names and types. What a field does in the game is not part of it.

## Labels and hints

The map editor shows a label for most fields. The texts are in `LocalizedData/Editor/EditorCatalogStrings.txt` of `core.sc2mod`:
`EDSTR_FIELDNAME_CUnit_LifeMax` is the label of `LifeMax` in `CUnit`, `EDSTR_FIELDHINT_...` a description, which 2,529 fields have.

## Differences to an XML schema

[Catalog.xsd](https://github.com/sc2-arcade-watcher/sc2-xsd) describes the same files for XML editors. In December 2026 it was corrected with this JSON: classes,
structs, enums, index names and limits now agree. The JSON is a different kind of schema:

- An XSD cannot express the rules above completely: it accepts any `##name##`, and it does not know names that a map declares with `<const>`.
- The JSON has the catalog of each class and the defaults as data; the XSD has defaults and limits as text in its descriptions.
- Elements may come in any order, and an array element is one more element with the same name and another `index`.
- Descriptions of fields are only in the XSD.
