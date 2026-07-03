# SSOString — Small String Optimization Container

The engine's universal string type. An inline-buffered string container that heap-allocates when the content exceeds the compile-time capacity. Used by 1,500+ call sites across the binary — every subsystem that handles paths, names, or text uses this type.

## Memory Layout

```c
struct SSOStringN {                      // total = 8 + align(capacity, 8)
    /* +0x00 */ unsigned int size_x4;    // (char_count << 2) | low_flags
    /* +0x04 */ unsigned int cap_flags;  // (capacity  << 2) | flags
    /* +0x08 */ char         data[];     // inline buf, OR *(void**)data when heap
};
```

**`size_x4`** — the string length is encoded as `size_x4 >> 2`. The low 2 bits are preserved flags (bit 0 is set during initialization). Initialized to `1` (length 0, flag 0x01).

**`cap_flags`** — the inline buffer capacity is `cap_flags >> 2`. The low bits encode allocation state:

| Bit | Meaning |
|-----|---------|
| 0 | Case-insensitive comparison flag (set when `SSOString__Init` receives `case_flag == 1`) |
| 1 | Heap-allocated — `data[0..7]` is a `void*` to heap memory, not inline characters |

**`data`** — when `cap_flags & 2 == 0`, characters are stored inline starting at offset 0x08. When `cap_flags & 2 != 0`, `*(void**)(self + 8)` is the heap pointer.

## Size Variants

Three capacity tiers cover all uses. The capacity value includes the null terminator, so max string length = `capacity - 1`.

```c
struct SSOString8 {                      // 16 bytes (0x10) — capacity 8, max 7 chars
    /* +0x00 */ unsigned int size_x4;
    /* +0x04 */ unsigned int cap_flags;  // initialized to 0x21 (cap=8, flag=1)
    /* +0x08 */ char         data[8];
};

struct SSOString32 {                     // 40 bytes (0x28) — capacity 32, max 31 chars
    /* +0x00 */ unsigned int size_x4;
    /* +0x04 */ unsigned int cap_flags;  // initialized to 0x80 (cap=32)
    /* +0x08 */ char         data[32];
};

struct SSOString260 {                    // 272 bytes (0x110) — capacity 260, max 259 chars
    /* +0x00 */ unsigned int size_x4;
    /* +0x04 */ unsigned int cap_flags;  // initialized to 0x410 (cap=260)
    /* +0x08 */ char         data[264];
};
```

| Capacity | Total Size | IDA Type | Approx. Sites | Primary Use |
|----------|-----------|----------|---------------|-------------|
| 8 | 16 (0x10) | `SSOString8` | ~500+ | CVariable names, UI frame names, short identifiers |
| 32 | 40 (0x28) | `SSOString32` | ~1,446 | General-purpose text, format strings |
| 260 | 272 (0x110) | `SSOString260` | ~100 | File/mod/archive paths (`MAX_PATH`-aligned) |

## Capacity Determination

The inline/heap split is driven by the capacity stored in `cap_flags >> 2`:

- If `length + 1 <= capacity`: characters stored inline at `data` (offset 0x08)
- If `length + 1 > capacity`: `SSOString__Assign` heap-allocates a buffer (rounded to 16-byte alignment), sets `cap_flags |= 2`, and stores the pointer at `data[0..7]`

The heap flag (`cap_flags & 2`) is the discriminator — read it before accessing `data`.

## Subsystem Usage

### CVariable System

CVariable embeds `SSOString8` for variable names and string values:

```c
struct CVariable {                       // 72 bytes
    /* +0x08 */ SSOString8 ssoName;      // variable name (SSO capacity 8, heap for long names)
    // ...
};

struct CVariableT_string {               // 144 bytes
    // ... CVariable base (72 bytes) ...
    /* +0x60 */ SSOString8 defaultValue; // SSO string (16 bytes)
    /* +0x70 */ SSOString8 currentValue; // SSO string (16 bytes)
    // ...
};
```

