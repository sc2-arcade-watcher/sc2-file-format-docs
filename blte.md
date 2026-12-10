# BLTE (CASC encoded-file container)

Every CASC blob named by an EKey is BLTE: an optional chunk table, then chunks that are each stored, compressed or
encrypted. The EKey is the MD5 of the BLTE header for a blob that carries a chunk table (`header_size != 0`); a tableless
blob (`header_size == 0`) is keyed by the MD5 of the whole encoded blob. The client decodes it with a streaming decoder in its TACT library.
Observed on the StarCraft II client 5.0.15.96921. C = seen in the client's code, I = inferred, D = seen in data.
The NGDP / CASC context is in [ngdp-casc.md](ngdp-casc.md).

## Layout (C)

Integers are big-endian except the magic.

```c
struct BlteHeader {                     // 12 bytes (0xC)
    /* +0x000 */ uint32_t         magic;
    /* +0x004 */ uint8_t          header_size_be[4];
    /* +0x008 */ uint8_t          table_format;
    /* +0x009 */ uint8_t          chunk_count_be[3];
};
```

```c
struct BlteChunkEntry {                 // 24 bytes (0x18)
    /* +0x000 */ uint8_t          compressed_size_be[4];
    /* +0x004 */ uint8_t          decompressed_size_be[4];
    /* +0x008 */ uint8_t          md5[16];
};
```

- **Header size 0.** There is no table. The blob is one chunk starting at offset 8, its sizes are unknown, and the format
  byte is not read.
- **Header size non-zero.** It must equal `24 × count + 12`, else `header size mismatch`. A wrong magic logs
  `frame header mismatch (bad BLTE file)`. `table_format` must be `0x0F`; `chunk_count` 0 is rejected as a bad table format.
- The chunks start at `header_size` and follow each other.
- `magic` is `"BLTE"` (`0x45544C42` read little-endian). `compressed_size` counts the chunk's encoded bytes, mode byte
  included; `md5` is the MD5 of those encoded bytes.

**Chunk modes** (C, a jump table on the chunk's first byte):

| Byte | Mode | Notes |
|---|---|---|
| `N` | stored | |
| `Z` | zlib | default window, zlib wrapper; the decoder is a vendored zlib 1.2.8 with verbatim upstream error strings ("unknown compression method", "invalid distance too far back", ...) |
| `4` | TACT LZ4 stream (C) | **custom framing**, not standard LZ4F (no LZ4 magic). A 10-byte stream header: byte 0 version (must be `1`), bytes 1..8 BE u64 decoded size, byte 9 block-size shift `S` (`S` <= 31, block size `1<<S` must be 1024..65536); blocks then follow. The per-block codec is unconfirmed |
| `E` | encrypted, then decoded again as a nested chunk | see below |
| `F` | a nested BLTE frame (magic after the `F`) | parsed recursively |
| other | `unrecognized encoding type for E-key %s`, error 16 | |

**Encrypted chunk (`E`, C).** After the mode byte:
- a `u8` key-name size (non-zero), then the key name;
- a `u8` IV size (at most 16), then the IV;
- a `u8` cipher: `S` = Salsa20, `A` = a stream cipher with a ~274-byte state (ARC4, I).

The decryption key comes from a key service owned by the caller; when the key is missing, the decoder returns 18
(pending). The Salsa20 nonce is the IV's first 8 bytes, with the chunk index XORed in little-endian. The decrypted bytes are
decoded by an inner decoder, so they start with their own mode byte.

## Checks (C)

- **Hashes.**
  - For a blob with a chunk table the header bytes are MD5-hashed and compared with the expected EKey; for a tableless blob
    (`header_size == 0`) the running hash covers the whole encoded blob and is finalized at end of stream
    (`hash verification failed (expected %s, actual %s)`).
  - Each chunk gets a child decoder seeded with the chunk entry's MD5 and sizes, so every chunk's encoded bytes are verified.
- **Sizes.** Sizes are checked against the table. Codes:
  - 17: decoded size mismatch;
  - 21: truncated at end of stream;
  - 20: block boundary;
  - 16: format or zlib data error.
  Zlib verifies its own Adler-32 (I).
- **Streaming.** The decoder is incremental. It reports how many more bytes it needs and keeps its state between calls; a
  whole-buffer entry point wraps it.

## In memory (C)

The decoder keeps one 32-byte record per table entry: compressed size, decompressed size, MD5, and a lazily created child
decoder. A frame object holds the records, their count, the total encoded and decoded sizes, and the current offsets.

## Real files (D)

The [ENCODING](encoding-table.md) blobs of B98745, B94137 and B89720 each have a 180-byte header with 7 chunks (5 `N`, 2 `Z`). The header MD5
equals the EKey and every chunk MD5 matches.

## Other readers

WhiteoutLib (`codec/blte.cpp`) reads the same layout. Where it differs from the client:
- **Header.** It never reads the format byte, and does not check the header size against `12 + 24n`.
- **Hashes.** It checks no MD5 at all: no chunk MD5, and no header MD5 against the EKey.
- **Encryption.** It accepts only `S`.
- **Modes.** It has no `4` mode.
