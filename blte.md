# BLTE (CASC encoded-file container)

Every CASC blob named by an EKey is BLTE: an optional chunk table, then chunks that are each stored, compressed or
encrypted. The EKey is the MD5 of the BLTE header for a blob that carries a chunk table (`header_size != 0`); a tableless
blob (`header_size == 0`) is keyed by the MD5 of the whole encoded blob. The client decodes it with a streaming decoder in its TACT library.
Observed on the StarCraft II client 5.0.15.96921. C = seen in the client's code, I = inferred, D = seen in data.
The NGDP / CASC context is in [ngdp-casc.md](ngdp-casc.md).

## Layout (C)

Integers are big-endian except the magic.

<!-- generated: struct:BlteHeader -->
```c
struct BlteHeader {                     // 12 bytes (0xC)
    /* +0x00 */ uint32_t         magic;              // "BLTE" (0x45544C42 read little-endian; the other fields are big-endian)
    /* +0x04 */ uint8_t          header_size_be[4];  // big-endian; 24 * chunk_count + 12, or 0 when there is no chunk table and the data starts at offset 8
    /* +0x08 */ uint8_t          table_format;       // must be 0x0F; not read when header_size is 0
    /* +0x09 */ uint8_t          chunk_count_be[3];  // big-endian; not 0
};
```
<!-- /generated: struct:BlteHeader -->

<!-- generated: bytes:BlteHeader -->
<img src="img/bytes/BlteHeader.svg" alt="Byte map of BlteHeader">

<!-- /generated: bytes:BlteHeader -->

<!-- generated: struct:BlteChunkEntry -->
```c
struct BlteChunkEntry {                 // 24 bytes (0x18)
    /* +0x00 */ uint8_t          compressed_size_be[4];    // big-endian; encoded size of the chunk, mode byte included
    /* +0x04 */ uint8_t          decompressed_size_be[4];  // big-endian; decoded size of the chunk
    /* +0x08 */ uint8_t          md5[16];                  // MD5 of the chunk's encoded bytes
};
```
<!-- /generated: struct:BlteChunkEntry -->

<!-- generated: bytes:BlteChunkEntry -->
<img src="img/bytes/BlteChunkEntry.svg" alt="Byte map of BlteChunkEntry">

<!-- /generated: bytes:BlteChunkEntry -->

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
| `Z` | zlib | default window, zlib wrapper; the decoder is a vendored zlib with verbatim upstream error strings ("unknown compression method", "invalid distance too far back", ...) |
| `4` | TACT LZ4 stream (C) | **custom framing**, not standard LZ4F (no LZ4 magic). A 10-byte stream header: byte 0 version (must be `1`), bytes 1..8 BE u64 decoded size, byte 9 block-size shift `S` (`S` <= 31, block size `1<<S` must be 1024..65536); blocks then follow. The stream reader works on the 196,952-byte LZ4 stream state held by the codec object, not on the decoder. The per-block codec is an LZ4 block decoder with a stream-decode context: the LZ4 algorithm is identified, but it takes an extra consumed-input argument, so no exact upstream API is claimed |
| `E` | encrypted, then decoded again as a nested chunk | see below |
| `F` | a nested BLTE frame (magic after the `F`) | parsed recursively |
| other | `unrecognized encoding type for E-key %s`, error 16 | |