See [cvariable-system.md](cvariable-system.md) for the full CVariable layout.

All 450 CVars use `SSOString__InitEmpty` for their name strings. String CVars additionally use `SSOString__CopyFrom` for default values.

### UI Framework

DescNode embeds `SSOString8` for frame names:

```c
struct DescNode {
    // ...
    /* +0x58 */ SSOString8 name;         // frame name — 16 bytes
    // next field at +0x68
};
```

With capacity 8, frame names ≤ 7 chars stay inline; longer names heap-allocate.

### Mod Loading Pipeline

DependencyEntry embeds `SSOString260` for archive paths:

```c
struct DependencyEntry {                 // 352 bytes (0x160)
    /* +0x000 */ SSOString260 path;      // mod archive path (e.g. "Mods/Liberty.SC2Mod")
    /* +0x110 */ unsigned int path_byte_len;
    // ...
};
```

### Static Initializers

SSOString initialization accounts for ~200 CRT static init entries:

| Function | Init Count | Purpose |
|----------|------------|---------|
| `SSOString__Init` | 94 | SSO with initial value + variable capacity |
| `SSOString__InitEmpty` | 55 | SSOString8 from C string (capacity 8 hardcoded) |
| `SSOString__InitWithSize` | 54 | Empty SSO with variable capacity |

### BNL Browser (separate implementation)

`BNL_SSOString` in the Battle.net Libraries browser code is a **different SSO implementation** — it uses 64-bit flags (`0x800000000000000F` for inline+cap), places the pointer before the length, and has a 40-byte total size. This is NOT the same type as the engine's SSOString and should not be conflated.

## Reading an SSOString

```c
const char *get_chars(SSOString *s) {
    if (s->cap_flags & 2)
        return *(const char **)(s->data);   // heap pointer
    return s->data;                          // inline buffer
}

uint32_t get_length(SSOString *s) {
    return s->size_x4 >> 2;
}
```

## Cleanup Pattern

Every function that initializes an SSOString on the stack cleans it up before returning:

```c
if ((cap_flags & 3) == 3)              // heap-allocated AND owned
    SSOString__HeapFree(*(void**)(self + 8));
cap_flags = 10;                         // poison: capacity=2, heap bit set
size_x4  = 4;                          // poison: length=1
*(uint64_t*)data = 2989;               // poison: unmapped address
```

The poison values (`10`, `4`, `2989`) appear in every SSO cleanup sequence. Accessing a freed SSOString reads `cap_flags=10` (heap bit set) and dereferences `2989` as a pointer — an unmapped address that crashes immediately. This is a deliberate use-after-free detector.

## API Summary

### Capacity-Parameterized Constructors

```c
// SSOString__Init
SSOString *__fastcall SSOString__Init(
    SSOString    *dest,         // target SSO string
    int           capacity,     // inline buffer capacity (8, 32, 260, etc.)
    const void  **source_pair,  // {begin_ptr, end_ptr} pair
    int           case_flag     // 1 = case-insensitive; stored in cap_flags bit 0
);

// SSOString__InitWithSize
SSOString *__fastcall SSOString__InitWithSize(
    SSOString *dest,
    int        capacity,
    int        case_flag
);
```

Both set `size_x4 = 1`, `cap_flags = (capacity << 2) | (case_flag == 1)`, clear data; `Init` also calls `Assign`.

### Capacity-8 Specialized Constructors

Hardcode `cap_flags = 0x21` (capacity 8, flag bit 0). Used exclusively for `SSOString8`:

```c
// SSOString__InitEmpty
SSOString8 *__fastcall SSOString__InitEmpty(
    SSOString8 *dest,
    const char *cstr           // null-terminated C string to copy
);

// SSOString__CopyFrom
SSOString8 *__fastcall SSOString__CopyFrom(
    SSOString8   *dest,
    const void  **source_pair  // {begin_ptr, end_ptr}
);
```

