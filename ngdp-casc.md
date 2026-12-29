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
| other | (none) | none: path resolution fails |

For Heroes, if `HeroesData\` does not exist the loader falls back to `BNTData\`. For SC2 and Heroes alike, if the product-specific file is absent, the generic `.build.info` is tried.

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

<!-- generated: struct:NGDPCdnConfig -->
```c
struct NGDPCdnConfig {                  // 460 bytes (0x1CC)
    /* +0x000 */ SSOString32      product_str;          // .build.info column "Product"
    /* +0x028 */ SSOString32      branch_str;           // .build.info column "Branch" of the active row, e.g. "eu"
    /* +0x050 */ uint8_t          active_flag;          // .build.info column "Active"; the client takes the first row where it is non-zero
    /* +0x051 */ char             build_key_lo[16];     // "Build Key" key object, bytes 0-15: byte 0 is the key length (must be 16), the key data follows
    /* +0x061 */ char             build_key_hi[8];      // "Build Key" key object, bytes 16-23: rest of the key data and padding
    /* +0x069 */ char             bgdl_key_lo[16];      // "BGDL Key" key object, bytes 0-15: byte 0 is the key length, the key data follows
    /* +0x079 */ char             bgdl_key_hi[8];       // "BGDL Key" key object, bytes 16-23: rest of the key data and padding
    /* +0x081 */ char             cdn_key_lo[16];       // "CDN Key" key object, bytes 0-15: byte 0 is the key length (must be 16), the key data follows
    /* +0x091 */ char             cdn_key_hi[8];        // "CDN Key" key object, bytes 16-23: rest of the key data and padding
    /* +0x099 */ char             install_key_lo[16];   // "Install Key" key object, bytes 0-15: byte 0 is the key length, the key data follows
    /* +0x0A9 */ char             install_key_hi[8];    // "Install Key" key object, bytes 16-23: rest of the key data and padding
    /* +0x0B1 */ char             keyring_lo[16];       // "KeyRing" key object, bytes 0-15: byte 0 is the key length, the key data follows
    /* +0x0C1 */ char             keyring_hi[8];        // "KeyRing" key object, bytes 16-23: rest of the key data and padding
    /* +0x0C9 */ char             _pad[7];
    /* +0x0D0 */ SSOString32      cdn_path_str;         // .build.info column "CDN Path", e.g. "tpr/sc2"
    /* +0x0F8 */ char             cdn_hosts_vec[24];    // .build.info column "CDN Hosts", as a string vector
    /* +0x110 */ char             cdn_servers_vec[24];  // .build.info column "CDN Servers", as a string vector
    /* +0x128 */ SSOString32      tags_str;             // .build.info column "Tags"
    /* +0x150 */ SSOString32      armadillo_str;        // .build.info column "Armadillo": names the key file looked up for content decryption
    /* +0x178 */ SSOString32      last_activated_str;   // .build.info column "Last Activated"
    /* +0x1A0 */ SSOString32      version_str;          // .build.info column "Version"
    /* +0x1C8 */ uint32_t         init_flag;            // bit 0 is set once this cache is filled; the copy from .build.info happens only the first time
};
```
<!-- /generated: struct:NGDPCdnConfig -->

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

Each HEX field is a 32-char hex string encoding 16 bytes. The game's reader requires exactly one value on each of these five lines and stops with "unexpected number of fields" otherwise. Shipped build configs list two values on `install`, so by the code the reader would fail there, after storing the root key (not checked live). The `build-name` field is parsed as `B<digits>-<platform>` — only the digit portion is extracted as the build number.

### Parsed Build Config Layout

<!-- generated: struct:NGDPBuildConfigData -->
```c
struct NGDPBuildConfigData {            // 80 bytes (0x50)
    /* +0x00 */ uint8_t          root_hash[16];          // key "root": content key of the root manifest; the line must hold exactly one 16-byte value
    /* +0x10 */ uint8_t          install_hash[16];       // key "install": one 16-byte hex value; the reader rejects a line with any other number of tokens
    /* +0x20 */ uint8_t          build_fixed_hash[16];   // key "build-fixed-hash": equal together with "install" means two builds are the same
    /* +0x30 */ uint8_t          build_replay_hash[16];  // key "build-replay-hash": replay compatibility hash
    /* +0x40 */ uint32_t         build_number;           // number after the leading "B" of "build-name"
    /* +0x44 */ char             _pad[4];
};
```
<!-- /generated: struct:NGDPBuildConfigData -->

### Active Version Entry

An object holds the root content key and the build config key of the currently active CASC build; a process-wide pointer refers to it.

<!-- generated: struct:NGDPVersionEntry -->
```c
struct NGDPVersionEntry {               // 64 bytes (0x40)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint32_t         refcount;              // reference count
    /* +0x0C */ uint32_t         _pad;
    /* +0x10 */ uint32_t         data_build_id;         // second build id of the MNDX root header (0 before header version 2); reported as the active build number; -1 = root not loaded
    /* +0x14 */ uint32_t         build_id;              // first build id of the MNDX root header (0 before header version 2); returned by the version handle's build-id getter
    /* +0x18 */ uint8_t          root_content_key[16];  // content key of the MNDX root; the version slots are searched by it
    /* +0x28 */ uint8_t          build_config_key[16];  // build config key (not the root key); used to fetch the build config of the active version
    /* +0x38 */ NGDPVersionHandle * handle;             // reference-counted handle (24 bytes) of the parsed MNDX root (136 bytes)
};
```
<!-- /generated: struct:NGDPVersionEntry -->

When the entry stores no build config key, the build-config key getter (see [Functions](#functions-501596921)) supplies it; it returns the build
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

<!-- generated: struct:NGDPVersionHandle -->
```c
struct NGDPVersionHandle {              // 24 bytes (0x18)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint32_t         refcount;
    /* +0x0C */ uint32_t         _pad;
    /* +0x10 */ MndxRoot *       root;
};
```
<!-- /generated: struct:NGDPVersionHandle -->

<!-- generated: struct:NGDPVersionHandleVtbl -->
```c
struct NGDPVersionHandleVtbl {          // 56 bytes (0x38)
    /* +0x00 */ NGDPVersionHandle * (*Dtor)(NGDPVersionHandle * self, char flags);
    /* +0x08 */ uint32_t (*GetRefCount)(NGDPVersionHandle * self);
    /* +0x10 */ void (*AddRef)(NGDPVersionHandle * self);
    /* +0x18 */ void (*Release)(NGDPVersionHandle * self);
    /* +0x20 */ void (*SetRefCount)(NGDPVersionHandle * self, int32_t count);
    /* +0x28 */ void (*DeleteThis)(NGDPVersionHandle * self);
    /* +0x30 */ void (*OnFirstRef)(NGDPVersionHandle * self);
};
```
<!-- /generated: struct:NGDPVersionHandleVtbl -->

The handle's virtual-method table has seven slots (above), <!-- generated: size:NGDPVersionHandleVtbl -->56<!-- /generated: size:NGDPVersionHandleVtbl --> bytes.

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

<!-- generated: enum:NGDPDownloadState -->
```c
enum NGDPDownloadState : uint32_t {
    DLSTATE_NEW = 0,
    DLSTATE_QUEUED = 1,
    DLSTATE_INFLIGHT = 2,
    DLSTATE_STOPPING = 3,
    DLSTATE_PREEMPTED = 4,
    DLSTATE_SUCCESS = 5,
    DLSTATE_FAILED = 6,
    DLSTATE_CANCELED = 7,
};
```
<!-- /generated: enum:NGDPDownloadState -->

| Value | Meaning |
|-------|---------|
| 0 | Allocated, not yet submitted to the pending queue |
| 1 | In the pending queue, waiting for the coordinator thread |
| 2 | Asynchronous fetch in progress |
| 3 | Fetch succeeded; the coordinator turns it into 5 |
| 4 | Fetch failed or did not start; the coordinator queues the request again after a stop, else marks it 6 |
| 5 | Completed successfully |
| 6 | Failed |
| 7 | Canceled by a cancel request |

The names of values 3 and 4 do not describe what they hold.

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
- **Which index files an offline boot needs** (D, 98370, one run each):
  - Without `patch-file-index` alone, the client had not reached its first screen after loading in 5.5 minutes: the connect dialog for about
    4 minutes, then a black window. The file is not recreated. The run was stopped 81 s after the window opened, so a later recovery is not excluded.
  - Without `archive-group` and `patch-archive-group`, the client rebuilds both within about 4 s of launch (MD5 equal to the removed files)
    and starts as fast as with them (62 s against 61 s).
  - A CDN config that does not name `patch-file-index` needs no such file: with its two lines removed, the config stored under its new MD5
    and the file absent, the client started in 57 s (55 s with the file and the original config). Online with that config and the
    original CDN hosts, an incomplete store went on downloading and a complete one opened its SC2 API port within 15 s, both without an
    error; nothing beyond that was checked online.
- **Where `patch-file-index` comes from** (D, 98370 and 98311): the CDN serves it under `patch/`, not `data/`:
  `<cdn path>/patch/xx/yy/<key>.index`, 8 268 bytes, MD5 of its footer = its name.
- **How the CDN host fails decides the offline start time** (D, 98370, a complete store with all index files; one to four runs per row):

  | CDN host in `.build.info` | Time to the first screen after loading |
  |---|---|
  | `http://0.0.0.0:9/` | 16 to 19 s |
  | names that do not resolve | 12 to 22 s |
  | `http://127.0.0.1:9/` (closed port) | 54 s, about 40 s of it idle |
  | addresses that never answer | not reached within 271 s (one run) |

  With the original CDN hosts and without a login, a complete store fetched nothing in 8 minutes.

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
different locale than the previous run requires a different set. In 98370 and 98745 (D), 19 of the 276 mod-root
packages (Core, Liberty, Swarm and Void among them) and all 6 campaign roots hold no records and so pass trivially.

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