**Encrypted chunk (`E`, C).** After the mode byte:
- a `u8` key-name size (non-zero), then the key name;
- a `u8` IV size (at most 16), then the IV;
- a `u8` cipher: `S` = Salsa20, `A` = RC4-drop768 with a per-chunk MD5-derived key (C; see [Cipher `A`](#cipher-a-c)).

The decryption key comes from the [key-service chain](#key-service-link-c) through a virtual call; when the key is missing, the decoder returns 18
(pending). The Salsa20 nonce is the IV's first 8 bytes, with the chunk index XORed in little-endian; the block counter is the stream offset divided by 64. The decrypted bytes are
decoded by an inner decoder, so they start with their own mode byte.

## Checks (C)

- **Hashes.**
  - For a blob with a chunk table the header bytes are MD5-hashed and compared with the expected EKey; for a tableless blob
    (`header_size == 0`) the running hash covers the whole encoded blob and is finalized at end of stream
    (`hash verification failed (expected %s, actual %s)`).
  - Each chunk gets a child decoder seeded with the chunk entry's MD5 and sizes, so every chunk's encoded bytes are verified.
- **Sizes.** Sizes are checked against the table. Codes:
  - 17: decoded size mismatch;
  - 21: the input ends before the blob does, or not at a chunk boundary;
  - 20: the data was not verified although verification was requested, for example because decoding did not start at the beginning of a chunk;
  - 16: format, hash, zlib or LZ4 data error.
  Zlib verifies its own Adler-32 (I).
- **Streaming.** The decoder is incremental. It reports how many more bytes it needs and keeps its state between calls; a
  whole-buffer entry point wraps it.

## In memory (C)

The decoder keeps one 32-byte record per table entry: compressed size, decompressed size, MD5, and a lazily created child
decoder. A frame object holds the records, their count, the total encoded and decoded sizes, and the current offsets.

The full layouts are under [In-memory types](#in-memory-types-501596921); the object model is under
[Codec objects](#codec-objects-c).

## Key-service link (C)

On the normal game start path, the decoder's key service is the keyring embedded in the client handler. It is not the game's
own [TACT key service](ngdp-casc.md#tact-key-service) directly: that service is the keyring's fallback (its one built-in key and
the content it covers are described there).

The link is set up in four steps:

1. The client passes the game key service in the client-handler initialization parameters, read together with `.build.info`.
2. When the client loads the keyring, it stores the game key service as the keyring's fallback. It then optionally loads the
   build's keyring manifest into the keyring.
3. The access-component setup passes the keyring to the TACT container's access-component factory.
4. The factory passes it to each [ENCODING](encoding-table.md) handler, which hands it to the BLTE decoders it reads files with;
   the decoder of its repair scan, which only verifies hashes, gets none.
   Chunk decoders inherit the same service and request context from their frame or encrypted parent.

A key lookup first searches the keyring's loaded key-id/value records. On a miss it asks the fallback through the same
interface; without a fallback it returns no key. The interface takes a key name and its size, an output buffer, an output
capacity and a request context, and returns the key size. The encrypted-chunk parser calls it with an output capacity of 16
bytes.

## Cipher `A` (C)

Cipher `A` is set up per chunk when the encrypted decoder receives its chunk index, and set up again on reset for the stored
index. The chunk index comes from the enclosing frame; a tableless child gets index 0.

Initialization:

1. Copy the service-supplied key into a zero-filled 16-byte field, and copy at most the first 4 IV bytes into a zero-filled
   4-byte field.
2. Compute the MD5 of **28 bytes**: `BE64(chunk_index) || IV4 || key16`. `IV4` is the IV prefix padded with zeros when
   shorter; the IV bytes keep their input order.
3. Run the RC4 key schedule with the 16-byte MD5 digest as the key, then set both stream indices to zero.
4. Generate and discard **768** keystream bytes, keeping the resulting permutation and indices.

This is RC4-drop768, keyed by the MD5 digest rather than by the service key itself. The cipher state is 274 bytes: the
padded original key (kept for resets), the 256-byte permutation and two byte indices. Decryption XORs the RC4 keystream
into the data, and the state carries over between calls.

This is established statically in the 5.0.15.96921 client. No `A`-encrypted sample was decoded, so interoperability with
such a file is untested.

## Codec objects (C)

**Decoding.** `BlteDecoder` (264 B) is the streaming decoder for one blob or one chunk. `BlteDecoder_ctor` starts in mode 1 and
expects a BLTE frame header; `BlteDecoder_ctorChunk` starts in mode 0 and expects a mode byte. `BlteDecoder_ParseModeByte`
builds the inner object, and `BlteDecoder_DecodeBody` dispatches on the mode:

| Mode | Inner object | Decoder |
|---|---|---|
| 0 `N` | the stored-mode object (a static object from `BlteStore_GetInstance`) | `Blte_DecodeStore` |
| 1 `F` | `BlteFrame` (96 B): chunk records and positions; each chunk gets its own child decoder (`BlteFrame_CreateChunkDecoder`) | `Blte_DecodeFrame` |
| 2 `Z` / `4` | `BlteCodec` (112 B): the zlib stream, or a pointer to the 196,952-B LZ4 stream state | `Blte_DecodeZlibOrLz4` |
| 3 `E` | `BlteEncrypted` (368 B): the crypt state, then a nested chunk decoder | `Blte_DecodeEncrypted` |

The union `BlteDecoderInner` holds the pointer to that object. `BlteDecoder.mode` says which alternative is valid: `store` for 0,
`frame` for 1, `codec` for 2, `encrypted` for 3.

**Encryption state.** `BlteCryptState` (344 B) is the common prefix of the decoder's `BlteEncrypted` and the encoder's
`BlteCryptEncoderState`, with the same offsets on both sides. The selector picks the transform: 0 (`S`) runs
`BlteCryptState_TransformSalsa20`, 1 (`A`) runs `BlteCryptState_TransformArc4`. Both transform the data in place, so the same
calls encrypt and decrypt.

**Encoding.** `BlteEncoder_Create` parses an ESpec string (`ESpec_ParseNode`) and builds a `BlteEncoder` (48 B) of one of four kinds:

| Kind | ESpec | Inner object | Output |
|---|---|---|---|
| 0 | `n` | `BlteStoreEncoder` | `N`, then the input as is |
| 1 | `b:{...}` | `BlteEncoderFrame` (296 B), one `BlteEncoderChunk` and encoder per block | `BLTE` header with a block table (`Blte_FinalizeHeader`) |
| 2 | `z`, optional level 0..9 (default 9), then either zlib window bits (8..15, or -15..-8; default 15) or an algorithm: `zlib` (default), `mpq` (window bits derived from the input size when the first encode call also carries the final input; otherwise the configured window bits stay) or `lz4hc`; `lz4` is rejected ("algorithm 'lz4' not supported") | `BlteCodecEncoder` (128 B) | `Z` or `4`, then the compressed stream |
| 3 | `e:{key name, IV, inner spec[, algorithm]}` (`BlteCryptEncoder_Create`) | `BlteCryptEncoderState` (376 B) | `E`, key-name length and name, IV length and IV, `S` or `A`, then the transformed inner stream |

The union `BlteEncoderInner` works the same way with `BlteEncoder.kind`: `store` for 0, `frame` for 1, `codec` for 2, `crypt` for 3.

The `b` block specs take the forms `size*count=spec`, `N=spec` and `*=spec`, with optional `K` / `M` size suffixes
(`BlteEncoderFrame_Create`, log tag `EncoderFrame`). A single-chunk frame without a block table is built by
`BlteEncoderFrame_CreateSingle`. An encrypted inner spec may not carry its own header ("cannot be nested in encrypted data").

**Review notes.**
- End-of-stream edge cases, recorded as observed: `BlteFrame_IsBlockAligned` returns true at the exact end of stream
  (index == count and offset == the accumulated decoded size), whatever the length; `BlteFrame_Seek` to the decoded end
  of a frame with a table only updates the frame positions and returns 0 without writing `enc_pos_out`.
- `BlteDecoder.allow_short_ekey`: three callers set it right before `BlteDecoder_SetEKey`; its only reader is SetEKey, which
  otherwise rejects a non-zero E-key length other than 16 ("size: %d!=16", status 2). `BlteDecoder_FinishHashVerify` then
  compares only the given length and stores the full 16-byte digest.
- `BlteFrame.nested_frame`: set only in the `F` branch of `BlteDecoder_ParseModeByte` (a frame behind a mode byte); the
  raw-BLTE path leaves it 0. `BlteDecoder_Verify` and `BlteDecoder_DecodeBody` hash the encoded bytes as one stream when the
  frame has no table or is nested, and `BlteDecoder_CanSeekInPlace` returns true in the same cases.
- Write-only fields (no reader found): `BlteEncoderFrame.output_bytes` (single-chunk mode accumulates the output; chunked mode
  keeps the last chunk call's output), `BlteEncrypted.header_len` (the same value as `BlteDecoder.header_size`, which the
  readers use), `BlteEncoder.key_service`. `BlteEncoder.produced` is read by an encode-and-write loop as the output offset
  (header size + produced).
- `BlteDecoder.ekey_data` is 23 bytes of storage, but `BlteDecoder_SetEKey` accepts at most 16.
- Role names inferred from use (counts and widths confirmed): the output roles of `BlteDecoder_GetSpan` / `BlteFrame_GetSpan`,
  the unused second argument of `BlteDecoder_HashUpdate`, `BlteDecoder.verify_active`.
- `BlteLz4Stream_DecompressFrame`: its `self` is the LZ4 stream, not the decoder.
- Opaque here (pointer-only forward declarations): the key service, the request context, the stored-mode object, the keyring,
  and the LZ4 / LZ4HC stream and state objects. The vendored zlib `z_stream` is kept as 88 opaque bytes inside `BlteCodec` and
  `BlteCodecEncoder`.
- `void *` remains only for byte buffers (`in`, `out`, `data`, key ids).

## Functions (5.0.15.96921)

Prototypes of the functions in this domain; every row was checked against the client code and reviewed. Public names are the
ones the published headers use.

195 other functions of the BLTE code range are not listed: 43 vendored library functions (zlib, LZ4 / LZ4HC), 10
compiler-generated stubs, and 142 that belong to the generic TACT file framework, the TVFS manifest reader, or shared codec
and cipher glue (the pooled zlib allocators, the Salsa20 primitives and the LZ4 block decoder, whose algorithm is identified
but whose exact upstream API is not claimed).

| Public name | Internal name | Prototype |
|---|---|---|
| `KeyRing_GetKey` | `tact__KeyRing__GetKey` | `uint64_t KeyRing_GetKey(tactKeyRing * self, const void * key_id, uint64_t key_id_len, void * out, uint64_t out_cap, tactRequestContext * request_ctx);` |
| `BlteDecoder_ctor` | `tact__Decoder__ctor` | `BlteDecoder * BlteDecoder_ctor(BlteDecoder * self, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteDecoder_ctorChunk` | `tact__Decoder__ctorChunk` | `BlteDecoder * BlteDecoder_ctorChunk(BlteDecoder * self, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteChunkRec_dtor` | `tact__BlteChunkRec__dtor` | `void BlteChunkRec_dtor(BlteChunkRec * self);` |
| `BlteDecoder_PoolAcquire` | `tact__Decoder__PoolAcquire` | `BlteDecoder * BlteDecoder_PoolAcquire();` |
| `BlteDecoder_PoolRelease` | `tact__Decoder__PoolRelease` | `void BlteDecoder_PoolRelease(BlteDecoder * self);` |
| `BlteDecoder_Destroy` | `tact__Decoder__Destroy` | `void BlteDecoder_Destroy(BlteDecoder ** owner_slot, BlteDecoder * decoder);` |
| `BlteDecoder_PoolGrow` | `tact__Decoder__PoolGrow` | `void BlteDecoder_PoolGrow(BlteDecoder ** free_head);` |
| `BlteDecoder_ResetToInitial` | `tact__Decoder__ResetToInitial` | `void BlteDecoder_ResetToInitial(BlteDecoder * self);` |
| `BlteDecoder_DecodeAll` | `tact__Decoder__DecodeAll` | `int32_t BlteDecoder_DecodeAll(BlteDecoder * self, const void * data, uint64_t size, void ** out_buf_io, uint64_t * out_size, uint32_t flags);` |
| `BlteDecoder_DisableHashing` | `tact__Decoder__DisableHashing` | `void BlteDecoder_DisableHashing(BlteDecoder * self);` |
| `BlteDecoder_GetInputSizeForOutput` | `tact__Decoder__GetInputSizeForOutput` | `uint64_t BlteDecoder_GetInputSizeForOutput(BlteDecoder * self, uint64_t decoded_size);` |
| `BlteDecoder_GetBlockBoundaries` | `tact__Decoder__GetBlockBoundaries` | `int32_t BlteDecoder_GetBlockBoundaries(BlteDecoder * self, uint64_t block_index, uint64_t * enc_off, uint64_t * enc_len, uint64_t * dec_off, uint64_t * dec_len);` |
| `BlteDecoder_GetBlockCount` | `tact__Decoder__GetBlockCount` | `uint64_t BlteDecoder_GetBlockCount(const BlteDecoder * self);` |
| `BlteDecoder_FindBlockByDecodedOffset` | `tact__Decoder__FindBlockByDecodedOffset` | `int32_t BlteDecoder_FindBlockByDecodedOffset(const BlteDecoder * self, uint64_t dec_offset, uint64_t * block_index_out);` |
| `BlteDecoder_GetBoundaries` | `tact__Decoder__GetBoundaries` | `int32_t BlteDecoder_GetBoundaries(const BlteDecoder * self, uint64_t dec_offset, uint64_t * enc_off, uint64_t * dec_off, uint64_t * enc_len, uint64_t * dec_len);` |
| `BlteDecoder_GetEKey` | `tact__Decoder__GetEKey` | `Key24 * BlteDecoder_GetEKey(const BlteDecoder * self, Key24 * out);` |
| `BlteDecoder_GetOutputBlockSpan` | `tact__Decoder__GetOutputBlockSpan` | `int32_t BlteDecoder_GetOutputBlockSpan(const BlteDecoder * self, uint64_t enc_off, uint64_t enc_len, uint64_t * dec_off_out, uint64_t * dec_len_out);` |
| `BlteDecoder_GetDecodedSize` | `tact__Decoder__GetDecodedSize` | `uint64_t BlteDecoder_GetDecodedSize(const BlteDecoder * self);` |
| `BlteDecoder_GetInputBlockSpan` | `tact__Decoder__GetInputBlockSpan` | `int32_t BlteDecoder_GetInputBlockSpan(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len, uint64_t * enc_off_out, uint64_t * enc_len_out);` |
| `BlteDecoder_GetSpan` | `tact__Decoder__GetSpan` | `int32_t BlteDecoder_GetSpan(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len, uint64_t * first_block_dec_off, uint64_t * enc_off, uint64_t * enc_len, uint64_t * first_block_enc_off, uint64_t * first_block_index_opt);` |
| `BlteDecoder_IsBlockAligned` | `tact__Decoder__IsBlockAligned` | `bool BlteDecoder_IsBlockAligned(const BlteDecoder * self, uint64_t dec_off, uint64_t dec_len);` |
| `BlteDecoder_CanResume` | `tact__Decoder__CanResume` | `bool BlteDecoder_CanResume(const BlteDecoder * self);` |
| `BlteDecoder_Decode` | `tact__Decoder__Decode` | `int32_t BlteDecoder_Decode(BlteDecoder * self, const void * data, uint64_t * size_io, void * out, uint64_t * out_size_io, uint32_t flags);` |
| `BlteDecoder_ResetStream` | `tact__Decoder__ResetStream` | `int32_t BlteDecoder_ResetStream(BlteDecoder * self);` |
| `BlteDecoder_Seek` | `tact__Decoder__Seek` | `int32_t BlteDecoder_Seek(BlteDecoder * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);` |
| `BlteDecoder_SetEncParam` | `tact__Decoder__SetEncParam` | `void BlteDecoder_SetEncParam(BlteDecoder * self, uint64_t enc_param);` |
| `BlteDecoder_SetEKey` | `tact__Decoder__SetEKey` | `int32_t BlteDecoder_SetEKey(BlteDecoder * self, const Key24 * ekey, uint64_t enc_size, uint64_t dec_size);` |
| `BlteDecoder_SetKeepState` | `tact__Decoder__SetKeepState` | `void BlteDecoder_SetKeepState(BlteDecoder * self, bool keep);` |
| `BlteDecoder_GetPositions` | `tact__Decoder__GetPositions` | `int32_t BlteDecoder_GetPositions(const BlteDecoder * self, uint64_t * enc_pos_out, uint64_t * dec_pos_out);` |
| `BlteDecoder_Verify` | `tact__Decoder__Verify` | `int32_t BlteDecoder_Verify(BlteDecoder * self, const void * data, uint64_t * size_io, bool * done, uint32_t flags);` |
| `BlteDecoder_GetChunkRemainder` | `tact__Decoder__GetChunkRemainder` | `bool BlteDecoder_GetChunkRemainder(const BlteDecoder * self, uint64_t * enc_remaining_out, uint64_t * dec_remaining_out);` |
| `BlteDecoder_ParseModeByte` | `tact__Decoder__ParseModeByte` | `int32_t BlteDecoder_ParseModeByte(BlteDecoder * self, const uint8_t * data, uint64_t len, uint64_t * need_out);` |
| `BlteDecoder_CanSeekInPlace` | `tact__Decoder__CanSeekInPlace` | `bool BlteDecoder_CanSeekInPlace(const BlteDecoder * self);` |
| `BlteDecoder_AccumulateHeader` | `tact__Decoder__AccumulateHeader` | `bool BlteDecoder_AccumulateHeader(BlteDecoder * self, const void * data, uint64_t * size_io, uint32_t * status_io, uint32_t flags);` |
| `BlteDecoder_DecodeBody` | `tact__Decoder__DecodeBody` | `uint32_t BlteDecoder_DecodeBody(BlteDecoder * self, uint64_t enc_pos, uint64_t dec_pos, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);` |
| `BlteDecoder_SeekInner` | `tact__Decoder__SeekInner` | `uint32_t BlteDecoder_SeekInner(BlteDecoder * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);` |
| `BlteDecoder_HashUpdate` | `tact__Decoder__HashUpdate` | `bool BlteDecoder_HashUpdate(BlteDecoder * self, uint64_t enc_pos, const void * data, uint64_t len);` |
| `BlteDecoder_FinishHashVerify` | `tact__Decoder__FinishHashVerify` | `bool BlteDecoder_FinishHashVerify(BlteDecoder * self);` |
| `BlteEncoderChunk_dtor` | `tact__BlteEncoderChunk__dtor` | `void BlteEncoderChunk_dtor(BlteEncoderChunk * self);` |
| `BlteEncoder_PoolAcquire` | `tact__Encoder__PoolAcquire` | `BlteEncoder * BlteEncoder_PoolAcquire();` |
| `BlteEncoder_PoolRelease` | `tact__Encoder__PoolRelease` | `void BlteEncoder_PoolRelease(BlteEncoder * self);` |
| `BlteEncoder_Destroy` | `tact__Encoder__Destroy` | `void BlteEncoder_Destroy(BlteEncoder ** owner_slot, BlteEncoder * encoder);` |
| `BlteEncoder_PoolGrow` | `tact__Encoder__PoolGrow` | `void BlteEncoder_PoolGrow(BlteEncoder ** free_head);` |
| `BlteEncoder_Create` | `tact__Encoder__Create` | `int32_t BlteEncoder_Create(BlteEncoder ** encoder_io, uint64_t total_in, const char * espec, uint32_t wrap_in_frame, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteCryptEncoder_Create` | `tact__CryptEncoder__Create` | `int32_t BlteCryptEncoder_Create(BlteEncoder ** encoder_io, uint64_t total_in, const char * const* args, uint64_t argc, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteEncoder_GetEKey` | `tact__Encoder__GetEKey` | `const uint8_t * BlteEncoder_GetEKey(const BlteEncoder * self);` |
| `BlteEncoder_GetHeaderData` | `tact__Encoder__GetHeaderData` | `const uint8_t * BlteEncoder_GetHeaderData(const BlteEncoder * self);` |
| `BlteEncoder_GetHeaderSize` | `tact__Encoder__GetHeaderSize` | `uint64_t BlteEncoder_GetHeaderSize(const BlteEncoder * self);` |
| `BlteEncoder_IsComplete` | `tact__Encoder__IsComplete` | `bool BlteEncoder_IsComplete(const BlteEncoder * self);` |
| `BlteEncoder_Encode` | `tact__Encoder__Encode` | `int32_t BlteEncoder_Encode(BlteEncoder * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io);` |
| `BlteEncoder_SetBlockIndex` | `tact__Encoder__SetBlockIndex` | `void BlteEncoder_SetBlockIndex(BlteEncoder * self, uint64_t block_index);` |
| `ESpec_ParseNode` | `tact__ESpec__ParseNode` | `bool ESpec_ParseNode(char * espec, char ** name_out, char *** args_out, uint64_t * argc_out);` |
| `BlteFrame_SetRecords` | `tact__BlteFrame__SetRecords` | `void BlteFrame_SetRecords(BlteFrame * self, BlteChunkRec * records);` |
| `BlteChunkRec_ctor` | `tact__BlteChunkRec__ctor` | `void BlteChunkRec_ctor(BlteChunkRec * self);` |
| `BlteFrame_PoolRelease` | `tact__BlteFrame__PoolRelease` | `void BlteFrame_PoolRelease(BlteFrame * self);` |
| `BlteFrame_Delete` | `tact__BlteFrame__Delete` | `void BlteFrame_Delete(BlteFrame ** owner_slot, BlteFrame * frame);` |
| `BlteFrame_PoolGrow` | `tact__BlteFrame__PoolGrow` | `void BlteFrame_PoolGrow(BlteFrame ** free_head);` |
| `Blte_ParseFrameHeader` | `tact__Blte__ParseFrameHeader` | `int32_t Blte_ParseFrameHeader(BlteFrame ** frame_io, const void * data, uint64_t size, uint64_t * header_size_out, uint64_t * bytes_needed_out, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteFrame_DisableHashing` | `tact__BlteFrame__DisableHashing` | `void BlteFrame_DisableHashing(BlteFrame * self);` |
| `BlteFrame_GetInputSizeForOutput` | `tact__BlteFrame__GetInputSizeForOutput` | `uint64_t BlteFrame_GetInputSizeForOutput(BlteFrame * self, uint64_t out_size);` |
| `BlteFrame_GetBlockBoundaries` | `tact__BlteFrame__GetBlockBoundaries` | `int32_t BlteFrame_GetBlockBoundaries(const BlteFrame * self, uint64_t block_index, uint64_t * enc_off, uint64_t * enc_len, uint64_t * dec_off, uint64_t * dec_len);` |
| `BlteFrame_FindBlockByDecodedOffset` | `tact__BlteFrame__FindBlockByDecodedOffset` | `int32_t BlteFrame_FindBlockByDecodedOffset(const BlteFrame * self, uint64_t dec_offset, uint64_t * block_index_out);` |
| `BlteFrame_GetBoundaries` | `tact__BlteFrame__GetBoundaries` | `int32_t BlteFrame_GetBoundaries(const BlteFrame * self, uint64_t dec_offset, uint64_t * enc_off, uint64_t * dec_off, uint64_t * enc_len, uint64_t * dec_len);` |
| `BlteFrame_GetOutputBlockSpan` | `tact__BlteFrame__GetOutputBlockSpan` | `int32_t BlteFrame_GetOutputBlockSpan(const BlteFrame * self, uint64_t enc_off, uint64_t enc_len, uint64_t * dec_off_out, uint64_t * dec_len_out);` |
| `BlteFrame_GetDecodedSize` | `tact__BlteFrame__GetDecodedSize` | `uint64_t BlteFrame_GetDecodedSize(const BlteFrame * self);` |
| `BlteFrame_GetInputBlockSpan` | `tact__BlteFrame__GetInputBlockSpan` | `int32_t BlteFrame_GetInputBlockSpan(const BlteFrame * self, uint64_t dec_off, uint64_t dec_len, uint64_t * enc_off_out, uint64_t * enc_len_out);` |
| `BlteFrame_GetEncodedSize` | `tact__BlteFrame__GetEncodedSize` | `uint64_t BlteFrame_GetEncodedSize(const BlteFrame * self);` |
| `BlteFrame_GetSpan` | `tact__BlteFrame__GetSpan` | `int32_t BlteFrame_GetSpan(BlteFrame * self, uint64_t dec_off, uint64_t dec_len, uint64_t * first_block_dec_off, uint64_t * enc_off, uint64_t * enc_len, uint64_t * first_block_enc_off, uint64_t * first_block_index_opt);` |
| `BlteFrame_CreateChunkDecoder` | `tact__BlteFrame__CreateChunkDecoder` | `void BlteFrame_CreateChunkDecoder(BlteFrame * self, BlteChunkRec * rec, uint64_t chunk_index);` |
| `BlteFrame_IsBlockBoundary` | `tact__BlteFrame__IsBlockBoundary` | `bool BlteFrame_IsBlockBoundary(const BlteFrame * self, uint64_t encoded_offset, uint64_t decoded_offset);` |
| `BlteFrame_HasTable` | `tact__BlteFrame__HasTable` | `bool BlteFrame_HasTable(const BlteFrame * self);` |
| `BlteFrame_IsBlockAligned` | `tact__BlteFrame__IsBlockAligned` | `bool BlteFrame_IsBlockAligned(const BlteFrame * self, uint64_t dec_off, uint64_t dec_len);` |
| `BlteFrame_CanResume` | `tact__BlteFrame__CanResume` | `bool BlteFrame_CanResume(const BlteFrame * self);` |
| `Blte_DecodeFrame` | `tact__Blte__DecodeFrame` | `int32_t Blte_DecodeFrame(BlteFrame * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);` |
| `BlteFrame_ResetStream` | `tact__BlteFrame__ResetStream` | `void BlteFrame_ResetStream(BlteFrame * self);` |
| `BlteFrame_Seek` | `tact__BlteFrame__Seek` | `int32_t BlteFrame_Seek(BlteFrame * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);` |
| `BlteFrame_SetKeepState` | `tact__BlteFrame__SetKeepState` | `void BlteFrame_SetKeepState(BlteFrame * self, bool keep);` |
| `BlteFrame_VerifyEncoded` | `tact__BlteFrame__VerifyEncoded` | `int32_t BlteFrame_VerifyEncoded(BlteFrame * self, uint64_t enc_off, const void * data, uint64_t * size_io, bool * done, uint32_t flags);` |
| `BlteFrame_GetChunkRemainder` | `tact__BlteFrame__GetChunkRemainder` | `void BlteFrame_GetChunkRemainder(BlteFrame * self, uint64_t * enc_remaining_out, uint64_t * dec_remaining_out);` |
| `BlteFrame_FindChunk` | `tact__BlteFrame__FindChunk` | `uint64_t BlteFrame_FindChunk(BlteFrame * self, uint64_t * enc_start_out, uint64_t * dec_start_out);` |
| `BlteLz4Stream_ctor` | `tact__Lz4Stream__ctor` | `tactLz4Stream * BlteLz4Stream_ctor(tactLz4Stream * self);` |
| `BlteLz4Stream_FreeContext` | `tact__Lz4Stream__FreeContext` | `void BlteLz4Stream_FreeContext(tactLz4StreamDecode ** owner_slot, tactLz4StreamDecode * ctx);` |
| `BlteLz4Stream_DecompressFrame` | `tact__Decoder__DecompressLZ4Frame` | `int32_t BlteLz4Stream_DecompressFrame(tactLz4Stream * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, bool final);` |
| `BlteCodec_PoolAcquire` | `tact__BlteCodec__PoolAcquire` | `BlteCodec * BlteCodec_PoolAcquire();` |
| `BlteCodec_PoolRelease` | `tact__BlteCodec__PoolRelease` | `void BlteCodec_PoolRelease(BlteCodec * self);` |
| `BlteCodec_PoolGrow` | `tact__BlteCodec__PoolGrow` | `void BlteCodec_PoolGrow(BlteCodec ** free_head);` |
| `BlteCodec_Finish` | `tact__BlteCodec__Finish` | `void BlteCodec_Finish(BlteCodec * self);` |
| `Blte_DecodeZlibOrLz4` | `tact__Blte__DecodeZlibOrLz4` | `int32_t Blte_DecodeZlibOrLz4(BlteCodec * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);` |
| `BlteCodec_Reset` | `tact__BlteCodec__Reset` | `void BlteCodec_Reset(BlteCodec * self);` |
| `BlteStore_GetInstance` | `tact__BlteStore__GetInstance` | `tactBlteStore * BlteStore_GetInstance();` |
| `Blte_DecodeStore` | `tact__Blte__DecodeStore` | `int32_t Blte_DecodeStore(tactBlteStore * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io);` |
| `BlteEncrypted_dtor` | `tact__BlteEncrypted__dtor` | `void BlteEncrypted_dtor(BlteEncrypted * self);` |
| `BlteEncrypted_PoolRelease` | `tact__BlteEncrypted__PoolRelease` | `void BlteEncrypted_PoolRelease(BlteEncrypted * self);` |
| `BlteEncrypted_Delete` | `tact__BlteEncrypted__Delete` | `void BlteEncrypted_Delete(BlteEncrypted ** owner_slot, BlteEncrypted * obj);` |
| `Blte_ParseEncryptedHeader` | `tact__Blte__ParseEncryptedHeader` | `int32_t Blte_ParseEncryptedHeader(BlteEncrypted ** enc_io, const void * data, uint64_t size, uint64_t * header_size_out, uint64_t * bytes_needed_out, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteEncrypted_DisableHashing` | `tact__BlteEncrypted__DisableHashing` | `void BlteEncrypted_DisableHashing(BlteEncrypted * self);` |
| `BlteEncrypted_GetInputSizeForOutput` | `tact__BlteEncrypted__GetInputSizeForOutput` | `uint64_t BlteEncrypted_GetInputSizeForOutput(const BlteEncrypted * self, uint64_t out_size);` |
| `BlteEncrypted_GetDecodedSize` | `tact__BlteEncrypted__GetDecodedSize` | `uint64_t BlteEncrypted_GetDecodedSize(const BlteEncrypted * self);` |
| `Blte_DecodeEncrypted` | `tact__Blte__DecodeEncrypted` | `int32_t Blte_DecodeEncrypted(BlteEncrypted * self, const void * in, uint64_t * in_size_io, void * out, uint64_t * out_size_io, uint32_t flags);` |
| `BlteEncrypted_ResetStream` | `tact__BlteEncrypted__ResetStream` | `void BlteEncrypted_ResetStream(BlteEncrypted * self);` |
| `BlteEncrypted_Seek` | `tact__BlteEncrypted__Seek` | `int32_t BlteEncrypted_Seek(BlteEncrypted * self, uint64_t * enc_pos_out, uint64_t dec_pos, uint32_t flags);` |
| `BlteEncrypted_SetEncParam` | `tact__BlteEncrypted__SetEncParam` | `void BlteEncrypted_SetEncParam(BlteEncrypted * self, uint64_t chunk_index);` |
| `BlteEncrypted_SetKeepState` | `tact__BlteEncrypted__SetKeepState` | `void BlteEncrypted_SetKeepState(BlteEncrypted * self, bool keep);` |
| `BlteEncoderChunk_ctor` | `tact__BlteEncoderChunk__ctor` | `void BlteEncoderChunk_ctor(BlteEncoderChunk * self);` |
| `BlteEncoderFrame_ctor` | `tact__BlteEncoderFrame__ctor` | `BlteEncoderFrame * BlteEncoderFrame_ctor(BlteEncoderFrame * self);` |
| `BlteEncoderChunk_DeleteArray` | `tact__BlteEncoderChunk__DeleteArray` | `void BlteEncoderChunk_DeleteArray(BlteEncoderChunk ** array_slot);` |
| `BlteEncoderFrame_PoolAcquire` | `tact__BlteEncoderFrame__PoolAcquire` | `BlteEncoderFrame * BlteEncoderFrame_PoolAcquire();` |
| `BlteEncoderFrame_PoolRelease` | `tact__BlteEncoderFrame__PoolRelease` | `void BlteEncoderFrame_PoolRelease(BlteEncoderFrame * self);` |
| `BlteEncoderFrame_Delete` | `tact__BlteEncoderFrame__Delete` | `void BlteEncoderFrame_Delete(BlteEncoderFrame ** owner_slot, BlteEncoderFrame * frame);` |
| `BlteEncoderFrame_Create` | `tact__BlteEncoderFrame__Create` | `int32_t BlteEncoderFrame_Create(BlteEncoderFrame ** out, uint64_t total_size, uint32_t outer_wrap, const char * const* block_specs, uint64_t block_count, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteEncoderFrame_CreateSingle` | `tact__BlteEncoderFrame__CreateSingle` | `int32_t BlteEncoderFrame_CreateSingle(BlteEncoderFrame ** out, uint64_t total_size, uint32_t outer_wrap, BlteEncoder * inner);` |
| `Blte_FinalizeHeader` | `tact__Blte__FinalizeHeader` | `void Blte_FinalizeHeader(BlteEncoderFrame * self);` |
| `BlteEncoderFrame_EncodeChunked` | `tact__BlteEncoderFrame__EncodeChunked` | `int32_t BlteEncoderFrame_EncodeChunked(BlteEncoderFrame * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);` |
| `BlteEncoderFrame_EncodeSingle` | `tact__BlteEncoderFrame__EncodeSingle` | `int32_t BlteEncoderFrame_EncodeSingle(BlteEncoderFrame * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len, bool is_final);` |
| `BlteEncoderFrame_ResetOwner` | `tact__BlteEncoderFrame__ResetOwner` | `void BlteEncoderFrame_ResetOwner(BlteEncoderFrame ** slot, BlteEncoderFrame * new_frame);` |
| `BlteLz4HcStream_ctor` | `tact__BlteLz4HcStream__ctor` | `tactBlteLz4HcStream * BlteLz4HcStream_ctor(tactBlteLz4HcStream * self, uint64_t total_size, int32_t level, uint64_t block_size);` |
| `BlteLz4HcStream_FreeState` | `tact__BlteLz4HcStream__FreeState` | `void BlteLz4HcStream_FreeState(tactLz4HcState ** owner_slot, tactLz4HcState * state);` |
| `BlteLz4HcStream_Encode` | `tact__BlteLz4HcStream__Encode` | `int32_t BlteLz4HcStream_Encode(tactBlteLz4HcStream * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);` |
| `BlteCodecEncoder_ctor` | `tact__BlteCodecEncoder__ctor` | `BlteCodecEncoder * BlteCodecEncoder_ctor(BlteCodecEncoder * self, int32_t mode, uint64_t raw_size, int32_t level, int32_t window_bits);` |
| `BlteCodecEncoder_PoolAcquire` | `tact__BlteCodecEncoder__PoolAcquire` | `BlteCodecEncoder * BlteCodecEncoder_PoolAcquire();` |
| `BlteCodecEncoder_PoolRelease` | `tact__BlteCodecEncoder__PoolRelease` | `void BlteCodecEncoder_PoolRelease(BlteCodecEncoder * self);` |
| `BlteCodecEncoder_End` | `tact__BlteCodecEncoder__End` | `void BlteCodecEncoder_End(BlteCodecEncoder * self);` |
| `BlteCodecEncoder_Encode` | `tact__BlteCodecEncoder__Encode` | `int32_t BlteCodecEncoder_Encode(BlteCodecEncoder * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len, bool is_final);` |
| `BlteStoreEncoder_PoolAcquire` | `tact__BlteStoreEncoder__PoolAcquire` | `BlteStoreEncoder * BlteStoreEncoder_PoolAcquire();` |
| `BlteStoreEncoder_PoolRelease` | `tact__BlteStoreEncoder__PoolRelease` | `void BlteStoreEncoder_PoolRelease(BlteStoreEncoder * self);` |
| `BlteStoreEncoder_Encode` | `tact__BlteStoreEncoder__Encode` | `int32_t BlteStoreEncoder_Encode(BlteStoreEncoder * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);` |
| `BlteCryptEncoderState_dtor` | `tact__CryptEncoderState__dtor` | `void BlteCryptEncoderState_dtor(BlteCryptEncoderState * self);` |
| `BlteCryptEncoderState_PoolRelease` | `tact__CryptEncoderState__PoolRelease` | `void BlteCryptEncoderState_PoolRelease(BlteCryptEncoderState * self);` |
| `BlteCryptEncoderState_Delete` | `tact__CryptEncoderState__Delete` | `void BlteCryptEncoderState_Delete(BlteCryptEncoderState ** owner_slot, BlteCryptEncoderState * state);` |
| `BlteCryptEncoderState_Create` | `tact__CryptEncoderState__Create` | `int32_t BlteCryptEncoderState_Create(BlteCryptEncoderState ** out, uint32_t algorithm, const uint8_t * key_name, uint64_t key_name_len, const uint8_t * iv, uint64_t iv_len, uint64_t raw_size, const char * inner_spec, tactKeyService * key_service, tactRequestContext * request_ctx);` |
| `BlteCryptEncoderState_GetHeaderData` | `tact__CryptEncoderState__GetHeaderData` | `const uint8_t * BlteCryptEncoderState_GetHeaderData(BlteCryptEncoderState * self);` |
| `BlteCryptEncoderState_Encode` | `tact__CryptEncoderState__Encode` | `int32_t BlteCryptEncoderState_Encode(BlteCryptEncoderState * self, const void * in, uint64_t * in_len, void * out, uint64_t * out_len);` |
| `BlteCryptEncoderState_SetBlockIndex` | `tact__CryptEncoderState__SetBlockIndex` | `void BlteCryptEncoderState_SetBlockIndex(BlteCryptEncoderState * self, uint64_t block_index);` |
| `BlteCryptEncoderState_ResetOwner` | `tact__CryptEncoderState__ResetOwner` | `void BlteCryptEncoderState_ResetOwner(BlteCryptEncoderState ** slot, BlteCryptEncoderState * new_state);` |
| `Arc4_Init` | `tact__Arc4__Init` | `Arc4State * Arc4_Init(Arc4State * self);` |
| `Arc4_ClearKeyAndSbox` | `tact__Arc4__ClearKeyAndSbox` | `void Arc4_ClearKeyAndSbox(Arc4State * self);` |
| `Arc4_Skip` | `tact__Arc4__Skip` | `void Arc4_Skip(Arc4State * self, uint64_t count);` |
| `Arc4_InitChunk` | `tact__Arc4__InitChunk` | `void Arc4_InitChunk(Arc4State * self, const uint8_t * iv4, uint64_t chunk_index);` |
| `Arc4_SetKey` | `tact__Arc4__SetKey` | `void Arc4_SetKey(Arc4State * self, const uint8_t * key, uint32_t key_bits);` |
| `Arc4_XorBytes` | `tact__Arc4__XorBytes` | `void Arc4_XorBytes(Arc4State * self, uint8_t * data, uint64_t length);` |
| `BlteCryptState_Init` | `tact__BlteCryptState__Init` | `BlteCryptState * BlteCryptState_Init(BlteCryptState * self);` |
| `BlteCryptState_Clear` | `tact__BlteCryptState__Clear` | `void BlteCryptState_Clear(BlteCryptState * self);` |
| `BlteCryptState_TransformArc4` | `tact__BlteCryptState__TransformArc4` | `void BlteCryptState_TransformArc4(BlteCryptState * self, void * data, uint64_t stream_offset, uint64_t length);` |
| `BlteCryptState_TransformSalsa20` | `tact__BlteCryptState__TransformSalsa20` | `void BlteCryptState_TransformSalsa20(const BlteCryptState * self, void * data, uint64_t stream_offset, uint64_t length);` |
| `BlteCryptState_ResetArc4Stream` | `tact__BlteCryptState__ResetArc4Stream` | `void BlteCryptState_ResetArc4Stream(BlteCryptState * self);` |
| `BlteCryptState_SetBlockIndex` | `tact__BlteCryptState__SetBlockIndex` | `void BlteCryptState_SetBlockIndex(BlteCryptState * self, uint64_t block_index);` |

## In-memory types (5.0.15.96921)

Layouts for build 5.0.15.96921, under the names the published headers use. `_pad` rows are alignment gaps. Types reached only
through pointers stay opaque (forward declarations): the key service, the keyring, the request context, the stored-mode object and
the LZ4 / LZ4HC states.

<!-- generated: struct:BlteDecoder -->
```c
struct BlteDecoder {                    // 264 bytes (0x108)
    /* +0x000 */ uint64_t         enc_pos;
    /* +0x008 */ uint64_t         dec_pos;
    /* +0x010 */ uint64_t         skip_remaining;
    /* +0x018 */ uint64_t         header_size;
    /* +0x020 */ uint32_t         status;
    /* +0x024 */ bool             verify_active;     // set by BlteDecoder_Verify; BlteDecoder_Decode fails with status 2 while it is set; cleared by BlteDecoder_Seek
    /* +0x025 */ uint8_t          _pad_25[3];
    /* +0x028 */ uint8_t *        hdr_buf;
    /* +0x030 */ uint64_t         hdr_len;
    /* +0x038 */ uint64_t         hdr_cap;
    /* +0x040 */ uint32_t         mode;              // 0 stored (also a chunk whose mode byte is not read yet), 1 frame, 2 Z or 4, 3 encrypted
    /* +0x044 */ uint32_t         _pad_44;
    /* +0x048 */ BlteDecoderInner inner;
    /* +0x050 */ uint8_t          allow_short_ekey;  // lets BlteDecoder_SetEKey accept an EKey shorter than 16 bytes
    /* +0x051 */ uint8_t          ekey_data[23];     // 23 bytes of storage; BlteDecoder_SetEKey accepts at most 16
    /* +0x068 */ uint64_t         ekey_len;
    /* +0x070 */ uint64_t         enc_size;
    /* +0x078 */ uint64_t         dec_size;
    /* +0x080 */ bool             hash_enabled;
    /* +0x081 */ bool             sizes_known;
    /* +0x082 */ bool             hash_disabled;
    /* +0x083 */ bool             keep_state_cur;
    /* +0x084 */ bool             keep_state_base;
    /* +0x085 */ bool             has_mode_byte;     // 1 for a chunk decoder, whose data starts with a mode byte; 0 for a decoder that starts at a frame header
    /* +0x086 */ bool             md5_active;
    /* +0x087 */ uint8_t          _pad_87;
    /* +0x088 */ Md5Context       md5;
    /* +0x0E0 */ uint64_t         md5_bytes;
    /* +0x0E8 */ tactKeyService * key_service;
    /* +0x0F0 */ tactRequestContext * request_ctx;
    /* +0x0F8 */ uint64_t         enc_param;         // index of the chunk in its frame; used by encrypted chunks
    /* +0x100 */ uint64_t         hash_cmp_len;      // bytes of the hash to compare, at most ekey_len; 0 = all ekey_len bytes
};
```
<!-- /generated: struct:BlteDecoder -->

<!-- generated: struct:BlteDecoderInner -->
```c
union BlteDecoderInner {                // 8 bytes (0x8)
    /* +0x00 */ tactBlteStore *  store;
    /* +0x00 */ BlteFrame *      frame;
    /* +0x00 */ BlteCodec *      codec;
    /* +0x00 */ BlteEncrypted *  encrypted;
};
```
<!-- /generated: struct:BlteDecoderInner -->

<!-- generated: struct:BlteFrame -->
```c
struct BlteFrame {                      // 96 bytes (0x60)
    /* +0x00 */ BlteChunkRec *   records;
    /* +0x08 */ uint64_t         count;
    /* +0x10 */ uint64_t         total_encoded;  // encoded size of the chunks plus the frame header; 0 when there is no chunk table
    /* +0x18 */ uint64_t         total_decoded;
    /* +0x20 */ uint64_t         enc_pos;
    /* +0x28 */ uint64_t         dec_pos;
    /* +0x30 */ uint64_t         cache_index;
    /* +0x38 */ uint64_t         cache_enc_start;
    /* +0x40 */ uint64_t         cache_dec_start;
    /* +0x48 */ tactKeyService * key_service;
    /* +0x50 */ tactRequestContext * request_ctx;
    /* +0x58 */ uint8_t          nested_frame;   // 1 for a frame that follows an F mode byte; its encoded bytes are hashed as one stream
    /* +0x59 */ bool             keep_state;
    /* +0x5A */ bool             hash_disabled;
    /* +0x5B */ uint8_t          _pad[5];
};
```
<!-- /generated: struct:BlteFrame -->

<!-- generated: struct:BlteChunkRec -->
```c
struct BlteChunkRec {                   // 32 bytes (0x20)
    /* +0x00 */ uint32_t         comp_size;
    /* +0x04 */ uint32_t         decomp_size;
    /* +0x08 */ uint8_t          md5[16];
    /* +0x18 */ BlteDecoder *    child;
};
```
<!-- /generated: struct:BlteChunkRec -->

<!-- generated: struct:BlteCodec -->
```c
struct BlteCodec {                      // 112 bytes (0x70)
    /* +0x00 */ uint32_t         type;         // 1 zlib (mode byte Z), 2 LZ4 stream (mode byte 4)
    /* +0x04 */ uint32_t         _pad_4;
    /* +0x08 */ uint8_t          zstream[88];  // zlib z_stream, used by type 1
    /* +0x60 */ tactLz4Stream *  lz4;
    /* +0x68 */ bool             initialised;
    /* +0x69 */ uint8_t          _pad_69[7];
};
```
<!-- /generated: struct:BlteCodec -->

<!-- generated: struct:BlteEncrypted -->
```c
struct BlteEncrypted {                  // 368 bytes (0x170)
    /* +0x000 */ BlteCryptState   crypt;
    /* +0x158 */ uint64_t         header_len;  // size of the chunk header: mode byte, key name and IV with their length bytes, cipher byte
    /* +0x160 */ BlteDecoder *    nested;
    /* +0x168 */ bool             keep_state;
    /* +0x169 */ bool             hash_disabled;
    /* +0x16A */ uint8_t          _pad[6];
};
```
<!-- /generated: struct:BlteEncrypted -->

<!-- generated: struct:BlteCryptState -->
```c
struct BlteCryptState {                 // 344 bytes (0x158)
    /* +0x000 */ uint8_t          iv[16];
    /* +0x010 */ uint64_t         iv_len;
    /* +0x018 */ uint8_t          key[16];
    /* +0x028 */ uint64_t         key_len;
    /* +0x030 */ uint64_t         block_index;  // chunk index, mixed into the cipher setup; -1 until it is set
    /* +0x038 */ uint32_t         selector;     // 0 Salsa20 (cipher byte S), 1 RC4 (cipher byte A)
    /* +0x03C */ Arc4State        arc4;
    /* +0x14E */ uint8_t          _pad[2];
    /* +0x150 */ uint64_t         stream_pos;
};
```
<!-- /generated: struct:BlteCryptState -->

<!-- generated: struct:Arc4State -->
```c
struct Arc4State {                      // 274 bytes (0x112)
    /* +0x000 */ uint8_t          key[16];
    /* +0x010 */ uint8_t          sbox[256];
    /* +0x110 */ uint8_t          i;
    /* +0x111 */ uint8_t          j;
};
```
<!-- /generated: struct:Arc4State -->

<!-- generated: struct:Md5Context -->
```c
struct Md5Context {                     // 88 bytes (0x58)
    /* +0x00 */ uint64_t         bit_count;
    /* +0x08 */ uint32_t         state[4];
    /* +0x18 */ uint8_t          buffer[64];
};
```
<!-- /generated: struct:Md5Context -->

<!-- generated: struct:BlteEncoder -->
```c
struct BlteEncoder {                    // 48 bytes (0x30)
    /* +0x00 */ uint32_t         kind;         // 0 stored, 1 frame, 2 zlib or LZ4, 3 encrypted
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ BlteEncoderInner inner;
    /* +0x10 */ uint64_t         total_in;
    /* +0x18 */ uint64_t         consumed;
    /* +0x20 */ uint64_t         produced;
    /* +0x28 */ tactKeyService * key_service;  // set for kinds 1 and 3, null for 0 and 2
};
```
<!-- /generated: struct:BlteEncoder -->

<!-- generated: struct:BlteEncoderInner -->
```c
union BlteEncoderInner {                // 8 bytes (0x8)
    /* +0x00 */ BlteStoreEncoder * store;
    /* +0x00 */ BlteEncoderFrame * frame;
    /* +0x00 */ BlteCodecEncoder * codec;
    /* +0x00 */ BlteCryptEncoderState * crypt;
};
```
<!-- /generated: struct:BlteEncoderInner -->

<!-- generated: struct:BlteEncoderFrame -->
```c
struct BlteEncoderFrame {               // 296 bytes (0x128)
    /* +0x000 */ uint32_t         chunk_index;
    /* +0x004 */ uint32_t         _pad_4;
    /* +0x008 */ uint8_t *        stage_buf;
    /* +0x010 */ uint64_t         stage_cap;
    /* +0x018 */ uint64_t         stage_len;
    /* +0x020 */ uint64_t         stage_pos;
    /* +0x028 */ uint64_t         chunk_consumed;
    /* +0x030 */ uint64_t         chunk_produced;
    /* +0x038 */ Md5Context       chunk_md5;
    /* +0x090 */ uint8_t *        header;
    /* +0x098 */ uint64_t         header_size;
    /* +0x0A0 */ uint64_t         output_bytes;  // single chunk: encoded bytes so far; chunk table: bytes of the last staged encode call
    /* +0x0A8 */ BlteEncoderChunk * chunks;
    /* +0x0B0 */ uint64_t         chunk_count;
    /* +0x0B8 */ bool             single_chunk;
    /* +0x0B9 */ bool             frame_prefix;
    /* +0x0BA */ bool             header_done;
    /* +0x0BB */ uint8_t          _pad_BB[5];
    /* +0x0C0 */ Md5Context       header_md5;
    /* +0x118 */ uint8_t          ekey[16];
};
```
<!-- /generated: struct:BlteEncoderFrame -->

<!-- generated: struct:BlteEncoderChunk -->
```c
struct BlteEncoderChunk {               // 40 bytes (0x28)
    /* +0x00 */ uint32_t         encoded_size;
    /* +0x04 */ uint32_t         raw_size;
    /* +0x08 */ uint8_t          md5[16];
    /* +0x18 */ char *           espec;
    /* +0x20 */ BlteEncoder *    encoder;
};
```
<!-- /generated: struct:BlteEncoderChunk -->

<!-- generated: struct:BlteCodecEncoder -->
```c
struct BlteCodecEncoder {               // 128 bytes (0x80)
    /* +0x00 */ uint8_t          zstream[88];  // zlib z_stream, used by modes 1 and 2
    /* +0x58 */ tactBlteLz4HcStream * lz4hc;
    /* +0x60 */ int32_t          mode;         // 1 zlib, 2 zlib with window bits taken from the input size, 3 LZ4 HC
    /* +0x64 */ uint32_t         _pad_64;
    /* +0x68 */ uint64_t         raw_size;
    /* +0x70 */ int32_t          level;
    /* +0x74 */ int32_t          window_bits;
    /* +0x78 */ bool             initialised;
    /* +0x79 */ bool             mode_byte_written;
    /* +0x7A */ bool             finished;
    /* +0x7B */ uint8_t          _pad_7B[5];
};
```
<!-- /generated: struct:BlteCodecEncoder -->

<!-- generated: struct:BlteCryptEncoderState -->
```c
struct BlteCryptEncoderState {          // 376 bytes (0x178)
    /* +0x000 */ BlteCryptState   crypt;
    /* +0x158 */ uint8_t *        header;
    /* +0x160 */ uint64_t         header_size;
    /* +0x168 */ uint64_t         prefix_size;
    /* +0x170 */ BlteEncoder *    inner;
};
```
<!-- /generated: struct:BlteCryptEncoderState -->

<!-- generated: struct:BlteStoreEncoder -->
```c
struct BlteStoreEncoder {               // 1 bytes (0x1)
    /* +0x00 */ bool             mode_byte_written;
};
```
<!-- /generated: struct:BlteStoreEncoder -->

## Real files (D)

The [ENCODING](encoding-table.md) blobs of B98745, B94137 and B89720 each have a 180-byte header with 7 chunks (5 `N`, 2 `Z`). The header MD5
equals the EKey and every chunk MD5 matches.

## Other readers

WhiteoutLib (`codec/blte.cpp`) reads the same layout. Where it differs from the client:
- **Header.** It never reads the format byte.
- **Hashes.** It checks no MD5 at all: no chunk MD5, and no header MD5 against the EKey.
- **Encryption.** It accepts only `S`.
- **Modes.** It has no `4` mode.