`InitEmpty` computes length via `strlen`, builds a `{begin, end}` pair, then calls `Assign`. `CopyFrom` takes the pair directly; used by `CVariableT<string>` for default values.

### Data Operations

```c
// SSOString__Assign
void __fastcall SSOString__Assign(
    SSOString    *dest,
    const void  **source_pair  // {begin_ptr, end_ptr}
);
```

Core copy logic:
1. Computes source length: `end - begin`
2. If `length + 1 > capacity`: allocates via `SSOString__HeapAlloc` (16-byte aligned), sets `cap_flags |= 2`, stores pointer at `data[0..7]`
3. Copies with `memmove` into inline buffer or heap
4. Null-terminates
5. Updates `size_x4 = (size_x4 & 3) | (char_count << 2)`

### Heap Management

```c
void __fastcall SSOString__HeapFree(void *ptr);
// Frees heap-allocated SSO buffers via the SSO allocator.
// Validates magic bytes in a 4-byte trailer before the allocation, then dispatches through the allocator vtable.

void *__fastcall SSOString__HeapAlloc(size_t size, int alloc_flags);

void *__fastcall SSOString__HeapRealloc(void *old_ptr, size_t new_size, int alloc_flags);

size_t __fastcall SSOString__HeapCapacity(void *heap_ptr);
```

### Length / Padding

```c
// SSOString__GetLength
int __fastcall SSOString__GetLength(unsigned int *sso);
// Returns character count (sso[0] >> 2).

// SSOString__PadWithChar
void __fastcall SSOString__PadWithChar(unsigned int *sso, char ch, unsigned int count);
// Appends 'count' copies of 'ch' to the string.

// SSOString__PadToColumn
void __fastcall SSOString__PadToColumn(unsigned int *sso, int *params);
// params[0] = target column width, params[1] (byte) = pad character.
// Pads string to target width if current length < target.
```

### Integer / Boolean Formatters

```c
// SSOString__AppendBool
void __fastcall SSOString__AppendBool(unsigned int *sso, _BYTE *value);
// Appends "true" or "false" based on *value.

// SSOString__AppendUByte
void __fastcall SSOString__AppendUByte(unsigned int *sso, unsigned __int8 value);
// Appends decimal representation of unsigned 8-bit integer.

// SSOString__AppendInt
void __fastcall SSOString__AppendInt(unsigned int *sso, int value);
// Appends decimal representation of signed 32-bit integer (handles '-' prefix).

// SSOString__AppendUInt
void __fastcall SSOString__AppendUInt(unsigned int *sso, unsigned int value);
// Appends decimal representation of unsigned 32-bit integer.

// SSOString__AppendUInt64
void __fastcall SSOString__AppendUInt64(unsigned int *sso, uint64_t value);
// Appends decimal representation of unsigned 64-bit integer.

// SSOString__AppendFixed32
void __fastcall SSOString__AppendFixed32(unsigned int *sso, void *fixed_ptr);
// Appends a Q12 fixed-point value as decimal.
```

### Hex Formatters

```c
// SSOString__AppendHex32
void __fastcall SSOString__AppendHex32(unsigned int *sso, unsigned int value);
// Appends 32-bit value as hex.

// SSOString__AppendHexDump
__int64 __fastcall SSOString__AppendHexDump(__int64 data_ptr, unsigned int *sso);
// Appends a hex dump of the data at data_ptr.
```

### String Append / Path

```c
// SSOString__AppendSSOString
void __fastcall SSOString__AppendSSOString(unsigned int *sso, void *src_sso_at_offset48);
// Appends the content of src SSOString into sso.

// SSOString__FindExtSeparator
int __fastcall SSOString__FindExtSeparator(char *start, char *end, char **ext_out);
// Finds the extension separator '.' within [start, end). Sets *ext_out to the '.' position.
// Returns nonzero if found.
```
