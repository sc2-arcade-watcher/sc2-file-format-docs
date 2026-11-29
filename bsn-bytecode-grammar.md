# BSN Bytecode Grammar

Complete specification of the BSN bytecode format used by `bsnc 2.2.13`. The grammar (§2–§8) is **build-independent** — identical across all SC2 builds using the same bsnc version.

---

## 1. Bytecode Blob Layout

Each protocol namespace stores its types as a single contiguous bytecode blob. Verified layout (NNet_Game, 77,342 bytes):

```
┌──────────────────────────────────────────────────┐
│  Header (20 bytes)                               │
├──────────────────────────────────────────────────┤
│  type_info_offsets[typeIdCount]  (u32be)          │  7,416 B
├──────────────────────────────────────────────────┤
│  Type Descriptors (codeInfoSize bytes)           │  13,836 B
├──────────────────────────────────────────────────┤
│  dump_info_offsets[typeIdCount]  (u32be)          │  7,416 B
├──────────────────────────────────────────────────┤
│  DumpInfo: name offset rows + C-strings          │  48,654 B
│  (dumpInfoSize bytes)                            │
└──────────────────────────────────────────────────┘
  Total = 20 + typeIdCount*4 + codeInfoSize + typeIdCount*4 + dumpInfoSize
```

### 1.1 Header (20 bytes, big-endian u32)

```
Offset  Size  Field           Description
0x00    4     version         Must equal 7
0x04    4     field_24        Reserved/flags (always 0 in observed protocols)
0x08    4     typeIdCount     Number of type IDs in this protocol
0x0C    4     codeInfoSize    Size of CodeInfo section
0x10    4     dumpInfoSize    Size of DumpInfo section
```

All header values are big-endian u32, byte-swapped on read via `_byteswap_ulong`.

### 1.2 Offset Tables

**type_info_offsets** — immediately after the header (byte offset 20). `typeIdCount` big-endian u32 entries. Each `type_info_offsets[typeId]`, when byte-swapped, gives the offset into `bytecode_data` where that type's descriptor begins.

**dump_info_offsets** — after the type descriptors section (byte offset `20 + typeIdCount*4 + codeInfoSize`). `typeIdCount` big-endian u32 entries. Each points to a per-type DumpInfo row within the DumpInfo section (0 = no dump info for this type).

The DumpInfo section contains per-type name offset rows (arrays of u32be offsets into `bytecode_data` pointing to null-terminated C-strings). Name indexing: index 0 = type name, index N+1 = field/variant/enum member name.

### 1.3 Protocol Namespaces

The following namespaces are present across observed SC2 builds:

| Namespace | Size | typeIdCount |
|-----------|------|-------------|
| NNet_Game | 77,342 B | 1,854 |
| Battlenet | ~468–471 KB | ~9,928–9,987 |
| Battlenet_Client | ~188 KB | ~4,033–4,038 |
| Battlenet_Achievement | ~64 KB | ~1,313–1,315 |
| NBlizzardAgent | 3,244 B | 89 |

---

## 2. Type Tag Byte

Every type descriptor begins with a single **typeTag** byte:

```
Bit 7       Bit 6       Bits [5:0]
simpleBounds  obfuscated   type kind (1-16)
```

- **Bits [5:0]**: Type kind, values 1 through 16
- **Bit 6**: The `obfuscated` flag. The type's wire member order is permuted and filler bits are inserted (see §7). Observed only on Struct: in 96921, 1,219 of 9,987 Battlenet types and 488 of 4,038 Battlenet_Client types carry it, and none in NNet_Game, Battlenet_Achievement or NBlizzardAgent. In 94137 the flag agrees with 96921 on all 3,694 shared type names, so it is stable across branches even though the permutations are not. A type with the flag set cannot be encoded without its per-type table.
- **Bit 7**: The `simpleBounds` flag. Controls two things:
  1. For BoundsField types: whether the range is single-value (set) or explicit min/max (clear)
  2. For composite types (Struct/Choice/Enum): whether fieldCount is implicit (`bound - base + 1`) or explicitly encoded

| Kind | Type | Category |
|------|------|----------|
| 1 | Array | BoundsField + elementTypeId |
| 2 | AsciiString | IntBounds |
| 3 | BitArray | BoundsField |
| 4 | Blob | BoundsField |
| 5 | Bool | Trivial |
| 6 | Choice | IntBounds + fieldCount + tag/typeId tables |
| 7 | Enum | IntBounds + fieldCount + value table |
| 8 | FourCC | Trivial |
| 9 | Int | IntBounds |
| 10 | Null | Trivial |
| 11 | Optional | Wrapper (innerTypeId) |
| 12 | Real32 | Trivial |
| 13 | Real64 | Trivial |
| 14 | Struct | IntBounds + fieldCount + offset/typeId tables |
| 15 | String | IntBounds (doubled, UTF-8 adjusted) |
| 16 | DynArray | Wrapper (elementTypeId) |

