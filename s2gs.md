# s2gs: Battle.net game summary (score screen, build order, graphs)

An `.s2gs` is the server-written summary of one finished game, fetched by SHA-256 from the depot. A GameHistory
record's `Game.summary` field (record type 1049) is its 40-byte `Cache::Handle` ([depot-cache.md](depot-cache.md)). The
container is `ZpmC` plus BSN versioned data ([bsn-versioned.md](bsn-versioned.md)). The root types, all in the
Battlenet_Client protocol, are `Battlenet::S2Game::Summary::Data` (3508), `Result::DefinitionListContainer` (3297),
`Result::PlayerListContainer` (3326), then `Result::InstanceListContainer` (3324) x N.

Evidence: 352 unique summaries from the China (CN) depot and local GameHistory records (arcade, co-op, melee and
vs-A.I. games, 2026-11). Every one decodes to the last byte. Observed on S2C 96921.

Tools: [`scripts/s2gs_summary.py`](scripts/s2gs_summary.py) (this format), [`scripts/map_titles.py`](scripts/map_titles.py)
(map title table), [`scripts/bnet_cache.py`](scripts/bnet_cache.py) (file resolver),
[`scripts/bsn_versioned.py`](scripts/bsn_versioned.py) (codec).

Labels: CONFIRMED = checked by value against the client's own score screen or against client code; INFERRED = fits
the data but is not proven.

## Reading a file

Ten rules for a reader. The details are in the sections named on the right.

| # | Rule | Details |
|---|---|---|
| 1 | Inflate the `ZpmC` container and decode the roots in order: summary data, definitions, players, then instance lists up to the end. | top of this page |
| 2 | **Stop at the first empty instance list.** It ends the result. Lists after it are a second copy of the same game (4 of 17,379 files). 44 stored results have no empty list; then the file ends the result. | 1, "Repeated handles" |
| 3 | **Join what repeats before it.** In files of 2012 and 2013 a handle can come twice: append the samples of each slot in file order. In all known cases it is an `EVENT` handle and the sequence number (rule 6) keeps rising; if not, it is no continuation. | 1, "Repeated handles" |
| 4 | The key of a statistic is the whole handle `{m_nameSpace, m_id}`. The index in `m_values` is the player slot of the summary data. | 1 |
| 5 | Build-order entries are the samples of `EVENT` definitions **and** of the handles `{999, 0x01......}` (unit) and `{999, 0x02......}` (upgrade) that have no definition. 2,088 of 17,379 files have such entries. | 1, "Value keys with no definition" |
| 6 | In a build-order sample `m_value` is the supply used. The low 16 bits of `m_maxValue` are the supply cap, the high 16 bits a sequence number. | 1, "Time units" |
| 7 | Sort a player's entries by the sequence number. It counts over all players, so gaps between one player's numbers are normal. | 1, "Time units" |
| 8 | Build-order time is `m_time / 4096` seconds; graph samples are in whole seconds. Both use the clock of `m_simulationTime`. | 1, "Time units"; 6 |
| 9 | An entry marks the **start** of a unit, structure, upgrade or morph. | 1, "What records an entry" |
| 10 | **A build order can be incomplete.** It has at most the first 64 entries of a player. In current files, if a player has more than 32 entries of one type, the first 32 are lost, and so are the other players' entries of that type. Cancelled orders, orders ended by the death of their unit or producer, and units or upgrades without a score result are missing. So are units made by triggers. A private game with the privacy setting `NoBO` has none. | 1, "Lost samples", "What records an entry" |

For the other statistics the last sample of a slot is the final value.

**Basis.** All ten rules were read in the code of client 96921, with two limits. That Battle.net stores one list per message of the client (rule 2) is inferred
from the files. The client of 2012 was not examined: for rule 3 the current writer explains the cut at 32, and the files show the rest. `NoBO` and the deletion
of cancelled orders (rule 10) are known from code only. Rules 2, 3 and 5 are also checked with two readers (Python and C++) on ten files, and with the C++
one on all 17,379.

[`scripts/s2gs_summary.py`](scripts/s2gs_summary.py)
follows all ten. The game client differs in rules 2 and 3: it reads every list and keeps the last instance of a handle (`--as-client`).

## 1. Model

| Part | Where | Meaning |
|---|---|---|
| Header | root 0: `m_mapLink`, `m_instanceHandle`, `m_endTime` (unix s), `m_simulationTime` (whole seconds of the game clock; real time at the game speed when the scale gate is set, see section 6), `m_seed`, `m_roundList` | equals the history's `Game.mapLink` / `location` / `ended` (100 / 100) |
| Players | root 0 `m_playerList[16]`: `m_playerObject.m_playerObjectType` = `Player {m_toonHandle, m_toonProfileAddress}` / `Computer` / `Empty`; `m_role.Participant.m_resultCode` (`PlayerResultCode`); `m_actualRace`; `m_game.gameSC2.m_commander` (co-op commander FourCC, e.g. `Abat`, `Vora`) | slot index = the value index in every stat |
| Strings | root 0 `m_workingSet.m_locales[locale].m_stringFileTable[i]` = Cache::Handles (usage `s2ml`) | a ref `{m_fileIndex, m_id}` = `<e id="m_id">` in file `i`. CONFIRMED by value (meaningful names for every ref in the corpus). A zero handle = no file for that locale; other locales may have it |
| Map title | root 0 `m_workingSet.m_name` (string ref) | resolves for arcade maps; for Blizzard melee maps the referenced file slot is zero in every locale (no title in the summary) |
| Definitions | root 1 `m_definitionList[]`: `m_handle {m_nameSpace, m_id}`, `m_form`, `m_containers [{m_handle, m_orderHint}]`, `m_visual {m_text, m_tip, m_art}` | the score-screen catalog: 402 to 1,169 definitions (co-op about 1,142) |
| Values | roots 3+ `m_instanceList[]`: `m_handle`, `m_values[slot] = [{m_value, m_maxValue, m_time}]` | final value = last sample |

**Forms and the score screen.** `m_containers` builds a tree: `*_TEMPLATE` definitions are the score-screen tabs,
`HEADING` groups rows, `VALUE` / `EVENT` are the rows.