Every file request is a heap-allocated `NGDPDownloadRequest` (<!-- generated: size:NGDPDownloadRequest -->848<!-- /generated: size:NGDPDownloadRequest --> bytes, 8-byte aligned):

<!-- generated: struct:NGDPDownloadRequest -->
```c
struct NGDPDownloadRequest {            // 848 bytes (0x350)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ uint32_t         refcount;               // reference count
    /* +0x00C */ char             _pad_C[4];
    /* +0x010 */ int64_t          pending_left;           // left child in the pending tree (a left-leaning red-black tree)
    /* +0x018 */ int64_t          pending_right;          // right child in the pending tree
    /* +0x020 */ uint32_t         pending_red;            // pending tree node colour: 1 = red, 0 = black
    /* +0x024 */ char             _pad_24[4];
    /* +0x028 */ int64_t          list2_fwd;              // queue link toward older entries, used by the incoming queue and later by the completed queue; a set low bit tags a list end
    /* +0x030 */ int64_t          list2_bwd;
    /* +0x038 */ int64_t          link_offset;            // initialised to 40, the byte offset of the queue link inside the request
    /* +0x040 */ int64_t          group_link_next;        // link to the next entry of the request group's request list
    /* +0x048 */ int64_t          group_link_prev;        // second word of the request group list link
    /* +0x050 */ int64_t          group_link_offset;      // initialised to 64, the byte offset of the group list link inside the request
    /* +0x058 */ uint32_t         request_id;             // sequential request id, pre-incremented from a global counter
    /* +0x05C */ char             _pad_5C[4];
    /* +0x060 */ SSOPath288       path;                   // local file path (unverified)
    /* +0x180 */ SSOPath288       file_path;              // path of the requested file (not a CDN key); passed to the completion callback
    /* +0x2A0 */ uint8_t          content_key[16];        // content key of the requested file (16 bytes)
    /* +0x2B0 */ uint8_t          content_size_tier[16];  // content size (u64, 0 = unknown) followed by the tier byte (-1 = none)
    /* +0x2C0 */ int64_t          ngdp_handle;            // NNGDP session handle; acquired when the download starts if none is held
    /* +0x2C8 */ int64_t          file_offset;            // start offset of the requested range
    /* +0x2D0 */ int64_t          range_length;           // requested byte count, clamped to content size minus offset (0 if the offset is past the end)
    /* +0x2D8 */ uint32_t         priority_packed;        // priority: int8 byte 0 << 24 | byte 1 << 16 | u16 at bytes 2-3; a lower value is more urgent
    /* +0x2DC */ char             _pad_2DC[4];
    /* +0x2E0 */ int64_t          group;                  // reference-counted request group that collects byte totals and the first error of its requests
    /* +0x2E8 */ int64_t          callback_fn;            // completion callback (file path, success, user data)
    /* +0x2F0 */ int64_t          callback_userdata;      // user data passed to the completion callback
    /* +0x2F8 */ int64_t          bytes_fetched;          // value read from the async fetch right after it starts; not updated later, so not a progress counter; meaning unknown
    /* +0x300 */ NGDPDownloadState state;                 // request state; 3 = fetch succeeded, 4 = fetch failed, both until the coordinator processes the result
    /* +0x304 */ uint16_t         cancel_flag;            // low byte: cancel requested. High byte: 1 until the first queue pass has done the size accounting (initial value 0x0100)
    /* +0x306 */ char             _pad_306[2];
    /* +0x308 */ int64_t          total_bytes;            // byte count of the request, rescaled when the content size reported by the client library differs
    /* +0x310 */ int64_t          local_bytes;            // part of the byte count that is already present locally
    /* +0x318 */ uint32_t         result_size_x4;         // error message string (inline capacity 32): length word, byte length << 2
    /* +0x31C */ uint32_t         result_cap_flags;       // error message string: capacity and flags word (flag 2 = data is a heap pointer)
    /* +0x320 */ char             result_data[32];        // error message string: inline bytes, or the heap pointer
    /* +0x340 */ uint32_t         errcode_size_x4;        // error code string (inline capacity 8): length word, byte length << 2; the initial value 1 is an empty string
    /* +0x344 */ uint32_t         errcode_cap_flags;      // error code string: capacity and flags word (initial 0x21 = capacity 8)
    /* +0x348 */ uint32_t         errcode_data_lo;        // error code string: inline bytes 0-3
    /* +0x34C */ uint32_t         errcode_data_hi;        // error code string: inline bytes 4-7
};
```
<!-- /generated: struct:NGDPDownloadRequest -->