---

## 3. ReadIntByKind — Sized Integer Reading

Many fields in type descriptors are read via `ReadIntByKind`, which reads a big-endian integer of a size determined by a `kind` byte (0-7):

| Kind | C Type | Bytes | Byte-Swap | Sign Extension |
|------|--------|-------|-----------|----------------|
| 0 | `int8_t` | 1 | none | sign-extend to i64 |
| 1 | `uint8_t` | 1 | none | zero-extend to u64 |
| 2 | `int16_t` | 2 | bswap16 | sign-extend to i64 |
| 3 | `uint16_t` | 2 | bswap16 | zero-extend to u64 |
| 4 | `int32_t` | 4 | bswap32 | sign-extend to i64 |
| 5 | `uint32_t` | 4 | bswap32 | zero-extend to u64 |
| 6 | `int64_t` | 8 | bswap64 | native i64 |
| 7 | `uint64_t` | 8 | bswap64 | native u64 |

Pattern: `kind & 1` → signedness (0=signed, 1=unsigned). `1 << (kind >> 1)` → byte size (1, 2, 4, or 8).

---

## 4. Type Descriptor Formats

### 4.1 Trivial Types

**Bool** (5), **FourCC** (8), **Null** (10), **Real32** (12), **Real64** (13)

```
[typeTag:u8]
```

No additional metadata. Just the single tag byte.

### 4.2 BoundsField Types — Array (1), BitArray (3), Blob (4)

These use `ReadBoundsField` to parse length/count bounds.

**When `simpleBounds` is set** (typeTag bit 7 = 1):
```
[typeTag:u8] [kind:u8] [fixedValue:IntByKind(kind)]
```
- `lower = upper = fixedValue` (no range — fixed size)
- `bitCount = 0`, `isUnsigned = 0`

**When `simpleBounds` is clear** (typeTag bit 7 = 0):
```
[typeTag:u8] [kind:u8] [bitsAndSign:u8] [lower:IntByKind(kind)] [upper:IntByKind(kind)]
```
- `bitCount = bitsAndSign & 0x7F`
- `isUnsigned = bitsAndSign >> 7`

**Array** (1) additionally reads an element type reference:
```
... [elementTypeId:u32be]
```

**BitArray** (3) and **Blob** (4) have no additional data after the BoundsField.

### 4.3 IntBounds Types — Int (9), AsciiString (2)

```
[typeTag:u8] [kind:u8] [bitsAndSign:u8] [base:IntByKind(kind)] [bound:IntByKind(kind)]
```

- `kind`: determines the size of base/bound values (0-7 per ReadIntByKind)
- `bitCount = bitsAndSign & 0x7F`: number of bits read from the bitstream
- `isUnsigned = bitsAndSign >> 7`: unsigned flag for bounds checking
- `base`: value added to the decoded bitstream bits
- `bound`: upper range limit

Decoded value = `ReadBits(bitCount) + base`, validated against `[base, bound]`.

**AsciiString** uses these bounds for the string length (in bytes).

### 4.4 String (15)

```
[typeTag:u8] [kind:u8] [bitsAndSign:u8] [base:IntByKind(kind)] [bound:IntByKind(kind)]
```

Same bytecode as AsciiString, but post-processed for UTF-8 worst-case expansion:
- `bitCount += 2` (extra bits for 4× codepoint expansion)
- `bound *= 4` (max bytes = max codepoints × 4)

The base/bound represent codepoint counts in the bytecode, converted to byte counts in the CodeInfo struct.

### 4.5 Composite Types — Choice (6), Enum (7), Struct (14)

All three share an identical bytecode prefix:

```
[typeTag:u8] [kind:u8] [bitsAndSign:u8] [base:IntByKind(kind)] [bound:IntByKind(kind)]
```

Followed by an optional fieldCount:

**When `simpleBounds` is set** (typeTag bit 7 = 1):
```
(no additional bytes — fieldCount = bound - base + 1)
```

**When `simpleBounds` is clear** (typeTag bit 7 = 0):
```
... [sizeKind:u8] [fieldCount:IntByKind(sizeKind)]
```
Where `sizeKind` must be unsigned (`sizeKind & 1 != 0`) and `1 << (sizeKind >> 1) <= 8`.

