# SC2 File Format Documentation

File format specifications for files stored inside StarCraft II archives (SC2Map, SC2Mod, SC2Campaign, SC2Replay). Covers binary sequential formats, structured/XML formats, text formats, and the archive system itself.

Derived from IDA reverse-engineering of SC2 build 96921, with IDA-specific content (virtual addresses, vtable tables, globals) stripped for portability.

> Source: [sc2-ida-mcp-setup @ `3560eee`](https://github.com/Talv/sc2-ida-mcp-setup/tree/3560eee)

## Archive System

| File | Covers |
|------|--------|
| [archive-system.md](archive-system.md) | SC2 archive system: archive types (SC2Map/SC2Mod/SC2Campaign/SC2Replay/SC2Archive), **27-slot sub-archive structure** (Base.SC2Assets, Base.SC2Data, locale assets/data, Teen, Team — with numbered variants up to 999), **22 builtin mod descriptors** (Core through WarCoopData with type_flags), expansion eras (Liberty/Swarm/Void), **dependency ordering** (CDependencyManager load pipeline, locale dependency chains, multi-mod stacking, refresh diff algorithm), **archive priority system** (`100*(db_slot+1) + 10*subtype + tier`), file resolution (4-step priority-sorted lookup), extra mod list, campaign maps, key paths |
| [mpq-format.md](mpq-format.md) | MPQ archive format as used by SC2: **MPQHeader** struct (magic `0x1A51504D`, versions 0–3+, user-data block), hash and block tables, **SC2-specific divergences** from StormLib (4 differences), **SFile__ArchiveHandle (1048 B)** internal struct, file lookup (`handle_id & 0x3FF`), MPQ vs directory mode behavioral differences, **VFS__ArchiveReader (904 B)** and **VFS__MPQDirReader (944 B)** struct layouts, archive enumeration |

## Binary Formats

| File | Covers |
|------|--------|
| [document-header.md](document-header.md) | DocumentHeader binary format: versioned layout (v0–v8), **DocumentHeader (96 B) / DocHeaderDep (560 B) / DocHeaderLocale (48 B) structs**, build ID sub-format (3 encoding variants), read pipeline, locale resolution (4-level priority), error codes |
| [mapinfo.md](mapinfo.md) | MapInfo binary format: magic `0x4D617049`, **39 version gates**, core fields (map dimensions, locale strings, bounds, camera limits, fog, publish mode, author entries), **4 dual-use fields**, **MapInfo__PlayerEntry (432 B) full field map**, **MapInfo__TeamEntry (96 B)**, **VariantBlock** with VarArray32/VarBitSet slot arrays, lighting/camera block (v>=33), integrity hash, **full on-disk stream format**, CheckNonMeleeConditions, community struct corrections, read/write pipelines |
| [version-file.md](version-file.md) | Version file (`.version`) binary format: magic `0x73656463` ("cdes"), **3 format versions** (v0=36B, v1=40B, v2=44B), 11 asset type FourCC tags, **VersionFileData (32 B) struct**, non-sequential serialization order, version consolidation |
| [t3heightmap.md](t3heightmap.md) | t3HeightMap terrain heightmap binary format: magic `0x50414D48` ("HMAP"), version 101, **t3HeightMap__Header (32 B) / t3HeightMap__Cell (6 B) structs**, dequantization pipeline, terrain loading sequence (7 files), community doc corrections |
| [t3texturemasks.md](t3texturemasks.md) | t3TextureMasks terrain blend mask binary format: magic `0x4B53414D` ("MASK"), **t3TextureMasks__Header (64 B)**, **2 format versions** (v>=102 tiled 64×64 nibble-packed, v<102 raw 16-bit rows), 8 flat blend layers, nibble expansion, 16/32-bit GPU pixel modes, **t3TextureMasks__Descriptor (56 B)**, writer (Editor only) |

## Structured / XML Formats

| File | Covers |
|------|--------|
| [component-list.md](component-list.md) | ComponentList.SC2Components XML format: archive component manifest, **15 ComponentType FourCC codes**, dual PascalCase+lowercase tag variants, **ComponentEntry (312 B) struct**, read filter (excludes attr/aiai/trig in non-editor context) |
| [document-info.md](document-info.md) | DocumentInfo XML metadata file: `<DocInfo>` schema (ModType, Icon, Dependencies, Screenshots, Preload, PatchNotes, Tutorial), **DocumentInfo (~1640 B) in-memory struct**, combined loader with MapInfo, tile→world-space coordinate conversion |
| [t3terrain-xml.md](t3terrain-xml.md) | t3Terrain.xml terrain descriptor: **18-element XML schema**, **t3HeightMapDesc (~4208 B) struct**, grid dims, texture sets (8×88B), textures (64×48B), **t3Ramp (240 B)** with 6 TileSet handles, **t3CliffCell (12 B)**, **t3CliffSet (56 B)**, **t3CliffDoodad (416 B)**, version gates, full reader + writer analysis |

## Text Formats

| File | Covers |
|------|--------|
| [preload-xml.md](preload-xml.md) | Preload.xml asset preload declarations: `<Asset path= Type=/>` raw files and `<Unit/Sound/Actor/Terrain/User id=/>` catalog references |
| [preload-asset-db.md](preload-asset-db.md) | PreloadAssetDB.txt INI-style asset preload database: `[Section]`/`id=`/`key=val,val` format, **3 section types** (Actor/Effect/Texture), 7 asset reference keys, `##id##` template variables, combined pipeline with Preload.xml |
