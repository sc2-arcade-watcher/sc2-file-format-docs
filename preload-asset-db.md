# PreloadAssetDB.txt — Asset Preload Database

Text file stored as `PreloadAssetDB.txt` inside SC2Map/SC2Mod archives. Declares which game assets (actors, models, textures, sounds, effects) should be pre-fetched during map loading, organized by game data catalog section. Loaded alongside `Preload.xml` by the combined preload pipeline.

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

`Preload__LoadAndStream` processes preload data from all loaded archives:

```
Preload__LoadAndStream
  │
  ├─ Pass 1: Preload.xml (per archive)
  │    ├─ ArchiveManager__FindReaderForFile("Preload.xml")
  │    └─ XML parser with callbacks:
  │         ├─ element handler
  │         └─ value handler
  │
  ├─ Pass 2: PreloadAssetDB.txt (per archive)
  │    ├─ ArchiveManager__FindReaderForFile("PreloadAssetDB.txt")
  │    └─ Text parser — INI-style reader
  │
  ├─ Merge & resolve
  │    └─ Combines Preload.xml and PreloadAssetDB.txt entries
  │
  ├─ Progress callback — reports entry count
  │
  └─ NGDP streaming (per resolved asset)
       ├─ Resolve asset type:
       │    ├─ Type 5 → mod asset resolution
       │    └─ Type 9 → streaming asset
       ├─ Construct SSOString260 path from entry
       └─ NGDP__StreamingCoord__RequestFile — queue download
            └─ Poll with Sleep(150ms) until complete
```

### Relationship to Preload.xml

Both files serve the same purpose (declaring preload assets) but in different formats:

| File | Format | Typical Use |
|------|--------|-------------|
| `Preload.xml` | XML | Editor-generated preload declarations |
| `PreloadAssetDB.txt` | INI-text | Build-generated asset dependency database |

Both are read from every loaded archive in sequence. Results are merged before NGDP streaming begins.

## Load Pipeline Function Signatures

```c
void __fastcall Preload__LoadAndStream(
    void   *context,     // preload context (callbacks at [1],[3],[5])
    void   *progress,    // progress tracking struct
    char   *cancel_flag  // set to 1 to abort
);
// Combined preload pipeline: reads Preload.xml + PreloadAssetDB.txt from
// all loaded archives, resolves asset types, issues NGDP download requests.
```

```c
void PreloadAssetDB__StaticInit();
// Registers "PreloadAssetDB.txt" in serialization catalog.
```

```c
void PreloadXml__StaticInit();
// Registers "Preload.xml" in serialization catalog.
```

## Relationship to Other Systems

- **DocumentInfo** ([document-info.md](document-info.md)): The `<Preload>` section in DocumentInfo XML declares high-level preload hints (`GameLink:Type;Name`, `AssetFile;Path`, `Bank;Name`). PreloadAssetDB.txt provides the detailed per-entry asset dependency graph that the engine uses for actual pre-fetching.
- **NGDP Reader**: Resolved assets are streamed via `NGDP__StreamingCoord__RequestFile` — the streaming coordinator queues downloads through the NGDP CDN backend.
- **VFS Reader**: `ArchiveManager__FindReaderForFile` locates the preload files within loaded archives.
