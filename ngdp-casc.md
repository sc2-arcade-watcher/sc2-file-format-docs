# NGDP/CASC File Formats and Protocol

The NGDP reader is one of three VFS archive backends (MPQ, DIR, NGDP). It provides CDN-based content streaming via Blizzard's TACT/CASC protocol ("Next-Generation Download Protocol"). Requests flow through a single-threaded coordinator that manages a three-phase queue (incoming → pending → completed) and drives the underlying NNGDP library.

---

## Archive Type Codes

The ArchiveManager enumerates readers by `GetType()` return value. MPQ and DIR share the same reader class and both return type 1 — they are distinguished at runtime by an `is_mpq` byte flag (see [mpq-reader.md](mpq-reader.md)).

| GetType() | String | Reader |
|-----------|--------|--------|
| 1 | MPQ or DIR | `VFS__MPQDirReader` — `is_mpq`=1 for MPQ, 0 for DIR |
| 2 | NGDP | `VFS__NGDPEntry` — CDN streaming |

---

## `.build.info` File Format

`.build.info` is a CASC/TACT plaintext manifest placed in the game install root. It tells SC2 which CDN build to request and provides the Build Key, CDN Key, CDN server list, version string, and platform tags.

### Path Resolution

The product-specific path suffix is determined by the product ID:

| ProductId | Data directory | `.build.info` suffix |
|-----------|---------------|----------------------|
| 0 (SC2) | `SC2Data` | `.sc2.build.info` |
| 1 (Heroes) | `HeroesData` (fallback: `BNTData`) | `.heroes.build.info` |
| other | (none) | `.build.info` |

