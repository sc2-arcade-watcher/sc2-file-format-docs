# Depot files and the Battle.net client cache

How a 40-byte `Cache::Handle` names a depot file, how the depot URL is built, and how the SC2 client stores those
files on disk. Also the formats of the cache bookkeeping files (`index`, `s2sites`), the `ZpmC` wrapper, how map images are requested and decoded, and how an
unlockable id is resolved through `.unlk`, `ldpt`, `ldpl` and `s2ql` files.

Observed on S2C 96921 and Global 96883; the logic below was read on 96921, and on 96883 only where stated. Tool:
[`scripts/bnet_cache.py`](scripts/bnet_cache.py) (read-only cache access, resolver, depot fetch, portraits). Versioned
depot types (`s2mh`, `s2mi`, `s2gs`, `s2qh`) are in [bsn-versioned.md](bsn-versioned.md); the CASC side of content
delivery is in [ngdp-casc.md](ngdp-casc.md).

Labels: CONFIRMED = read in client code or observed on disk; INFERRED = not proven; [disk] = observed in a real
Battle.net cache (Global and CN sessions, 2025-01 to 2026-10).

## 1. Cache::Handle and the depot URL

**Handle layout** (40 bytes):

<!-- generated: struct:Cache_Handle -->
```c
struct Cache_Handle {                   // 40 bytes (0x28)
    /* +0x00 */ char             usage[4];   // FourCC read as a big-endian number, leading zero bytes skipped: "xml" is stored as 00 78 6D 6C
    /* +0x04 */ char             region[4];  // FourCC read as a big-endian number, leading zero bytes skipped: "US" is stored as 00 00 55 53
    /* +0x08 */ uint8_t          sha256[32];
};
```
<!-- /generated: struct:Cache_Handle -->

FourCCs become strings by skipping leading NULs. A handle is written as 80 hex characters in tools and captures.

**File name.** `<lowercase sha256 hex>.<usage>`. The same name is used on the depot and in the local cache. The
SHA-256 is of the stored bytes exactly as served (CONFIRMED; [disk] every file checked has a name equal to the SHA-256
of its contents).

**URL.** `http://<host>[:<port>]/<lowercase sha256 hex>.<usage>`.

**Host selection** in the client. Special regions: `CN`, `CNST`, `DEV`, `XX` (the default), `BN`. Usage `auth` always
takes the default path below and ignores an override host.

| Case | Host | Port |
|---|---|---|
| override host set and usage is not `auth` | the override host | none |
| local mode, region `BN`, usage is not `auth` | `localhost` | 80 |
| default: region `CN` | `cn-sc2.depot.battlenet.com.cn` | 1119 |
| default: region `XX` | `us.depot.battle.net` | 1119 |
| default: region `DEV` | `depot.battle.net` | 1119 |
| default: other region R (e.g. `US`, `EU`) | `R.depot.battle.net` | 1119 |
| alternate: region `CN` | `cn-s2-depot.necdn.leihuo.netease.com` | 80 |
| alternate: region `XX` | `us-s2-depot.classic.blizzard.com` | 80 |
| alternate: region `DEV` | `dev-s2-depot.classic.blizzard.com` | 80 |
| alternate: region `CNST` or any other | `cnst-s2-depot.necdn.leihuo.netease.com` | 80 |

- The ports 80 and 1119 are inferred from the constants passed to the URL formatter; the formatter itself was not read.
- The region in `R.depot.battle.net` is written as stored. Hosts are case-insensitive.
- **Reachability (2026-11-12):** `cn-sc2.depot.battlenet.com.cn` did not resolve from the analysis machines; the
  alternate CN host `cn-s2-depot.necdn.leihuo.netease.com` (port 80) served all 54 requested `s2ml` files (SHA-256
  verified).
- **Global differs:** the Global 94137 string table has `cn-s2-depot.battlenet.com.cn` where 96921 has the NetEase
  hosts. The Global selection logic was not checked.
