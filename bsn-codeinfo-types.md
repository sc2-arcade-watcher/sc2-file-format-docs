# BSN CodeInfo Type Reference

The CodeInfo struct layout (§1–§2) and decoder behavior (§3–§4) are **build-independent** — identical across builds using `bsnc 2.2.13`. Only function addresses differ per build.

Per-type CodeInfo extended struct layouts and decoder behavior for all 16 BSN types. See [bsn-bytecode-grammar.md](bsn-bytecode-grammar.md) for the bytecode format these structs are parsed from.

---

## 1. BSN_Meta_CodeInfo Base Struct

The CodeInfo context is a runtime struct initialized for each type lookup. It is not a file-format struct — the fields below describe its logical purpose rather than binary offsets.

| Field | Type | Description |
|-------|------|-------------|
| `protocol` | `BSN_Meta_Protocol*` | Back-pointer to parent protocol |
| `typeId` | `u32` | This type's ID |
| `typeInfoPtr` | `const u8*` | Bytecode cursor (advances past parsed data) |
| `dumpInfoPtr` | `const u8*` | Dump info for this type |
| `codeInfoNext` | `const u64*` | Pointer into codeInfoData table (chain data) |
| `typeTag` | `u8` | Raw tag: bit7=simpleBounds, bit6=obfuscated, bits[5:0]=kind |

The base constructor:
1. Stores `protocol`, `typeId`
2. Resolves `typeInfoPtr` via `TypeInfo(protocol, typeId)`
3. Resolves `dumpInfoPtr` via `DumpInfo(protocol, typeId)`
4. Reads `codeInfoNext` from `codeInfoData[typeId + 1]` (0 → NULL)
5. Reads `typeTag` = first byte at `typeInfoPtr`, advances cursor past it

---

## 2. Extended Fields by Category

### 2.1 IntBounds Fields (Int, AsciiString, Choice, Enum, Struct, String)

Written by the IntBounds parsing code at the start of each constructor:

| Field | Type | Description |
|-------|------|-------------|
| `kind` | `u32` | IntType kind (0-7) — determines base/bound size |
| `bitCount` | `u64` | Bits to read from stream (`bitsAndSign & 0x7F`) |
| `base` | `i64` | Value offset added to decoded bits |
| `bound` | `i64` | Upper range limit |
| `isUnsigned` | `u8` | Unsigned flag (`bitsAndSign >> 7`). Also serves as `isOpen` for composites |
| `fieldCount` | `u64` | Composites only: number of fields/tags/values |

For **String** (tag 15): the constructor first reads IntBounds into a scratch area, then copies with adjustments: `bitCount += 2`, `bound *= 4`.

### 2.2 BoundsField Fields (Array, BitArray, Blob)

Written by `ReadBoundsField`:

| Field | Type | Description |
|-------|------|-------------|
| `kind` | `u32` | IntType kind (0-7) |
| `bitCount` | `u64` | 0 if simpleBounds, else `bitsAndSign & 0x7F` |
| `lower` | `i64` | Minimum count/length |
| `upper` | `i64` | Maximum count/length (= lower if simpleBounds) |
| `isUnsigned` | `u8` | 0 if simpleBounds, else `bitsAndSign >> 7` |

For **Array**: an additional `elementTypeId` field (u32, byte-swapped from u32be in the bytecode).

### 2.3 Wrapper Fields (Optional, DynArray)

| Field | Type | Description |
|-------|------|-------------|
| `innerTypeId` | `u32` | Referenced type ID (byte-swapped from u32be) |

### 2.4 Trivial Types (Bool, FourCC, Null, Real32, Real64)

No fields beyond the base struct. Only the `typeTag` byte is consumed from the bytecode.

---

## 3. Per-Type Decoder Behavior

All decoders are dispatched by `BSN::Decoder::Dispatch`, switching on `typeTag & 0x3F`.

### 3.1 Int (tag 9)

1. `ReadBitsOffset(decoder, &value, boundsStruct)` — reads `bitCount` bits MSB-first, adds `base`
2. `Bounds::Contains(boundsStruct, value)` — validates `base <= value <= bound`
3. `WriteBytesLE(value, byteWidth, destPtr)` — writes to output in little-endian

`byteWidth` comes from `*codeInfoNext` (first qword of the chain data).

### 3.2 Enum (tag 7)

1. `ReadBitsOffset(decoder, &enumValue, boundsStruct)` — read from bitstream
2. Validation:
   - If `isOpen`: only `Bounds::Contains` check
   - If `!isOpen`: `GetEnumFieldLinear(codeInfo, enumValue, &idx)` — full scan
3. `WriteBytesLE(enumValue, *codeInfoNext, destPtr)` — write to output

### 3.3 Bool (tag 5)

1. Read 1 bit from stream
2. Validate: must be 0 or 1
3. Write to output via `WriteBytesLE` (1 byte)

### 3.4 Choice (tag 6)

1. `ReadBitsOffset(decoder, &tagValue, boundsStruct)` — read discriminator
2. `Bounds::Contains` — range check
3. `GetTagField(codeInfo, tagValue, &tagIndex)` — map tag to field index
   - If not found and `isOpen`: return 4 (unknown variant, graceful)
   - If not found and `!isOpen`: return 1 (error)
4. Call the output object's discriminator setter in output buffer, get variant pointer
5. `GetFieldTypeId(codeInfo, tagIndex, &fieldTypeId)` — look up variant type
6. `Dispatch(decoder, {protocol, fieldTypeId, variantPtr})` — recursive decode