`path` (+0x060) and `file_path` (+0x180), listed as `StringWithMeta`, have the `SSOPath288` layout below. The path length is stored when the request is created and the three cached offsets start at -1.

`SSOPath288` is an `SSOString260` (272 bytes, see [sso-string.md](sso-string.md)) followed by a 16-byte tail, the lazily computed path metadata (`-1` = not computed yet; `root_end` is the end of the root prefix, not the last directory separator; the same quad is `PathMeta16` and the path-view type in [archive-system.md](archive-system.md#path-and-helper-types)):

<!-- generated: struct:SSOPath288 -->
```c
struct SSOPath288 {                     // 288 bytes (0x120)
    /* +0x000 */ SSOString260     str;         // the path itself, at most 259 characters
    /* +0x110 */ uint32_t         byte_len;    // cached byte length of the path
    /* +0x114 */ int32_t          root_end;    // cached offset of the end of the drive or network-share prefix (0 = none); -1 = not computed yet
    /* +0x118 */ int32_t          file_start;  // cached offset of the file name; -1 = not computed yet
    /* +0x11C */ int32_t          ext_start;   // cached offset of the last '.' of the file name, or the path length if there is none; -1 = not computed yet
};
```
<!-- /generated: struct:SSOPath288 -->

### Coordinator State

All coordinator state is held in a cluster of process-wide variables. Accesses are protected by the queue lock (a `CRITICAL_SECTION`) except where noted as atomic.

<!-- generated: struct:NGDPCoordGlobals -->
```c
struct NGDPCoordGlobals {               // 280 bytes (0x118)
    /* +0x000 */ uint64_t         pending_version_entry;      // staged version entry (slot 1 of 3); released and cleared when the session activates it
    /* +0x008 */ uint64_t         version_slot2;              // third version entry slot; searched by key and released with the other two
    /* +0x010 */ uint32_t         request_id_counter;         // last request id handed out; incremented for each new request
    /* +0x014 */ uint8_t          streaming_active;           // 1 from thread start until the stop routine clears it
    /* +0x015 */ char             _pad_15[3];
    /* +0x018 */ HANDLE           pause_event;                // event reset when a download starts and set when it ends; Pause() callers wait on it
    /* +0x020 */ NGDPDownloadRequest * incoming_queue_head;   // incoming queue: newest entry
    /* +0x028 */ NGDPDownloadRequest * incoming_queue_tail;   // incoming queue: oldest entry, processed first
    /* +0x030 */ CRITICAL_SECTION queue_lock;                 // critical section protecting the queues
    /* +0x058 */ uint64_t         cancel_handle;              // handle of the async fetch in progress, used to cancel it
    /* +0x060 */ NGDPDownloadRequest * pending_queue_head;    // root of the pending tree, ordered by priority
    /* +0x068 */ uint32_t         pending_count;              // number of requests in the pending tree
    /* +0x06C */ char             _pad_6C[4];
    /* +0x070 */ NGDPDownloadRequest * completed_queue_head;  // completed queue (callbacks not yet fired): newest entry
    /* +0x078 */ NGDPDownloadRequest * completed_queue_tail;  // completed queue: oldest entry
    /* +0x080 */ HANDLE           resume_event;               // event that wakes the coordinator thread
    /* +0x088 */ CRITICAL_SECTION callback_lock;              // critical section held while a completion callback runs
    /* +0x0B0 */ uint64_t         thread_context;             // handle of the coordinator thread; waited on and closed by the stop routine
    /* +0x0B8 */ char             _pad_B8[16];
    /* +0x0C8 */ uint32_t         idle_start_tick;            // tick count when the coordinator became idle (-1 stands for a tick of 0); also set at thread start
    /* +0x0CC */ uint32_t         pause_count;                // nesting depth of Pause(); no new download starts while non-zero
    /* +0x0D0 */ NGDPDownloadRequest * active_request;        // request whose completion callback is running
    /* +0x0D8 */ uint32_t         enqueued_count;             // current number of requests in the incoming queue
    /* +0x0DC */ uint32_t         download_state;             // atomic download phase: 0 none, 1 starting, 2 running, 3 stop requested, 4 stopped (the request is queued again)
    /* +0x0E0 */ NGDPDownloadRequest * current_request;       // request currently being downloaded
    /* +0x0E8 */ uint32_t         completed_count;            // current number of requests in the completed queue
    /* +0x0EC */ uint32_t         success_count;
    /* +0x0F0 */ uint64_t         bytes_inflight;             // bytes still to download over all queued and active requests
    /* +0x0F8 */ uint64_t         success_bytes;
    /* +0x100 */ uint32_t         canceled_count;
    /* +0x104 */ uint32_t         failed_count;
    /* +0x108 */ uint64_t         canceled_bytes;
    /* +0x110 */ uint64_t         failed_bytes;
};
```
<!-- /generated: struct:NGDPCoordGlobals -->

<!-- generated: struct:NGDPInitGlobals -->
```c
struct NGDPInitGlobals {                // 80 bytes (0x50)
    /* +0x00 */ uint64_t         init_lock;                  // reader/writer spin lock over this block: 1 = exclusive holder, bit 1 = exclusive waiter, shared holders count in fours
    /* +0x08 */ CRITICAL_SECTION log_lock;                   // critical section (40 bytes) that guards the NGDP log path string
    /* +0x30 */ uint64_t         nngdp_session;              // NNGDP client handler object, stored by the initialization thread; null after teardown
    /* +0x38 */ uint32_t         session_mode;               // session mode, written atomically; 3 and 4 mean a session is active
    /* +0x3C */ uint8_t          init_in_progress;           // 1 once initialization has started; cleared at teardown
    /* +0x3D */ uint8_t          cancel_requested;           // set by a cancel request while the session mode is 1; checked by the initialization thread
    /* +0x3E */ uint16_t         _pad;
    /* +0x40 */ uint32_t         build_info_path_size_x4;    // .build.info path string: length word, byte length << 2
    /* +0x44 */ uint32_t         build_info_path_cap_flags;  // .build.info path string: capacity and flags word (flag 2 = heap pointer)
    /* +0x48 */ uint64_t         build_info_path_data;       // .build.info path string: inline bytes (8), or the heap pointer
};
```
<!-- /generated: struct:NGDPInitGlobals -->

`init_lock` guards the initialization state. `session_mode` is written atomically, and a cancel request sets `cancel_requested` without taking the lock.

Related process-wide state: the current manifest object (1064 bytes, allocated per initialization); the one-shot init flag at `NGDPCdnConfig+0x1C8`, set after the first successful client initialization; the parsed `dataVersion` argument (a string, see launcher-ipc.md); three wildcard keys (build, CDN, install; each 16 bytes of `0xFF`) passed as defaults to NGDP initialization; and a 16-byte all-zero "no content hash provided" sentinel.

### Three-Phase Queue Architecture

The coordinator runs a single background thread ("Streaming Coordinator Thread") that processes one download at a time via three queues:

1. **Incoming queue** — new requests are appended here; a wake event is signaled after each enqueue.
2. **Pending queue** — a tree ordered by priority (a lower value is more urgent); the coordinator drains incoming into pending on each wake cycle.
3. **Completed queue** — finished requests awaiting callback dispatch.

Request flow:

```
RequestFile()
  -> allocate NGDPDownloadRequest
  -> fill: paths, content reference, priority, callback, userdata, request_id
  -> enqueue into incoming queue
  -> signal resume event

Coordinator thread wakes:
  -> ProcessIncomingQueue: drain incoming -> sort into pending queue
  -> if completed items exist: fire callbacks under callback lock
  -> if pending items exist and no download active: start next download via NNGDP async fetch
  -> download completes: move to completed queue
  -> sleep until next resume event
```

Priority preemption: when a higher-priority request arrives while a download is in flight, the coordinator performs an atomic CAS on the download state (1 or 2 → 3/stopping) to interrupt the in-flight NNGDP operation. The interrupted request goes back into the pending queue and runs after the more urgent one.

### Pause/Unpause Protocol

The pause/unpause mechanism is reference-counted:

- `Pause()` increments a pause counter. On the first pause (0 → 1), any in-flight download is stopped. Every `Pause()` call then waits on the pause event, which is set when no download is running; the coordinator starts no new download while the counter is non-zero.
- `Unpause()` decrements the counter. When it reaches zero, the resume event is signaled to wake the coordinator thread.

Nested pause calls are supported; downloads resume only when all outstanding `Pause()` calls have been matched by `Unpause()`.

### Content Key Resolution

A request stores a content reference: the 16-byte content key (`content_key`, +0x2A0), then the content size and tier byte (`content_size_tier`, +0x2B0). The lookup from package and file path to this reference has three paths, in order:

1. **Stored reference**: a content reference already attached to the request parameters is copied directly.
2. **Archive lookup**: if the parameters name an archive reader, it must be an NGDP reader and the path is looked up in it.
3. **Fallback**: a path lookup without an archive reader.

After key resolution, the local cache path is derived from the CDN key via a path-derivation function that converts CDN key bytes to a local filesystem path (unverified).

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
- **Live updates** go through a journal in the `.idx` files and the `SC2Data/data/shmem` shared state. What triggers the `._idx` commit is
  unresolved; a full journal is folded by another path ([below](#index-open-generations-and-space-allocation)).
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
  +0x10 is not validated (it feeds the free-space table end). D: files preallocated, three generations seen per bucket. Live (D, 2026-12-22,
  98370): with `shmem` deleted and 3 buckets at generation 2 (old records plus new ones, journal carried over) beside 13 at generation 1, the
  client booted offline from a build config whose root, ENCODING and one override blob exist only in the generation-2 files, and showed the
  overridden text: per-bucket generations may differ, and each bucket's highest one is read. A missing bucket
  file is created empty in writable mode and fails in read-only mode. **The stock client uses the writable mode** (C): the read-only and
  alternate flags stay clear, and the reconstruction-header check runs at every open (its skip bit is never set). The index is opened with
  the `0x4000000000` span seen at `.idx` +0x10.
- **`shmem`:** deleted and recreated at each start by a sole client (plus a `.lock` file), so a stale or foreign `shmem` is not required.
  An existing one must match the expected version (4 / 5) and header size; path, generations and free-space tables are not validated;
  all-zero generations lead to a directory scan. The client creates the file before it reads the index, and nothing in its code deletes it at
  exit (C): a tool that deleted `shmem` and finds it again knows that a client has opened the store since.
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
  untouched, no new generation within 6 minutes). It wrote its own reconstruction-header keys (size 30) into the 16 zeroed slots of segment 0
  only, although blobs also went into segments 1 and 8, and placed new blobs in the slack at the end of each 1 GiB segment. It stored one
  large blob in pieces: one type 2 slot (23 264 525 bytes with the header) and 355 contiguous type 6 spans that add up to exactly that size,
  so the blob is complete (slot types: [casc-local-store.md](casc-local-store.md#bucket-index-files-idx)). No stored blob was re-fetched or
  overwritten.
- **Appending to a store between client runs (D, 98370, one run):** a tool added a segment `data.002` and `.idx` generation 2 to a store the
  client had written to. In two online sessions, both killed, the client wrote blobs only to `data.001`, never to the added segment, and used
  the journals of the generation 2 files. A second append added `data.003` and generation 3. After each step every complete blob read back
  correctly and none had moved. The client opened the store again and removed the generation 1 files.
- **Two builds in one store (D, one run):** a full enUS store reduced to 98311 booted offline with the 98311 client; after four blobs
  (60 596 891 bytes) were appended, the 98370 client booted offline from it (first screen after 61 s and 56 s). All 189 781 blobs read back
  correctly. A store updated from S2C 98370 to Global 98745 (2026-12-29) ran the 98745 client to the login screen and through a match,
  with the CDN unreachable. Afterwards no 98370 game data was missing, and the 98370 client started again.
- **An interrupted build can be resumed (D, 98370):** a store written by WhiteoutLib's `RawStoreWriter`, killed while it wrote the 14th segment
  and then finished, was byte-identical to an uninterrupted build (199 files), and the client booted it offline.
- **Replacing the content of a shipped file (D, 98370):** a root rebuilt so that the one record of `Mods\Liberty.SC2Mod\Base.SC2Data\GameData\UnitData.xml`
  names an edited file (new CKey; the original blob still in the store) made the client serve the edited bytes offline. The API reported the
  Marine with a mineral cost of 77 and a maximum life of 99, against 50 and 45 under the original build config. The choice of the root is the only
  switch: no check per file ties a path to its original CKey. The same worked with root, ENCODING and blobs all written by WhiteoutLib, together
  with edited texts of the first screen.

### Index Open, Generations and Space Allocation

What an interrupted append or a second writer can run into (S2C 96921 code, C, 2026-12-24; D = one run each on 98370). Slot types and the
record rules are in [casc-local-store.md](casc-local-store.md#bucket-index-files-idx).

**Open**

- **Generation scan.** The client keeps the two highest `.idx` generations per bucket and deletes lower ones. The scan also matches
  `<bucket><generation>._idx`: one below the bucket's newest `.idx` is deleted; one at or above it makes the scan fail with error 13. Other
  names are ignored.
- **Error 13 ends the start.** D: with one leftover `0000000002._idx` the client exits after 2 s with "An error occurred downloading game data
  from Blizzard's servers"; `NGDPTrace.txt` names `13 (CCE_INCOMPLETE_RECONSTRUCTION)`. The client leaves the file in place; without it the
  same store boots.
- **A newest `.idx` that fails the bind checks** (per bucket): the previous generation is bound and the bad file deleted. If that one fails
  too, both are deleted and an empty index is created, so every blob of the bucket counts as absent, without an error.
- **Segment check.** It covers every segment up to the highest non-empty `data.NNN`. Zeros in front pass. A missing or empty segment below the
  highest fails the open, and so does a front header with a valid hash that the index does not hold at that offset. Restoring older `.idx`
  files alone can therefore break a store the client has written to.
- **`SC2Data\data\CASCRepair.mrk`** is written when the segment check fails and on index errors 2 and 5. What reads it is not traced.

**Free space and allocation**

- **Free space comes from the index only:** the gaps between indexed spans, split at segment boundaries; gaps under 64 bytes are dropped, and
  the table holds at most 1090 entries. A segment that no index names is free space. D: offline, the client boots and leaves such a segment
  untouched. Online, with no other room, it wrote the 16 reconstruction headers and then its own blobs over the data in that segment, from the
  front, and its journal names the segment from then on.
- **Allocation** takes the first entry that is large enough. If that range starts at a segment boundary and holds at least 480 bytes, the
  client first writes the 16 reconstruction headers there. The order seen in the online boot above fits this: segment 0, then 1, and the large
  blob in 8, the first with enough room. So zeros in front do not prove that the client never wrote to an indexed segment.

**Writes**

- **A full journal makes a new generation.** When no slot is free, the client writes the folded records under a name starting with
  `tempfile`, flushes it, renames it straight to `<bucket><generation + 1>.idx` and writes the slot there. A journal without a free slot is
  therefore no error. This path uses no `._idx` name.
- **Data first, slot second.** For a blob that arrives whole, the client writes header and bytes, then the type 1 slot. For a span, it writes
  the bytes, then the type 6 slot. For a blob without data yet, the type 2 slot comes first, then the header. The 16 reconstruction headers of
  a segment are written before their slots too. A client stopped in between leaves bytes that no journal names.
- **Segments are not sized ahead.** A write is a seek and a write, so a `data.NNN` can end before the space of a blob held in part does.

---

## File Handle

When an archive open resolves to the NGDP backend, the file-open path constructs a 400-byte per-open read handle; its layout, interface slots and read path are in [archive-system.md](archive-system.md). The handle keeps no path-lookup state: the (package, path) to content resolution has already happened, and the open copies the resolved content reference (content key, content size, tier) whole into the handle and acquires an NNGDP session handle. Reads go through the streaming store described above (see Streaming Fetch Protocol) unless the content is already resident in memory.

---

## Functions (5.0.15.96921)

Helpers of the streaming and trace layer. The path-view type in the prototypes and the file-handle and reader functions of the same code range are in [archive-system.md](archive-system.md#functions-501596921).

| Public name | Internal name | Prototype |
|---|---|---|
| `SSOString_AppendHex32` | `SSOString__AppendHex32` | `SSOStringHeader * SSOString_AppendHex32(SSOStringHeader * str, uint32_t value);` |
| `NGDPTrace_LogRequest` | `NGDP__Trace__LogRequest` | `void NGDPTrace_LogRequest(uint32_t request_id, uint32_t priority_tag, int64_t file_offset, int64_t file_size, const uint8_t * content_hash, int64_t bytes_fetched, const PathView * path, const PathView * file_path, const char * const* messages);` — appends two C strings (`messages[0]`, `messages[1]`) to the trace record; its only caller is the streaming coordinator's cancel-request routine |
| `Thread_RunDescriptor` | `Thread__RunDescriptor` | `uint32_t Thread_RunDescriptor(ThreadStartDesc * desc);` — start routine of the streaming coordinator and watchdog threads; applies name, affinity and priority from the descriptor (the creator uses the stack size) and frees it |
| `TaggedList_Clear` | `TaggedList__Clear` | `void TaggedList_Clear(TaggedListHead * head);` |
| `NGDP_GetBuildConfigKey` | `NGDP__GetBuildConfigKey` | `uint8_t * NGDP_GetBuildConfigKey(uint8_t * out_key);` — returns the build config key, not the CASC root key |
| `NNGDP_GetContentSize` | `NNGDP__GetContentSize` | `uint64_t NNGDP_GetContentSize(const uint8_t * content_key);` |
| `NGDP_ReadViaSession` | `NGDP__ReadViaSession` | `bool NGDP_ReadViaSession(const uint8_t * content_key, const uint64_t * offset, uint64_t * io_size, uint8_t * dest, SSOStringHeader * err_str, int64_t nngdp_handle, bool no_cache);` |

<!-- generated: struct:ThreadStartDesc -->
```c
struct ThreadStartDesc {                // 56 bytes (0x38)
    /* +0x00 */ void (*fn)(void);
    /* +0x08 */ char             name[32];
    /* +0x28 */ uint32_t         stack_size;
    /* +0x2C */ uint32_t         affinity_mask;  // 0 = unchanged; else passed to SetThreadAffinityMask after masking with the process mask
    /* +0x30 */ uint32_t         priority;
    /* +0x34 */ uint32_t         _pad;
};
```
<!-- /generated: struct:ThreadStartDesc -->
