# SC2 File Format Documentation

File format specifications for files stored inside StarCraft 2 archives (SC2Map, SC2Mod, SC2Campaign, SC2Replay). Covers binary sequential formats, structured/XML formats, and text formats.

## Structural Analysis

Binary format specifications derived from empirical analysis of sample files, cross-referenced with IDA reverse-engineering of SC2 build 96921.

| File | Covers |
|------|--------|
| [sc2-documentheader-format.md](structural-analysis/sc2-documentheader-format.md) | DocumentHeader binary format: fixed 48-byte header, dependency strings, localized key-value attributes (name, description, patch notes, player names), UTF-8 encoded, little-endian |
| [sc2-mapinfo-format.md](structural-analysis/sc2-mapinfo-format.md) | MapInfo binary format: map dimensions, playable bounds, player slot configuration, camera/lighting settings, loading screen references, version-gated fields (v23–v39), 188 sample files analyzed |
| [sc2-version-format.md](structural-analysis/sc2-version-format.md) | .version binary format: fixed-size uint32 struct with SC2 build number, version tuple, creation timestamp, entry count, 3 format versions (v0–v2), 1,952 sample files analyzed, fully confirmed |

## Reverse-Engineering Analysis

In-depth format documentation from IDA disassembly of the SC2 client binary, covering struct layouts, version gates, parser functions, and in-memory representations.

| File | Covers |
|------|--------|
| [document-header.md](s2-re-analysis/document-header.md) | DocumentHeader archive metadata file format: versioned binary layout (v0–v8), **DocumentHeader (96 B) / DocHeaderDep (560 B) / DocHeaderLocale (48 B) structs**, build ID sub-format (3 encoding variants), read pipeline (`DocumentHeader__Read` parser), locale resolution (4-level priority), dependency path-parse cache, 8 functions |
| [mapinfo.md](s2-re-analysis/mapinfo.md) | MapInfo map metadata file format: magic `0x4D617049`, **39 version gates**, core fields (map dimensions, locale strings, bounds, camera limits, fog, publish mode, author entries), **MapInfo__PlayerEntry (432 B) full field map**, **MapInfo__TeamEntry (96 B)**, **VariantBlock** with slot arrays, lighting/camera block (v>=33), integrity hash, **full on-disk stream format**, 28 functions |
| [document-info.md](s2-re-analysis/document-info.md) | DocumentInfo structured metadata file: XML-like format (generic parser), **DocumentInfo (~1640 B) in-memory struct**, combined loader with MapInfo, tile→world-space coordinate conversion, 5 functions |
| [preload-xml.md](s2-re-analysis/preload-xml.md) | Preload.xml asset preload declarations: flat XML with `<Asset path= Type=/>` raw files and `<Unit/Sound/Actor/Terrain/User id=/>` catalog references |
| [preload-asset-db.md](s2-re-analysis/preload-asset-db.md) | PreloadAssetDB.txt INI-style asset preload database: `[Section]`/`id=`/`key=val,val` format, **3 section types** (Actor/Effect/Texture), 7 asset reference keys, NGDP streaming integration, 3 functions |
| [t3heightmap.md](s2-re-analysis/t3heightmap.md) | t3HeightMap terrain heightmap binary format: magic `0x50414D48` ("HMAP"), version 101 only, **t3HeightMap__Header (32 B) / t3HeightMap__Cell (6 B) structs**, dequantization pipeline, terrain loading sequence (7 files), 6 functions |
