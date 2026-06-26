# Structural Analysis — Documentation Index

Binary format specifications for files stored inside SC2 archives (SC2Map, SC2Mod), derived from empirical analysis of sample files and cross-referenced with IDA reverse-engineering of SC2 build 96921.

## Documents

| File | Covers |
|------|--------|
| [sc2-documentheader-format.md](sc2-documentheader-format.md) | DocumentHeader binary format: fixed 48-byte header, dependency strings, localized key-value attributes (name, description, patch notes, player names), UTF-8 encoded, little-endian |
| [sc2-mapinfo-format.md](sc2-mapinfo-format.md) | MapInfo binary format: map dimensions, playable bounds, player slot configuration, camera/lighting settings, loading screen references, version-gated fields (v23–v39), 188 sample files analyzed |
| [sc2-version-format.md](sc2-version-format.md) | .version binary format: fixed-size uint32 struct with SC2 build number, version tuple, creation timestamp, entry count, 3 format versions (v0–v2), 1,952 sample files analyzed, fully confirmed |