- Which flags each caller passes was not traced.

### 1.1 Depot endpoints for tools

The table above is what the client builds. Tools in this repository download from these base URLs, as
`<base>/<sha256>.<usage>`:

| Files | Region | Base URL |
|---|---|---|
| SC2 game files (`s2gs`, `s2ml`, `s2mh`, `s2qh`, `unlk`, ...) | US / EU / KR | `http://{us,eu,kr}-s2-depot.classic.blizzard.com:80` |
| SC2 game files | CN | `http://cn-s2-depot.necdn.leihuo.netease.com:80` |
| Battle.net distribution blobs, not SC2-specific (e.g. `<sha256>.bpk`) | Global | `https://prod.depot.battle.net` |
| Battle.net distribution blobs | CN | `https://prod.depot.battlenet.com.cn` |

- A handle's region `XX` (the client default) maps to the US host.
- The client's `<region>.depot.battle.net:1119` primaries are not used, because they did not resolve on 2026-11-12.
- The resolver skips a host for the rest of a run after a DNS / connection failure, or after 3 timeouts in a row. A
  single read timeout is transient: on 2026-11-12, 55 / 55 timed-out CN files fetched fine later.
- **`.bpk` is not an SC2-client usage** (96921): the client has no `bpk` usage and no `prod.depot` host. INFERRED:
  `.bpk` blobs belong to the Battle.net desktop app's distribution, so they are fetched outside `SC2_x64.exe`.

## 2. Client cache layout and verification