For Heroes, if `HeroesData\` does not exist the loader falls back to `BNTData\`. If that also fails, the generic `.build.info` suffix is used.

### Column Schema

The file is a pipe-delimited text manifest. The first row is a typed header; subsequent rows are data records (one per branch). SC2 uses the first row with `Active=1`:

```
Branch!STRING:0|Active!DEC:1|Build Key!HEX:16|CDN Key!HEX:16|Install Key!HEX:16|IM Size!DEC:4|CDN Path!STRING:0|CDN Hosts!STRING:0|CDN Servers!STRING:0|Tags!STRING:0|Armadillo!STRING:0|Last Activated!STRING:0|Version!STRING:0|KeyRing!HEX:16|Product!STRING:0
eu|1|<build-key>|<cdn-key>|||tpr/sc2|level3.blizzard.com eu.cdn.blizzard.com|http://eu.cdn.blizzard.com/?maxhosts=4 ...|Windows code EU? acct-POL? ...|||<version>||
```

Column type notation:
- `!HEX:16` — 16-byte value stored as 32 lowercase hex chars
- `!DEC:1` — 1-byte decimal integer
- `!STRING:0` — variable-length string

The `dist::PSVReaderWriter<tact::InstallInfoEntry>` parser processes the manifest rows. The active record is identified by the `Active!DEC:1` column being non-zero. The linked list of parsed entries is traversed to find the matching active branch.

### CDN Config In-Memory Layout

After parsing the active `.build.info` row, fields are stored in a one-shot-initialized config structure (guarded by an init flag):

```c
struct NGDP__CDNConfig {            // 460 bytes
    /* +0x000 */ SSOString32 branch_str;       // Branch!STRING:0 — e.g. "eu"
    /* +0x028 */ SSOString32 cdn_path_str;     // CDN Path!STRING:0 — e.g. "tpr/sc2"
    /* +0x050 */ uint8_t  active_flag;         // Active!DEC:1 — active flag byte
    /* +0x051 */ uint8_t  build_key_lo[16];    // Build Key!HEX:16 — low 16 bytes
    /* +0x061 */ uint8_t  build_key_hi[8];     // Build Key!HEX:16 — high 8 bytes
    /* +0x069 */ uint8_t  install_key_lo[16];  // Install Key!HEX:16 — low 16 bytes
    /* +0x079 */ uint8_t  install_key_hi[8];   // Install Key!HEX:16 — high 8 bytes
    /* +0x081 */ uint8_t  cdn_key_lo[16];      // CDN Key!HEX:16 — low 16 bytes
    /* +0x091 */ uint8_t  cdn_key_hi[8];       // CDN Key!HEX:16 — high 8 bytes
    /* +0x099 */ uint8_t  field_99[16];        // role TBD
    /* +0x0A9 */ uint8_t  field_A9[8];         // role TBD
    /* +0x0B1 */ uint8_t  keyring_lo[16];      // KeyRing!HEX:16 — low 16 bytes
    /* +0x0C1 */ uint8_t  keyring_hi[8];       // KeyRing!HEX:16 — high 8 bytes
    /* +0x0C9 */ uint8_t  _pad_C9[7];          // alignment padding to 8-byte boundary
    /* +0x0D0 */ SSOString32 cdn_servers_str;  // CDN Servers!STRING:0
    /* +0x0F8 */ uint8_t  cdn_hosts_str[24];   // CDN Hosts!STRING:0
    /* +0x110 */ uint8_t  tags_str[24];        // Tags!STRING:0
    /* +0x128 */ SSOString32 version_str;      // Version!STRING:0
    /* +0x150 */ SSOString32 armadillo_str;    // Armadillo!STRING:0 — key name field
    /* +0x178 */ SSOString32 field_178;        // role TBD
    /* +0x1A0 */ SSOString32 field_1A0;        // role TBD
    /* +0x1C8 */ uint32_t init_flag;           // one-shot init flag: |=1 after first parse
};
```

---

## CASC Build Config Format

The CASC build config (`SC2Data/config/XX/YY/<BuildKey>`) is a plaintext `key = value` manifest fetched by the CASC library once the NNGDP session is active. SC2 reads exactly five fields:

```
root = <root-hash>
install = <install-key> <install-key-2>
build-fixed-hash = <fixed-hash>
build-replay-hash = <replay-hash>
build-name = B<digits>-<platform>
```

Each HEX field is a 32-char hex string encoding 16 bytes. The `install` field carries two hashes; only the first is consumed. The `build-name` field is parsed as `B<digits>-<platform>` — only the digit portion is extracted as the build number.

### Parsed Build Config Layout

```c
struct NGDP__BuildConfigData {       // 80 bytes
    /* +0x00 */ __int128 root_hash;         // "root" — VFS root content key
    /* +0x10 */ __int128 install_hash;      // "install" — first install content key
    /* +0x20 */ __int128 build_fixed_hash;  // "build-fixed-hash" — version identity hash
    /* +0x30 */ __int128 build_replay_hash; // "build-replay-hash" — simulation compatibility hash
    /* +0x40 */ uint32_t build_number;      // from "build-name" digit substring
    /* +0x44 */ char     _pad[4];
};
```

### `build-fixed-hash` vs `build-replay-hash`

**`build_fixed_hash`** covers all content that is identical across every region/variant of a given release. It is used to determine whether two builds are the same version: if both `install_hash` and `build_fixed_hash` match, the update path exits (no update needed). This hash changes with any data modification — code, assets, or tables.

**`build_replay_hash`** covers only the simulation-determinism surface: the subset of game logic that affects outcome when replaying recorded input. It is used exclusively to gate replay playback — a replay file is only valid on a build with the same `build_replay_hash`. This hash changes when balance or simulation code changes, but NOT for patches that only affect visuals, UI, or audio.

The two hashes are independently versioned:
- A hotfix updating textures or strings bumps `build_fixed_hash` but leaves `build_replay_hash` unchanged — old replays remain valid.
- A balance patch changes `build_replay_hash` (breaking replay compatibility) regardless of whether `build_fixed_hash` changed.

---

## Download State Machine

### Request State Enum

Every CDN file request is tracked with a `NGDP__DownloadState`:

```cpp
enum NGDP__DownloadState : unsigned __int32 {
    DLSTATE_NEW          = 0,  // allocated, not yet submitted to pending queue
    DLSTATE_QUEUED       = 1,  // in pending queue, waiting for coordinator thread
    DLSTATE_INFLIGHT     = 2,  // NNGDP async fetch in progress
    DLSTATE_STOPPING     = 3,  // stop initiated (CAS from state 1 or 2)
    DLSTATE_PREEMPTED    = 4,  // paused/preempted; coordinator will re-queue
    DLSTATE_SUCCESS      = 5,  // fetch completed successfully
    DLSTATE_FAILED       = 6,  // fetch failed (NNGDP error)
    DLSTATE_CANCELED     = 7,  // canceled or preempted-then-replaced
};
```

### Session Mode State Machine

The NGDP initialization session state is set atomically by the init thread after the initialization procedure completes:

| Value | Meaning |
|-------|---------|
| 0 | Uninit — NGDP not started or torn down |
| 1 | Initializing — init thread running |
| 2 | Failed — manifest or CDN error during initialization |
| 3 | Online — NNGDP session active, CDN connectivity confirmed |
| 4 | Offline/Canceled — session active but connectivity check failed, or initialization was canceled |

Build config fetch operations require session mode 3 or 4. Cancellation of initialization is only possible when session mode is 1.

---

## Content Delivery Architecture

### Request Object Layout

Every file request is a heap-allocated `NGDP__CDownloadRequest` (848 bytes):

```c
struct NGDP__CDownloadRequest {    // 848 bytes, aligned 8
    /* +0x000 */ void            **vtbl;
    /* +0x008 */ uint32_t          flags;              // state/list membership flags
    /* +0x00C */ uint32_t          _pad_0C;
    /* +0x010 */ uint64_t          list_fwd;           // intrusive list: next ptr (incoming/pending queues)
    /* +0x018 */ uint64_t          list_bwd;           // intrusive list: prev ptr
    /* +0x020 */ uint32_t          priority_queue_key; // sort key for pending-queue insertion
    /* +0x024 */ uint32_t          _pad_24;
    /* +0x028 */ uint64_t          list2_fwd;          // second intrusive list (completed queue)
    /* +0x030 */ uint64_t          list2_bwd;
    /* +0x038 */ uint64_t          field_38;           // init=40; role TBD
    /* +0x040 */ uint64_t          field_40;           // init=0; role TBD
    /* +0x048 */ uint64_t          field_48;           // init=0; role TBD
    /* +0x050 */ uint64_t          field_50;           // init=64; role TBD
    /* +0x058 */ uint32_t          request_id;         // sequential id per request
    /* +0x05C */ uint32_t          _pad_5C;
    // SSOPath288: SSOString260 (272B) + {byte_len, dot_pos, field_118, field_11C} (16B) = 288 bytes
    /* +0x060 */ SSOPath288        path;               // local file path
    /* +0x180 */ SSOPath288        remote_key;         // remote CDN key / hash string
    /* +0x2A0 */ __int128          ngdp_content_hash;  // 16-byte NGDP content hash (first half)
    /* +0x2B0 */ __int128          ngdp_content_hash2; // 16-byte NGDP content hash (second half / flags)
    /* +0x2C0 */ uint64_t          ngdp_handle;        // NNGDP async operation handle
    /* +0x2C8 */ uint64_t          file_offset;        // file offset for range request
    /* +0x2D0 */ uint64_t          file_size;          // expected content size
    /* +0x2D8 */ uint32_t          priority_packed;    // priority word, byte[0] — big-endian int24
    /* +0x2D9 */ uint8_t           priority_hi;        // priority high byte
    /* +0x2DA */ uint16_t          priority_lo;        // priority low word
    /* +0x2DC */ uint32_t          _pad_2DC;
    /* +0x2E0 */ uint64_t          reader_ref;         // back-ptr to owning NGDP reader
    /* +0x2E8 */ uint64_t          callback_fn;        // completion callback fn ptr
    /* +0x2F0 */ uint64_t          callback_userdata;  // completion callback user data
    /* +0x2F8 */ uint64_t          bytes_fetched;      // bytes received so far
    /* +0x300 */ NGDP__DownloadState state;            // request state (see enum above)
    /* +0x304 */ uint16_t          cancel_flag;        // init=0x0100; CancelRequest sets to 1
    /* +0x306 */ uint16_t          _pad_306;
    /* +0x308 */ uint64_t          field_308;          // NGDP secondary handle; role TBD
    /* +0x310 */ uint64_t          field_310;          // NGDP secondary handle; role TBD
    /* +0x318 */ uint32_t          result_size_x4;     // SSOString32 packed len
    /* +0x31C */ uint32_t          result_cap_flags;   // SSOString32 flags
    /* +0x320 */ uint8_t           result_data[32];    // SSOString32 inline buffer (capacity 32)
    /* +0x340 */ uint32_t          result_code;        // result/error code (init=1)
    /* +0x344 */ uint32_t          result_extra_a;     // init=33; role TBD
    /* +0x348 */ uint32_t          result_extra_b;     // init=0; role TBD
    /* +0x34C */ uint32_t          result_extra_c;     // init=0; role TBD
};
```

### Three-Phase Queue Architecture

The coordinator runs a single background thread ("Streaming Coordinator Thread") that processes one download at a time via three queues:

1. **Incoming queue** — new requests are appended here; a wake event is signaled after each enqueue.
2. **Pending queue** — priority-sorted; the coordinator drains incoming into pending on each wake cycle.
3. **Completed queue** — finished requests awaiting callback dispatch.

Request flow:

```
RequestFile()
  -> allocate NGDP__CDownloadRequest
  -> fill: path, content hash, priority, callback, userdata, request_id
  -> enqueue into incoming queue
  -> signal resume event

