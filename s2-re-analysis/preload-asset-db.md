# PreloadAssetDB.txt — Asset Preload Database

Text file stored as `PreloadAssetDB.txt` inside SC2Map/SC2Mod archives. Declares which game assets (actors, models, textures, sounds, effects) should be pre-fetched during map loading, organized by game data catalog section. Loaded alongside `Preload.xml` by the combined preload pipeline.

Build: S2C 96921 (imagebase `0x140000000`).

## Text Format

INI-style text format with section headers and key-value entries. No formal quoting or escaping — values are literal strings, multiple values are comma-separated.

### Structure

```
[SectionName]
id=EntryId
key=value1,value2,...
key=value1,value2,...
id=AnotherEntryId
key=value1,value2,...
...

[AnotherSection]
id=...
...
```

### Sections

Each section corresponds to a game data catalog type. Observed sections:

| Section | Description |
|---------|-------------|
| `[Actor]` | Actor definitions — units, effects, UI elements |
| `[Effect]` | Visual/gameplay effect chains |
| `[Texture]` | Texture assets (diffuse, specular, emissive maps) |

### Entry Structure

Each entry starts with `id=` and is followed by zero or more keyed asset references:

```
id={CatalogEntryName}
```

After `id=`, the following keys can appear (all optional, order varies):

| Key | Value Format | Description |
|-----|-------------|-------------|
| `id` | single name | Entry identifier in the game data catalog |
| `path` | directory path | Base asset path prefix (e.g. `Assets\Textures\.dds`) |
| `asset` | comma-separated names | Asset files to preload (combined with `path` if present) |
| `Actor` | comma-separated names | Actor dependencies referenced by this entry |
| `Model` | comma-separated names | 3D model assets |
| `Sound` | comma-separated names | Sound assets |
| `Texture` | comma-separated names | Texture catalog entries (not raw files — resolved via catalog) |
| `Effect` | comma-separated names | Effect chain dependencies |

### Template Variables

Sound names can contain the `##id##` token, which is replaced at runtime with the entry's `id` value:

```
Sound=##id##_Ambience
```

For an entry with `id=Mothership`, this resolves to `Mothership_Ambience`.

### Example

```ini
[Actor]
id=InterceptorOnboardFighter
path=Assets\Textures\.dds
asset=btn-unit-protoss-interceptor,wireframe-protoss-interceptor
Actor=CliffLocalSelection,GroundLocalSelection,PortraitActor,Snapshot,...
Model=Interceptor,InterceptorDeath,StaticPortrait,...
Sound=Interceptor_Ambience

[Effect]
id=BlinkAndNova
Actor=CommandUIHarnessAttackProtoss,...
Effect=BlinkNova3Novas,BlinkTeleport

[Texture]
id=MothershipDiffuse
asset=Assets\Textures\mothership_diffuse1.dds
Actor=CommandUIHarnessAttackProtoss,...
```

### Key Semantics

**`path` + `asset` combination**: When `path` is present, it provides a directory prefix and file extension. The `asset` values are file stems resolved relative to that path. For example:
```
path=Assets\Textures\.dds
asset=btn-unit-protoss-interceptor,wireframe-protoss-interceptor
```
Resolves to `Assets\Textures\btn-unit-protoss-interceptor.dds` and `Assets\Textures\wireframe-protoss-interceptor.dds`.

When `path` is absent, `asset` values are full paths:
```
asset=Assets\Textures\mothership_diffuse1.dds
```

**`Actor` key**: Present on nearly every entry. Lists all actor instances that depend on this entry's assets. The common set (`CommandUIHarnessAttackProtoss`, ..., `TerrainMgr`) appears to be a default harness list included for all gameplay-visible entries.

**Catalog reference keys** (`Model`, `Sound`, `Texture`, `Effect`): Reference entries in other game data catalog sections by name. These create a dependency graph — when entry X lists `Model=Y`, the preloader ensures model Y's assets are also loaded.

## Load Pipeline

