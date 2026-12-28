# Local CASC store (`SC2Data\data`) — data segments, `.idx` buckets, `shmem`

Byte layouts of the local store the SC2 client reads and writes under `<install>\SC2Data\` (S2C 96921 code, 98745 data; confirmed
2026-12-20 against the client's code and a client-written store). What the client **does** with these files (which checks run,
writable mode, startup validation of configs) is in [ngdp-casc.md](ngdp-casc.md#client-local-store-read-side-and-validation); this
page owns the byte formats. Evidence level markers: C = confirmed in the client's code, D = measured on data, I = inferred.
The measurements come from a client-built store (the 98745 data written by the client itself).

```
<install>\.build.info                    one active row: Build Key, CDN Key, CDN hosts / servers, Tags, Version (see ngdp-casc.md)
<install>\SC2Data\config\xx\yy\<key>     build / CDN config text, file name = MD5 of the bytes
<install>\SC2Data\data\data.NNN          1 GiB segments
<install>\SC2Data\data\{bb}{gggggggg}.idx  one or more generations per bucket bb = 00..0f
<install>\SC2Data\data\shmem (+ shmem.lock)  recreated by the client at each start
<install>\SC2Data\indices\<key>.index     CDN archive indexes (CDN format): needed for an offline boot (ngdp-casc.md)
```

## Data segments (`data.NNN`)

Segment *n* covers storage offsets `n << 30` … (1 GiB each; the segment file name is `data.%03d`). Each segment starts with **16
reconstruction headers** (30 B each, `flags` = 1, `size` = 30); after them, blobs are packed back to back: a 30-byte local header,
then the BLTE bytes exactly as on the CDN ([blte.md](blte.md)).

<!-- generated: struct:LocalHeader -->
```c
struct LocalHeader {                    // 30 bytes (0x1E)
    /* +0x00 */ uint8_t          ekey_reversed[16];  // the EKey, byte order reversed
    /* +0x10 */ uint32_t         size;               // little-endian, includes this header
    /* +0x14 */ uint8_t          flags;              // 0 data, 1 segment reconstruction header
    /* +0x15 */ uint8_t          zero;               // 0
    /* +0x16 */ uint32_t         hash;               // hashlittle(header, 22, 0x3D6BE971), over the bytes before this field
    /* +0x1A */ uint8_t          fold[4];            // checksum over the 26 bytes before this field
};
```
<!-- /generated: struct:LocalHeader -->

<!-- generated: bytes:LocalHeader -->
<img src="img/bytes/LocalHeader.svg" alt="Byte map of LocalHeader">

<!-- /generated: bytes:LocalHeader -->

`hashlittle` is Bob Jenkins' lookup3 `hashlittle` (`hashlittle2` below is its two-output variant).

**Fold at +0x1A:** `eo = (archive << 30) | offset` (offset of the header inside its segment); `x = table[(eo + 30) & 0xF] ^ (eo + 30)`
with the 16-dword table below; fold `hdr[0..26)` into 4 bytes, byte *i* into slot `(i + eo) & 3` (XOR); output byte *j* =
`folded[(j + 26 + eo) & 3] ^ x_bytes[(j + 26 + eo) & 3]`, where `x_bytes` is `x` as 4 little-endian bytes.

```
table[16] (uint32, in index order):
049396B8 72A82A9B EE626CCA 9917754F 15DE40B1 F5A8A9B6 421EAC7E A9D55C9A
317FD40C 04FAF80D 3D6BE971 52933CFD 27F64B7D C6F5C11B D5757E3A 6C388745
```

Both checksums reproduce on every sampled header of the client-built store; the client never verifies the fold on read
([ngdp-casc.md](ngdp-casc.md#client-local-store-read-side-and-validation)). `eo` is a u32 (`(archive & 3) << 30 | offset`): headers the
client wrote into segment 1 match only with the archive term, not with the bare offset (D, 2026-12-20).

**All-entries census (D, 2026-12-22):** over the newest `.idx` generation of a client-built store, every record that starts a blob —
98 141 in archives 0–3 (44 451 / 14 604 / 19 219 / 19 867; no archive ≥ 4) — has a valid +0x16 hash and +0x1A fold, size field = the
`.idx` size and the reversed EKey; flags are `00 00` except `01 00` on the 16 per-segment reconstruction records; all 64
reconstruction headers (16 × 4 segments) pass both checks. 161 further records (archive 3, every bucket) point **inside** a blob: the
same key also has a full-size record and a shorter one at the blob start (both with headers), and the inner record starts at a BLTE
chunk boundary (`5A 68 81…` / `5A 78 9C…`, chunk mode `Z`). These are the span records of a blob held in part (see "Several records of
one key" below), which carry no local header — a header check must skip records whose offset lies inside another record of the same key.

## Bucket index files (`.idx`)

**Name:** `<%02x bucket><%08x generation>.idx` (`._idx` = commit temp; a leftover one can block the open); the highest generation per bucket is
current (the client scans the directory for it; generations may differ across buckets — live in [ngdp-casc.md](ngdp-casc.md#client-local-store-read-side-and-validation)).
The scan keeps the two highest generations of a bucket and deletes lower ones ([ngdp-casc.md](ngdp-casc.md#index-open-generations-and-space-allocation)).
Files are preallocated (128 / 192 KiB seen).

**Bucket of a key** (the index bucket function, C): `x = key[0] ^ … ^ key[8]`; `bucket = (channel + ((x ^ (x >> 4)) & 0xFF)) & 0xF`;
channel 0 for data entries, 1 for the reconstruction headers.

| Offset | Size | Field |
|---|---|---|
| +0x00 | 4 | block-1 length, 16 |
| +0x04 | 4 | `hashlittle2(+0x08 .. +0x17, 0, 0)` first output |
| +0x08 | 2 | version, 7 |
| +0x0A | 1 | bucket (must equal the file name's) |
| +0x0B | 1 | 0 |
| +0x0C | 1 | size bytes, 4 |
| +0x0D | 1 | offset bytes, 5 |
| +0x0E | 1 | key bytes, 9 |
| +0x0F | 1 | offset bits, 30 (all buckets must agree) |
| +0x10 | 8 | span, `0x4000000000` (not validated) |
| +0x18 | 8 | zero |
| +0x20 | 4 | entries block length (18 × n) |
| +0x24 | 4 | `hashlittle2` chained over every 18-byte record, first output |
| +0x28 | 18 × n | records sorted by key: 9 key bytes, 5-byte big-endian `archive << 30 \| offset`, 4-byte LE size (incl. header) |

Then, from the next 4 KiB boundary, a **journal** of at least 0x7800 bytes: 512-byte pages of 21 slots × 24 bytes (slot dword 0 =
`hashlittle(slot + 4, 19, 0) | 0x80000000`, then 9-byte key, 5-byte big-endian offset, 4-byte LE size, type); a zero first dword
ends the scan. No footer.

Slots are applied in order on top of the records. **Slot types** (C, 96921; 1, 2 and 6 also seen in journals written by a 98370 client):

| Type | Meaning | Written by the client |
|---|---|---|
| 1 | new key, complete | yes, also for the reconstruction headers |
| 2 | new key, space allocated, content not complete | yes |
| 3 | key removed (no span) | yes |
| 4 | all of the key is present | no writer found |
| 5 | nothing of the key is present | no writer found |
| 6 | a span of the key is present (absolute offset, length) | yes |
| 7 | a span of the key is no longer present | yes |

The client reads types 4 and 5 and ignores any type outside 1 to 7. A key of type 2 is complete once its type 6 spans cover the allocated
size, so a reader must merge the spans before it calls a blob partial.

**Several records of one key** (C, 96921). Per key, the client takes its records in file order, then its slots in file order; other keys
have no influence.

- The **first** record is the key's extent: where all of the blob goes. If it is the only one, the whole blob is present.
- Otherwise the records after it are the spans that are present. A key with nothing present yet has a second record with **offset 0 and
  size 0**: skip it, it points at no data. The client's code writes such a record when it folds a journal; none has been seen in a real
  store so far.
- In the sampled buckets of a client-built store, the first record is also the largest for all 36 keys that have several (D).
- A type 3 slot applies after the records, so a record added for a removed key has no effect while that slot is in the journal.

**New generation** (C, 96921): records and journal are folded into sorted records, removed keys are dropped and the journal is empty. File
size = (journal start + 8 + 0x7800) rounded up to 64 KiB. When the client writes one:
[ngdp-casc.md](ngdp-casc.md#index-open-generations-and-space-allocation).

## `shmem`

| Offset | Size | Field |
|---|---|---|
| +0 | 4 | version: 4 (5 adds a repair bit at +336) |
| +4 | 4 | header size: 0x150 (v4) / 0x154 (v5) |
| +8 | 256 | `"Global\" + data path`, NUL-padded (e.g. `Global\C:/store/SC2Data/data`) |
| +264 | 4 | 10936 (free-space area size) |
| +268 | 4 | aligned header size |
| +272 | 4 × 16 | current `.idx` generation per bucket (all zero → directory scan) |
| … | | free-space area; 11 280 bytes total in the client-built store |

A sole client deletes and recreates `shmem` at start, so a writer need not produce one.