### 3.5 Struct (tag 14)

1. Get obfuscation table if obfuscator context present
2. Validate `obfTable->fieldCount == codeInfo->fieldCount`
3. Loop `fieldCount` times:
   - If obfuscator: read `entry = obfTable->entries[i]`
     - Skip `entry >> 26` padding bits
     - Use `entry & 0x3FFFFFF` as field index
   - If no obfuscator: field index = sequential `i`
   - `GetField(codeInfo, fieldIdx, &typeId, &outputOffset)`
   - `Dispatch(decoder, {protocol, typeId, destBase + outputOffset})` — recursive

### 3.6 Optional (tag 11)

1. Read 1-bit presence flag from stream
2. If not present: write 0 to output, done
3. If present: resolve `innerTypeId` from CodeInfo
4. `Dispatch(decoder, {protocol, innerTypeId, destPtr})` — recursive decode

### 3.7 Array (tag 1)

1. Read length from bounds (variable-width count)
2. Validate length in `[lower, upper]`
3. Loop `length` times:
   - `Dispatch(decoder, {protocol, elementTypeId, destBase + i * elementSize})`

### 3.8 DynArray (tag 16)

Delegates to the inner type's Array-like handling. The count is determined at runtime.

### 3.9 AsciiString (tag 2)

1. `ReadBitsLength(decoder, codeInfo)` — reads byte length from stream
2. Read `length` bytes from stream into output buffer
3. Null-terminate

### 3.10 String (tag 15)

Same as AsciiString but bounds were pre-scaled for UTF-8 (`bitCount += 2`, `bound *= 4`).

### 3.11 Blob (tag 4)

1. `Blob::ReadBitsLength` — reads byte count from bounds
2. Align to byte boundary
3. Read raw bytes from stream

### 3.12 BitArray (tag 3)

1. Read bit count from bounds
2. Read that many raw bits from stream into output buffer

### 3.13 FourCC (tag 8)

1. Read 32 bits from stream
2. Store as u32 (big-endian 4-char code)

### 3.14 Real32 (tag 12)

1. Read exactly 32 bits MSB-first (hardcoded, no codeInfo bitCount)
2. Store as raw **IEEE 754 single-precision** float: `*(DWORD*)dest = rawBits`
3. No base offset, no bounds check — the raw bits ARE the float

### 3.15 Real64 (tag 13)

1. Read exactly 64 bits MSB-first (hardcoded, no codeInfo bitCount)
2. Store as raw **IEEE 754 double-precision** float: `*(QWORD*)dest = rawBits`
3. No base offset, no bounds check — same as Real32 but 64-bit

### 3.16 Null (tag 10)

No-op. No bits read, nothing written.

---

## 4. Bit Stream Reading

### 4.1 Decoder State

```
decoder[0] = callback table pointer (refill callback in its second slot)
decoder[1] = buffer pointer (const u8*)
decoder[2] = total bit capacity
decoder[3] = current bit position
```

### 4.2 ReadBitsOffset

Core bit extraction function. Reads `bitCount` bits MSB-first from the stream, adds `base`.

```
ReadBitsOffset(decoder, outValue, boundsStruct):
    bitsRemaining = boundsStruct->bitCount
    accumulator = 0

    loop:
        bitPos = decoder[3]
        if bitPos >= decoder[2]:
            err = decoder->refill(decoder)   // refill callback
            if err: return err
            if still exhausted: return 2              // ERR_UNDERFLOW

        bitOffset = bitPos & 7                        // bit offset in current byte
        bitsAvail = 8 - bitOffset                     // bits left in byte
        bitsToRead = min(bitsRemaining, bitsAvail)

        byte = buffer[bitPos >> 3]                    // fetch byte
        extracted = (byte >> bitOffset) & ((1 << bitsToRead) - 1)

        bitsRemaining -= bitsToRead
        accumulator |= extracted << bitsRemaining     // MSB-first placement

        decoder[3] = bitPos + bitsToRead

        if bitsRemaining == 0:
            *outValue = accumulator + boundsStruct->base
            return 0
```

Two code paths: `bitCount > 32` uses 64-bit accumulator, `<= 32` uses 32-bit.

Bits are extracted LSB-first from each byte (right-shifted by bit offset) but placed MSB-first into the accumulator (left-shifted by remaining count). The first bits read occupy the highest positions in the final value.

**Return codes**: 0=success, 1=bounds failure, 2=underflow, 3=invalid field, 4=unknown choice tag (open type).

### 4.3 ReadBlobBits

Bulk reading for Blob, String, and BitArray types. Three optimization tiers:

1. **Byte-aligned fast path**: If position is byte-aligned and >= 8 bits remain, uses `memmove` for bulk copy
2. **32-bit chunk path**: For remaining >= 32 bits, reads MSB-first into a u32, stores big-endian
3. **Tail path**: For remaining < 32 bits, bit-by-bit extraction

### 4.4 Byte-Alignment Rules

Before calling ReadBlobBits, some types byte-align the cursor: `decoder[3] = (decoder[3] + 7) & ~7`

| Type | Byte-aligns before bulk read? |
|------|-------------------------------|
| AsciiString | **Yes** |
| String | **Yes** |
| Blob | **Yes** |
| BitArray | **No** — reads from current unaligned position |

### 4.5 ReadBitsArray

Used by Array, DynArray, String for reading element/byte counts:
1. Reads `bitCount` bits from stream
2. Adds `base` offset
3. Validates via `Bounds::Contains`
4. Calls resize callback to allocate buffer
5. Returns count and buffer pointer