- **Root:** `%ProgramData%\Blizzard Entertainment\Battle.net\Cache\` (CONFIRMED; the per-machine common app-data
  folder, shared by all users).
- **File path:** `Cache\<h[0:2]>\<h[2:4]>\<sha256 lowercase hex>.<usage>`. CONFIRMED.
- **Temporaries:**
  - `TMP\` holds downloads in progress. Names are 80 hex characters from 40 random bytes per task, not derived from
    the hash.
  - `Download\` holds URL downloads that are not depot files. [disk] It holds mostly 0-byte files named by an
    upper-case SHA-256, and one HTML error page from a failed download.
- **Index:** `%ProgramData%\Blizzard Entertainment\Battle.net\index` (next to `Cache\`, not inside it; section 3).
  The in-memory cache behind it has a **10 GiB** cap with least-recently-used eviction (CONFIRMED). [disk] Files from
  2024-12 are still present (0.92 GiB in total, far below the cap).
- **Reading a file** (CONFIRMED 96921): build the local path and depot URL; check existence only. On a hit the file is
  **re-hashed** with SHA-256 (128 KiB chunks): a match is accepted, a mismatch re-downloads when downloading is allowed
  and is an error otherwise. On a miss the file is fetched into `TMP\`, its SHA-256 is verified over the raw bytes as
  served (mismatch is an error, with no retry or alternate-host fallback), and it is renamed into the final path,
  creating the `hh\hh` directories. If the rename fails but the target already exists, the target is hashed instead; a
  bad hash there ends in error 4009 ("couldn't write file"). After a successful rename the file is not hashed again. Global 96883 has the same steps and error codes (static).
- **Error 4012** ("timeout") is set when libcurl returns 28 (`CURLE_OPERATION_TIMEDOUT`). The client sets no timeout of its own, so libcurl's
  defaults apply, such as its connect timeout.
- **No decompression in the cache layer.** Files are stored exactly as served (e.g. ZpmC `.pfty`); only consumers
  inflate.
- A tool that writes into a private cache directory with the same `hh\hh\<hash>.<usage>` layout is interoperable.
  **Reading** the installed client's cache is safe. **Writing** into it bypasses the client's `index` bookkeeping
  (section 3). INFERRED: such files are still found by existence, but LRU accounting misses them until a crawl.
- **No download limits.** The HTTP download sets no maximum file size, total timeout or low-speed abort, and the write
  callback has no size cap. The 500 ms value the callers pass is the progress-report interval, not a timeout. The cache
  layer checks the hash only, never the content type (section 8).

## 3. The `index` file and `s2sites`

**`index`** (`%ProgramData%\Blizzard Entertainment\Battle.net\index`). CONFIRMED 96921; checked against [disk] 1.49 MB,
15,400 records.

```c
struct CacheIndexFile {            // little-endian
    u32 version;                   // 1 (header bytes 01 00 00 00)
    struct {                       // 97 bytes, fixed
        u64  size;                 // file size in bytes
        u64  lastAccess;           // microseconds since the Unix epoch
        u32  usage;                // FourCC as a LE u32: "s2ml" is stored "lm2s"; "\0xml" is stored "lmx\0"
        char path[77];             // "\hh\hh\<sha256>.<usage>", relative to Cache\, NUL-padded
    } entries[];                   // to end of file; no count field
};
```

- [disk] The records match the files on disk exactly: per-usage counts are equal, every path follows the
  `hh\hh\<hash>.<usage>` scheme, and there are no duplicate hashes.
- **Writer.**
  - Mode 1 appends records to the existing file.
  - Mode 2 writes a fresh file into a random `TMP\` name (version header + a dump of the LRU) and renames it over
    `index`.
  - Both then clear the registry value **`DirtyCacheIndex`** under `Software\Blizzard Entertainment\Battle.net`.
    [disk] It currently reads absent (clean).
- **Dirty marking.** Removing an entry deletes its file, switches the writer to mode 2 and writes `DirtyCacheIndex = 1`.
- **Loader / rebuild.**
  - If `index` exists and no rebuild is forced, it is opened and parsed.
  - Otherwise the client writes a new index to a random TMP name, **crawls `Cache\` recursively** (skipping
    `.`-entries, `TMP` and `Download`) and renames it over the old one.
  - Crawled entries get the crawl's start time as `lastAccess`. [disk] 14,632 of 15,400 records share one start time,
    i.e. a crawl rebuild; the rest carry later access times (login fetches).
- **The index is bookkeeping, not the source of truth.** A hit is decided by file existence and hash (section 2).
  INFERRED: a file placed in `Cache\` by another tool is still served, but the index does not count it until the next
  crawl.

**`s2sites`** (`%ProgramData%\Blizzard Entertainment\Battle.net\s2sites`) sits beside the depot `Cache` directory.
CONFIRMED on 96921 and 96883. It is the persisted latency history of the client's game-site pinger.
- **Format:** CRLF text lines.
  - `<SITE>=<samples>` holds menu pings; `IN_GAME_<SITE>=<samples>` holds in-game pings.
  - Samples are comma-separated `value@unixSeconds[:a.b]`, where `a` and `b` are two optional bytes.
  - INFERRED: `value` is the ping in ms and `a.b` tags the client network.
  - Example: `US10-S2=297@1791423031:178.43`.
- **Retention.** Both save paths (the menu line and the `IN_GAME_` line) check the last **menu** sample before writing
  either line. They skip the site when its age exceeds **7 days** (604,800 s, signed comparison). A sample exactly that
  old still qualifies. A recent in-game sample alone cannot keep a stale menu entry.
- The history file alone cannot establish current availability of a site or a lobby's requested site.

`bnet_cache.py` covers both files read-only: `index` summarizes the index; `verify` re-hashes `Cache\` and reports bad,
missing and unindexed files; `show` unwraps ZpmC and decodes PFTY; `s2sites` parses the ping history.

## 4. `ZpmC` container

Used by some depot files (`s2gs`, most `pfty`): a 16-byte header, then a zlib stream.

<!-- generated: struct:ZpmC_Header -->
```c
struct ZpmC_Header {                    // 16 bytes (0x10)
    /* +0x00 */ char             magic[4];          // bytes "ZpmC" (little-endian u32 0x436D705A)
    /* +0x04 */ uint32_t         version;           // must be 0
    /* +0x08 */ uint64_t         uncompressedSize;  // size of the inflated data, little-endian; sizes the output buffer and must not be 0
};
```
<!-- /generated: struct:ZpmC_Header -->

<!-- generated: bytes:ZpmC_Header -->
<img src="img/bytes/ZpmC_Header.svg" alt="Byte map of ZpmC_Header">

<!-- /generated: bytes:ZpmC_Header -->

In every cached file checked, `uncompressedSize` equals the inflated length.

## 5. Usage FourCCs and file formats

The client has 36 usage FourCCs, indexed 0-35 (CONFIRMED on 96921 by reading all 36 values in a running client). The
index order is:

| Index | Usage | Index | Usage | Index | Usage |
|---|---|---|---|---|---|
| 0 | `s2mh` | 12 | `s2rs` | 24 | `ldpt` |
| 1 | `s2mv` | 13 | `unlk` | 25 | `ldpl` |
| 2 | `s2ml` | 14 | `s2cr` | 26 | `achv` |
| 3 | `s2ma` | 15 | `news` | 27 | `conf` |
| 4 | `fthd` | 16 | `s2qh` | 28 | `s2hk` |
| 5 | `fpst` | 17 | `s2ql` | 29 | `cata` |
| 6 | `s2rc` | 18 | `agre` | 30 | `clfl` |
| 7 | `s2rp` | 19 | `s2cs` | 31 | `game` |
| 8 | `s2st` | 20 | `s2mi` | 32 | `hogs` |
| 9 | `s2gs` | 21 | `wows` | 33 | `tsnp` |
| 10 | `auth` | 22 | `wmod` | 34 | `MRot` |
| 11 | `port` | 23 | `wafl` | 35 | `PLfr` |

`s2rp` is the replay file uploaded when creating a Battle.net replay lobby; dependency archive handles are separate.

Formats of the usages seen in caches:

| Usage | Format |
|---|---|
| `xml` | l10n `<locale><e id=...>` string tables (error text, division names), game category XML (`<GameCategories><category id><name locale/><desc/><mode id>...`), conference / chat string table with u16 ids |
| `s2` | plain l10n XML: queue-mode names keyed by queue id (`<e id="201">1V1</e>`; 1V1, 2V2, ..., FFA, 1VA.I., STAGE n). [disk] The other cached `.s2` holds presence strings |
| `pfty` | mostly `ZpmC` around **protobuf**: repeated field 1 = {1 category, e.g. "hatespeech"; 2 regex alternation}. One older raw-text variant: `<category> <regex>`. [disk] Categories seen: `hatespeech`, `reserved`, `bad`, as regex chunks. 18 locales (enTH, plPL, ptBR, esES, frFR, jaJP, enUS, esMX, enGB, deDE, enAU, zhTW, enSG, itIT, csCZ, koKR, zhCN, ruRU). Not BSN versioned |
| `s2qh` | **BSN versioned** `Battlenet::MatchMaker::Header` (queue definition): team size and count, premade attribute ("1v1", "4v4"), tags (Comp, Norm, WoL, HotS, ...), required licenses, matchmaking jitter and variance, tournament config, and per-locale `.s2ql` string-table handles for the queue name, short name and description |
| `s2ql` | plain XML string table (see [bsn-versioned.md](bsn-versioned.md) section 5) |
| `s2mh`, `s2mi`, `s2gs` | BSN versioned ([bsn-versioned.md](bsn-versioned.md), [s2gs.md](s2gs.md), [mapinfo.md](mapinfo.md)) |
| `unlk`, `ldpt`, `ldpl` | concatenated JSON (section 6) |
| `wafl` | DDS (DXT1 / DXT5 / uncompressed RGBA, 756-1008 px square) or PNG |
| `clfl` | PNG / JPEG images, 42x42 to 256x256 (clan graphics; the handle hashes the image buffer, read in pieces of 0x20000 bytes; that number is not a size limit) |
| `.dec` | an **uncompressed game summary**: the same 18 versioned roots as `.s2gs`, without the ZpmC wrapper. It decodes with `s2gs_summary.py` (EU co-op game, 2025-10-20). Not a usage in the 96921 table |
| `.coop` | JSON: `m_alliedCommander {m_difficultyRatings[{m_difficultyName FourCC, m_rating}], m_playerLevelRatingOffsets, m_difficultyXPBonuses}`, `m_vsAI {m_computerRatings, m_computerMatchRanges}`, `m_personalBias`: co-op / vs-A.I. matchmaking ratings. Matches `Battlenet::Config::S2Game::AlliedCommanderConfig` (Client protocol type 2171 CoopConfig) |
| `.xp` | JSON `RewardConfig` (Client protocol type 2108): `m_program` S2, `m_rewardName` XP, `m_friendship`, `m_firstWinOfDay`, `m_gameLengthBonus`, `m_timePeriods` (12 dated bonus windows, 2015-2022), `m_igrBonuses` (one version: licence 17440 x 0.25), `m_s2Bonuses` (co-op difficulty bonuses, co-op first win of the day) |
| `.metr` | ZpmC + protobuf: about 150 repeated records `{7, 8, 14 (32-bit hash?), 15}` |
| `.apps` | l10n XML |

`coop`, `xp`, `metr`, `dec` and `apps` have no usage constant in the client. INFERRED: their handles arrive as data
(config or RPC replies), so their extension is the FourCC rendered at fetch time.

## 6. Queue definitions: `s2qh` and `s2ql`

The chain is: the matchmaking queue info carries `QueueInfo.m_cacheHandle` (a 40-byte handle), which is the `.s2qh`; the `.s2qh` is BSN versioned `MatchMaker::Header` (typeId 2756); its
per-locale `.s2ql` handles are plain XML name tables (details in [bsn-versioned.md](bsn-versioned.md#5-s2qh-and-its-s2ql-string-files-what-the-codec-leaves-to-the-caller)). CONFIRMED 96921 (the client loads the `.s2qh` through the
versioned-decode path when the queue is not known locally).

Client-side queue record (in-memory layout of the object filled from the MMQGetInfo reply; CONFIRMED 96921):

| Offset | Size | Field |
|--------|------|-------|
| +32..+44 | 12 | MMQGetInfo handle fields |
| +48 | 1 | `allowAgents` |
| +49 | 40 | `m_cacheHandle` (the `.s2qh` handle; the `Cache_Handle` layout of section 1) |
| +1112 | | `m_profileAddress` |

The `S2/MMQs` display-name stream holds only queue-mode names, but it is keyed by queue id (`<e id="201">1V1</e>`;
CONFIRMED against 16 live queue records). Queue definitions come from the `.s2qh`, not that stream. A reader that
ports `scripts/bsn_versioned.py` can export the schema with `bsn_versioned.py schema`.

## 7. Unlockables: `.unlk`, `ldpt`, `ldpl`, `s2ql` and the portrait chain

Checked on a local Global cache copy (163 `unlk`, 43 `ldpt`, 123 `ldpl`, 60 `wafl`, 93 `s2ql`) and a CN client cache.
The portrait id is ToonProfile field 20 with key `PORT`.

Chain: **id -> `.unlk` entry -> `{m_textureFileIndex, m_offset}` -> `ldpt` atlas (`wafl` handle, cols x rows) ->
cell**, and **`m_name {m_id, m_fileIndex}` -> `ldpl` -> `s2ql` `<e id>`**.

Formats (concatenated JSON values):
- `.unlk` catalogue: header `{m_programId, m_typeTag, m_unlockableCount}`, then entries `{m_unlockableId, m_name {m_id,
  m_fileIndex}, m_imageHandle {m_offset, m_textureFileIndex}, m_uiOrderHint, m_flags}` (schema `UnlockableDesc`
  typeId 8872, `UnlockableFileHeader` 9950; no reward, licence or achievement link).
- `ldpt` atlas list: `{m_count, m_usage}` then, per atlas, `{m_cacheHandle}` (hex of the 40-byte `wafl` handle) and
  `{m_textureFileIndex, m_textureCols, m_textureRows}`.
- `ldpl`: the list of name files (`s2ql`) for one locale.

| Step | Finding | Tag |
|---|---|---|
| Catalogue | PORT `.unlk` = header `{m_programId 'S2', m_typeTag 'PORT', m_unlockableCount}` + entries; two S2 versions cached (570, 573) and one `DFLT`-program PORT file (17). The cache keeps old versions; newest-wins by id gives 573 | CONFIRMED (disk) |
| Atlas list | Every `ldpt` says `m_usage 'ldpt'`; nothing in the file or the `index` names its stream. 8 lists cover all PORT images; only the 17-atlas 6 x 6 lists match the catalogue's 17 texture indices, and all three carry the same handles. Rule: atlas count = distinct texture indices used, every offset < cols x rows, and the `wafl` files present | CONFIRMED (disk); rule INFERRED |
| Atlas image | Cell = `(W / cols) x (H / rows)`, column = offset % cols, row = offset / cols (152 px cells on 912 px atlases) | CONFIRMED (disk) |
| Native crop | The client rejects cols = 0, rows = 0 or offset >= cols x rows; UV = (offset % cols, offset / cols) / grid; frame size = texture size / grid. **No minimum-pixel-size filter** | CONFIRMED 96921 |
| Names | The `s2ql` whose `<e id>` set **equals** the catalogue's name-id set is the name table (enUS: 573 / 573). Partial-overlap files exist (achievement strings), so subset matching is wrong. Two `ldpl` reference it, differing only in the handle's region bytes (`US` / `EU`). Values are HTML-escaped (`&lt;br&gt;`) | CONFIRMED (disk) |
| Flags | `Battlenet::Unlockable::Flag::Enum`: 1 `UNLOCKED_BY_DEFAULT`, 2 `HIDDEN_UNTIL_AWARDED`, 4 `HIDDEN_IN_ACHIEVEMENT_UI` (schema). Current catalogue: 0 x 353, 6 x 186, 2 x 28, 1 x 6 | CONFIRMED (schema) |
| Ids across regions | CN ids and the captured CN / EU profiles' field-20 values all resolve in the Global catalogue | CONFIRMED (offline) |

In the client's image frame the atlas grid is held as `rows` at +1060 and `cols` at +1064.

- **Versions pair by fetch time, and mixing them mis-crops.** The 3 fitting 17-atlas lists differ at texture index 11
  (one image handle): the 2025-03-13 list was cached seconds after the 570-entry catalogue, the 2026-07-25 list 3 s
  after the 573-entry one; index 11 holds the newer portraits. `bnet_cache.py portraits` therefore refuses to choose
  and lists the candidates with their cache times next to the catalogue's (`--ldpt` picks one).
- **Ids are opaque.** The 573 S2 portraits are the 573 `CRewardPortrait` entries of `mods/liberty.sc2mod`
  (`RewardData.xml`): 540 pair uniquely by enUS name (`Reward/Name/<id>`) + `IconSlot` = cell, and `IconFile
  $PortraitsN` maps one-to-one onto texture indices 0-16 (Portraits1 -> 0, 4 -> 1, 8 -> 2, 10 -> 3, 11-16 -> 4-9, 9 ->
  10, 17 -> 11, 3 -> 12, 2 -> 13, 5-7 -> 14-16). The id is `JenkinsHash(reward id)` with the engine's `len + seed` init
  (seed `0x18273645`): 3,473 of 3,506 ids match. It is not FNV, CRC32, djb2, sdbm, an MD5 / SHA prefix or the MPQ
  string hash (0 of 540 for each tried), and not a FourCC or licence id.
- **`m_uiOrderHint` links to game data without names.** It is a global sequence. Each unlockable type is one
  contiguous block, ordered as the type's `CReward<Class>` entries appear in `RewardData.xml`, so `hint - offset(type)`
  = the reward's index within its class (decals: per-race blocks of 87). Measured against name-paired rewards:

| Type | Block start | Offset | Exact |
|---|---|---|---|
| PORT | 2309 | 2306 (= Icon 1,469 + Model 355 + Decal 261 + Emoticon 220 + 1) | 296 / 304 |
| SPRY | 3181 | 3180 | 94 / 94 |
| PCAL / TCAL / ZCAL | 2884 / 2971 / 3058 | 2752 / 2839 / 2926 | 8 / 9 each |

  The misses are duplicate names, where name pairing is ambiguous. INFERRED from data. `bnet_cache.py portraits <root>
  --tag <TAG> --list --gamedata [DIR]` adds a `reward` column: a unique exact enUS name match wins (`name`), otherwise
  the `m_uiOrderHint` rule applies (`by order`), calibrated per type on the name matches. For decals, `IconSlot` is
  not the atlas cell, so the slot check does not apply there.
- **Field set and id space.** 301 `.unlk` files across 123 `{program, tag}` types carry only the header fields and the
  9,675 entry fields above. The 3,506 distinct ids are disjoint across types.
- **Other unlockable types.** All 122 type tags in field 20 have a cached S2 `.unlk`. Offline: 39 types resolve image +
  names, 22 image only (e.g. `EMOT` 219, `ICON` 1,329: no exact-id-set name table), 61 are ambiguous (small
  catalogues fit many atlas lists). The stream identity `{S2, <tag>}` -> its `ldpt` / `ldpl` only comes from a live
  stream request.
- **How the client picks the PORT `ldpt`.** It is not hard-coded and is not a field of the `.unlk`. The client
  obtains the `ldpl` and `ldpt` handles from the Cache service's stream for `{m_channel "S2", m_itemName "PORT"}` (=
  `{programId, typeTag}` of the `.unlk` header); the `.unlk` comes separately.
  - **Per region, same content.** Two region-specific `ldpt` lists and the CN list are the same 2,867-byte file. They
    differ only in the region bytes of the 17 `wafl` handles, which have the same SHA-256 in every region. The `ldpt`
    handle changes with each publication.
  - **starcraft2.com `portraits/<a>-<b>.jpg`:** the 36 such URLs in one catalogue are all `0-<b>`; for all 36, (`a`,
    `b`) = (`m_textureFileIndex`, `m_offset`) in the CN 575 `.unlk`. Only texture 0 is covered. `a` is not the 1-based
    `$PortraitsN` number (Portraits1 -> index 0).
- **All types from a live manifest.** With a manifest of the 241 files a live client names, `bnet_cache.py portraits
  --tag <TAG> --manifest` extracts 123 / 123 types: 3,505 items, 3,393 images, 2,824 named. 7 types have no atlases
  (voice packs `TVOI` / `ZVOI` / `PVOI`, `CSKI`, `TROP`, `POIG`, `SpUD`) and are listed by name only.
- **zhCN names offline.** `bnet_cache.py portraits <root> --tag <TAG> --list --locale zhCN` picks the table by exact
  id-set match in that locale. 56 / 123 types have both an enUS and a zhCN table (1,164 zhCN names); the other 67 have
  no exact-match table in either locale. An `.ldpl` lists one locale's file, so it cannot pair enUS with zhCN. With a
  live zhCN manifest, 121 types reference zhCN tables (2,824 labels), one (`S2/TROP`) references enUS, and `DFLT/PORT`
  has no name-file reference.

Open: which `.unlk` version a session uses (offline = newest by id); what the `DFLT` program's 17-entry PORT file is
for.

## 8. Map images: who requests them, and what reaches disk

CONFIRMED on 96921 (static); the request logic matches on Global 96883 where stated.

**Request triggers.** Images are fetched one slot at a time, on demand. Loading a map record or header does not fetch
the `m_visualFiles` entries by itself.

| Trigger | Slot requested |
|---|---|
| A `CBattleMapIcon` frame is given a map (`MapHandle`) | one: `m_mapIcon`, else `m_bigMap`, else `m_mapThumbnail` |
| `CBattleMapGameInfoScreenshotTileList` is given a map | every `m_gameInfoScreenshots` entry |
| `CBattleMapHowToPlayScreenshotTileList` is given a map | every `m_howToPlayScreenshots` entry |
| Game start (the load step of the launcher session) | `m_bigMap`, flagged optional |

The slot order of the icon is the same on Global 96883.

- All UI requests end in one routine that calls the maps cache-request routine, then the Creep 10/0 `Cache::Resolve`
  and the `ReadTask` of section 2.
- **Game start checks first, then downloads.** The first request does not allow downloading, so it only checks the
  cache. The result handler collects the entries that the check did not find and requests them again, now with
  downloading allowed. UI requests allow it from the start.
- [layouts, 5.0.15.96883 data] `BattleMapIcon` is part of the Arcade list row, the open-lobby list row, the bookmark row
  and the map page
  (`CustomGamesTemplates`, `CustomGamesLobbies`, `LobbyListTemplates`, `ScreenBattleMapProfile`), so showing a row is
  enough; no click or join is needed. Whether off-screen rows are bound was not checked.
- **Failure:** the result handler removes the pending entry only on success. A failed slot stays pending, so the same
  map object does not ask again. The icon frame stays in `IconState` `Hide`. At game start a failed optional entry is
  skipped.

**Download limits.** The HTTP download routine (the same 21 options on Global) sets no `CURLOPT_MAXFILESIZE`, `TIMEOUT`
or `LOW_SPEED_*`; its write callback has no size cap. The cache layer checks the hash only, never the content type.
Redirects are followed, at most 5 (`FOLLOWLOCATION` 1, `MAXREDIRS` 5), and an HTTP error status fails the download
(`FAILONERROR` 1).

**Image decoding: two paths.** The texture type check reads 4 bytes of a `.s2mv`: `DDS ` -> 4 (DDS), `.PNG` -> 3, third
byte 2, 3, 10 or 11 -> 2 (TGA), anything else -> 5.
- **DDS / TGA:** the client's own readers.
- **Everything else (JPEG, PNG, and any non-image):** texture init sets job flag `+76`. The job reads the whole file into
  memory (no size cap), and its completion passes the buffer to the texture's slot `+136`: the D3D11 path calls
  `D3DX11GetImageInfoFromMemory`, then `D3DX11CreateTextureFromMemory`; the D3D9 path calls `D3DX*FromFileInMemory`. A
  failed `GetImageInfo` ends the load. The client itself does not check for `MZ` or `MPQ` before that call; what the
  D3DX library does with such data was not tested.
- **Dimension limits:** after `GetImageInfo` succeeds, the D3D11 loader (both builds) refuses a width or height above
  8192, a depth above 255, and 15 or more mip levels. The limits apply to the parsed image header, not to the file size.
- **Type names:** the client's table of image types is `bmp`, `jpg`, `tga`, `png`, `dds`, `ppm`, `dib`, `hdr`; the type check uses the first five.
  The decoders come from the DLLs `d3dx11_42.dll` and `d3dx9_42.dll`.

Global 96883 has the same chain (static). A failed load logs `WARNING: texture <name> failed to create` (string in both
builds). The cached file is not deleted when the load fails.

**On-access antivirus.** An unmodified copy of the served bytes exists in `TMP\` and then at the final path, and the
client reopens it to hash it and to read the texture type. If the TMP file cannot be opened, the hash step finishes
empty and the task fails with 4013 ("hash bad"). If the final file is removed later, the next request downloads it
again. Not tested with a live client.

