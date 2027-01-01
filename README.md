# SC2 File Format Documentation

File format specifications for files stored inside StarCraft II archives (SC2Map, SC2Mod, SC2Campaign, SC2Replay), plus the archive system, content delivery and depot cache, local APIs and IPC, Galaxy and UI layout references, engine behaviour notes for map makers, and reference scripts.

A partial research publication: findings from reverse engineering of the SC2 client, edited for portability (tooling-specific details such as addresses and internal symbol names are removed). Coverage is selective and grows with interest and available time; no support or release schedule is implied.

> Source: sc2-ida-mcp-setup @ `ec87fcf6173ce3d98cadc39efaf8d9a89e1824c0` (private), commit 2593 of 2027-01-01

---

## Disclaimer

This information is shared discreetly and in good faith with the StarCraft II modding community.

- **Intended use:** These specs exist to help developers build and improve third-party community tools — map editors, parsers, asset extractors, and other modding utilities. They are not intended to facilitate cheating, piracy, or circumvention of game protections.
- **Credit:** Redistributing or adapting this documentation follows the attribution terms of its [license](#license). If you write your own tool informed by these specs, an acknowledgment is appreciated.
- **Future updates:** More information may be shared in the future depending on demand and my own interests; see the [Roadmap](#roadmap).

— Talv

---

## Archive & Content Delivery

| File | Covers |
|------|--------|
| [archive-system.md](archive-system.md) | SC2 archive system: archive types (SC2Map/SC2Mod/SC2Campaign/SC2Replay/SC2Archive), **27-slot sub-archive structure** with numbered variants (`<stem>_%03u`), dependency ordering and load pipeline, `-testmod` / `extramods`, **archive priority** (`100*(db_slot+1) + 10*subtype + tier`), file resolution, lookup cache, locale flags, key paths, file-handle slots, VFS path helper catalog and path types |
| [mpq-format.md](mpq-format.md) | MPQ archive format as used by SC2: header (magic `0x1A51504D`, versions 0–3+, user-data block), hash and block tables, client behaviour worth noting, archive handle (header-mirror fields), MPQ vs directory mode, archive enumeration |
| [ngdp-casc.md](ngdp-casc.md) | NGDP/CASC content delivery: **`.build.info`** schema, build-config manifest keys, CDN config, fixed vs replay build hashes, download-state machine, streaming modes, CDN URL arguments, ranged streaming fetch, on-disk `.idx`, trace/error-report formats, the **required local file set** (offline gate), the **client local store read side and validation** (bucket rule, unchecked local header, reconstruction-header check, `.idx` bind checks, config / ENCODING / BLTE hash checks) |
| [casc-config.md](casc-config.md) | CASC config files (build, CDN, patch): plain-text grammar and token census, the **5 build-config fields** read by the game's NGDP code, the full key set of the TACT reader, CDN config archive lists, patch-config keys, function catalog and in-memory config types, real-file census |
| [encoding-table.md](encoding-table.md) | CASC ENCODING table: **CKey → EKey / ESpec** map, page and entry layout, lookup rules, key widths, the handler layer (query and read / write states), function catalog and in-memory types, real-file verification (builds 98745, 94137, 89720) |
| [blte.md](blte.md) | BLTE encoded-file container: chunk table, per-chunk stored / compressed / encrypted modes, chunk ciphers (Salsa20, RC4-drop768) and the key-service and keyring chain (no key values), codec objects, streaming decode, function catalog and in-memory decoder / encoder types |
| [casc-local-store.md](casc-local-store.md) | Local CASC store byte formats (`SC2Data\data`): `data.NNN` segments, the **30-byte local header** (+0x16 lookup3 hash, +0x1A fold with its table), the 16 segment-start reconstruction headers, `.idx` bucket files (**bucket rule**, header, 18 B records, journal slots, generations), `shmem`; an all-entries header census of a client-built store |
| [depot-cache.md](depot-cache.md) | Battle.net depot cache: cache handles and on-disk naming, depot URL construction, `index`, `s2sites`, `ZpmC`, `.unlk` / `ldpt` / `s2ql` resolution, map image request triggers |
| [mndx-root.md](mndx-root.md) | MNDX root (the SC2 / Heroes CASC root manifest): header, MAR table, 24 B records (package index, **6-bit download tier**, last-in-group), groups, nested packages, game path normalization (260 B truncation, one trailing separator), package-list order, function catalog and in-memory root / iterator types, measured counts |
| [mar-database.md](mar-database.md) | MAR name databases: **marisa-trie 0.2 `LoudsTrie` serializations with a `MAR\0` header** (verified with the stock library), stream grammar, marisa / CascLib name crosswalk, exact lookup and reversed next-trie matching, rank / select, rules for building a MAR, function catalog and in-memory database / searcher types |
| [mndx-evidence.md](mndx-evidence.md) | Historic test matrix: every MNDX root found (388: SC2 root builds 38215–98745, Heroes 39153–89754), checked by an independent reader, a sample by the spec-only readers and stock marisa-trie; links to copies of roots the CDN no longer serves |
| [data/include-coverage-layouts-96921.json](data/include-coverage-layouts-96921.json) | Fixed-size on-disk record layouts of the MNDX root, ENCODING, BLTE and local store formats, MPQ archives, versioned containers and some terrain file headers (build 96921): struct names, field offsets, sizes and kinds |

## Product & Dependency

| File | Covers |
|------|--------|
| [product-system.md](product-system.md) | Product configuration: **25 file extensions**, expansion eras (Liberty/Swarm/Void), **mod descriptor table** and records, expansion base mods, extra mod list, locale dependencies, campaign base maps, multi-mod chain, race FourCCs, CVar defaults (SC2 vs HotS), version info, single-player cheat codes |

## Binary Formats

| File | Covers |
|------|--------|
| [document-header.md](document-header.md) | DocumentHeader binary format: versioned layout (v0–v8), header / dependency / locale records, build ID sub-format (3 encodings), locale resolution priority, error codes |
| [mapinfo.md](mapinfo.md) | MapInfo binary format: magic `0x4D617049`, versions 0–39 with **34 version steps** from v5 on, core fields, **player entry (432 B)** and **team entry (96 B)** field maps, variant block, lighting/camera block, integrity hash, full stream format, community corrections |
| [version-file.md](version-file.md) | `.version` binary format: magic `0x73656463` ("cdes"), 3 format versions, asset-type FourCCs, record layout, serialization order |
| [s2gs.md](s2gs.md) | Game summary (`.s2gs`) format: match summary, players, score screen, build order, graphs |
| [dds-lvl0-mips.md](dds-lvl0-mips.md) | DDS mip-level-0 handling for SC2 texture assets |
| [texture-resolution.md](texture-resolution.md) | Which file a texture path resolves to, what happens when it is missing, material layers in the shaders |
| [splat-rendering.md](splat-rendering.md) | What shapes a splat or projector decal, when the engine drops splat attenuation, fault finding |
| [shader-cache-bin.md](shader-cache-bin.md) | Shader cache files (`userCache.bin` / `baselineCache.bin` / `deltaCache.bin`): header, entries, validation |

## Terrain Binary Formats

| File | Covers |
|------|--------|
| [t3heightmap.md](t3heightmap.md) | t3HeightMap: magic `"HMAP"`, v101, header (32 B) / cell (6 B), dequantization, community corrections |
| [t3water.md](t3water.md) | t3Water: magic `"WATR"`, **7 versions** (v104–v110), water body / water state / entry layouts, version matrix |
| [t3fluffdoodad.md](t3fluffdoodad.md) | t3FluffDoodad: magic `"DLFT"`, 3 version paths, entries of 8 B (v102) or 9 B (v103) in the file |
| [t3hardtile.md](t3hardtile.md) | t3HardTile: magic `"HRDT"`, v102, group→tile hierarchy (tile 58 B in the file), scale and normal validation |
| [t3cellflags.md](t3cellflags.md) | t3CellFlags: magic `"LFCT"`, two layouts (index list up to v100 / byte grid v101–v102), 24 B header |
| [t3vertcol.md](t3vertcol.md) | t3VertCol: magic `"VTCL"`, v103/v104, header and entry layouts, how an entry is matched with a terrain patch |
| [t3texturemasks.md](t3texturemasks.md) | t3TextureMasks: magic `"MASK"`, 64 B header, tiled nibble-packed vs raw 16-bit, 8 blend layers, GPU pixel modes, writer |
| [t3syncheightmap.md](t3syncheightmap.md) | t3SyncHeightMap: compact uint16 grid (257×257) for the deterministic simulation |
| [t3synccliff.md](t3synccliff.md) | t3SyncCliffLevel: cliff level per cell in quarter levels, 16-plane bitmask, fallback derivation from the sync heightmap |
| [t3synctextureinfo.md](t3synctextureinfo.md) | t3SyncTextureInfo: magic `"RTXT"`, up to 64 texture names, texture-set indexed cell grid |
| [painted-pathing-layer.md](painted-pathing-layer.md) | PaintedPathingLayer: 512×512 pathing paint mask, paint value → mask layer |
| [painted-creep-layer.md](painted-creep-layer.md) | PaintedCreepLayer: 512×512 creep paint mask |

## Structured / XML Formats

| File | Covers |
|------|--------|
| [t3terrain-xml.md](t3terrain-xml.md) | t3Terrain.xml: element schema, height-map descriptor, texture sets and textures, ramps, cliff sets and doodads, writer order, version gates |
| [document-info.md](document-info.md) | DocumentInfo XML: `<DocInfo>` schema (ModType, Icon, Dependencies, Screenshots, Preload, PatchNotes, Tutorial), loading with MapInfo, tile→world coordinates |
| [component-list.md](component-list.md) | ComponentList.SC2Components XML: component manifest, **15 ComponentType FourCCs**, tag variants, entry fields, write filter |

## Text Formats

| File | Covers |
|------|--------|
| [preload-xml.md](preload-xml.md) | Preload.xml: `<Asset path= Type=/>` raw files and `<Unit/Sound/Actor/Terrain/User id=/>` catalog references |
| [preload-asset-db.md](preload-asset-db.md) | PreloadAssetDB.txt: `[Section]` / `id=` / `key=val,val` format, 3 section types, asset reference keys, `##id##` templates |

## Terrain Runtime & Engine

| File | Covers |
|------|--------|
| [terrain-loading-pipeline.md](terrain-loading-pipeline.md) | Terrain load sequence: **7-file load order**, CPU vs GPU texture-mask path, terrain vertex (40 B) and dequantization, error handling, editor writer |
| [terrain-runtime-api.md](terrain-runtime-api.md) | Terrain queries: height sampling, raycast (DDA + Möller–Trumbore), coordinate conversion, cliff levels, height brush, terrain regions |
| [render-sim-pipeline.md](render-sim-pipeline.md) | Per-frame pipeline: **20-stage scene/render order**, GFX error codes, visual scene/render/post-render phases, device reset and fog-of-war smoothing; presentation timing is linked separately |
| [graphics-safety-check.md](graphics-safety-check.md) | Graphics quality validation: **13 presets** with CPU/GPU/VRAM requirements, GPU tier → texture quality, VRAM thresholds |
| [telemetry.md](telemetry.md) | Client telemetry: context and metric-slot layout, metric ids and producers, timed sections, FPS windows and PerfNotifier reports, memory-statistics record, the Battle.net SDK `poll` / `file` request routes |

## Engine Variables

| File | Covers |
|------|--------|
| [cvariable-list.md](cvariable-list.md) | Client CVars by category: name, type, default, scope and meaning |

## Network / BSN Codec

| File | Covers |
|------|--------|
| [bsn-bytecode-grammar.md](bsn-bytecode-grammar.md) | BSN bytecode format (bsnc 2.2.13): blob layout, header, **16 type-tag kinds**, per-type descriptor formats, CodeInfo table, grammar summary |
| [bsn-codeinfo-types.md](bsn-codeinfo-types.md) | BSN CodeInfo type system: field catalog, per-type decoder behaviour, bit-stream reading (MSB-first, byte alignment, return codes) |
| [bsn-versioned.md](bsn-versioned.md) | Versioned codec used by depot files (s2mh / s2mi / s2gs / s2qh) |
| [battlelobby-schema.md](battlelobby-schema.md) | `replay.server.battlelobby` typings and per-build JSON schemas |

## Local APIs & IPC

| File | Covers |
|------|--------|
| [launcher-ipc.md](launcher-ipc.md) | Battle.net launcher shared-memory IPC: 64 KB mapping, header, state machine, LaunchMode, full payload layout, dispatch flags, capability block, run-request keys |
| [game-editor-ipc.md](game-editor-ipc.md) | Game↔Editor shared-memory channel: mapping names and handshake, wire format, command table, map-launch command line (`-run`, `-reloadcheck`) |
| [clientapi-http-server.md](clientapi-http-server.md) | `-clientapi` local HTTP server: `/game` JSON schema, `/ui` screen names, binding, SC2API contrast |

## Galaxy & UI

| File | Covers |
|------|--------|
| [galaxy-native-catalog.md](galaxy-native-catalog.md) | Galaxy native functions: count, type-signature alphabet, arity/return distributions, categories |
| [gamedata-schema.md](gamedata-schema.md) | Game data (`GameData/*.xml`): how to read the schema of all catalog classes, rules of the XML, what is confirmed |
| [gamedata-check.md](gamedata-check.md) | Checking the game data of a map or mod: use, kinds of findings, false alarms measured on the game's own data, comparison with the XSD |
| [ui-text-tags.md](ui-text-tags.md) | Inline text markup (`<c>`, `<s>`, `<d/>`, `<img/>`, `<n/>`, `<k/>`, `<lang>` …): attributes, evaluation, behaviour ledger |
| [ui-animation-layer.md](ui-animation-layer.md) | SC2Layout `<Animation>` / `<StateGroup>`: elements, controllers, keys, events, state conditions and actions |
| [ui-desc-tree-architecture.md](ui-desc-tree-architecture.md) | DescTree: layout path resolution, templates, overrides |
| [ui-frame-class-catalog.md](ui-frame-class-catalog.md) | Frame classes: registration groups, inheritance, properties and value types, `descType` usage |
| [ui-frame-type-catalog.md](ui-frame-type-catalog.md) | Layout frame type names and child-frame slots |

## Core Data Structures

| File | Covers |
|------|--------|
| [sso-string.md](sso-string.md) | SSOString container: 3 size variants (8/32/260 B inline), `size_x4` / `cap_flags` / data layout, inline vs heap, capacity rules, the common header type, path strings |

## Modding Evidence

| File | Covers |
|------|--------|
| [sim-timing-evidence.md](sim-timing-evidence.md) | 19 claim cards on missile stepping, `Wait` and periodic timers, weapon periods, time scale, missile collision, ground movement and pathing (measured on S2C 5.0.15.96921) |

## Engine Overview

| File | Covers |
|------|--------|
| [engine-overview.md](engine-overview.md) | Engine domains (subsystems), how functions were assigned to them and the measured precision, the dependency graph, and the start-up / per-map load / frame / shutdown order |
| [frame-and-clocks.md](frame-and-clocks.md) | Frame order and guards, gameplay and display clocks, pause/replay/listen stepping, input modes and queue-service order |
| [pathing-and-avoidance.md](pathing-and-avoidance.md) | Ground movement per game loop, path search, pushing and separation, what no-fly zones do, trigger functions |
| [log-files.md](log-files.md) | Which log file holds which messages, the variables that switch them, files for trigger debug output |
| [rendering-and-presentation.md](rendering-and-presentation.md) | Render gates, interpolation, present/FPS ring, throttling, slow-operation window and movie-frame rounding |
| [loading-and-shutdown.md](loading-and-shutdown.md) | Match end versus next-map reset and process quit, numeric states, nested loading pumps and traced cleanup lifetimes |
| [include/sc2/frame.hpp](include/sc2/frame.hpp) | Generated frame lanes, guarded phases and fixed-point clock constants as C++17 data (MIT) |
| [include/sc2/lifecycle.hpp](include/sc2/lifecycle.hpp) | The lifecycle tables as `constexpr` C++17 data, ordering guarantees as `static_assert`s (MIT) |
| [binary-map.md](binary-map.md) | What the client executable consists of: sections, entropy, share per subsystem, built-in libraries with the kind of evidence, and what is still unknown |
| [include/sc2/](include/sc2/) | Reference type layouts, one header per domain plus `base.h` and the umbrella `sc2.h`; every size and offset `static_assert`-ed (MIT). The function prototypes in them are documentation: they name functions inside the game client and cannot be called |
| [data/domain-graph-96921.json](data/domain-graph-96921.json) | Domain-to-domain call counts and label precision |

## C++ Readers

Header-only C++20 readers for the binary map files, generated from the same facts as the pages: no dependencies, no exceptions, every read bounds-checked. They return the raw
file content; what the client does with it afterwards is described on the pages. MIT-licensed.

```cpp
#include <sc2/format/t3_height_map.hpp>
auto map = sc2::format::read<sc2::format::T3HeightMap>(bytes);  // std::span<const std::byte>
if (!map) report(map.err().code, map.err().offset, map.err().field);
```

| File | Reads | Checked on real files |
|------|-------|-----------------------|
| [map_info.hpp](include/sc2/format/map_info.hpp) | [MapInfo](mapinfo.md) v4–v39 | v32, v34, v39 |
| [document_header.hpp](include/sc2/format/document_header.hpp) | [DocumentHeader](document-header.md) v0–v8 | v8 |
| [version_file.hpp](include/sc2/format/version_file.hpp) | [`.version`](version-file.md) v0–v2 | v0, v1, v2 |
| [t3_height_map.hpp](include/sc2/format/t3_height_map.hpp) | [t3HeightMap](t3heightmap.md) v101 | v101 |
| [t3_vert_col.hpp](include/sc2/format/t3_vert_col.hpp) | [t3VertCol](t3vertcol.md) v103–v104 | v104 |
| [t3_cell_flags.hpp](include/sc2/format/t3_cell_flags.hpp) | [t3CellFlags](t3cellflags.md) up to v102 | v101, v102 |
| [t3_hard_tile.hpp](include/sc2/format/t3_hard_tile.hpp) | [t3HardTile](t3hardtile.md) v102 | v102 |
| [t3_fluff_doodad.hpp](include/sc2/format/t3_fluff_doodad.hpp) | [t3FluffDoodad](t3fluffdoodad.md) v101–v103 | v103 |
| [t3_texture_masks.hpp](include/sc2/format/t3_texture_masks.hpp) | [t3TextureMasks](t3texturemasks.md) up to v102 | v102 |
| [t3_water.hpp](include/sc2/format/t3_water.hpp) | [t3Water](t3water.md) v104–v110 | v110 |
| [painted_layer.hpp](include/sc2/format/painted_layer.hpp) | [PaintedPathingLayer](painted-pathing-layer.md), [PaintedCreepLayer](painted-creep-layer.md) | pathing only |
| [t3_sync_height_map.hpp](include/sc2/format/t3_sync_height_map.hpp), [t3_sync_cliff_level.hpp](include/sc2/format/t3_sync_cliff_level.hpp), [t3_sync_texture_info.hpp](include/sc2/format/t3_sync_texture_info.hpp) | [t3SyncHeightMap](t3syncheightmap.md), [t3SyncCliffLevel](t3synccliff.md), [t3SyncTextureInfo](t3synctextureinfo.md) | none available |
| [shader_cache.hpp](include/sc2/format/shader_cache.hpp) | [shader caches](shader-cache-bin.md) format 8 | one `userCache.bin` |
| [helpers.hpp](include/sc2/format/helpers.hpp) | MapInfo integrity value, DocumentHeader dependency texts | 40 maps, 67 texts |
| [source.hpp](include/sc2/source.hpp) | finds a component file by path (upper and lower case alike) in a map saved as a folder, or in any other source with the same two functions | 2 maps |

Versions that no real file covers follow the client's reader only.

### Battle.net files

Readers for the files that Battle.net stores for games, maps and queues, in the encoding of [bsn-versioned.md](bsn-versioned.md). They are generated from the
[message schema](data/bsn-versioned-schema-96921.json) of client build 96921. [bsn/types.hpp](include/sc2/bsn/types.hpp) has the types of all four, so the readers can be used together.

| File type | Holds | Call | Result | Checked against [bsn_versioned.py](scripts/bsn_versioned.py) |
|-----------|-------|------|--------|------|
| `.s2gs` | [summary of a game](s2gs.md): map, players, results, statistics | [read_s2gs](include/sc2/bsn/s2gs.hpp), after `unpack` | `summary`, `definitions`, `players`, `instances` | 2,783 files |
| `.s2mh` | header of a published map: names, variants, lobby attributes, dependencies | [read_s2mh](include/sc2/bsn/s2mh.hpp) | `header` | 7,507 files |
| `.s2mi` | short information about a published map | [read_s2mi](include/sc2/bsn/s2mi.hpp) | `info` | 1,309 files |
| `.s2qh` | header of a matchmaking queue: team size, tags, map pool | [read_s2qh](include/sc2/bsn/s2qh.hpp) | `header` | 236 files |

```cpp
const auto raw = sc2::bsn::unpack(file);  // <sc2/bsn/inflate.hpp>; file: std::span<const std::byte>
if (!raw) return;                         // raw.err(): code, offset, field
const auto game = sc2::bsn::read_s2gs(*raw);  // <sc2/bsn/s2gs.hpp>
if (!game) return;
for (const auto& p : *game->summary.player_list) {
    const auto* part = p.role->as_participant();  // null for an observer
    if (!part || !p.player_object->player_object_type->as_player() || !p.actual_race || !part->result_code) continue;
    std::printf("%s %s\n", p.actual_race.get()->str().c_str(), sc2::bsn::enum_name(*part->result_code.get()).data());  // Terr WIN
}
```

- **Missing fields.** Older files lack fields. `if (f)` asks for a value; `f.absent()` tells that the file does not hold the field. A number is read with `f.value_or(x)`, `f.get()` or `f == x`,
  so a missing one is never 0 by accident. Lists, text and records can be used directly (`*f`, `f->`): without a value they are empty.
- **Unknown fields** are skipped. `unknown` counts them and lists the first 64 with type, tag and offset. The real name of a map's author (`m_authorRealName`) is treated the same way: these readers do not expose it.
- **Limits.** Values outside the client's limits are an error, as in the client; `{.client_limits = false}` keeps them. `max_memory` (64 MB) bounds the decoded data in any case.
- What the page leaves open (a flag byte above 1, a handle of another length) is kept and listed in `irregular`.
- Texts such as the map title are references into string files of the depot; see [bsn-versioned.md](bsn-versioned.md).

### Catalogs and build

**Catalogs:** the same tables for C++ (constant arrays, no start-up cost) and as JSON.

| C++ | JSON | Holds | Page |
|-----|------|-------|------|
| [galaxy_natives.hpp](include/sc2/catalog/galaxy_natives.hpp) | [galaxy-natives-96921.json](data/galaxy-natives-96921.json) | all 2,874 Galaxy natives: index, name, return and parameter types | [galaxy-native-catalog.md](galaxy-native-catalog.md) |
| [cvars.hpp](include/sc2/catalog/cvars.hpp) | [cvars-96921.json](data/cvars-96921.json) | 572 console variables: type, default, scope, description | [cvariable-list.md](cvariable-list.md) |
| [product.hpp](include/sc2/catalog/product.hpp) | [product-96921.json](data/product-96921.json) | file extensions, mods and their dependencies, expansions | [product-system.md](product-system.md) |
| | [ui-frames-96921.json](data/ui-frames-96921.json) | 869 layout frame types: class, parent, properties, child frames, whether only Blizzard layouts may use them | [classes](ui-frame-class-catalog.md), [types](ui-frame-type-catalog.md) |
| | [ui-animations-96921.json](data/ui-animations-96921.json) | animation classes with their parents | [ui-animation-layer.md](ui-animation-layer.md) |
| | [ui-text-tags-96921.json](data/ui-text-tags-96921.json) | inline text tags, data reference words, style flags, measured examples | [ui-text-tags.md](ui-text-tags.md) |
| | [gamedata-schema-96921.json](data/gamedata-schema-96921.json) | game data: 642 classes, 786 structs, 6,318 fields with type, limits and default, 700 enums | [gamedata-schema.md](gamedata-schema.md) |

**Use with CMake:** `add_subdirectory` or FetchContent, or install it and call `find_package(sc2_sdk)`; then link `sc2::sdk` (C++20). There is no tagged release yet, so pin a commit:

```cmake
include(FetchContent)
FetchContent_Declare(sc2_sdk
  GIT_REPOSITORY https://github.com/sc2-arcade-watcher/sc2-file-format-docs
  GIT_TAG <full commit hash>)
FetchContent_MakeAvailable(sc2_sdk)
target_link_libraries(your_tool PRIVATE sc2::sdk)
```

[ci.yml](.github/workflows/ci.yml) builds the headers with GCC, Clang, MSVC and for 32 bit.

| Part | What it is |
|------|------------|
| [examples/sc2-inspect](examples/sc2-inspect/main.cpp) | prints a component file or a whole component folder field by field: offset, bytes, name, value, note (`-DSC2_SDK_BUILD_EXAMPLES=ON`) |
| [adapters/whiteout](adapters/whiteout/README.md) | reads the files straight out of a `.SC2Map` or `.SC2Mod` through WhiteoutLib, in your program and in `sc2-inspect` (`-DSC2_SDK_WITH_WHITEOUT=ON`). BSD-3-Clause |

## Reference Implementations

All scripts are MIT-licensed, standard-library Python unless noted.

| File | Covers |
|------|--------|
| [scripts/mapinfo_parser.py](scripts/mapinfo_parser.py) | MapInfo binary parser: version-gated fields (v0–v39), integrity-hash check. Checked against the C++ reader on synthetic files (v4–v39) and on 17 real maps (v39); an earlier revision parsed 188 map files (v23–v39). |
| [scripts/sc2_launcher_ipc.py](scripts/sc2_launcher_ipc.py) | Launcher IPC shared-memory utility (Windows): status, launcher-side handshake |
| [scripts/sc2_editor_ipc.py](scripts/sc2_editor_ipc.py) | Game↔Editor IPC driver (Windows; `selftest` anywhere); mutating commands need `--unsafe` |
| [scripts/sc2_clientapi.py](scripts/sc2_clientapi.py) | Read-only poller for the `-clientapi` `/game` and `/ui` endpoints |
| [scripts/s2gs_summary.py](scripts/s2gs_summary.py) | `.s2gs` reader: players, build order, score tabs, graph CSV/PNG (matplotlib optional) |
| [scripts/gamedata_check.py](scripts/gamedata_check.py) | Game-data validator for map makers: unknown names, wrong values, duplicate ids, broken XML in `GameData/*.xml`, with file, line and suggestion ([page](gamedata-check.md)) |
| [scripts/mar_stream.py](scripts/mar_stream.py) | MAR stream parser from the grammar alone; requires byte-exact consumption of every MAR in an MNDX root |
| [scripts/mar_index_check.py](scripts/mar_index_check.py) | Rebuilds every rank / select index of every MAR bit vector and compares with the stored arrays |
| [scripts/mar_ref.py](scripts/mar_ref.py) | Reference MNDX reader: enumerates every MAR, runs the client's exact lookup on every key, expands records; compares two roots or a listing |
| [scripts/mar_marisa_check.py](scripts/mar_marisa_check.py) | Loads MNDX MARs into stock marisa-trie (header swapped): ids, restored keys, byte round trip, default-build comparison (needs `marisa-trie`) |
| [scripts/mar_fixture_gen.py](scripts/mar_fixture_gen.py) | Synthetic multi-level MAR fixtures (no Blizzard data) built with stock marisa-trie, fixed seed (needs `marisa-trie`) |
| [scripts/mar_dump.py](scripts/mar_dump.py) | Bounded MAR trie dump (subtree at a prefix, node / byte budgets checked before writing, JSON or DOT) and a streaming audit that hashes every key of every MAR |
| [scripts/mndx_fixture_gen.py](scripts/mndx_fixture_gen.py) | Synthetic MNDX root (no Blizzard data) from a small JSON description, MARs built with stock marisa-trie; writes a manifest with the CKey, item ids and records (needs `marisa-trie`) |
| [scripts/bnet_cache.py](scripts/bnet_cache.py) | Depot cache reader: index, verify, show, portraits (Pillow optional), resolve and fetch depot files |
| [scripts/map_titles.py](scripts/map_titles.py) | Map id → title table from map header (s2mh) handles |
| [scripts/bsn_versioned.py](scripts/bsn_versioned.py) | Versioned codec decode/encode with the bundled schema `data/bsn-versioned-schema-96921.json` |
| [scripts/sc2_shader_cache_parse.py](scripts/sc2_shader_cache_parse.py) | Shader cache parser and validator |
| [data/battlelobby/](data/battlelobby/) | `battlelobby_types.py` and per-build JSON schemas (94137, 96883) |

---

## Roadmap

Topics that are researched but not yet published here. *Planned* topics will be published at some point; no schedule is implied. *Available on request* topics are published when someone has a concrete use for them: [open a request](https://github.com/sc2-arcade-watcher/sc2-file-format-docs/issues/new?template=spec-request.yml) naming the topic and what you are building. Need something that is not listed? [Ask what, and what for](https://github.com/sc2-arcade-watcher/sc2-file-format-docs/issues/new?template=info-request.yml).

Account security, anti-cheat and game protections are deliberately not published here, and issues are not the place for them. If your work runs into one of them (a vulnerability report, preservation, research, a tool that hit a protected area), write to talv@sc2arcade.com and say what you are working on; an answer is not guaranteed.

<!-- roadmap:begin -->
### Planned

| Topic | Covers |
|-------|--------|
| Battle.net message schemas | BSN namespace type schemas per build (types, fields, enums), Python renderings, and build-to-build diffs |
| BSN protocol model and tools | Namespaces, type identity, bytecode helpers; offline query and diff tools over the schemas |
| Battle.net service method registry | Per-service method ids, FourCCs, routing; handler map as JSON; per-build method-name tables, decoder sizes and FourCCs, client send costs |
| Map publishing protocol | S2Map publish RPC commands, two-phase pipeline, artifact types, Global/S2C wire layouts |
| Battle.net small services | Message layouts, enums and event types of the smaller Battle.net services (replays, map favorites, news, leagues, tournaments, achievements, ...) |
| Battle.net cache and region URLs | Cache architecture, NGDP and depot URL forms, region table (extends depot-cache) |
| Game state machine | GamePlayState enum, transition graph, player table, end-of-game flow |
| Diagnostic dumps | Fields of the diagnostic, game-context and game-session dumps |
| SC2API raw client | Request preconditions and error strings per command, verified quirks (DebugGameState gas has no handler, Blizzard/s2client-proto#196), the two internal-only commands (warmstart_game, take_over), a small diagnostic client (protocol files from Blizzard's MIT-licensed s2client-proto) |
| Editor IPC test-config channel | Why map-load code 1 leaves lobby attributes unset and which channel carries them (extends game-editor-ipc) |
| Engine runtime internals | Module catalog, static initializers, slab allocator, query console, assert/crash flow |
| BSN Hard codec and wire layouts | Hard-codec encoding, solved per-method wire layouts, decoder |
| Simulation timing raw measurements | Measured data behind the timing evidence cards |
| M3 model loader | How the engine loads M3 models: version handling, accepted structures, validation (for m3addon / m3studio style tools) |
| CASC config and ENCODING verification tools | Reference scripts and result sets behind the 'Real files' sections of the ENCODING and CASC config pages: BLTE decode, page and chunk MD5 checks, config grammar census |

### Available on request

| Topic | Covers |
|-------|--------|
| Galaxy VM interpreter | Bytecode format, opcode table, trigger pool; offline bytecode assembler and reader; probe map |
| Engine variables registry | CVar registry and variable system internals beyond the published CVar list |
| UI framework internals | Frame-class behaviour, screens, dialogs, input routing, editor overlay |
| Profile record decoding | Toon profile record layouts and decoder |
| Simulation lifecycle details | Deeper trigger, unit, missile and effect lifecycle beyond the published frame-and-clock reference and timing evidence cards |
| Input and cursor | Input dispatch modes, device topology, cursor catalog |
| Graphics device and headless rendering | Render-API enum and selection, unbound-sampler behaviour, sim/render separation |
| Process start and launch modes | Entry chain, launch modes and CLI, map-load session, menu subsystem manager, Battle.net init order |
| Camera parameters | Camera parameter index map and dispatch actions |
| Debug console commands | Command registry and catalog |
| BSN capture and cache tools | Offline decoders: BSN capture logs, cache file records |
| Battle.net large services | Ladder, maps, presence, reviews, party, friends, battlepay, club, toons, matchmaker; error strings |
| Battle.net transport and client runtime | Connection classes, transport, event dispatch, service bring-up |
| BSN wire obfuscation | Hardcoded client-server wire obfuscation tables and transforms, needed to decode BSN traffic |
| MNDX historic-root and verification data | Per-root result sets behind the historic test matrix and the 98745 reader verification (hashes, counts and verdicts, no Blizzard bytes) |
| MNDX survey and evidence tools | Reference scripts: read an MNDX root through the CDN, inventory a local CDN mirror, batch-test every root, merge results, render the evidence table, predict the mounted package order |
<!-- roadmap:end -->

---

## License

Unless otherwise noted, original documentation and reference data are licensed under [CC BY 4.0](LICENSE). Original source code, reusable code examples and type declarations, and machine-readable schemas are licensed under [MIT](LICENSE-MIT), including when embedded in the documentation. The folder [adapters/whiteout](adapters/whiteout/LICENSE) is under the BSD 3-Clause license of WhiteoutLib. Third-party material retains its own rights and notices.

This project is not affiliated with or endorsed by Blizzard Entertainment. StarCraft, Heroes of the Storm and Battle.net are trademarks of Blizzard Entertainment, Inc. Game files, and names, paths, hashes and build numbers quoted from them, belong to their owners and are not covered by these licences; externally hosted files linked from these pages are not part of this repository.