After parsing, the bytecode cursor points to the remaining inline data. The layout of this data differs by type:

#### 4.5.1 Struct Inline Data

**Simple bounds mode** (bit 7 set):
```
codeInfoData → [typeId array: fieldCount × u32be]
```

**Explicit mode** (bit 7 clear):
```
codeInfoData → [field tag values: fieldCount × IntByKind(kind)]
               [typeId array: fieldCount × u32be]
```

TypeId lookup by field index:
- Simple mode: `typeId = bswap32(codeInfoData[4 * fieldIdx])`
- Explicit mode: `typeId = bswap32(codeInfoData[fieldCount * stride + 4 * fieldIdx])` where `stride = 1 << (kind >> 1)`

**Output offsets** come from the per-type chain entry in the CodeInfo data table (section 5):
```
chain entry -> [structSize:u64] [offset0:u64] [offset1:u64] ... [offsetN-1:u64] [callback pointers ...]
```
Offsets are the in-memory member offsets, in declaration (field index) order. Verified on build 96883 (Battlenet namespace):
- `S2Map::InfoBase` (typeId 4666): `680, 0, 8, 48, 52, 53, 54, 56, 64, 408, ..., 672, 677, 678`, i.e. struct size 680 followed by the 28 member offsets.
- `S2Map::Info` (4663): `992, 0, 680`.
- `S2Map::Handle` (934): `8, 0, 4`.

The qwords after the offsets are function pointers, not per-field typeIds; typeIds come from the bytecode (above).

#### 4.5.2 Choice Inline Data

**Simple bounds mode** (bit 7 set — tags are contiguous `base..bound`):
```
codeInfoData → [typeId array: fieldCount × u32be]
```
Tag-to-index mapping: `index = tagValue - base` (no table needed).

**Explicit mode** (bit 7 clear — arbitrary tag values):
```
codeInfoData → [tag value table: fieldCount × IntByKind(kind)]
               [typeId array: fieldCount × u32be]
```
Tag-to-index: linear scan through tag value table. TypeId access skips past the tag table.

#### 4.5.3 Enum Inline Data

**Simple bounds mode** (bit 7 set — values are contiguous `base..bound`):
```
(no inline data — validation is just range check)
```

**Explicit mode** (bit 7 clear — arbitrary enum values):
```
codeInfoData → [enum value table: fieldCount × IntByKind(kind)]
```
Value validation: linear scan through value table (`GetEnumFieldLinear`).

Enum has **no typeId array** — enum values are terminal data, not type references.

#### isOpen Flag

The `isUnsigned` field (`bitsAndSign >> 7`) also serves as the `isOpen` flag for composites:
- When set: validation only checks `Bounds::Contains` (range check), not the linear scan
- When clear: full linear scan validation required
- For Choice: unknown tags return error code 4 (graceful "unknown variant") when isOpen is set

### 4.6 Wrapper Types — Optional (11), DynArray (16)

```
[typeTag:u8] [innerTypeId:u32be]
```

Both store only a type reference. The inner type is decoded recursively.

