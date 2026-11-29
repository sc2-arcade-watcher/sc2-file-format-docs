# SC2 File Format Documentation

File format specifications for files stored inside StarCraft II archives (SC2Map, SC2Mod, SC2Campaign, SC2Replay), plus the archive system, VFS layer, network protocols, and engine subsystems.

A partial research publication: findings from reverse engineering of the SC2 client, edited for portability (tooling-specific details such as addresses and internal symbol names are removed). Coverage is selective and grows with interest and available time; no support or release schedule is implied.

> Source: [sc2-ida-mcp-setup @ `97eb11d`](https://github.com/Talv/sc2-ida-mcp-setup/commit/97eb11d5cc7870bb003ca004daad50e042fde54b)

---

## Disclaimer

This information is shared discreetly and in good faith with the StarCraft II modding community.

- **Intended use:** These specs exist to help developers build and improve third-party community tools — map editors, parsers, asset extractors, and other modding utilities. They are not intended to facilitate cheating, piracy, or circumvention of game protections.
- **Credit:** Redistributing or adapting this documentation follows the attribution terms of its [license](#license). If you write your own tool informed by these specs, an acknowledgment is appreciated.
- **Future updates:** More information may be shared in the future depending on demand and my own interests.

— Talv

---

## Archive & Content Delivery

| File | Covers |
|------|--------|
| [archive-system.md](archive-system.md) | SC2 archive system: archive types (SC2Map/SC2Mod/SC2Campaign/SC2Replay/SC2Archive), **27-slot sub-archive structure** (Base.SC2Assets, Base.SC2Data, locale assets/data, Teen, Team — with numbered variants up to 999), **22 builtin mod descriptors** (Core through WarCoopData with type_flags), expansion eras (Liberty/Swarm/Void), **dependency ordering** (CDependencyManager load pipeline, locale dependency chains, multi-mod stacking, refresh diff algorithm), **archive priority system** (`100*(db_slot+1) + 10*subtype + tier`), file resolution (4-step priority-sorted lookup), archive lookup cache, locale flags and archive loading, launch/mod-selection CVars, extra mod list, campaign maps, key paths |
| [mpq-format.md](mpq-format.md) | MPQ archive format as used by SC2: **MPQHeader** struct (magic `0x1A51504D`, versions 0–3+, user-data block), hash and block tables, **SC2-specific divergences** from StormLib (4 differences), **SFile__ArchiveHandle (1048 B)** internal struct, file lookup (`handle_id & 0x3FF`), MPQ vs directory mode behavioral differences, **VFS__ArchiveReader (904 B)** and **VFS__MPQDirReader (944 B)** struct layouts, archive enumeration |
| [ngdp-casc.md](ngdp-casc.md) | NGDP/CASC content delivery: **`.build.info` file format** (pipe-delimited column schema), CASC build-config manifest (`key = value` format, recognized keys), `NGDP__CDNConfig` and `NGDP__BuildConfigData` struct layouts, `build-fixed-hash` vs `build-replay-hash` versioning semantics, **NGDP__DownloadState enum** (8 states), session_mode state machine, three-phase download queue architecture |

## Product & Dependency

| File | Covers |
|------|--------|
| [product-system.md](product-system.md) | PathRoot product configuration: product-table dispatch, **25 file extensions** (.SC2Assets/.SC2Data/.SC2Map etc.), **expansion eras** (Liberty/Swarm/Void), **22-entry mod descriptor table** (type_flags bit meanings), extra mod list, locale mod dependency table, campaign base maps, multiplayer mod stacking chain, **3 race FourCCs** (Terr/Prot/Zerg), cursor names, **13 CVar default values** (SC2 vs HotS), VersionInfo struct, **24 cheat codes** |

## Binary Formats

| File | Covers |
|------|--------|
| [document-header.md](document-header.md) | DocumentHeader binary format: versioned layout (v0–v8), **DocumentHeader (96 B) / DocHeaderDep (560 B) / DocHeaderLocale (48 B) structs**, build ID sub-format (3 encoding variants), read pipeline, locale resolution (4-level priority), error codes |
| [mapinfo.md](mapinfo.md) | MapInfo binary format: magic `0x4D617049`, **39 version gates**, core fields (map dimensions, locale strings, bounds, camera limits, fog, publish mode, author entries), **MapInfo__PlayerEntry (432 B) full field map**, **MapInfo__TeamEntry (96 B)**, **VariantBlock** with VarArray32/VarBitSet slot arrays, lighting/camera block (v≥33), integrity hash, **full on-disk stream format**, community struct corrections, read/write pipelines |
| [version-file.md](version-file.md) | Version file (`.version`) binary format: magic `0x73656463` ("cdes"), **3 format versions** (v0=36B, v1=40B, v2=44B), 11 asset type FourCC tags, **VersionFileData (32 B) struct**, non-sequential serialization order, version consolidation |

## Terrain Binary Formats

| File | Covers |
|------|--------|
| [t3heightmap.md](t3heightmap.md) | t3HeightMap: magic `"HMAP"`, v101, **Header (32 B) / Cell (6 B) structs**, dequantization pipeline, community corrections |
| [t3water.md](t3water.md) | t3Water: magic `"WATR"`, **7 versions** (v104–v110), **Water Body / Wave Record / Wave Entry structs**, version compatibility matrix |
| [t3fluffdoodad.md](t3fluffdoodad.md) | t3FluffDoodad: magic `"DLFT"`, **3 version paths**, 12 B entry struct, array descriptor layout |
| [t3hardtile.md](t3hardtile.md) | t3HardTile: magic `"HRDT"`, v102, **group→tile hierarchy** (Group 120 B / Tile 60 B), UV-scale and normal validation rules |
| [t3cellflags.md](t3cellflags.md) | t3CellFlags: magic `"LFCT"`, **two eras** (sparse index list v<102 / bulk byte grid v≥102), 24 B header, grid dimensions |
| [t3vertcol.md](t3vertcol.md) | t3VertCol: magic `"VTCL"`, **v103/v104**, header/entry/dynbuffer structs, version differences |
| [t3texturemasks.md](t3texturemasks.md) | t3TextureMasks: magic `"MASK"`, **Header (64 B)**, tiled nibble-packed vs raw 16-bit versions, 8 blend layers, 16/32-bit GPU pixel modes, **Descriptor (56 B)**, writer |
| [t3syncheightmap.md](t3syncheightmap.md) | t3SyncHeightMap: compact uint16 grid (257×257) for multiplayer deterministic sim, secondary_grid, 4-copy buffering |
| [t3synccliff.md](t3synccliff.md) | t3SyncCliffLevel: uint16→uint8 4-bit cliff-level grid, 16-plane bitmask, fallback derivation from sync heightmap |
| [t3synctextureinfo.md](t3synctextureinfo.md) | t3SyncTextureInfo: magic `"RTXT"`, up to 64 texture names, per-cell texture index grid |
| [painted-pathing-layer.md](painted-pathing-layer.md) | PaintedPathingLayer: fixed 512×512 editor-authored pathing paint mask, paint-value → passability-layer mapping |
| [painted-creep-layer.md](painted-creep-layer.md) | PaintedCreepLayer: fixed 512×512 creep-eligibility mask, paint-value → creep-layer mapping |

## Structured / XML Formats

| File | Covers |
|------|--------|
| [t3terrain-xml.md](t3terrain-xml.md) | t3Terrain.xml terrain descriptor: **18-element XML schema**, **t3HeightMapDesc (~4208 B) struct**, grid dims, texture sets (8×88B), textures (64×48B), **t3Ramp (240 B)**, **t3CliffSet (56 B)**, **t3CliffDoodad (416 B)**, version gates |
| [document-info.md](document-info.md) | DocumentInfo XML metadata file: `<DocInfo>` schema (ModType, Icon, Dependencies, Screenshots, Preload, PatchNotes, Tutorial), **~1640 B in-memory struct**, combined loader with MapInfo, tile→world-space coordinate conversion |
| [component-list.md](component-list.md) | ComponentList.SC2Components XML: archive component manifest, **15 ComponentType FourCC codes**, dual tag variants, **ComponentEntry (312 B) struct**, read filter |

## Text Formats

| File | Covers |
|------|--------|
| [preload-xml.md](preload-xml.md) | Preload.xml asset preload declarations: `<Asset path= Type=/>` raw files and `<Unit/Sound/Actor/Terrain/User id=/>` catalog references |
| [preload-asset-db.md](preload-asset-db.md) | PreloadAssetDB.txt INI-style asset preload database: `[Section]`/`id=`/`key=val,val` format, **3 section types**, 7 asset reference keys, `##id##` template variables, NGDP streaming integration |

## Terrain Runtime & Engine

| File | Covers |
|------|--------|
| [terrain-loading-pipeline.md](terrain-loading-pipeline.md) | Terrain load sequence: **7-file load order** (FourCC/version for each), CPU vs GPU texture-mask path, **CTerrain3 (~4632 B) struct layout**, **TerrainVertex (40 B)** with dequantization semantics, error handling, editor writer |
| [terrain-runtime-api.md](terrain-runtime-api.md) | Terrain runtime query/modification API: **TerrainPatchCell (112 B) / TerrainZone (264 B) / TerrainRegion (336 B) structs**, 6 height-sample variants, surface/info queries, DDA/Möller-Trumbore raycasting, coordinate conversion, editor height-brush, dirty-region rebuild, OBB geometry helpers |
| [render-sim-pipeline.md](render-sim-pipeline.md) | Per-frame simulation/render pipeline: **20-stage tick ordering**, `GFX_ErrorCode` enum, three-phase tick model (sim/render/post-render), frame-context stack, FPS throttle/vsync, D3D device-reset MSAA cascade, fog-of-war GPU smoothing pass |
| [graphics-safety-check.md](graphics-safety-check.md) | Graphics safety/quality validation: **13 quality presets** with CPU/GPU/VRAM capability requirements, GPU tier → texture-quality mapping, VRAM thresholds, CVar integration |

## Network / BSN Codec

| File | Covers |
|------|--------|
| [bsn-bytecode-grammar.md](bsn-bytecode-grammar.md) | BSN bytecode format (bsnc 2.2.13): blob layout, header, **16 type-tag kinds**, ReadIntByKind dispatch table, **per-type descriptor formats** (Void/Bool/Int/Float/Fixed/String/Blob/Array/Struct/Choice/Enum/Flags/BitField/Record/Message/Custom), CodeInfo data table, name recovery, obfuscation layer note, complete grammar summary, validation results |
| [bsn-codeinfo-types.md](bsn-codeinfo-types.md) | BSN CodeInfo type system: `BSN_Meta_CodeInfo` field catalog, extended fields by category, **per-type decoder behavior** for all 16 types, bit-stream reading algorithm (MSB-first extraction, ReadBlobBits tiers, byte-alignment, return codes) |

## Launcher & IPC

| File | Covers |
|------|--------|
| [launcher-ipc.md](launcher-ipc.md) | Battle.net launcher shared-memory IPC: **64 KB named shared-memory protocol**, `LauncherIPC_SharedMemHeader` struct, **8-state IPC state machine**, **5-value LaunchMode enum**, `LauncherIPC_Payload` (16,764 B) with all game launch parameter fields, Game↔Editor shared-memory channel and command dispatch table |

## Core Data Structures

| File | Covers |
|------|--------|
| [sso-string.md](sso-string.md) | SSOString container: **3 size variants** (8/32/260 B inline), `size_x4`/`cap_flags`/`data` layout, inline vs heap discriminator, capacity determination, subsystem usage, use-after-free poison-value detector, formatting/append API |

## Reference Implementations

| File | Covers |
|------|--------|
| [scripts/mapinfo_parser.py](scripts/mapinfo_parser.py) | Pure-Python MapInfo binary parser: `StreamReader`, version-gated field parsing (v0–v39), integrity-hash verification, SSOString dispatch. Validated against 188 real map files (187/187 hashes match). |
| [scripts/sc2_launcher_ipc.py](scripts/sc2_launcher_ipc.py) | Windows utility for the Battle.net launcher IPC shared-memory protocol: `SC2LauncherIPC` class, state machine, LaunchMode enum, CLI (`status`/`inject`/`write-uid`/`read-uid`/`check-notify`/`reset`). |

---

## License

Unless otherwise noted, original documentation and reference data are licensed under [CC BY 4.0](LICENSE). Original source code, reusable code examples and type declarations, and machine-readable schemas are licensed under [MIT](LICENSE-MIT), including when embedded in the documentation. Third-party material retains its own rights and notices.
