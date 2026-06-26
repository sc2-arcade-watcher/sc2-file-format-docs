# Preload.xml — Asset Preload Declarations

XML file stored as `Preload.xml` inside SC2Map/SC2Mod archives. Declares game data catalog entries and raw asset files that should be pre-fetched during map loading. Processed alongside `PreloadAssetDB.txt` by the combined preload pipeline (see [preload-asset-db.md](preload-asset-db.md)).

Build: S2C 96921 (imagebase `0x140000000`).

## XML Format

Simple flat XML with a `<Preload>` root element containing self-closing child elements. Two element forms: catalog references by `id` and raw asset files by `path`.

### Schema

```xml
<?xml version="1.0" encoding="utf-8"?>
<Preload>
    <!-- Raw asset file -->
    <Asset path="{file_path}" Type="{asset_type}"/>

    <!-- Game data catalog reference (by section type) -->
    <Actor   id="{catalog_name}"/>
    <Sound   id="{catalog_name}"/>
    <Terrain id="{catalog_name}"/>
    <Unit    id="{catalog_name}"/>
    <User    id="{catalog_name}"/>
</Preload>
```

### Element Types

#### `<Asset>` — Raw Asset File

Preloads a specific file from the archive or filesystem.

| Attribute | Required | Description |
|-----------|----------|-------------|
| `path` | yes | Asset file path (backslash or forward slash) |
| `Type` | yes | Asset type hint for the loader |

Known `Type` values:

| Type | Description |
|------|-------------|
| `Image` | Texture/image file (`.dds`, `.tga`, `.jpg`) |

#### Catalog Reference Elements

Each element name corresponds to a game data catalog section. The `id` attribute names a specific entry in that catalog.

| Element | Catalog | Typical Entries |
|---------|---------|-----------------|
| `<Actor>` | Actor catalog | UI harnesses, visual effect actors, `SYSTEM_ActorConfig` |
| `<Sound>` | Sound catalog | Sound effects, ambient sounds |
| `<Terrain>` | Terrain catalog | Terrain tilesets (e.g. `AvernusEx1`) |
| `<Unit>` | Unit catalog | Game units (e.g. `Viking`, `MothershipBase`) |
| `<User>` | User data catalog | Custom data tables (e.g. `GameplayData`, `Achievements`) |

### Example

```xml
<?xml version="1.0" encoding="utf-8"?>
<Preload>
    <Asset path="assets\textures\ui_wol_achievementicons_sheet1.dds" Type="Image"/>
    <Actor id="SYSTEM_ActorConfig"/>
    <Sound id="UI_Achievement"/>
    <Terrain id="AvernusEx1"/>
    <Unit id="Viking"/>
    <Unit id="MothershipBase"/>
    <User id="GameplayData"/>
    <User id="Achievements"/>
</Preload>
```

## Relationship to PreloadAssetDB.txt

Both files declare assets for preloading but at different granularity levels:

| Aspect | Preload.xml | PreloadAssetDB.txt |
|--------|------------|-------------------|
| Format | XML | INI-style text |
| Granularity | High-level: catalog entry or raw file | Low-level: per-entry dependency graph with Actor/Model/Sound/Texture refs |
| Content | What to preload | What to preload + all transitive dependencies |
| Origin | Editor-generated | Build-system-generated |
| Parser | XML parser (`sub_14166CAA0`) | Text parser (`sub_1424A3260`) |

The combined loader (`Preload__LoadAndStream` at `0x14114E790`) reads Preload.xml first (pass 1), then PreloadAssetDB.txt (pass 2) from every loaded archive. Results are merged before NGDP streaming begins.

## Relationship to DocumentInfo `<Preload>`

The `<Preload>` section in [DocumentInfo](document-info.md) also declares preload hints, but uses a different format with type-prefixed strings:

| DocumentInfo `<Preload>` | Preload.xml equivalent |
|--------------------------|----------------------|
| `GameLink:Unit;Viking` | `<Unit id="Viking"/>` |
| `GameLink:Sound;UI_Achievement` | `<Sound id="UI_Achievement"/>` |
| `GameLink:User;GameplayData` | `<User id="GameplayData"/>` |
| `AssetFile;Assets\Textures\icon.dds` | `<Asset path="Assets\Textures\icon.dds" Type="Image"/>` |

DocumentInfo preload entries are parsed during document metadata loading (earlier in the pipeline), while Preload.xml is processed during the dedicated preload streaming phase.

## Load Pipeline

See [preload-asset-db.md](preload-asset-db.md) for the full `Preload__LoadAndStream` pipeline documentation.

## Globals

| Address | Name | Type | Purpose |
|---------|------|------|---------|
| `0x14436BD60` | `g_PreloadXml_TypeName` | `SSOString260` | Holds `"Preload.xml"` for serialization catalog |
| `0x14436BE70` | `g_PreloadXml_TypeId` | `uint32` | Derived type ID |
