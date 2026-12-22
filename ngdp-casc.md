# NGDP/CASC File Formats and Protocol

The NGDP reader is one of three VFS archive backends (MPQ, DIR, NGDP). It provides CDN-based content streaming via Blizzard's TACT/CASC protocol ("Next-Generation Download Protocol"). Requests flow through a single-threaded coordinator that manages a three-phase queue (incoming → pending → completed) and drives the underlying NNGDP library. Observed on S2C 5.0.15.96921 (S2C) and Global 98310 captures.

---

## Archive Type Codes

The archive manager enumerates readers by `GetType()` return value. MPQ and DIR share the same reader class and both return type 1 — they are distinguished at runtime by an `is_mpq` byte flag (see [mpq-format.md](mpq-format.md)).

| GetType() | String | Reader |
|-----------|--------|--------|
| 1 | MPQ or DIR | MPQ directory reader (944 bytes) — `is_mpq` (byte at +916) = 1 for MPQ, 0 for DIR |
| 2 | NGDP | NGDP archive entry (920 bytes) — CDN streaming |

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

The active record is the first row whose `Active!DEC:1` column is non-zero. The `CDN Servers` value must be non-empty (the loader fails with "does not contain a non empty cdn server name" otherwise), and only needs to begin with `http`; no host allowlist is applied. Each server URL may carry query arguments, see [CDN Server URL Arguments](#cdn-server-url-arguments).

**Tags and the download manifest (D, 2026-12-20 measurement on Global 98745).** The client does not use the Tags column to choose the
locale; the Battle.net Agent uses it to pick download-manifest entries. A rule that reproduces a real Agent-written store (166 469
resident manifest files): alternatives separated by `:` are unioned; within an alternative, tags are grouped by tag type, and a file
qualifies when, for every type named, it carries at least one named tag of that type (OR within a type, AND across types); the `?`
suffix is ignored; tags absent from the manifest (`acct-*`, `geoip-*`) do not constrain; `code` (type `0x4000`, 442 files, none
resident) names loose binaries, not store content. With the install's two locales named (`enUS`, `deDE`) the rule selects every
resident file (0 missed); requiring all tags (AND-all) misses 58 561. The store holds only part of the selection: priority 0-1 plus
some priority 2 (a streaming install).

### CDN Config In-Memory Layout

After parsing the active `.build.info` row, the client copies it into a one-shot-initialized cache (guarded by an init flag).
This cache is distinct from the parsed text [CDN config](casc-config.md#cdn-config-keys-c). Column identities come from the
`.build.info` field descriptors, which bind each literal column name to its destination offset:

```c
struct NGDPCdnConfig {                  // 460 bytes (0x1CC)
    /* +0x000 */ SSOString32      product_str;          // Product!STRING:0
    /* +0x028 */ SSOString32      branch_str;           // Branch!STRING:0 — e.g. "eu"
    /* +0x050 */ uint8_t          active_flag;          // Active!DEC:1
    /* +0x051 */ char             build_key_lo[16];     // Build Key: first 16 bytes of the 24-byte key object
    /* +0x061 */ char             build_key_hi[8];      // remaining 8 bytes
    /* +0x069 */ char             bgdl_key_lo[16];      // BGDL Key: first 16 bytes
    /* +0x079 */ char             bgdl_key_hi[8];       // remaining 8 bytes
    /* +0x081 */ char             cdn_key_lo[16];       // CDN Key: first 16 bytes
    /* +0x091 */ char             cdn_key_hi[8];        // remaining 8 bytes
    /* +0x099 */ char             install_key_lo[16];   // Install Key: first 16 bytes
    /* +0x0A9 */ char             install_key_hi[8];    // remaining 8 bytes
    /* +0x0B1 */ char             keyring_lo[16];       // KeyRing: first 16 bytes
    /* +0x0C1 */ char             keyring_hi[8];        // remaining 8 bytes
    /* +0x0C9 */ char             _pad[7];
    /* +0x0D0 */ SSOString32      cdn_path_str;         // CDN Path!STRING:0 — e.g. "tpr/sc2"
    /* +0x0F8 */ char             cdn_hosts_vec[24];    // CDN Hosts: string vector
    /* +0x110 */ char             cdn_servers_vec[24];  // CDN Servers: string vector
    /* +0x128 */ SSOString32      tags_str;             // Tags!STRING:0
    /* +0x150 */ SSOString32      armadillo_str;        // Armadillo!STRING:0 — key name
    /* +0x178 */ SSOString32      last_activated_str;   // Last Activated!STRING:0
    /* +0x1A0 */ SSOString32      version_str;          // Version!STRING:0
    /* +0x1C8 */ uint32_t         init_flag;            // set to 1 after the first read
};
```

The `_lo` / `_hi` names describe the compiler's 16 + 8-byte copy of each key object, not a 24-byte digest: each object is a
one-byte key length followed by up to 23 data bytes. The vector fields keep raw storage types; their element type follows the
column descriptors. The cache is then handed to client-handler initialization as its installation info.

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
struct NGDPBuildConfigData {       // 80 bytes
    /* +0x00 */ __int128 root_hash;         // "root" — VFS root content key
    /* +0x10 */ __int128 install_hash;      // "install" — first install content key
    /* +0x20 */ __int128 build_fixed_hash;  // "build-fixed-hash" — version identity hash
    /* +0x30 */ __int128 build_replay_hash; // "build-replay-hash" — simulation compatibility hash
    /* +0x40 */ uint32_t build_number;      // from "build-name" digit substring
    /* +0x44 */ char     _pad[4];
};
```

### Active Version Entry

An object holds the two content keys of the currently active CASC build; a process-wide pointer refers to it.

```c
struct NGDPVersionEntry {              // 64 bytes (0x40)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint32_t  refcount;     // shared ownership count
    /* +0x0C */ uint32_t  _pad;
    /* +0x10 */ int32_t   data_build_id;  // from the version-info header (format version >= 2); -1 = not loaded
    /* +0x14 */ uint32_t  build_id;   // the 32-bit value stored next to the build number in the header; meaning unknown
    /* +0x18 */ uint8_t   content_hash[16];  // key the version table is searched by (compared in the acquire-by-key lookup)
    /* +0x28 */ uint8_t   root_key[16];     // active content key: the 16-byte key used to fetch the live build config
    /* +0x38 */ NGDPVersionHandle *handle;   // 24-byte handle (ref-counted) pointing at the 136-byte parsed version info
};
```

When the entry has no active key, the build-config key getter (see [Functions](#functions-501596921)) supplies it; it returns the build
config key, not the CASC root key. Where the key value is read (C, 2026-12-20): only with an NGDP session active, the replay reader
requires the file's version dword to equal the byte-swapped first dword of the build config key (without a session it compares the game's
effective build number); a mismatch fails with "Version mismatch: %s ReplayVersion: %u ClientVersion: %u" (error `0x2001000F`), so a client
running a rebuilt build config rejects replays written under the original key, and the reverse. The `build-replay-hash` check compares the
hash's **contents** (the key is only the fetch handle), and only under a launcher capability flag; otherwise the hash is a wildcard and only
the build number is compared. No constant or peer comparison of the build config key, the root content key or the encoding key was found.

The handle is a 24-byte reference-counted object: the reference count at `+0x08` and, at `+0x10`, the parsed MNDX root
(136 bytes, see [mndx-root.md](mndx-root.md)). The last release destroys the parsed root and its databases.

The handle's build-id getter returns the **MNDX root header's build id** (header version 2 only; 0 otherwise, see
[mndx-root.md](mndx-root.md#layout)), not the build config's `build-name` (C, 2026-12-20). The executable-versus-data build-number check
therefore compares the executable with the root: a rebuilt root must carry the executable's build id to pass it.

```c
struct NGDPVersionHandle {              // 24 bytes (0x18)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ uint32_t         refcount;
    /* +0x00C */ uint32_t         _pad;
    /* +0x010 */ MndxRoot *       root;
};

struct NGDPVersionHandleVtbl {          // 56 bytes (0x38)
    /* +0x000 */ NGDPVersionHandle *(*)(NGDPVersionHandle *self, char flags) Dtor;
    /* +0x008 */ unsigned int (*)(NGDPVersionHandle *self) GetRefCount;
    /* +0x010 */ void (*)(NGDPVersionHandle *self) AddRef;
    /* +0x018 */ void (*)(NGDPVersionHandle *self) Release;
    /* +0x020 */ void (*)(NGDPVersionHandle *self, int count) SetRefCount;
    /* +0x028 */ void (*)(NGDPVersionHandle *self) DeleteThis;
    /* +0x030 */ void (*)(NGDPVersionHandle *self) OnFirstRef;
};
```

The handle's virtual-method table has seven slots (above), 56 bytes.

### `build-fixed-hash` vs `build-replay-hash`

**`build_fixed_hash`** covers all content that is identical across every region/variant of a given release. It is used to determine whether two builds are the same version: if both `install_hash` and `build_fixed_hash` match, the update path exits (no update needed). This hash changes with any data modification — code, assets, or tables.

**`build_replay_hash`** covers only the simulation-determinism surface: the subset of game logic that affects outcome when replaying recorded input. It is used exclusively to gate replay playback — a replay file is only valid on a build with the same `build_replay_hash`. This hash changes when balance or simulation code changes, but NOT for patches that only affect visuals, UI, or audio.

The two hashes are independently versioned:
- A hotfix updating textures or strings bumps `build_fixed_hash` but leaves `build_replay_hash` unchanged — old replays remain valid.
- A balance patch changes `build_replay_hash` (breaking replay compatibility) regardless of whether `build_fixed_hash` changed.

---

## TACT Key Service

The client embeds a minimal key service for CASC/TACT content decryption. It knows exactly one key: requests with any other key ID, or an ID that is not 8 bytes long, return 0 bytes.

| Field | Value |
|---|---|
| Key name (uint64) | `0xD0CAE11366CEEA83` (request bytes `83 EA CE 66 13 E1 CA D0`) |
| Key (16 bytes, in order) | `004161078E5A6120321EA5FFE4DCD126` |
| Service version | 3 |

The service interface has three methods: destructor, `GetKey(key_id, key_id_len, out_key, out_cap)` (copies `min(out_cap, 16)` key bytes in the order shown and returns that count) and `GetVersion()`. The binary stores the key XOR-masked with a repeating `0x92` byte and unmasks it on each call.

**Content that uses it (D, 98370).** ENCODING ESpecs name two Salsa20 keys. This one covers 1052 EKeys (33 MB), of which the MNDX root
references 547, all in `Mods\NovaStoryAssets.SC2Mod` (Nova Covert Ops mission maps: scripts, XML, text, map metadata); all 547 are in the
enUS offline required set, so the check reads them through this built-in key and no keyring file is needed. The second key name
(`2c37ee593d8e0c07`, as a uint64 `0x070C8E3D59EE372C`; 1230 EKeys, 1.63 GB) is referenced by no root record and is not known to this
service (C, 96921: neither half of that name occurs in the binary), so the client cannot decrypt it. The service is installed as the
keyring fallback during client handler initialization; there is no {name, key} table. The 98370 build and CDN configs carry no keyring
line and the `.build.info` KeyRing column is empty, so no other key reaches the client offline. The same key is public (upstream CascLib's
static key list). Not checked: what the decoder does when a key is missing (error versus skip).

## Download State Machine

### Request State Enum

Every CDN file request is tracked with a `NGDPDownloadState`:

```cpp
enum NGDPDownloadState : uint32_t {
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

### Initialization and Connectivity Check

The initialization thread ("NGDP Initialization Thread") opens the NNGDP client handler from the parsed `.build.info` entry, then runs a download test and publishes the result as the session mode (2 = failed, 3 = online, 4 = offline or canceled). Observed behaviour:

- **Client handler initialization** stops with error 28 if a repair marker exists in the install directory, retries a busy result (error 27) up to 3 times within the busy timeout (5000 ms default), and fetches config, build, keyring and patch files through a cache-first config fetcher (5 retries on bad data).
- **Download test:** a single request through the session's access component; result 0 gives mode 3, any other result or a cancellation gives mode 4. It has no URL of its own.
- **An unreachable CDN alone does not reach the download test** (D, a live offline run, 98370): with `.build.info` pointing at a closed
  port and no `SC2Data\indices\` files, the client logs `NGDP error: "failed to create archive component"` to `NGDPTrace.txt`, keeps
  retrying the connection and stays in the connect dialog (over 4 minutes, empty texts, Cancel). With the CDN config's archive indexes
  present locally as `<key>.index` (the 149 archives, `archive-group`, `patch-archives`, `patch-archive-group`, `file-index` and
  `patch-file-index`) the same boot goes offline and passes the required-files gate.
- **Waiting on the main thread:** the caller polls the session mode in sleeps of at most 25 ms. After 3000 ms it shows a "streaming server connect" dialog with a Cancel button, which stays up until initialization finishes. Cancel requests cancellation (mode 4).

### Streaming Mode

The outcome of the connect step is stored as a separate streaming-mode value that later startup code branches on:

| Value | Meaning |
|-------|---------|
| 0 | Connect dialog canceled (exit) |
| 1 | Initialization failed / no session |
| 2 | Local install (no `.build.info`) |
| 3 | Offline streaming (session mode 4) |
| 4 | Online streaming (session mode 3) |

In streaming mode 4 the client verifies the required file set and shows the required-files download dialog if anything is missing. In mode 3 it only checks that the required files are already local; if not, it shows an "offline, not local" dialog and exits. Session modes 3 and 4 are otherwise treated alike by the streaming coordinator and by the read path.

### Required Local File Set

The startup check builds its set from **every MNDX root package** ([mndx-root.md](mndx-root.md)), each classified by its path (C,
2026-12-20; case-insensitive, relative to the install root; this supersedes an earlier reading that started from the `Versions.WinArchive`
manifest group): packages under `Campaigns\` or `Mods\` are required (state 2) when the last path component's extension is the campaign
or mod extension (the mod-root package), or its stem starts with `Base` or `Teen` (unconditional), or equals the text or asset locale;
`Battle.net\` packages are classified separately (none in the sampled build); everything else is not required. The `Versions.WinArchive`
folder list is skipped in this mode. No CVar narrows the set beyond the two locales (the `localeiddata` / `localeidassets` CVars): a
different locale than the previous run requires a different set. In 98370 (D) the stock mod-root packages hold no records and so pass
trivially.

For each required package the check walks **every file** (files under the `Versions` and shader sub-folders of a base-data package are
skipped) and asks "is this key local" by the root record's content key, with no tier test (a request type that returns no data). It stops
at the first miss; nothing records what is missing. **Consequence:** an offline boot from a CASC store needs every required package
complete: all mod-root, `Base*`, `Teen*` and chosen-locale packages of every mod and campaign, a full install for that locale rather than a
boot subset.

When the check fails online, the required-files dialog starts a version download thread, shows a progress dialog after 2000 ms (texts `%CURRENT%`, `%TOTAL%`, `%RATE%`), and exits on cancel. Its texts are not GameStrings: they are `Key=Value` lines in the executable's own `RT_RCDATA` resources, selected by the text locale's language ID, then the user UI language, then en-US.

**What the download fetches (C, 2026-12-20).** The download builds the same package set as the check and walks every file of each
package (same `Versions` / shader skip), but queues a file only if its MNDX tier ([mndx-root.md](mndx-root.md#package-selection-and-tiers-client))
is **below** a threshold argument of the download UI call (its value was not resolved). The online download is therefore a tier-limited
subset of the check's set (98370 enUS set: 26.25 GB encoded), and a client-filled store does not pass the offline gate. Live (D, 98370):
booting online from a store that lacked one required package (632 tier-1 and 867 tier-20 blobs), the client queued none of them; it did fetch,
by reads at startup, the 87 `Versions` / shader files the gate skips, so the exception does not make them unnecessary. Most of a
3.56 GB self-filled store seen earlier was then likely read-on-demand rather than this pass (I).

### CDN Server URL Arguments

Each entry of the `.build.info` CDN Servers column may carry query arguments:

| Argument | Meaning |
|----------|---------|
| `priority` | Server priority |
| `fallback` | Fallback flag |
| `maxhosts` | Caps how many of the server's resolved addresses are enabled (-1 = all) |
| `strict` | Strict flag |

Example: `http://eu.cdn.blizzard.com/?maxhosts=4`. `maxhosts` limits addresses per server, not connections: one connection is used per enabled address. Measurements: a CN install with one host name and `maxhosts=5` used 1 connection to 1 address during a 3-minute locale download; Global 98310 with `maxhosts=4` used up to 3 simultaneous connections, each to a different address.

---

## Content Delivery Architecture

### Request Object Layout

Every file request is a heap-allocated `NGDPDownloadRequest` (848 bytes):

```c
struct NGDPDownloadRequest {    // 848 bytes, aligned 8
    /* +0x000 */ (object header, 8 bytes)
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
    // SSOPath288: SSOString260 (272B) + {byte_len, root_end, file_start, ext_start} (16B) = 288 bytes
    /* +0x060 */ SSOPath288        path;               // local file path
    //   path.str.size_x4   @ +0x060  packed len (actual = >> 2)
    //   path.str.cap_flags @ +0x064  flags (bit 1 = heap ptr at +0x068)
    //   path.str.data[264] @ +0x068  inline SSO buffer
    //   path.byte_len      @ +0x170  cached byte count (written by RequestFile)
    //   path.root_end      @ +0x174  end of the drive / UNC root prefix (-1 = not computed)
    //   path.file_start    @ +0x178  start of the last path segment (init -1)
    //   path.ext_start     @ +0x17C  index of the last '.' of the last segment, else the length (init -1)
    /* +0x180 */ SSOPath288        remote_key;         // remote CDN key / hash string
    //   remote_key.byte_len  @ +0x290  cached byte count
    //   remote_key.root_end   @ +0x294  as path.root_end (init -1)
    //   remote_key.file_start @ +0x298  as path.file_start (init -1)
    //   remote_key.ext_start  @ +0x29C  as path.ext_start (init -1)
    /* +0x2A0 */ __int128          ngdp_content_hash;  // 16-byte NGDP content hash (low 16 bytes of the content key)
    /* +0x2B0 */ __int128          ngdp_content_hash2; // high 16 bytes + flags (BYTE8 = -1 if valid)
    /* +0x2C0 */ uint64_t          ngdp_handle;        // NNGDP async operation handle
    /* +0x2C8 */ uint64_t          file_offset;        // file offset for range request
    /* +0x2D0 */ uint64_t          file_size;          // expected content size
    /* +0x2D8 */ uint32_t          priority_packed;    // priority word, byte[0] — big-endian int24
    //              byte +1 = priority high byte, bytes +2..+3 = priority low word (overlay of priority_packed)
    /* +0x2DC */ uint32_t          _pad_2DC;
    /* +0x2E0 */ uint64_t          reader_ref;         // back-ptr to owning NGDP reader
    /* +0x2E8 */ uint64_t          callback_fn;        // completion callback fn ptr
    /* +0x2F0 */ uint64_t          callback_userdata;  // completion callback user data
    /* +0x2F8 */ uint64_t          bytes_fetched;      // bytes received so far
    /* +0x300 */ NGDPDownloadState state;            // request state (see enum above)
    /* +0x304 */ uint16_t          cancel_flag;        // init=0x0100; CancelRequest sets to 1
    /* +0x306 */ uint16_t          _pad_306;
    /* +0x308 */ uint64_t          field_308;          // NGDP secondary handle; role TBD
    /* +0x310 */ uint64_t          field_310;          // NGDP secondary handle; role TBD
    // SSOString32 (40B): size_x4+cap_flags+data[32]; tail fields follow
    /* +0x318 */ uint32_t          result_size_x4;     // SSOString32 packed len
    /* +0x31C */ uint32_t          result_cap_flags;   // SSOString32 flags
    /* +0x320 */ uint8_t           result_data[32];    // SSOString32 inline buffer (capacity 32)
    /* +0x340 */ uint32_t          result_code;        // result/error code (init=1)
    /* +0x344 */ uint32_t          result_extra_a;     // init=33; role TBD
    /* +0x348 */ uint32_t          result_extra_b;     // init=0; role TBD
    /* +0x34C */ uint32_t          result_extra_c;     // init=0; role TBD
};
```

`SSOPath288` is an `SSOString260` (272 bytes, see [sso-string.md](sso-string.md)) followed by a 16-byte tail, the lazily computed path metadata (`-1` = not computed yet; `root_end` is the end of the root prefix, not the last directory separator; the same quad is `PathMeta16` and the path-view type in [archive-system.md](archive-system.md#path-and-helper-types)):

```c
struct SSOPath288 {                // 288 bytes (0x120)
    /* +0x000 */ SSOString260 str;     // size_x4 @ +0x00, cap_flags @ +0x04, data[264] @ +0x08
    /* +0x110 */ uint32_t  byte_len;   // cached byte count
    /* +0x114 */ int32_t   root_end;   // end of the drive / UNC root prefix (X:, X:\, \\srv\share\); -1 = not computed
    /* +0x118 */ int32_t   file_start;   // start of the last path segment; -1 = not computed
    /* +0x11C */ int32_t   ext_start;   // index of the last '.' of the last segment, else the length; -1 = not computed
};
```

### Coordinator State

All coordinator state is held in a cluster of process-wide variables. Accesses are protected by the queue lock (a `CRITICAL_SECTION`) except where noted as atomic.

```c
struct NGDPCoordGlobals {
    /* +0x00 */ uint64_t          pending_session_reader;  // reader being activated; cleared to 0 once activation has called through it
    /* +0x08 */ uint64_t          _reserved_08;            // unnamed qword; purpose unconfirmed
    /* +0x10 */ uint32_t          request_id_counter;   // auto-increments per RequestFile call
    /* +0x14 */ uint8_t           streaming_active;     // 1 while coordinator thread is running
    /* +0x15 */ uint8_t           _pad15[3];
    /* +0x18 */ HANDLE            pause_event;          // thread waits here when pause_count > 0
    /* +0x20 */ NGDPDownloadRequest *incoming_queue_head;  // intrusive list head (incoming)
    /* +0x28 */ NGDPDownloadRequest *incoming_queue_tail;  // intrusive list tail (incoming)
    /* +0x30 */ CRITICAL_SECTION  queue_lock;           // 40B — protects all queue ops
    /* +0x58 */ uint64_t          cancel_handle;        // active NNGDP cancel token for current request
    /* +0x60 */ NGDPDownloadRequest *pending_queue_head;   // priority-sorted pending queue head
    /* +0x68 */ uint32_t          pending_count;        // items in pending queue
    /* +0x6C */ uint32_t          _pad6C;
    /* +0x70 */ NGDPDownloadRequest *completed_queue_head; // completed-but-not-dispatched queue head
    /* +0x78 */ NGDPDownloadRequest *completed_queue_tail; // completed queue tail
    /* +0x80 */ HANDLE            resume_event;         // signaled to wake coordinator thread
    /* +0x88 */ CRITICAL_SECTION  callback_lock;        // 40B — held while firing callback
    /* +0xB0 */ uint64_t          thread_context;       // Concurrency::_ContextCallback descriptor ptr
    /* +0xB8 */ uint8_t           _padB8[16];
    /* +0xC8 */ uint32_t          idle_start_tick;      // GetTickCount when queue first went idle
    /* +0xCC */ uint32_t          pause_count;          // nested pause depth (Pause/Unpause)
    /* +0xD0 */ NGDPDownloadRequest *active_request;       // request being dispatched (callback lock held)
    /* +0xD8 */ uint32_t          enqueued_count;       // total items enqueued (incoming + pending)
    /* +0xDC */ uint32_t          download_state;       // (atomic) CAS state machine for in-flight dl
    /* +0xE0 */ NGDPDownloadRequest *current_request;      // request currently being downloaded
    /* +0xE8 */ uint32_t          completed_count;      // total dispatched callbacks
    /* +0xEC */ uint32_t          success_count;
    /* +0xF0 */ uint64_t          bytes_inflight;       // bytes in active download
    /* +0xF8 */ uint64_t          success_bytes;
    /* +0x100 */ uint32_t         canceled_count;
    /* +0x104 */ uint32_t         failed_count;
    /* +0x108 */ uint64_t         canceled_bytes;
    /* +0x110 */ uint64_t         failed_bytes;
};
// All fields under queue_lock except download_state (atomic CAS)

struct NGDPInitGlobals {
    /* +0x00 */ uint64_t          init_lock;            // CAS spin lock protecting initialization
    /* +0x08 */ CRITICAL_SECTION  critsec_08;           // 40B; role TBD
    /* +0x30 */ uint64_t          nngdp_session;         // NNGDP session object ptr (set by the init start routine)
    /* +0x38 */ uint32_t          session_mode;         // atomic; see Session Mode State Machine
    /* +0x3C */ uint8_t           init_in_progress;     // set to 1 at the start of initialization
    /* +0x3D */ uint8_t           cancel_requested;     // set to 1 by the cancel request; checked by the init thread
    /* +0x3E */ uint16_t          _pad3E;
    /* +0x40 */ uint32_t          error_str_size;       // error-message string: size field
    /* +0x44 */ uint32_t          error_str_flags;      // error-message string: flags
    /* +0x48 */ uint64_t          error_str_data;       // error-message string: data pointer
};
// All fields under init_lock except session_mode (atomic)
```

Related process-wide state: the current manifest object (1064 bytes, allocated per initialization); the one-shot init flag at `NGDPCdnConfig+0x1C8`, set after the first successful client initialization; the parsed `dataVersion` argument (a string, see launcher-ipc.md); three wildcard keys (build, CDN, install; each 16 bytes of `0xFF`) passed as defaults to NGDP initialization; and a 16-byte all-zero "no content hash provided" sentinel.

### Three-Phase Queue Architecture

The coordinator runs a single background thread ("Streaming Coordinator Thread") that processes one download at a time via three queues:

1. **Incoming queue** — new requests are appended here; a wake event is signaled after each enqueue.
2. **Pending queue** — priority-sorted; the coordinator drains incoming into pending on each wake cycle.
3. **Completed queue** — finished requests awaiting callback dispatch.

Request flow:

```
RequestFile()
  -> allocate NGDPDownloadRequest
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

1. **Direct root key** — a pre-stored 128-bit key (reader field at +600, non-zero) is used directly (fastest path).
2. **Encoded key** — (reader field at +304, non-zero) the reader type must be 2 (NGDP); the key is decoded and resolved via a content hash lookup.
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

### Trace Ring and Error Reports

A separate streaming trace keeps the last 500 requests in a ring of 1152-byte records (tick, request id, priority, offset, size, 16-byte key, path, archive, message). Error reports (the `GameLogs\<timestamp> <host> B<build> <Crash|Error|Unknown Error>\` folders) include both rings:

- `<timestamp> ... Streaming.txt` — exactly 500 lines: `<tick>ms ID:<req> Pr:<prio> <off> + <size> <key> <message> "<archive>" "<path>"`.
- `<timestamp> ... NGDP.txt` — HTTP client noise lines such as `requesting resource 'http://<cdn>/tpr/sc2/data/xx/yy/<key>' from host address <ip>:80 ... offset=..., size=...`, plus the connection lifecycle.

`NGDPTrace.txt` itself carries only error and warning lines. A `LocalityFail` log channel (`LocalityFail.txt`, CVar `LogLocalityFail`, default on) is meant to record reads of ranges that are not local; no such file was found after an online Global 98310 session that streamed about 240 MB.

---

## Streaming Fetch Protocol

Observed on Global 98310: after the "Preparing game data" dialog, a capture showed about 10 000 ranged GETs (median 4 KB, about 1 in flight, a new TCP connection every 3 requests or so) plus 4 whole-file GETs.

- **Serial coordinator.** The coordinator starts the next download only when none is in flight.
- **Ranged requests.** For a key found in a data or patch archive index, one ranged request is issued per encoded span (at most 16 per call): archive offset plus span offset, span size. A key that is not in an archive index is fetched whole (`bytes=0-N`). Manifests (encoding, download, install, patch) are fetched whole at client initialization.
- **HTTP shape.** `GET <path> HTTP/1.1`, `Host`, `Range: bytes=%d-%d`, `Connection: keep-alive`. Data URLs follow `http://<cdn>/<cdn path>/data/xx/yy/<key>`, with `<cdn path>` from the `.build.info` CDN Path column (`tpr/sc2`).
- **Connections.** At most 2 per host and 10 total. A connection is dropped on a server `Connection: close` or after an idle-reuse limit (configured value 500000000, probably nanoseconds = 500 ms).
- **Hosts.** A CN install uses `cn.version.battlenet.com.cn:1119` as version server, product `s2c`, a NetEase CDN host and CDN path `tpr/sc2`; Global uses `level3.blizzard.com` and `<region>.cdn.blizzard.com`.

### What a Non-Local File Does at Read Time

- **Open succeeds, the read fails.** Opening a file needs it only in the manifest / encoding table (otherwise error `0x2003000B`, not found); the NGDP file handle's open fetches no data. The read asks the NNGDP client handler for the range, in either session mode 3 or 4. Whether it retries or gives up immediately without a network is inside the downloader (strings "Retrying download: E-key %s", "failed to download data for '%s': %s").
- **Fatal or not depends on the caller's open flag.** On a failed read the error text reads "... from CFile::Read(), C-Key: ... NGDP Errors: ...". Open flag `0x40` set: non-fatal (" (non-fatal)", error code returned; used for textures, models and the shader cache, giving a low-resolution or missing asset). Flag clear: "A fatal error occurred:" and the process ends (used for core data, mod descriptor and JSON reads, opened with 0).

---

## On-Disk Index and Residency

Residency is tracked in the CASC data directory, not in a separate download cache. Byte layouts of the segments, the local header, the
`.idx` files (header, entries, journal) and `shmem` are in [casc-local-store.md](casc-local-store.md); this page keeps the behaviour.

- **Bucket index generations:** `SC2Data/data/<bucket hex2><seq hex8>.idx`, written as `._idx` and committed with flush and fsync into
  18-byte-record files, one bucket per file (the bucket rule is below). Residency per key: 0 absent, 1 allocated, 2 partial, 3 complete.
- **Live updates** go through a journal in the `.idx` files and the `SC2Data/data/shmem` shared state; the bucket-commit trigger is unresolved.
- The container keeps LRU bookkeeping (`lru_status`, `lru_shard_N`, `num-shards`, `table-size`, `large-file-size`; statuses `CE_NOT_RESIDENT`, `CE_INSUFFICIENT_CAPACITY`, `CE_DISK_FULL`); what caps it and evicts is unresolved.
- The executable does no background backfill.
- A blob is stored as a 30-byte local header plus the BLTE bytes as received, in 1 GiB segments (`data.NNN`; archive number = offset >> 30); each new segment starts with 16 reserved 30-byte reconstruction headers. An optional Salsa20 stream (key per E-key IV) can decrypt CDN data before it is stored (I).

---

## Client Local Store: Read Side and Validation

What a store written by another tool must satisfy for this client to read it (S2C 96921 code; C = confirmed in the client's code, D =
measured on a client-built store; 2026-12-20). Layouts: [casc-local-store.md](casc-local-store.md).

- **Bucket.** `bucket = (channel + low nibble of (x ^ x>>4)) & 0xF` with `x` the XOR of the first 9 key bytes (C). Channel **0 for data
  entries** (D: 6101-6227 of 6105-6231 records per sampled file) and **1 for the segment reconstruction headers** (the only literal-channel
  call sites pass 1 over the 16 header keys; D: all 12 sampled exceptions sit in their file's bucket under channel 1). Other call sites take
  the channel as a parameter through indirect calls on the index objects and were not traced. A lookup searches **only that bucket's file**, by binary search
  on the 9-byte key (entries are sorted); a miss means "absent".
- **The local header is not checked on read.** A read takes offset and size from the index and skips 30 bytes; the only check is index
  size >= 30. The fold table has no other user than the header builder, so the +0x1A fold is never verified (C). D: both header checksums
  reproduce on all 17 sampled headers.
- **Segment-start reconstruction headers** (checked once, at container open): per segment, 16 headers of 30 bytes. A header whose +0x16 hash
  fails, or whose size is not 30, ends that segment's check **without error** (zeros pass); a header with a valid hash must be in the index
  at the same offset, otherwise the container fails to open (C).
- **`.idx` bind checks:** block-1 length >= 16 and its hash, version 7, bucket = the file name's, field sizes 4 / 5 / 9, equal offset bits
  in all buckets, the entries-block hash, room for a journal region of at least 0x7800 bytes, and every journal slot's hash. The span at
  +0x10 is not validated (it feeds the free-space table end). D: files preallocated, three generations kept per bucket. Live (D, 2026-12-22,
  98370): with `shmem` deleted and 3 buckets at generation 2 (old records plus new ones, journal carried over) beside 13 at generation 1, the
  client booted offline from a build config whose root, ENCODING and one override blob exist only in the generation-2 files, and showed the
  overridden text: per-bucket generations may differ, and each bucket's highest one is read. A missing bucket
  file is created empty in writable mode and fails in read-only mode. **The stock client uses the writable mode** (C): the read-only and
  alternate flags stay clear, and the reconstruction-header check runs at every open (its skip bit is never set). The index is opened with
  the `0x4000000000` span seen at `.idx` +0x10.
- **`shmem`:** deleted and recreated at each start by a sole client (plus a `.lock` file), so a stale or foreign `shmem` is not required.
  An existing one must match the expected version (4 / 5) and header size; path, generations and free-space tables are not validated;
  all-zero generations lead to a directory scan.
- **Startup metadata** (C): `.build.info` is only parsed. The build config, CDN config and keyring are fetched through
  `HandlerFactory_FetchConfigFile` (see [encoding-table.md](encoding-table.md)) with a validator: **MD5(file) must equal the 16-byte key that
  names it**; on a mismatch the client logs "downloaded bad data for key" and retries up to 5 times. ENCODING: each page's MD5 is checked
  against its own page index (`EncodingTable_VerifyPageHash`, [encoding-table.md](encoding-table.md)). The BLTE decoder
  (`BlteDecoder_FinishHashVerify`, [blte.md](blte.md)) checks the frame-header MD5 against the EKey, or the whole blob when the header size
  is 0 (failure text "hash verification failed (expected %s, actual %s)"), and the encoded size against the build config's `encoding-size`.
  The MNDX root is structure-checked only: its decoded MD5 is **not** compared with the root content key, and `root-size` is never read.
- **A client-written store, offline (D, 98370):** an unmodified client booted with an unreachable CDN from a store holding the full required
  set (no `Versions` / shader skip; 189 773 blobs) plus the `indices\` files, passed the required-files gate, and over the SC2 API created
  and stepped a game on a local map that depends on `Liberty.SC2Mod`; no `LocalityFail.txt` was written for that map.
- **A rebuilt root offline (D, 98370):** with the same store plus an overlay (a rebuilt MNDX root with one new mod package, header version 2
  with the build ids copied; an ENCODING with the new entries re-paged greedily; a new build config differing only in `root`, `encoding` and
  `encoding-size`) the client booted offline from the new config, passed the gate, and a map depending on the new mod loaded its game data.
  The root's content key and the build-config key are not checked against anything offline (only the build ids, see above). The first
  attempt failed on the ENCODING page layout ([encoding-table.md](encoding-table.md)).
- **An online boot from a store written by another tool (D, 98370):** the client opened a store with one `.idx` generation per bucket,
  zeroed segment-start headers and no `shmem` without error. It created `shmem` (11 280 B), cached 154 CDN archive indexes under
  `indices\`, and recorded new blobs only in the existing generation-1 `.idx` files' journal regions (459 entries; header and entry blocks
  untouched, no new generation within 6 minutes). It wrote its own reconstruction-header keys (size 30) into the 16 zeroed slots, placed new
  blobs in the slack at the end of each 1 GiB segment, and stored a large blob partially (64 751 of 23 264 495 bytes, 356 journal updates of
  type 6; types 1 and 2 also seen, meanings not mapped). No stored blob was re-fetched or overwritten.

---

## File Handle

When an archive open resolves to the NGDP backend, the file-open path constructs a 400-byte per-open read handle; its layout, interface slots and read path are in [archive-system.md](archive-system.md). The handle keeps no path-lookup state: the (package, path) to content resolution has already happened, and the open copies the resolved content reference (content key, content size, tier) whole into the handle and acquires an NNGDP session handle. Reads go through the streaming store described above (see Streaming Fetch Protocol) unless the content is already resident in memory.

---

## Functions (5.0.15.96921)

Helpers of the streaming and trace layer. The path-view type in the prototypes and the file-handle and reader functions of the same code range are in [archive-system.md](archive-system.md#functions-501596921).

| Public name | Internal name | Prototype |
|---|---|---|
| `SSOString_AppendHex32` | `SSOString__AppendHex32` | `SSOStringHeader * SSOString_AppendHex32(SSOStringHeader * str, uint32_t value);` |
| `NGDPTrace_LogRequest` | `NGDP__Trace__LogRequest` | `void NGDPTrace_LogRequest(uint32_t request_id, uint32_t priority_tag, int64_t file_offset, int64_t file_size, const uint8_t * content_hash, int64_t bytes_fetched, const PathView * path, const PathView * remote_key, const char * const* messages);` — appends two C strings (`messages[0]`, `messages[1]`) to the trace record; its only caller is the streaming coordinator's cancel-request routine |
| `Thread_RunDescriptor` | `Thread__RunDescriptor` | `uint32_t Thread_RunDescriptor(ThreadStartDesc * desc);` — start routine of the streaming coordinator and watchdog threads; applies name, affinity and priority from the descriptor (the creator uses the stack size) and frees it |
| `TaggedList_Clear` | `TaggedList__Clear` | `void TaggedList_Clear(TaggedListHead * head);` |
| `NGDP_GetBuildConfigKey` | `NGDP__GetBuildConfigKey` | `uint8_t * NGDP_GetBuildConfigKey(uint8_t * out_key);` — returns the build config key, not the CASC root key |
| `NNGDP_GetContentSize` | `NNGDP__GetContentSize` | `uint64_t NNGDP_GetContentSize(const uint8_t * content_key);` |
| `NGDP_ReadViaSession` | `NGDP__ReadViaSession` | `bool NGDP_ReadViaSession(const uint8_t * content_key, const uint64_t * offset, uint64_t * io_size, uint8_t * dest, SSOStringHeader * err_str, int64_t nngdp_handle, bool no_cache);` |

```c
struct ThreadStartDesc {                // 56 bytes (0x38)
    /* +0x000 */ void (*)(void)   fn;
    /* +0x008 */ char             name[32];
    /* +0x028 */ uint32_t         stack_size;
    /* +0x02C */ uint32_t         affinity_mask;  // 0 = unchanged; else SetThreadAffinityMask (masked by the process mask)
    /* +0x030 */ uint32_t         priority;
    /* +0x034 */ uint32_t         _pad;
};
```
