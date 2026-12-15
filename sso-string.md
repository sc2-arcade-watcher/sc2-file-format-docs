# SSOString — Small String Optimization Container

The engine's universal string type. An inline-buffered string container that heap-allocates when the content exceeds the compile-time capacity. Every subsystem that handles paths, names, or text uses this type.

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
| 0 | Case-insensitive comparison flag (set when the string is initialized with `case_flag == 1`) |
| 1 | Heap-allocated — `data[0..7]` is a `void*` to heap memory, not inline characters |

**Bit 0 also gates heap growth (C).** When an append needs more than the inline capacity, the append checks
`cap_flags & 1` and does not grow the string when it is clear. Whether bit 0 also selects case-insensitive comparison (the
reading above, from an initializer parameter name) is not re-verified. Bit 1 of `size_x4` is a sticky error flag: appends
return early while it is set, and clearing the string resets it.

**Common header type.** Functions that take a string of any capacity are typed with the 8-byte header alone:

```c
struct SSOStringHeader {                // 8 bytes (0x8)
    /* +0x000 */ uint32_t         size_x4;
    /* +0x004 */ uint32_t         cap_flags;
};
```

`size_x4` is `(len << 2) | flags`, with bit 1 the sticky error flag; `cap_flags` is `(capacity << 2) | flags`, with bit 0 =
may grow to the heap and bit 1 = data is a heap pointer. The header alone is not a string object: inline storage of the
declared capacity, or the 8-byte heap pointer, always follows at `+0x08`, so never allocate or copy a bare header. The
hex-append helper and the NGDP stream-read paths take this type; their callers pass 32-, 64- and 512-capacity strings.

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

| Capacity | Total Size | Type | Primary Use |
|----------|-----------|------|-------------|
| 8 | 16 (0x10) | `SSOString8` | CVar names, UI frame names, short identifiers |
| 32 | 40 (0x28) | `SSOString32` | General-purpose text, format strings |
| 260 | 272 (0x110) | `SSOString260` | File/mod/archive paths (`MAX_PATH`-aligned) |

## Capacity Determination

The inline/heap split is driven by the capacity stored in `cap_flags >> 2`:

- If `length + 1 <= capacity`: characters stored inline at `data` (offset 0x08)
- If `length + 1 > capacity`: assignment heap-allocates a buffer (rounded to 16-byte alignment), sets `cap_flags |= 2`, and stores the pointer at `data[0..7]`

The heap flag (`cap_flags & 2`) is the discriminator — read it before accessing `data`.

## Subsystem Usage

| Embedding | Type | Notes |
|-----------|------|-------|
| CVar name (offset 0x08 of the CVar object) and string-CVar default/current values | `SSOString8` | Names longer than 7 characters spill to the heap |
| UI frame name (DescNode, offset 0x58) | `SSOString8` | Frame names of 7 characters or fewer stay inline |
| Mod dependency entry path (offset 0x000 of a 352-byte entry), e.g. `Mods/Liberty.SC2Mod` | `SSOString260` | Followed by a 32-bit byte length at +0x110 |

The embedding objects, abbreviated to the SSOString fields:

```c
struct CVariable {                       // 72 bytes
    /* +0x08 */ SSOString8 ssoName;      // variable name (SSO capacity 8, heap for long names)
    // ...
};

struct CVariableT_string {               // 136 bytes (0x88)
    // ... CVariable base (72 bytes) ...
    /* +0x60 */ SSOString8 defaultValue; // SSO string (16 bytes)
    /* +0x70 */ SSOString8 currentValue; // SSO string (16 bytes)
    // ...
};

struct DescNode {
    // ...
    /* +0x58 */ SSOString8 name;         // frame name — 16 bytes
    // next field at +0x68
};

struct DependencyEntry {                 // 352 bytes (0x160)
    /* +0x000 */ SSOString260 path;      // mod archive path (e.g. "Mods/Liberty.SC2Mod")
    /* +0x110 */ unsigned int path_byte_len;
    // ...
};
```

### BNL Browser (separate implementation)

The Battle.net Libraries browser code uses a **different SSO implementation**, `BNL_SSOString`: it uses 64-bit flags (`0x800000000000000F` for inline+cap), places the pointer before the length, and has a 40-byte total size. It is not the same type as the engine's SSOString and should not be conflated.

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

A string on the stack is released before the function returns: if `(cap_flags & 3) == 3` (heap-allocated and owned) the heap buffer is freed. Heap blocks carry a 4-byte magic trailer that is validated on free.

After freeing, the engine poisons the string:

```c
cap_flags = 10;                         // poison: capacity=2, heap bit set
size_x4  = 4;                          // poison: length=1
*(uint64_t*)data = 2989;               // poison: unmapped address
```

Reading a freed SSOString therefore sees the heap bit set and dereferences `2989`, an unmapped address, so a use-after-free faults immediately.

## Operations

### Constructors

- **Capacity-parameterized** (`capacity`, `case_flag`): sets `size_x4 = 1` and `cap_flags = (capacity << 2) | (case_flag == 1)`, and clears the data. The variant that takes an initial value then assigns from a `{begin_ptr, end_ptr}` pair.
- **Capacity-8** (`SSOString8` only): hardcodes `cap_flags = 0x21` (capacity 8, flag bit 0). One form takes a null-terminated C string (length via `strlen`, then assigns); the other takes a `{begin_ptr, end_ptr}` pair directly and is used for string-CVar default values.

### Assignment

Assignment from a `{begin_ptr, end_ptr}` pair:
1. Computes the source length: `end - begin`.
2. If `length + 1 > capacity`: allocates a heap buffer (16-byte aligned), sets `cap_flags |= 2`, and stores the pointer at `data[0..7]`.
3. Copies with `memmove` into the inline buffer or heap.
4. Null-terminates.
5. Updates `size_x4 = (size_x4 & 3) | (char_count << 2)`.

### Append and formatting helpers

| Helper | Behaviour |
|--------|-----------|
| Pad with char | Appends `count` copies of a character |
| Pad to column | `params[0]` = target width, `params[1]` (byte) = pad character; pads only if the current length is below the target |
| Append bool | Appends `true` or `false` |
| Append u8 / i32 / u32 / u64 | Decimal; the signed form emits a `-` prefix |
| Append fixed-point | A Q12 fixed-point value as decimal |
| Append hex | A 32-bit value as hex |
| Append hex dump | A hex dump of a memory range |
| Append string | Appends another SSOString |

### Path helpers

A path string is a 260-capacity string followed by its 16-byte path metadata cache (length, root-prefix end, filename start,
extension-dot index; -1 = not computed; see [mpq-format.md](mpq-format.md#file-handles)):

```c
struct PathStr288 {                     // 288 bytes (0x120)
    /* +0x000 */ SSOString260     str;
    /* +0x110 */ PathMeta16       meta;
};

struct PathMeta16 {                     // 16 bytes (0x10)
    /* +0x000 */ uint32_t         len;
    /* +0x004 */ int32_t          root_end;
    /* +0x008 */ int32_t          file_start;
    /* +0x00C */ int32_t          ext_start;
};
```

The extension-separator finder searches `[start, end)` for the `.` and returns its position (nonzero if found). A matching directory-separator finder exists.