| Template (namespace 999) | Name | Children |
|---|---|---|
| `67108868` SCORE_TEMPLATE | SCORE SUMMARY | Resources, Units, Structures, Technology, Overview |
| `67108869` SCORE_TEMPLATE | UNITS | Units Trained, Killed Unit Count, Structures Built, Structures Razed Count |
| `67108867` PERFORMANCE_TEMPLATE | PERFORMANCE | Average Unspent Resources, Time Supply Capped, Workers Created, APM |
| `67108865` / `67108874` EXPERIENCE_TEMPLATE | EXPERIENCE / (unnamed) | Resources Spent, Enemies Destroyed / rows 43 **Main Objective XP** and 44 **Optional Objective XP** (co-op; section 3) |
| `67108871` GRAPH_TEMPLATE | GRAPHS | Army Value, Resource Collection Rate, Upgrade Spending, Workers Active |
| `67108870` BUILD_ORDER_TEMPLATE | BUILD ORDER | one `EVENT` per unit / structure / upgrade type (295-632) |
| `67108873` SCORE_TEMPLATE | ALLIED COMMANDERS | rows 24-42; every row's `m_text` resolves to the tab title, but each row carries `m_uniqueTag`: `CLVL` Commander Level, `CSEL` Commander Selection, `DIFF` Difficulty, `NMEP` Enemy Personality, `MLVL` `MasteryLevel`, `MAS1`-`MAS6` `MasteryPoints1`-`6`, `mChl` Mutator Is Weekly Challenge, `TRY1`-`TRY4` Mutator Try Again, `acER` / `acEC` (`ACEnemyRace` / `ACEnemyComposition`), `ADIF` Advanced Difficulty |
| `67108872` SCORE_TEMPLATE | (unnamed) | one child, row 23. Present in all 352 summaries |
| `67108876` SCORE_TEMPLATE | (unnamed) | co-op commander stats; the template is present in melee and arcade summaries too. Rows 45-49 hold FourCC values: the stats this game's screen shows (45 = mission `sm...`, 46-47 = commander A, 48-49 = commander B; the same for both players). Rows 53-110 = one row per score value, each with its `m_uniqueTag` (e.g. 73 `scBS`, 74 `scBC`, 89 `scDS`, 110 `mgWP`), values for every player. Rows 50-52 untagged: row 51 equals row 15 (Units Trained) in every summary where it is non-zero (345 / 345; INFERRED duplicate); rows 50 and 52 are open |

**Tags and labels.** Built-in definitions may carry `m_uniqueTag` = the `UniqueTag` of a `CScoreValue*` entry in the
game data (`ScoreValueData.xml`; all SC2 tags are in `liberty.sc2mod`), named by the game strings
`ScoreValue/Name/<id>`. 76 of the 78 tags seen in 252 CN summaries have a name. This is the only label source for the
co-op rows.

**Map-defined definitions.** Namespaces other than 999 come from the map / mod. Example: an arcade map's
namespace `187293` adds `EVENT`s under BUILD ORDER for its own units; their names resolve through the same string
files.

**Time units.**
- Graph samples (`VALUE`, about 32 per stat) use the same seconds as `m_simulationTime` (section 6). The last sample
  is at or before it (7,036 / 7,036 player series), equal in 2,664; the rest end within one sampling step, or earlier
  when the player left. The latest sample over all series equals `m_simulationTime` in 330 / 352 summaries.
- Build-order samples (`EVENT`) use **1/4096 of the `m_simulationTime` second** (real seconds when the section 6 speed
  gate is set, game seconds otherwise). CONFIRMED: the client shows `m_time >> 12`, and `m_value` is the supply count
  at that moment. CONFIRMED by value: a ranked PvP shows Pylon 0:17 @ 14, Gateway 0:36 @ 16, Cybernetics Core 1:25 @
  21, Warp Gate 2:02, and a vs-A.I. opener matches too.
- **Build-order `m_maxValue` packs two u16** (the client reads them as the optional pair of the sample):
  - **low = supply cap**, e.g. 15 shows as "13 / 15";
  - **high = a game-wide sequence number**, shared by all players and increasing in time; it orders one player's list
    but is not 0, 1, 2, ... per player (a ranked 1V1: slot 0 has 4, 10, 18, ..., slot 1 has 0, 3, 5, ...). It has
    gaps even across all players (contiguous in 14 of 97 multi-builder games with no capped list), so it also counts
    events that are not stored. Contiguous per player only in single-builder games (7 of 560 lists). The counter
    advances only when a record is stored (below), so the gaps come from records lost after recording: cancelled orders, which are
    deleted again, and the chunk replacement under **Lost samples** below.
  - The client shows the time truncated: `m_time >> 12`, so 53215 shows as 0:12.
  - Reproduced against the client's own score screen for one vs-A.I. game (0:42 long): build order, Performance,
    Score Summary, Units and the Resource Collection Rate graph all match.