`Preload__LoadAndStream` (`0x14114E790`) processes preload data from all loaded archives:

```
Preload__LoadAndStream (0x14114E790)
  │
  ├─ Pass 1: Preload.xml (per archive)
  │    ├─ ArchiveManager__FindReaderForFile("Preload.xml")
  │    └─ XML parser (sub_14166CAA0) with callbacks:
  │         ├─ sub_14114E4D0 — element handler
  │         └─ sub_14114E550 — value handler
  │
  ├─ Pass 2: PreloadAssetDB.txt (per archive)
  │    ├─ ArchiveManager__FindReaderForFile("PreloadAssetDB.txt")
  │    └─ Text parser (sub_1424A3260) — INI-style reader
  │
  ├─ Merge & resolve (sub_14114E580)
  │    └─ Combines Preload.xml and PreloadAssetDB.txt entries
  │
  ├─ Progress callback (a1[1]) — reports entry count
  │
  └─ NGDP streaming (per resolved asset)
       ├─ Resolve asset type (sub_140946C10):
       │    ├─ Type 5 → sub_140CA7F20 (mod asset resolution)
       │    └─ Type 9 → sub_1411BF0D0 (streaming asset)
       ├─ Construct SSOString260 path from entry
       └─ NGDP__StreamingCoord__RequestFile — queue download
            └─ Poll with Sleep(150ms) until complete
```

### Relationship to Preload.xml

Both files serve the same purpose (declaring preload assets) but in different formats:

| File | Format | Parser | Typical Use |
|------|--------|--------|-------------|
| `Preload.xml` | XML | Generic XML parser (`sub_14166CAA0`) | Editor-generated preload declarations |
| `PreloadAssetDB.txt` | INI-text | Text parser (`sub_1424A3260`) | Build-generated asset dependency database |

Both are read from every loaded archive in sequence. Results are merged before NGDP streaming begins.

## Function Catalog

```c
// Preload__LoadAndStream @ 0x14114E790
void __fastcall Preload__LoadAndStream(
    void   *context,     // preload context (callbacks at [1],[3],[5])
    void   *progress,    // progress tracking struct
    char   *cancel_flag  // set to 1 to abort
);
// Combined preload pipeline: reads Preload.xml + PreloadAssetDB.txt from
// all loaded archives, resolves asset types, issues NGDP download requests.
```

```c
// PreloadAssetDB__StaticInit @ 0x14001A240
void PreloadAssetDB__StaticInit();
// Registers "PreloadAssetDB.txt" in serialization catalog.
```

```c
// PreloadXml__StaticInit @ 0x14001A1D0
void PreloadXml__StaticInit();
// Registers "Preload.xml" in serialization catalog.
```

## Globals

| Address | Name | Type | Purpose |
|---------|------|------|---------|
| `0x14436BB20` | `g_PreloadAssetDB_TypeName` | `SSOString260` | Holds `"PreloadAssetDB.txt"` |
| `0x14436BC30` | `g_PreloadAssetDB_TypeId` | `uint32` | Derived type ID |
| `0x14436BD60` | `g_PreloadXml_TypeName` | `SSOString260` | Holds `"Preload.xml"` |
| `0x14436BE70` | `g_PreloadXml_TypeId` | `uint32` | Derived type ID |

## Relationship to Other Systems

- **DocumentInfo** ([document-info.md](document-info.md)): The `<Preload>` section in DocumentInfo XML declares high-level preload hints (`GameLink:Type;Name`, `AssetFile;Path`, `Bank;Name`). PreloadAssetDB.txt provides the detailed per-entry asset dependency graph that the engine uses for actual pre-fetching.
- **NGDP Reader** ([../ngdp-reader.md](../ngdp-reader.md)): Resolved assets are streamed via `NGDP__StreamingCoord__RequestFile` — the streaming coordinator queues downloads through the NGDP CDN backend.
- **VFS Reader** ([../vfs-readers.md](../vfs-readers.md)): `ArchiveManager__FindReaderForFile` locates the preload files within loaded archives.