- **Optional**: decoder reads a 1-bit presence flag, then decodes inner type if present
- **DynArray**: decoder reads a variable-length count (from the inner type's bounds), then loops

---

## 5. CodeInfo Data Table

The `codeInfoData` parameter to `Protocol::Init` is an array of u64 entries separate from the bytecode blob:

```
codeInfoData[0]                = typeIdCount (must match header)
codeInfoData[1..typeIdCount]   = per-type index values
codeInfoData[typeIdCount+1..]  = chain data (field offset mappings, etc.)
```

For each type, `codeInfoData[typeId + 1]` contains either:
- **0**: no chain data (codeInfoNext = NULL)
- **N**: `codeInfoNext = &codeInfoData[N]` (index into the table)

The chain data meaning depends on the type:
- **Struct**: `[structSize:u64] [offset0:u64] ... [offsetN-1:u64]` — in-memory member offsets in declaration order (section 4.5.1; verified on 96883)
- **Enum**: `[byteWidth:u64]` — output field size in bytes
- **Other types**: varies by usage

### Per-Namespace CodeInfo Table Sizes

| Namespace | Entry Count |
|-----------|-------------|
| NNet_Game | 6,007 |
| Battlenet | ~33,597–33,815 |
| Battlenet_Client | ~13,010–13,030 |
| Battlenet_Achievement | ~4,164–4,172 |

---

## 6. DumpInfo & Name Recovery

Type names, field names, and enum member names are stored as null-terminated C-strings embedded in `bytecode_data`, indexed by the `dump_name_offsets` table.

### Name Indexing Convention

For a given type's name offset row:
- `DumpString(protocol, nameRow, 0)` = **type name** (e.g., `"SLobbySlot"`)
- `DumpString(protocol, nameRow, fieldIdx + 1)` = **field name** at that index
- For Choice: `DumpString(protocol, nameRow, tagIndex + 1)` = **variant name**
- For Enum: `DumpString(protocol, nameRow, enumField + 1)` = **enum member name**

`DumpString` reads a big-endian u32 offset from `nameRow[4 * index]`, byte-swaps it, and returns `&bytecode_data[offset]`. Returns `""` if the nameRow is NULL; returns `NULL` if the offset is 0.

---

## 7. Obfuscation Layer

> **Note:** BSN bytecode includes an obfuscation layer that reorders fields and inserts skip-bit padding. The grammar above describes the logical (post-deobfuscation) structure; parsers must account for this obfuscation when reading raw bytecode blobs.

---

## 8. Complete Grammar Summary

```
TypeDescriptor := typeTag:u8  body[typeTag & 0x3F]

body[1  Array]       := BoundsField  elementTypeId:u32be
body[2  AsciiString] := IntBounds
body[3  BitArray]    := BoundsField
body[4  Blob]        := BoundsField
body[5  Bool]        := ε
body[6  Choice]      := IntBounds  FieldCount?  TagValues*  TypeIds*
body[7  Enum]        := IntBounds  FieldCount?  EnumValues*
body[8  FourCC]      := ε
body[9  Int]         := IntBounds
body[10 Null]        := ε
body[11 Optional]    := innerTypeId:u32be
body[12 Real32]      := ε
body[13 Real64]      := ε
body[14 Struct]      := IntBounds  FieldCount?  FieldTags*  TypeIds*
body[15 String]      := IntBounds                             (post: bits+=2, bound*=4)
body[16 DynArray]    := elementTypeId:u32be

BoundsField :=
  if simpleBounds:  kind:u8  fixedValue:IntByKind(kind)
  else:             kind:u8  bitsAndSign:u8  lower:IntByKind(kind)  upper:IntByKind(kind)

IntBounds := kind:u8  bitsAndSign:u8  base:IntByKind(kind)  bound:IntByKind(kind)

FieldCount? :=
  if simpleBounds:  ε                                          (fieldCount = bound - base + 1)
  else:             sizeKind:u8  fieldCount:IntByKind(sizeKind)

TagValues*   := fieldCount × IntByKind(kind)                   (only if !simpleBounds)
TypeIds*     := fieldCount × u32be
EnumValues*  := fieldCount × IntByKind(kind)                   (only if !simpleBounds)
FieldTags*   := fieldCount × IntByKind(kind)                   (only if !simpleBounds)

IntByKind(kind) := { 1,1,2,2,4,4,8,8 }[kind] bytes, big-endian
```

---

## 9. Validation Results (NNet_Game)

Grammar validated against all 1,854 NNet_Game types. **1,854/1,854 parsed successfully, 0 errors, 0 invalid typeId references.**

### Type Distribution

| Kind | Type | Count | Kind | Type | Count |
|------|------|-------|------|------|-------|
| 1 | Array | 56 | 9 | Int | 128 |
| 2 | AsciiString | 12 | 10 | Null | 3 |
| 3 | BitArray | 26 | 11 | Optional | 92 |
| 4 | Blob | 12 | 12 | Real32 | 0 |
| 5 | Bool | 131 | 13 | Real64 | 0 |
| 6 | Choice | 8 | 14 | Struct | 270 |
| 7 | Enum | 55 | 15 | String | 70 |
| 8 | FourCC | 3 | 16 | DynArray | 988 |

DynArray wrappers dominate (988/1,854) — nearly every struct field is wrapped in a DynArray for bitstream encoding. 684 of 1,854 types have dump-info names.

### Known Type Cross-References

| Name | TypeId | Kind |
|------|--------|------|
| `NNet::Game::SCmdAbil` | 141 | Struct (3 fields) |
| `NNet::Game::SPointMini` | 261 | Struct |
| `NNet::Game::SPlayerDetails` | 665 | Struct (11 fields) |
| `NNet::Game::SChatMessage` | 849 | Struct |
| `NNet::SVarUint32` | 53 | Choice (4 variants: m_uint6/14/22/32) |
| `NNet::Replay::Tracker::SUnitBornEvent` | 996 | Struct (10 fields) |
| `NNet::Game::EEventId::Enum` | 140 | Enum (120 values) |