- **At most 64 entries per player, the first 64** (154 of 560 lists have exactly 64, none more; a 1,551 s co-op game
  has its last entries at 556 s and 631 s). **CONFIRMED in client code:** the cap is applied when a record is stored.
  - The unit and upgrade append functions return without storing once the player's list holds 64 records.
  - The list is per player and shared by all event types. Each 40-byte record is
    `{u64 unit link, u64 upgrade link, u32, u32, u32 supply used Q12, u32 supply made Q12, u32 game time Q12, u32 sequence}`.
  - The game-wide sequence counter advances only on a stored record. A dropped record takes no number.
  - At end of game the lists are grouped into a per-event-type table, which the writer reads.
  - **What records an entry.** The engine's order and ability classes call the two append functions:

    | Event | Recorded by |
    |---|---|
    | Structure placed (construction starts) | `COrderBuild` / `COrderBuildItem` |
    | Unit training starts | `COrderTrain` |
    | Unit warped in | `CAbilWarpTrain`, when the warp-in starts |
    | Morph starts | `COrderMorph`; also reached from the trigger native `UnitCreate` |
    | Merged unit created | `COrderMerge` |
    | Magazine item starts | `COrderArmMagazine` |
    | Research starts | `COrderResearch` (the only upgrade source) |

    - **An entry marks the start, and a cancel deletes it (CONFIRMED in client code; corrected 2027-01-01, this page said "when it finishes" before).** The
      engine writes the record when it starts the order's timer, before the time runs. A cancel after that deletes the record: training, research,
      magazine items, morphs, construction sites and warp-ins (read from the cancel command to the delete, 2027-01-02). Halting a construction
      deletes nothing. A deleted record leaves a gap in the sequence numbers and frees one of the 64 places.
      - **Death deletes too.** If a unit dies while it is under construction, warping in or morphing, or a producer dies with training or
        research running, those records are deleted. A missing entry therefore does not prove a cancel.
      - **A merge keeps its entry.** It is recorded when the merged unit appears, before the merge time runs, and no path deletes it, also not if
        the unit is killed while merging.
      - **Nothing changes after the result.** Once a player has a victory, defeat or draw, the client neither adds nor deletes records of that player. What
        was in progress at a defeat keeps its entry, so an entry does not prove that the unit was finished.
      - A morph cancel takes effect in the next update of the unit. If the morph completes in that update, the entry stays.
      - In the standard data (build 97364) warp-ins and Archon merges cannot be cancelled (`Cancelable` 0), only killed.
    - **Not everything is recorded (CONFIRMED in client code).** A unit or upgrade needs its `ScoreResult` field set; units with the flag `NoScore` or
      `Missile` are left out. Nothing is stored then and no sequence number is used. A co-op game of December 2026 shows it: seven researches without
      `ScoreResult` and two turrets with `NoScore` have neither entry nor gap.
    - A queued order is recorded when it begins to run, not when it is given.
    - Measured independently by ipax77 with replays: 36 SCV entries lie 271 to 272 game loops before the birth of the SCV, which is its training time, and
      building starts and Zerg egg morphs match on the exact loop ([comparison](https://github.com/ipax77/Sc2Depot.NET/blob/main/docs/VOID_THRASHING.md)). The same game shows **Lost samples** (below): 33 SCVs
      trained, one entry left, and it fits the 33rd. Recomputed from the raw files: the 32 numbers missing in 0 to 121 fit the other 32 SCVs one to one, in
      order. The replay has no cancelled order, so the deletion on a cancel is not yet seen in data.
    - **No build order at all (CONFIRMED in client code):** the client sends none if attribute 999/4000 (Game Privacy) is `NoBO` and 999/3009
      (Game Mode) is `Priv`. Not seen in data: all of 864 sampled games have `Norm`.
    - Worker rows (Probe / SCV / Drone) are the ones that pass 32 in the corpus check below.
    - **Only orders of a player or an A.I. are recorded (CONFIRMED in client code, 2027-01-02).** The order must have the command flag `User` or `AI`. Orders issued by triggers have the
      flag `Script` instead, and `OrderSetFlag` cannot set the other two. Orders that the engine makes itself, such as automatic morphs, and structures that `UnitCreate` creates under construction have none
      of these flags and no entry.
- **Writer (CONFIRMED in client code).** For one event type it walks 16 per-player record lists and writes, per
  record `r`: `m_value = r[6] >> 12` (supply used), `m_time` = the game time scaled by the speed factor (section 6),
  pair low u16 = `min(r[7] >> 12, player max supply)` (supply made, so 200 at most), pair high u16 = `r[9]` (the
  game-wide sequence number above). At most 32 samples per row per call; it returns a resume cursor, and the
  end-of-game results are sent in chunks of 10 instances.
- **Lost samples: a resumed chunk replaces the first (CONFIRMED in client code).**
  - **Writer.** Each writer call pushes a *new* instance with the same key. That instance holds rows for all 16 players,
    filled from one shared cursor.
  - **Resume.** When a player has more than 32 records of one event type, the writer stops at 32. The chunk is sent
    to the client's Battle.net layer as its own end-of-game request. Only the final request carries the player
    results. The next writer call pushes a second instance with the same key, holding the samples from index 32 on.
  - **Replace.** The Battle.net layer inserts every request into one result map that it keeps across requests. Inserting
    a key that is already present frees that instance's rows and copies the new rows in. The final request flattens
    the map and sends each handle **once**.
  - **Result.**
    - The player who passed 32 keeps only the tail (samples 33 onward).
    - Players with 32 or fewer records of that type lose it entirely.
    - The player's build-order list ends 32 short.
    - The lost entries are not in the file, so no reader can recover them.
  - **Corpus check.** In 50 player lists in 39 of 390 summaries (2020–2026), the row of a usually-early unit starts
    at supply 33 or more. Such a unit is one whose median first sample, over at least 20 rows, is at supply 14 or below.
    47 of those 50 lists hold exactly 32 entries, which is the 64 cap minus 32. Example, a ranked PvP, slot 0:
    supply climbs from 14 to 25 with no Probe entry, and the only Probe samples (8) start at 3:44 at supply 51.
    No (handle, player) row anywhere has more than 32 samples.
- **Repeated handles in the file.** The client merges nothing when it reads a summary either. The decoder passes every
  instance through the same insert, so a later instance with the same handle replaces the earlier one (last wins)
  before the score-screen list is built (section 4).
  - **How the client sends a result (CONFIRMED in client code).** It sends the instances in messages of at most 10, and then always one more message with an empty instance
    list, which carries the player results and the game time. Battle.net stores one list per message (inferred), so an empty list closes a result:
    all 17,255 results in 17,379 summaries are lists of 10 and a rest; 17,211 are closed by an empty list, also when the count is a multiple of 10
    (1,773 files), and 44 lack it. The client does not treat the empty list specially when it reads a summary; it reads every list to the end.
  - Current summaries hold each handle once, because the client dedupes before sending: 0 repeats in the 390 summaries above and in 17,274 of
    17,278 more from November and December 2026.
  - **The other four hold the result twice.** More instance lists follow the empty one and start again from the first
    handle. Two second copies are complete (108 and 151 handles), two stop early (60 of 134, 70 of 151). None of the other files has anything after an
    empty list. Three are 2v2 games, one is 3v3.
    - The second copy is the same game, sent again after one more end-of-game pass. Each pass (CONFIRMED in client code) takes one more graph sample and
      then thins every player's graph to 32 samples by merging neighbours. The files show exactly that: in the three games with full graphs, every changed
      graph row lacks just the second sample time and has one more sample at the end. Repeated `EVENT` instances are identical.
    - Every client sends its own copy, once, when the result of its own player is final (CONFIRMED in client code). Which client sent the second copy, and why Battle.net
      kept both in these four games, is not known. The client has no code that cuts a copy short.
    - So a repeat is not always a continuation. Appending every instance gives a player up to 128 build-order entries instead of 64.
  - **Reading rule:** take the instance lists up to the first empty one, and join what repeats there in file order. In all nine test files this gives the
    full build order without duplicates. The last instance of a handle, as the client takes it, gives the same count in the doubled files but loses
    32 entries of a player in each file of 2012 and 2013.

    ![Instance lists of four files. In the 2012 file one instance continues the one before it. In the two files of 2026 an empty list is followed by the same handles again.](img/s2gs/repeats-layout.svg)

    ![Build-order entries of one player in four files: up to the empty list with chunks joined 64, 64, 64, 33; every instance appended 64, 128, 108, 59; last instance 32, 64, 64, 33.](img/s2gs/repeats-entries.svg)
  - **Era.** The five sc2reader fixtures (ggtracker/sc2reader@382b19359d9031ffbc1efe3cda211c8a91fabd09 `test_s2gs/`) and
    the summaries above:

    | File | `m_endTime` | Repeated EVENT handles | Samples hidden by last-wins |
    |---|---|---|---|
    | `summary.s2gs` | 2012-04-18 | 2 | 64 |
    | `s2gs1.s2gs` | 2012-07-22 | 1 | 32 |
    | `hots1.s2gs` | 2013-01-26 | 1 | 32 |
    | `hots2.s2gs` | 2013-01-31 | 1 | 32 |
    | `lotv.s2gs` | 2019-06-24 | 0 | 0 |
    | 390 summaries | 2020-06-24 – 2026-11-12 | 0 | 0 |

    - Every hidden count is a multiple of 32, the chunk cut.
    - The pipeline switched from keeping the chunks to sending each handle once between 2013-01-31 and 2019-06-24.
      No 2013–2019 summaries were available to narrow that window.
  - `s2gs1.s2gs` (issue #7) has `{999, 16777328}` twice, with 32 samples and then 1. This is the same chunk cut,
    kept unmerged. From reading its code, the 96921 client would show 1 entry for that unit (not yet checked
    in-game). `scripts/s2gs_summary.py --as-client` replaces in the same way; by default the tool joins them.
  - **The stored instances join back (measured on the five fixtures above).** All five repeated handles are `EVENT`
    stats. In each case the second instance is the first entry of the next instance list after the one that holds the
    first instance. Joined in file order, the order number (`m_maxValue >> 16`) rises strictly and `m_time` never
    falls. Every player list in these files then has 64 entries with 64 different order numbers (with last-wins the
    affected lists have 32). `s2gs_summary.py` joins them; the client does not.
- **Event keys:** `{999, 0x01000000 | unit catalog index}` and `{999, 0x02000000 | upgrade catalog index}`. Every
  EVENT definition in the corpus has one of these two prefixes (148,537 unit + 101,427 upgrade definitions over 352
  summaries).
- In the vs-A.I. game workers appear only in the A.I.'s list; lists of human co-op players have SCVs and Drones too.
- Build-order samples by game type: none in the 100 CN arcade summaries; 140 of 143 co-op (the three without are 5-10
  s games); present in the melee / vs-A.I. games.
- **Value keys with no definition:**
  - `999/83886080` (`0x05000000`): per player, catalog records of a player list as name ids (`m_value = 0x31000000 |
    id`, pair = product FourCC). The instance is in all 352 summaries, always with **no samples**; what fills the
    list is not known.
  - All the others are build-order event keys (prefix `0x01` / `0x02`) with no definition: 126 keys, 1,014 samples,
    every one with the supply / sequence pair, mostly in arcade summaries (`999/16782493`, `999/16782501` in about
    49). They are units / upgrades the map gives no score definition, so the file has no label for them.
    The client shows them all the same (CONFIRMED in client code, corrected 2027-01-01): the score screen takes name and icon from its unit and upgrade
    catalogs by the low bits of the handle and checks no definition. They are real entries with sequence numbers of their own, so a
    reader that skips them sees false gaps: 2,088 of 17,379 summaries have some, 98,923 of 3,485,500 entries.
- **External readers agree.** The `sc2reader` Python library (`GameSummary.load_player_stats`) and the
  sc2-arcade-watcher Rust depot crate both skip `83886080` without explaining it ("always bad"). Both read
  build-order keys >= 1,000,000 with supply cap = `m_maxValue & 0xFF`, order = `>> 16`, time = `(m_time >> 8) / 16`.
  sc2reader's comment ("up to the first 64 successful actions in the game") matches the 64-entry cap seen here.
  Neither names the key prefixes or rows 43 / 44 / 50 / 52.

## 2. Tool: `scripts/s2gs_summary.py`

```text
python scripts/s2gs_summary.py SRC [...] [--view summary|score|build|all] [--stats N] [--json]
                               [--cache DIR ...] [--no-default-caches] [--fetch] [--store DIR] [--region CN]
                               [--locale enUS,zhCN] [--maps FILE] [--gamedata DIR]
                               [--timeline OUT.csv] [--plot OUT.png] [--as-client] [--flag-repeats]
python scripts/s2gs_summary.py --history REC.bin [...] [--all-records] [--view ...] [--json] [--fetch]
```

Environment: `$SC2_GAME_DATA` (game data for score labels, same as `--gamedata`), `$SC2_CACHE_DIRS` (extra cache
directories, `os.pathsep`-separated), `$SC2_BNET_STORE` (fetch store, default `./bnet_store`), `$SC2_MAP_TITLES` (map
title table, default `./map_titles.json`). `--history` needs a profile-record decoder that is not part of this repository.

Bad input exits with a one-line error and rc 1 (a SRC that is neither a file, a handle nor a SHA; a file that is not a
summary; an unreadable record); an unknown `--view` and `--timeline` / `--plot` / `--flag-repeats`
with `--history` are usage errors.

- **SRC:** a `.s2gs` path, a summary Cache::Handle (80 hex chars), or a bare SHA-256 (with `--region`, default CN).
- **Views:**
  - `summary`: header, players and the N (`--stats`) largest named values; unnamed rows (e.g. the co-op FourCC rows)
    appear only in `score`.
  - `score`: every score-screen tab with its non-zero rows per player.
  - `build`: per player: `m:ss` (`m_time >> 12`), supply / cap (from `m_maxValue`), item, in build-order position, every entry.
    Map-defined items are marked `(custom)`, entries without a definition are listed by handle with `(no definition)`.
  - `all`: all three.
- **`--json`:** one object per file with every view plus the graph series.
- **`--timeline`:** the graph series as CSV (`file,stat,slot,time,value`).
- **`--plot`:** a PNG with one panel per graph stat (matplotlib; with several files the name gets an `_<i>` suffix).
  Set `MPLCONFIGDIR` to a writable directory when running in a sandbox.
- **`--as-client`:** reads as the client does instead of by rules 2 and 3 of "Reading a file": every list, and the last instance of a
  handle wins. Names still come from the file, so entries without a definition are listed by handle.
- **`--flag-repeats`:** lists statistic handles stored more than once, with the samples per slot of each stored instance and what was
  done with them (`--json`: `repeatedHandles` with `joined`, `reason`, `secondCopy`). A repeated `EVENT` handle is joined only if the order
  number rises strictly over the joined list of every slot; otherwise, and for other forms, the last instance is kept and a warning on
  stderr names the handle.
- **Resolving files:** the resolver (`Store` in `bnet_cache.py`) searches the `--cache` directories, the installed
  client's cache when present, and a local download store (client cache layout; `--store`). `bnet_cache.py find`
  searches the same places. Only with `--fetch` does it download missing summaries and string files, SHA-256
  verified, from the region's SC2 depot (hosts in [depot-cache.md](depot-cache.md) section 2.1). A host that fails to
  connect is skipped for the rest of the run. Single files: `python scripts/bnet_cache.py find|fetch HANDLE|SHA.USAGE`.
- **History (`--history REC.bin...`):** lists the games of decoded GameHistory records (type 1049), newest first, one
  line each: date, type (`gameFilterId`: 0 1V1, 1 2V2, 2 3V3, 3 4V4, 5 VS_AI, 6 CUSTOM, 12 ARCHON, 15 COOP, 250
  UNKNOWN), result, `pts` / `bonus` / `mmr` (when the record has them: ranked games, and vs-A.I. as `pts+0 bonus+0
  mmr N`), map title, and players (race / commander / result from the summary). It joins `Game.summary` to the
  `.s2gs` and falls back to the record alone, marked `(summary not local)`, unless `--fetch`. `--view score|build`
  prints those views under each game; `--json` gives one object per game. Records with no games are skipped, and so
  is a record whose games repeat an earlier record's (the same toon captured in several requests) unless
  `--all-records`. Decoded summaries are cached across runs, keyed by the file's SHA-256 and by the decoder
  (`--no-decode-cache` bypasses it). The pure-Python decoder takes about 0.3 s per summary; output is identical with
  and without the cache.
- **Score-value labels (`--gamedata DIR`):** a tagged row whose text is missing or repeats its tab title is labelled
  from the game data. A value row holding a FourCC (co-op rows 45-49) prints `<tag> <name>`. The root is
  `--gamedata`, else `$SC2_GAME_DATA`; it must contain `mods/liberty.sc2mod`. Heroes data is excluded because its
  tags could collide. Without a root, rows keep their raw text.
- **Map titles (`--maps`):** when the summary has no title (Blizzard melee maps), the PRIMARY `m_mapLink` entry
  `{m_id, m_version}` is looked up in the [`scripts/map_titles.py`](scripts/map_titles.py) table. Order:
  1. the exact version in the table (`mapSource` `table`);
  2. the summary's own slot below the title slot, string id 1 (`summary slot N`; section 3). INFERRED rule, but it
     equals the exact table title in 71 / 71 melee summaries that the table covers (72 melee summaries in all);
  3. the nearest table version (`table vN`; the header line says `title from vN`).
  On 252 CN history summaries with a 4,616-version table: 180 titles from the summary's title ref, 71 exact from the
  table, 1 from another version, 0 unknown. A missing or invalid `--maps` file prints a warning.
  Build the table with `python scripts/map_titles.py build <capture files> --fetch` and / or `--cache-dir <Battle.net
  cache dir>` (reads `.s2mh` files directly). A table built from a large cache mirror gave 4,616 map versions across
  CN / EU / KR / SG / US, 3,768 with a title, 2,386 also in zhCN. With it, 252 / 252 history summaries are titled.
- **Examples:**

```text
python scripts/s2gs_summary.py games/*.s2gs --stats 10
python scripts/s2gs_summary.py <summary handle> --fetch --view all --plot game.png
python scripts/s2gs_summary.py --history records/*_1049_*.bin --fetch
```

## 3. Open questions and findings

- **Co-op row labels:** done via `m_uniqueTag` (section 1); rows 43 / 44 named (below). Still unnamed (untagged): rows
  50 and 52 of `67108876` (row 51 = Units Trained duplicate). The `67108876` FourCCs are `CScoreValueCustom`
  `UniqueTag`s in `ScoreValueData.xml` (`liberty.sc2mod`), named by `ScoreValue/Name/<id>`. In one Abathur + Vorazun
  game the tags were `smJP` "Infested Killed", `scBC` / `scBS` (Abathur) and `scVC` / `scVS` (Vorazun).
- **Map titles for Blizzard maps:** resolve the map id from `m_mapLink` / the history through the map header (s2mh).
  An `s2mh` gives `m_bnet.m_handle {m_id, m_version}` and a title ref into its `s2ml`. `map_titles.py` builds the
  table and `s2gs_summary.py` reads it (section 2). Maps never seen stay untitled.
- **Which handles a summary carries** (252 CN summaries):
  - Present: `s2ml` string files (`m_workingSet.m_locales[].m_stringFileTable[]`, 30,130 handles + 5,190 zero slots)
    and `s2mv` visual files (`m_workingSet.m_visualFiles[]`, 2,658).
  - Absent: **no `s2mh`** (nor `s2ma` / `s2mi`) handle anywhere. The map is named only by the PRIMARY `m_mapLink`
    `{m_id, m_version}`, so the header must come from elsewhere.
  - The map header's own `s2ml` **is** in the summary: for every summary whose exact map version is in the title
    table (218 / 218), at least one summary `s2ml` SHA equals one of the header's. Header `s2ml` files are unique per
    map id (0 shared), so this confirms the id to header mapping by hash, not just by id.
  - Where it sits: co-op (143) at slot 10 in every locale, the same slot as `m_workingSet.m_name.m_fileIndex`. Melee
    ladder (56): the title ref points at slot 7, which is zero in all 13 locales, while the header's enUS `s2ml` is
    at enUS slot 6; its `<e id="1">` equals the header title in every case checked (differences were only `&apos;`
    escaping or a version missing from the table). INFERRED: for melee maps the title is recoverable from the summary
    alone (slot 6, id 1), but the slot 7 / 6 offset is not explained. 72 / 72 melee summaries have the title ref at
    slot 7 with a zero handle in all 13 locales, and slot 6 `<e id="1">` equals the table title in every one the table
    covers (71). The server writes the summary; the client has no writer of `m_workingSet`.
- **`m_tip` / `m_art`** (icon atlas cells via `m_workingSet.m_visualFiles`) are not rendered by the tool.
- **Rows 43 / 44 = Main Objective XP / Optional Objective XP (INFERRED pairing, strong).**
  - The co-op score panel layout binds exactly two values: `ScoreValueLink` `MissionXP` and `BonusObjectiveXP`. Both
    are untagged `CScoreValueCustom` entries in `ScoreValueData.xml`, named "Main Objective XP" / "Optional Objective
    XP" in the game strings.
  - Values over 143 co-op summaries, per human player: row 43 is 20000 on every win (274) and 0 on every loss / bail
    (12); row 44 is 2000 (258), 0 (10 wins + all losses) or partial (1000, 1333, 1340, shared by both players). That
    is a main-objective / optional-objective reward.
  - `s2gs_summary.py` labels them.
- **Rows 50 / 52 (`67108876`):** no other value row, sum or difference of two value rows equals them in every summary
  (352 summaries). Row 50: co-op, 139; row 52: 228 summaries; both vary freely. Their catalog names cannot be derived
  offline: the row id is the runtime score-catalog index (see "Event keys"), and that order is neither load order,
  `ScoreValueData.xml` file order nor alphabetical (checked against the 78 tagged rows).
- **The 64-entry build-order cap** and the sequence counter `r[9]` (section 1): both traced to where a record is
  stored. Still open:
  - when the server-side pipeline stopped keeping repeated handles (between 2013-01-31 and 2019-06-24);
  - a live check that a game with more than 32 of one unit in the first 64 entries loses the samples as described.

## 4. Client reader (96921)

How SC2 decodes a summary and how the score screen reads it.

**Decode.** The client decodes the roots in order with one versioned decoder: (1) 3508 `Summary::Data`; (2) 3297
definitions; (3) 3326 players; (4) 3324 instances x N. It keeps the players, the definitions and a hash table of
instances keyed by the two ids of the instance handle; a repeated handle replaces the earlier instance ("Repeated
handles", section 1). It flattens the instances into one list and sends a copy to the game side. It then builds the
visual-file table and a string-store request from `m_workingSet`. The live end-of-game path fills the same result map,
one end-of-game request per chunk ("Lost samples", section 1). Decode failures report one of four error
codes (3413, 3414, 3415, 3417).

**String refs.** A ref `{m_fileIndex, m_id}` is looked up as `{slot byte, u16 id}`. The string store requests each
locale's `s2ml` handles in order: it skips zero handles but still counts them, so the slot is the raw index into
`m_stringFileTable`. Strings are inserted per slot; an earlier-priority locale that already loaded a slot wins. There
is **no re-indexing**, so the client cannot resolve the melee title ref (slot 7, zero handle) either. The post-game UI
must take Blizzard map titles from elsewhere, most likely from its own map catalog or map info (hypothesis, consistent
with this).

Functions of the decoder, build 5.0.15.96921:

<!-- generated: functions:s2gs -->
| Prototype | Purpose |
|---|---|
| `int64_t GameSummary_Decode(GameSummaryContext * self, int32_t request_id, const BSNResultMapVector * data)` | Decodes the roots of a summary into a result map and passes a copy to the game side. |
| `void ResultMap_AppendDefinitions(ResultMap * self, const BSNResultMapVector * definitions)` | Appends the 240-byte definitions of one root. |
| `void ResultMap_AppendPlayers(ResultMap * self, const BSNResultMapVector * players)` | Appends the 56-byte players of one root. |
| `void ResultMap_InsertInstances(ResultMap * self, const BSNResultMapVector * instances)` | Inserts every instance of one root. |
| `void ResultMap_InsertInstance(ResultMap * self, const ResultInstance * instance)` | Inserts one instance by its handle; an instance with the same handle is replaced, not merged. |
| `void ResultMap_Flatten(ResultMap * self)` | Copies the instances from the hash table into the list, in table order. |
<!-- /generated: functions:s2gs -->

The decoded roots are held in one result map:

<!-- generated: struct:ResultMap -->
```c
struct ResultMap {                      // 96 bytes (0x60)
    /* +0x00 */ BSNResultMapVector players;      // 56-byte entries (root 3326): u32, then a tagged value; tag 0 = toon handle, 1 or 2 = one byte (unverified)
    /* +0x18 */ BSNResultMapVector instances;    // 32-byte entries {u32 key_a, u32 key_b, vector of rows}; each row is a vector of 16-byte samples
    /* +0x30 */ BSNResultMapVector definitions;  // 240-byte definition entries (root 3297)
    /* +0x48 */ BSNResultMapVector byKey;        // 48-byte buckets: hash FNV1a(key_b) ^ FNV1a(key_a) | 0x80000000, the 8-byte key, the instance. Same key replaces
};
```
<!-- /generated: struct:ResultMap -->

Each of the four members is a 24-byte vector `{data, count, capacity}`; `byKey` is the hash table's bucket array.

<!-- generated: struct:ResultInstance -->
```c
struct ResultInstance {                 // 32 bytes (0x20)
    /* +0x00 */ uint32_t         key_a;   // name space of the handle
    /* +0x04 */ uint32_t         key_b;   // id of the handle
    /* +0x08 */ BSNResultMapVector rows;  // one 24-byte vector of 16-byte samples per row
};
```
<!-- /generated: struct:ResultInstance -->

**Score-screen readers.** The score screen holds the players, instances and definitions as three vectors. Instances
are 32-byte elements matched on their second key (the catalog record key). Rows are indexed per player. Each row is a
vector of 16-byte `Battlenet::Result::Value` samples:

| Sample | Type | Meaning |
|---|---|---|
| `+0` | u32 | value (`m_value`) |
| `+4` | u8 | presence of the optional pair |
| `+5` / `+7` | u16 / u16 | optional pair |
| `+12` | i32 | `m_time` |

The game-side result holder (the object the score screen reads) copies the map's vectors at fixed offsets:

<!-- generated: struct:GameResultHolder -->
```c
struct GameResultHolder {               // 12216 bytes (0x2FB8)
    /* +0x0000 */ uint8_t          _pad_0[8];
    /* +0x0008 */ uint32_t         eventId;  // u32; a result map is taken only when its event id equals this value
    /* +0x000C */ uint8_t          _pad_C[12076];
    /* +0x2F38 */ uint32_t         flags;
    /* +0x2F3C */ uint8_t          _pad_2F3C[52];
    /* +0x2F70 */ BSNResultMapVector players;
    /* +0x2F88 */ BSNResultMapVector instances;
    /* +0x2FA0 */ BSNResultMapVector definitions;
};
```
<!-- /generated: struct:GameResultHolder -->

The layout is partial (build 96921): the object continues past the listed members.

- `flags` bits: `0x2` result map received, `0x4` profile records received, `0x800` all inputs arrived, `0x20000` reset.
- The count of `instances` is at offset 12176.
- The score screen reads a per-player row index from the 32-bit value at offset `60 + 104 * player`.

- A stat's value is the last sample of its instance; the leaderboard sorts `{player, last value}`.
- Build-order tiles: one per sample; value = `m_value`, time = `m_time >> 12`, plus the optional pair. Tiles are
  sorted by sequence number, then time, then value.
- Graphs: x = `m_time` raw (float), y = value; axis labels step 30.

**Time unit (CONFIRMED in client code).**
- Build-order EVENT samples show `m_time >> 12`, i.e. 4096 ticks per second of the `m_simulationTime` unit (section
  6), truncated to whole seconds.
- Graph samples are plotted unscaled: whole seconds in the unit of `m_simulationTime` (real seconds when the section
  6 speed gate is set, game seconds otherwise).
- The engine's game-time resolver uses the same 1/4096 factor.

## 5. Lobby to game link (`m_instanceHandle`)

Root 0 `m_instanceHandle` is `S2Master::InstanceHandle` (type 883 in the Battlenet_Client protocol), with fields
`{m_instanceId u32, m_serverLabel u32, m_serverEpoch s32}` in schema order. It names the **game-server instance**, not
the lobby advert. The advert handle `S2Master::AdvertHandle {m_serverLabel, m_serverEpoch, m_advertId}` comes from a
different server tier, and no part of it is copied into the summary. The other roots also hold no lobby id:
- `m_replayCacheHandle` and the results / stats handles are `Cache::Handle` content hashes.
- `m_seed` is a 4-byte blob.
- `m_roundList` holds `{m_winningTeamCode, m_playerHeroes}` per round.
- The working set and statistics are map / stat data.

The profile `GameHistoryRecord` holds the same instance handle and no advert handle (member order: label, epoch,
instanceId).

Where both handles meet (schema: types that reach both `AdvertHandle` and `InstanceHandle`):
- The matchmaking register response holds the advert handle, `m_gameLocation.m_instanceId` and the instance handle.
- `S2GameDefines::EOGSurveyChoice::SurveySummary` (and `EOGSurveyQuestionResponse`) holds both, but the client
  sends it.
- `S2Master::AdvertInviteNotify` (`m_inviterToon`, `m_inviterProfile`, `m_instanceHandle`, `m_advertData`,
  `m_mapLink`) and `AdvertInviteRescindNotify` carry the instance handle to an **invited** player.

For custom games, the advert join / post responses hold `m_gameLocation {m_addressPort, m_instanceId,
m_maxClientReconnectTime}`. The game connection's `S2Game::ConnectResponse` `handles` and `ServerInformationNotify`
hold the full instance handle. INFERRED (schema-only): an **uninvited** observer learns none of these, since
`LobbyPreviewResponseData` is `{m_error, m_preview {m_slots, m_hostSlotIndex}}`. An invited player gets the instance
handle from `AdvertInviteNotify`, so the lobby to instance map is readable before joining when invited.

CONFIRMED on CN (one live vs-A.I. game, 2026-11): the instance handle in the match register response, in
`ConnectResponse.handles` and in the summary's `m_instanceHandle` were identical. The custom lobbies
seen in that session were not played to a summary, so "the instance id from the join / post reply equals the
summary's" is INFERRED for custom games.

## 6. Game length and end time (`m_simulationTime`, `m_endTime`; 96921)

The client computes `m_simulationTime` and sends it in `S2Game::EOGResults` (method 14). The server stamps
`m_endTime`: EOGResults has no end-time field.

**Producer chain (CONFIRMED in client code).**
- At game end the client snapshots the game clock into the results block. The source is the game clock (in **1/4096
  game seconds**, Q12), unless a map called `SetScoreTimer`; then the source is that Galaxy timer.
- The end-of-game request (engine request type 6) carries `m_simulationTime = scale(t) >> 12`, where `scale`
  depends on the gate below.
- When **`CGameUI.DisplayScaledTime`** is set, `scale(t) = (t << 12) / speedFactorQ12(speed)`. Otherwise `t` is
  unchanged.
- Speed factors (Q12): Slower 2457 (0.6), Slow 3276 (0.8), Normal 4096, Fast 4915 (1.2), **Faster 5734 (1.4)**.
- Build-order (Q12) and graph (`>> 12`) sample times go through the same scaler.

**Meaning.**
- `m_simulationTime` = elapsed game clock, truncated to whole seconds.
  - The clock counts simulation time from the game's first loop, so it excludes loading. It is not wall-clock.
  - It does not advance while the game is paused (INFERRED: it is the sim clock).
- With the gate set, it is **real seconds at the game's speed** (game seconds / 1.4 at Faster). With the gate clear,
  it is **game seconds** (16 loops per game second).
- **The gate is the game-data field `CGameUI.DisplayScaledTime`.**
  - It is a catalog field (data offset `0x498` in the `CGameUI` record; `DisplayTimeInSeconds` is at `0x49C`), filled
    from XML by the generic catalog loader.
  - Game data: `<DisplayScaledTime value="1"/>` appears only in `GameUIData.xml` of `voidmulti.sc2mod` and the
    `balancemulti*` mods. A map or mod can override it in its own `GameUIData`.
- **Which games set it (INFERRED from dependencies, 352 summaries).** VoidMulti is mod id 55 on CN (185978 EU,
  100679 KR, 264916 US); BalanceMulti 195676 EU, 110825 KR.
  - Melee / ladder: 90 of 106 depend on VoidMulti. That matches the ranked PvP and vs-A.I. evidence below.
  - Arcade: 14 of 103. The other arcade maps run in game seconds unless their own data sets the flag, which fits the
    unsteady arcade offsets below.
  - Co-op: 0 of 143 depend on VoidMulti or BalanceMulti, so co-op `m_simulationTime` is **game seconds** (unless
    `AlliedCommanders` or a commander mod sets the flag; `alliedcommanders.sc2mod` does not).
  - Evidence that ladder / melee games set it: the ranked PvP's build order (Pylon 0:17 @ 14, Cybernetics Core 1:25)
    has real-time-clock values.
  - The vs-A.I. timing (42 against 55.2 s of in-game wall time) does **not** decide it: either reading leaves 13 s or
    25 s unexplained (below). Its VoidMulti dependency (55) does.
- A map's `SetScoreTimer` replaces the source entirely (in that timer's units).
- Graph samples use the same clock and scaler, so the last one lies at or just before `m_simulationTime` (section 1).

**`m_endTime` (live, CN, the vs-A.I. game of sections 1 and 5).**
- The last EOGResults left the client at wall 1794093288.29 s. `PersistentStatsSaved` arrived at 289.92 and `GameOver`
  at 290.00.
- `m_endTime` = 1794093289, the server's time at the game's end. It is not when the history record was written.
- History `Game.3` equals `m_endTime`.
- The same game: the in-game phase began at 233.09, `m_simulationTime` was 42 at Faster.
  - With the gate set, 42 real seconds, leaving about 13 s unsimulated: the menu or surrender pause, or the start
    delay.
  - With the gate clear, 30 real seconds, which would need about 25 s unsimulated.
  - The turn stream cannot tell: turns flow through loading.

**Arcade check (six US arcade customs).**
- Each game's last open-list preview equals its summary players.
- Neither unit gives a steady offset between the computed start and the moment the lobby left the open list:

| Reading | Offsets (s) |
|---|---|
| real seconds: `m_endTime - m_simulationTime - leftList` | +15, +3, -10, +59, -52, -255 |
| game seconds: `m_endTime - m_simulationTime / 1.4 - leftList` | +120, +256, +373, +242, +9, +12 |

- Five of the six are map 208271 or similar arcade maps.
- INFERRED: a map-owned `SetScoreTimer` or a changed game speed explains this better than one gate value. The gate is
  per map (VoidMulti dependency or the map's own `CGameUI.DisplayScaledTime`), so the unit can differ between arcade
  maps. Classifying these six games needs their summaries' `m_mapLink`.
- **For arcade maps, `m_simulationTime` is not a usable start-time source.**

**No start time or load duration** in the summary or in EOGResults. Start is about `m_endTime - m_simulationTime`
(gate set) or `- m_simulationTime / speed factor` (gate clear), minus any pauses.

## 7. What the summary records about the hosted map and lobby

Schema (96921): `S2Game::Summary::Data` (typeId 3508 in the Battlenet_Client protocol, 9725 in the Battlenet protocol).
- `m_mapLink`: `S2Map::Link`.
- `m_definitionList`: `Attribute::Definition[]`.
- `m_workingSet`: `Attribute::WorkingSet`. The same type is `S2Map::BnetHeader.m_workingSet` (the map version's header),
  `S2GameDefines::LoadingPhaseInfo.m_finalWorkingSet` and `S2Game::EncodedGameDataHeader.m_workingSet`.

Evidence: one live CN session and its vs-A.I. summary; 101 CN depot summaries (100 arcade, 1 co-op); one US public
1v1 summary (Direct Strike 208271 v2.96, variant 4).

### 7.1 Map link (`m_mapLink`)

- **Order.** DEPENDENCY entries first, then PRIMARY last (103 / 103). OPTIONAL extension mods sit among the
  dependencies (CN game: dep 1, 1025, 3093, 1062, **OPTIONAL 55**, dep 1537, PRIMARY 4658).
  - Blizzard core mods are included (ids 1, 2, 10, 20, ... with `m_version` = major << 16 | minor, e.g. 65570 = 1.34).
  - INFERRED: the list is the full resolved dependency tree of the hosted version in post-order.
- **Built by the host client at lobby creation (live, CONFIRMED).**
  - The CN host's `S2Master::AdvertPostRequest` sends `m_mapLink` with all DEPENDENCY entries and versions, plus
    `m_shortLink` = the same link without them. The short link drops type 2 entries and walks the rest in reverse.
    Example: `{PRIMARY 8953 v65555}`.
  - The post response and a joiner's `AdvertJoinResponse` `gameData.m_mapLink` echo the host's full link unchanged.
- **Joins, start and summary.**
  - A joining client receives the host's resolved link; it does not resolve its own.
  - The game connection's `ConnectResponse.mapLink` equals the summary's link exactly (live, normalised).
  - Not observed: whether anything re-resolves versions between lobby creation and launch.
- **History.** `GameHistoryRecord.m_mapLink` (`Game.2`) equals the summary's link (100 / 100).
  - The profile "recently played" list is different: it drops DEPENDENCY entries and stores the rest as OPTIONAL.

### 7.2 Variant

- Only `m_mapLink.m_variantIndex` (the lobby's variant index). The summary has no variant category, mode or name;
  those are in the map version's header (`BnetHeader` VariantInfo).
- The active per-slot team attribute (one of 2001-2024, chosen through attribute 2000 Teams) is the only indirect
  trace of the variant's team layout.
- Presence `S2GameInfo` (0x60001) is set by the server, not the client.
  - INFERRED: a host showing a variant index different from the list row and the other members could be a lobby
    created on one variant and changed with `S2Game::VariantChangeRequest` (m20), with the host's presence not
    refreshed. Not traced.

### 7.3 Attributes (`m_definitionList` + `m_workingSet.m_instances`)

**Equals the lobby's final attribute state (live, CONFIRMED).** The CN game's `ConnectResponse.workingSet` and the
summary have:
- the same 86 instances in the same order with the same values;
- the same name, description, `m_bigMap`, `m_visualFiles` and `m_specialScope`.

Two differences:
- per-slot values are `m_baked` in the summary (Race slot 0 Random is baked);
- `m_locales` is the client's single locale in the connection but all 13 locales in the summary.

Definitions:
- each definition has `m_table` (codes with display string refs), `m_parents`, `m_arbitration` (`FCFS` for Team /
  Color), `m_visibility`, `m_access`, `m_flags`, `m_defaults` and `m_sortOrder`;
- names resolve through the summary's own `s2ml` files.

| Id (ns 999) | Name (enUS) | Scope | Values seen |
|---|---|---|---|
| 500 | Controller | slot | `Humn` User, `Clsd` Closed (table also has `Open`, ...) |
| 1000 | Rules | game | `Dflt` |
| 1001 | Premade Game | game | `yes` / `no` |
| 2000 | Teams | game | `t2` 2 Teams, ... (selects which team attribute applies) |
| 2001-2024 | Team | slot | `T1`...`T8`, one attribute per team layout |
| 3000 | Game Speed | game | `Fasr` ... (= `m_mapLink.m_speed`) |
| 3001 / 3002 / 3003 | Race / Color / Handicap | slot | `RAND` `Zerg` ..., `tc01`..., `100` |
| 3004 / 3100-3207 | Difficulty / AI Build | slot | A.I. settings |
| 3006 | Lobby Delay | game | the start countdown |
| 3007 | Participant Role | slot | `Part` Participant |
| 3008 | Observer Type | slot | `Obs` Spectator, ... |
| 3009 | Game Mode | game | `Priv` / `Pub` / `Amm` |
| 3011 / 3012 | Player Logo Index / Tandem Leader Slot | slot | |
| 3013-3016, 3019, 3020, 5000-5300 | co-op commander, level, mastery, prestige, Brutal+ | slot | |
| 3015 | Game Duration | game | `0` Infinite |
| 4000 | Game Privacy | game | `Norm` Normal (the replay / stats privacy setting) |
| 4005 | Ready | slot | |

- **Not in the summary:**
  - matchmaking queue id, ranked flag, lobby title and host name;
  - party grouping beyond team attributes;
  - a melee / arcade flag (history `Game.8` `gameFilterId` has the type).
- `m_specialScope` (US `SLOT1`, CN vs-A.I. `NONE` 22) is the working set's special-scope slot (meaning INFERRED).
- **Map-owned namespaces.**
  - A custom namespace (US 246347, CN 187237 / 187293 / 187071 ...) is never the map id or a dependency id.
  - It is constant per map across all its versions (5 maps, up to 12 versions each).
  - It is unique to that map.
  - **Definitions are identical for every game of the same map version** (16 versions with 2 or more games, 91
    games). So the definitions are content of the version's header.
  - INFERRED: the namespace is assigned to the map document at publish.

### 7.4 Handles

- `m_replayCacheHandle` and `m_resultsCacheHandle`: null in all 103 summaries.
- `m_workingSet.m_visualFiles`: `s2mv` handles; `m_locales`: `s2ml` handles. Both are the version header's files
  (equal to the connection's).
- **No `s2ma` / `s2mh` handle** in the summary. The archive and header handles are carried by the game-start message
  (`StartRequest.m_mapCacheHandles`, `m_headerCacheHandles` in the replay battle lobby,
  [battlelobby-schema.md](battlelobby-schema.md)), not by the summary.
- The `m_visualFiles` list (and the definitions) is a content-derived key that INFERRED-equals the header's working
  set, if an exact version key is needed.