Coordinator thread wakes:
  -> ProcessIncomingQueue: drain incoming -> sort into pending queue
  -> if completed items exist: fire callbacks under callback lock
  -> if pending items exist and no download active: start next download via NNGDP async fetch
  -> download completes: move to completed queue
  -> sleep until next resume event
```

Priority preemption: when a higher-priority request arrives while a download is in flight, the coordinator performs an atomic CAS on the download state (1 or 2 → 3/stopping) to interrupt the in-flight NNGDP operation, then re-queues it after the higher-priority item completes.

### Pause/Unpause Protocol

The pause/unpause mechanism is reference-counted:

- `Pause()` increments a pause counter. On the first pause (0 → 1), any in-flight download is stopped and the coordinator thread blocks on the pause event.
- `Unpause()` decrements the counter. When it reaches zero, the resume event is signaled to wake the coordinator thread.

Nested pause calls are supported; the thread only unblocks when all outstanding `Pause()` calls have been matched by `Unpause()`.

### Content Key Resolution

NGDP content is identified by a 32-byte content key split across two `__int128` fields in the request object (`ngdp_content_hash` at +0x2A0 and `ngdp_content_hash2` at +0x2B0). Key resolution proceeds through three paths, in order:

1. **Direct root key** — a pre-stored 128-bit key is used directly (fastest path).
2. **Encoded key** — the key is decoded and resolved via a content hash lookup.
3. **Fallback** — a 16-byte hash is used via a fallback content hash lookup.

After key resolution, the local cache path is derived from the CDN key via a path-derivation function that converts CDN key bytes to a local filesystem path.

### Tracing

The NGDP subsystem writes trace output to `NGDPTrace.txt`. Key logged events include:

- `RequestFile()` — on each new file request (or when file not found)
- `UpdateRequestPriority()` — on priority changes
- `CancelRequest()` — on cancellation
- `CDownloadStarter::StartDownload()` — when a download begins
- `CDownloadStopper(): Stopping Download` — when a download is preempted
- `StreamingThreadProc(): Calling Callback: success = true/false` — on completion callback
- `ReleaseRequest(): Success/Canceled/Failed` — on request teardown
- `Pause(): N => N+1` / `Unpause(): N => N-1` — pause state transitions
- `s_pauseEvent.set/reset/wait` — pause event lifecycle
