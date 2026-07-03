# SC2 Archive System

The engine organises all game content into a hierarchy of archives. A top-level archive (`.SC2Mod`, `.SC2Campaign`, etc.) contains up to 27 sub-archives arranged in a 3 × 9 matrix. `CDependencyManager` decides which top-level archives to open and in what order; `ArchiveManager__OpenByPath` opens each one; the VFS reader framework resolves individual files through a priority-sorted reader list.

---

## Archive Types

File extensions are stored in the `PathRoot` configuration singleton. The extensions relevant to the archive system are:

| Extension | Purpose |
|-----------|---------|
| `.SC2Assets` | Asset sub-archive (textures, models, sounds) |
| `.SC2Data` | Data sub-archive (game data, scripts, strings) |
| `.SC2Mod` | Mod archive — extension used as the primary dependency unit |
| `.SC2Campaign` | Campaign archive — treated identically to `.SC2Mod` at the archive layer |
| `.SC2Map` | Map archive — a self-contained playable map |
| `.SC2Replay` | Replay recording |
| `.SC2Save` | Saved game |
| `.SC2Archive` | Generic archive (used by the shader archive) |
| `.SC2Layout` | UI layout file (loaded from inside archives) |
| `.SC2Style` | UI style/font file |

`PathRoot` struct layout (selected fields):

```c
struct PathRoot {                             // 1232 bytes (0x4D0)
  /* +0x058 */ char*    ext_assets;           // ".SC2Assets"
  /* +0x060 */ char*    ext_data;             // ".SC2Data"
  /* +0x068 */ char*    ext_bank;             // ".SC2Bank"
  /* +0x070 */ char*    ext_campaign;         // ".SC2Campaign"
  /* +0x088 */ char*    ext_interface;        // ".SC2Interface"
  /* +0x090 */ char*    ext_map;              // ".SC2Map"
  /* +0x098 */ char*    ext_mod;              // ".SC2Mod"
  /* +0x0A0 */ char*    ext_replay;           // ".SC2Replay"
  /* +0x0A8 */ char*    ext_save;             // ".SC2Save"
  /* +0x0B0 */ char*    ext_layout;           // ".SC2Layout"
  /* +0x0C0 */ char*    ext_style;            // ".SC2Style"
  /* +0x178 */ char*    base_maps_dir;        // "Base.SC2Maps"
  /* +0x360 */ char*    base_data_dir;        // "Base.SC2Data"
  /* +0x368 */ char*    game_strings;         // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
  /* +0x470 */ char*    shader_archive;       // "Shaders.SC2Archive"
  /* +0x348 */ char*    desc_index_layout;    // "UI/Layout/DescIndex.SC2Layout"
  /* +0x350 */ char*    font_styles;          // "UI/FontStyles.SC2Style"
  /* +0x358 */ char*    font_styles_localized;// "LocalizedData/FontStyles.SC2Style"
};
```

---

## Sub-Archive Structure

### The 3 × 9 = 27 Sub-Slot Layout

For every top-level archive opened by `ArchiveManager__OpenByPath`, the engine attempts to open up to 27 sub-archives. These are arranged as an outer loop of **3 tiers** × an inner loop of **9 sub-archive types**.

The 9 sub-archive types are defined by static suffix, fallback, and type tables:

| Slot (subtype) | Path Suffix | Fallback Slot | Type | Required | Description |
|----------------|-------------|---------------|------|----------|-------------|
| 0 | *(root path itself)* | — | root | YES | Root archive, locale-0 slot |
| 1 | *(root path itself)* | — | root | YES | Root archive, locale-1 fallback slot |
| 2 | *(root path itself)* | — | root | YES | Root archive, data-fallback slot |
| 3 | `Base.SC2Assets` | → [0] | named | no | Base product asset archive |
| 4 | `Base.SC2Data` | → [0] | named | no | Base product data archive |
| 5 | `<locale>.SC2Assets` | → [1] | locale | no | Locale-specific assets |
| 6 | `<locale>.SC2Data` | → [2] | locale | no | Locale-specific data |
| 7 | `Teen.SC2Assets` | → [0] | named | no | Teen-rated content overlay |
| 8 | `Team.SC2Assets` | → [0] | named | no | Team / eSports content |

Placeholders substituted at runtime:
- `<locale>` → the active locale tag (e.g. `"enUS"`), from `g_LocaleTag`
- The product extension suffix (`SC2Assets`, `SC2Data`) is substituted from the product extension table

**Fallback chain:** locale slots fall back to the corresponding root slot — slot 5 falls back to slot 1 (locale-1), slot 6 falls back to slot 2 (data-fallback). This means if `enUS.SC2Assets` is absent, the engine uses the root archive for that slot instead.

**Tier loop:** the outer 3-tier loop generates a complete set of 9 sub-archives per tier. Each tier is checked independently; tiers can represent base, patch, and override layers.

### Sub-Archive Loading Matrix — Concrete Example

Loading `Mods/Liberty.SC2Mod` with locale `enUS` opens (per tier):

```
Mods/Liberty.SC2Mod/                     ← root × 3 tiers (slots 0, 1, 2)
Mods/Liberty.SC2Mod/Base.SC2Assets       ← base assets (slot 3)
Mods/Liberty.SC2Mod/Base.SC2Data         ← base data (slot 4)
Mods/Liberty.SC2Mod/enUS.SC2Assets       ← locale assets (slot 5)
Mods/Liberty.SC2Mod/enUS.SC2Data         ← locale data (slot 6)
Mods/Liberty.SC2Mod/Teen.SC2Assets       ← teen overlay (slot 7)
Mods/Liberty.SC2Mod/Team.SC2Assets       ← team overlay (slot 8)
  × 3 tiers
= up to 27 sub-archive attempts total
```

### Numbered Variants (SubArchiveNode)

Within each sub-archive slot, the engine also enumerates up to **999 numbered variants**. After opening `Base.SC2Assets`, it tries `Base.SC2Assets1`, `Base.SC2Assets2`, … `Base.SC2Assets999`. Each variant that opens successfully is inserted as a `SubArchiveNode` in a singly-linked list hanging off the `ArchiveSubSlot`.

```c
struct SubArchiveNode {               // 24 bytes (heap-allocated)
    /* +0x00 */ SubArchiveNode *next; // next node; bit 0 set = terminal marker
    /* +0x08 */ VFS__ArchiveReader *reader;
    /* +0x10 */ int             open_count;
    /* +0x14 */ int             _pad_14;
};
```

The linked list uses **tagged pointers**: bit 0 of the `next` field marks the last node (`next = self | 1`). Walk with `next & ~1`; stop when `next & 1`.

### ArchiveHandle and ArchiveSubSlot

Each opened top-level archive is tracked as a 912-byte `ArchiveHandle`:

```c
struct ArchiveHandle {                // 912 bytes (0x390)
    /* +0x000 */ char              path[16];     // SSOString header — archive path
    /* +0x010 */ struct ReaderSlot root_slot;    // 16 B — root reader
    /* +0x020 */ struct ArchiveSubSlot sub[27];  // 864 B — 27 sub-archive slots (32 B each)
    /* +0x380 */ int               parent_index; // index in ArchiveDatabase.handles[]
    /* +0x384 */ char              is_new;       // 1 if freshly allocated
    /* +0x388 */ __int64           hash_next;    // hash-cache linked list
};

struct ArchiveSubSlot {               // 32 bytes
    /* +0x00 */ __int64           serial;        // archive serial number
    /* +0x08 */ VFS__ArchiveReader *reader;      // primary reader for this slot
    /* +0x10 */ int               open_count;
    /* +0x14 */ int               _pad_14;
    /* +0x18 */ SubArchiveNode   *sub_list;      // linked list of numbered variants
};

struct ReaderSlot {                   // 16 bytes
    /* +0x00 */ VFS__ArchiveReader *reader;      // NULL = empty
    /* +0x08 */ int      open_count;             // active CFile::Open references
    /* +0x0C */ int      _pad_0C;
};
```

All open archive handles are stored in the `ArchiveDatabase`:

```c
struct ArchiveDatabase {              // 32 bytes
    /* +0x00 */ int           base_tier_offset;  // normally 0
    /* +0x08 */ unsigned int  count;
    /* +0x10 */ unsigned int  capacity;
    /* +0x14 */ int           growth_flags;      // bit 31 = use heap allocator
    /* +0x18 */ ArchiveHandle **handles;
};
```

---

## Builtin Mod Descriptors

The engine contains a 22-entry `ModDescriptor` table compiled into the binary. This table is static configuration data; it is not iterated at runtime by the dependency manager but is the authoritative list of recognised expansion/campaign/mod identities.

```c
struct ModDescriptor {               // 32 bytes (0x20)
    /* +0x00 */ const char *name;    // short key: "Core", "LibertyMod", …
    /* +0x08 */ const char *path;    // archive path: "Mods/Core.SC2Mod", …
    /* +0x10 */ uint32_t   type_flags; // see bit definitions below
    /* +0x14 */ uint32_t   era_idx;  // 0 = WoL/none, 1 = HotS, 2 = LotV
    /* +0x18 */ uint32_t   fourcc;   // LE FourCC brand tag; 0 = none
    /* +0x1C */ uint32_t   _pad;
};
```

**`type_flags` bit definitions:**

| Bit | Value | Meaning |
|-----|-------|---------|
| 0 | `0x01` | Single-player mod |
| 1 | `0x02` | Multiplayer mod |
| 2 | `0x04` | Campaign |
| 3 | `0x08` | Story campaign |
| 4 | `0x10` | Misc / optional |
| 5 | `0x20` | Glue / UI mod |
| 6 | `0x40` | Co-op component |
| — | `0x61` | Co-op combined (`0x40 | 0x20 | 0x01`) |

**Full 22-entry table:**

| # | Name | Path | type_flags | era_idx | FourCC |
|---|------|------|-----------|---------|--------|
| 0 | Core | Mods/Core.SC2Mod | 0x00 | 0 | — |
| 1 | LibertyMod | Mods/Liberty.SC2Mod | 0x01 | 0 | WoL |
| 2 | LibertyMultiMod | Mods/LibertyMulti.SC2Mod | 0x02 | 0 | WoLX |
| 3 | LibertyCampaign | Campaigns/Liberty.SC2Campaign | 0x04 | 0 | — |
| 4 | LibertyStoryCampaign | Campaigns/LibertyStory.SC2Campaign | 0x08 | 0 | — |
| 5 | SwarmMod | Mods/Swarm.SC2Mod | 0x01 | 1 | HotS |
| 6 | SwarmMultiMod | Mods/SwarmMulti.SC2Mod | 0x02 | 1 | HoSX |
| 7 | SwarmCampaign | Campaigns/Swarm.SC2Campaign | 0x04 | 1 | — |
| 8 | SwarmStoryCampaign | Campaigns/SwarmStory.SC2Campaign | 0x08 | 1 | — |
| 9 | VoidMod | Mods/Void.SC2Mod | 0x01 | 2 | LotV |
| 10 | VoidMultiMod | Mods/VoidMulti.SC2Mod | 0x02 | 2 | LoVX |
| 11 | VoidCampaign | Campaigns/Void.SC2Campaign | 0x04 | 2 | — |
| 12 | VoidStoryCampaign | Campaigns/VoidStory.SC2Campaign | 0x08 | 2 | — |
| 13 | War3 | Mods/War3.SC2Mod | 0x10 | 0 | — |
| 14 | NovaStoryAssets | Mods/NovaStoryAssets.SC2Mod | 0x10 | 0 | — |
| 15 | StarCoop | Mods/StarCoop/StarCoop.SC2Mod | 0x61 | 0 | — |
| 16 | Glue | Mods/Glue.SC2Mod | 0x20 | 0 | Glue |
| 17 | BalanceMultiMod | Mods/BalanceMulti.SC2Mod | 0x02 | 2 | Blnc |
| 18 | WarCoop | Mods/WarCoop.SC2Mod | 0x10 | 0 | — |
| 19 | WarClassic | Mods/WarCoop/WarClassic.SC2Mod | 0x01 | 0 | — |
| 20 | WarClassicSystem | Mods/WarCoop/WarClassicSystem.SC2Mod | 0x01 | 0 | — |
| 21 | WarCoopData | Mods/WarCoop/WarCoopData.SC2Mod | 0x61 | 0 | — |

The "X"-suffixed FourCCs (`WoLX`, `HoSX`, `LoVX`) are the cross-expansion multiplayer mod tags.

---

## Expansion Eras

Three expansion eras are defined, each with a name string and an integer ID:

```c
struct EraEntry {                    // 16 bytes
    /* +0x00 */ const char *name;    // era name
    /* +0x08 */ uint64_t    era_id;  // integer identifier
};
```

| Era | Internal Name | ID (decimal) |
|-----|--------------|--------------|
| Wings of Liberty | "Liberty" | 162 (0xA2) |
| Heart of the Swarm | "Swarm" | 259 (0x103) |
| Legacy of the Void | "Void" | 261 (0x105) |

### Expansion Base Mods

Four expansion base mods are listed in the `PathRoot` for probing. Each has a `skip_check` flag controlling whether the engine verifies the mod's presence on disk:

```c
struct ExpansionBaseMod {                    // 16 bytes
    /* +0x00 */ const char    *path;         // mod path string
    /* +0x08 */ unsigned __int64 skip_check; // 0 = disk check required; non-zero = skip
};
```

| # | Path | Skip |
|---|------|------|
| 0 | `Mods/Liberty.SC2Mod` | 0 |
| 1 | `Mods/Swarm.SC2Mod` | 0 |
| 2 | `Mods/Void.SC2Mod` | 0 |
| 3 | `Mods/VoidMulti.SC2Mod` | 0 |

`CDependencyManager__IsBaseModPresent` probes each entry by constructing the path `<mod_path>/Base.SC2Data` and checking for its existence on disk. Iteration stops at the first missing mod.

### Multi-Mod Chain Entries

Four entries define the stacking order for multiplayer mods, controlled at runtime by the `meleeMod` CVar:

```c
struct MultiModEntry {               // 16 bytes
    /* +0x00 */ const char *path;    // mod archive path
    /* +0x08 */ uint64_t requires_prev; // 0 = standalone, 1 = stacks on previous
};
```

| # | Path | requires_prev | Notes |
|---|------|---------------|-------|
| 0 | `Mods/LibertyMulti.SC2Mod` | 0 | Always loadable independently |
| 1 | `Mods/SwarmMulti.SC2Mod` | 1 | Requires LibertyMulti |
| 2 | `Mods/VoidMulti.SC2Mod` | 1 | Requires SwarmMulti |
| 3 | `Mods/BalanceMulti.SC2Mod` | 1 | Requires VoidMulti |

Multi-mod expansion names: `{"Liberty", "Swarm", "Void", "Balance"}`.

---

## Dependency Ordering

`CDependencyManager` maintains a list of `DependencyEntry` records — one per loaded mod archive. It decides which archives to load, in what order, and delegates the actual opening to `ArchiveManager__OpenByPath`.

```c
struct CDependencyManager {          // 72 bytes (0x48)
    /* +0x00 */ void                *vtable;
    /* +0x08 */ unsigned int         entry_count;  // loaded mod count
    /* +0x10 */ __int64              field_10;
    /* +0x18 */ struct DependencyEntry *entries;   // array, 352 bytes per entry
    /* +0x20 */ char                 field_20;
    /* +0x21 */ char                 ngdp_flag;    // NGDP session active
    /* +0x28 */ char                 dep_notif[16];
    /* +0x38 */ char                 load_notif[16];
};

struct DependencyEntry {             // 352 bytes (0x160)
    /* +0x000 */ struct SSOString260 path;         // mod archive path
    /* +0x110 */ unsigned int        path_byte_len;
    /* +0x114 */ int                 path_dot_pos; // -1 = not computed
    /* +0x128 */ int                 chain_flag;   // 0 = standalone, 1 = chained
    /* +0x12C */ char                ngdp_key[16]; // NGDP CDN root key
    /* +0x140 */ unsigned __int64    archive_handle;
    /* +0x148 */ char                post_data[24];
};
```

### Archive Lookup Cache

`ArchiveManager__LookupByHash` uses an `ArchiveHashCache` (keyed by Jenkins hash of the archive path) to locate previously opened `ArchiveHandle` instances without re-scanning `ArchiveDatabase`. When the same mod path is opened a second time, the cache hit returns the existing handle immediately. The cache is linked via the `hash_next` field at `ArchiveHandle+0x388`.

### Core Always First

`Game__StartupInit` opens the initial core archive (`Mods/Core.SC2Mod`) before `CDependencyManager` is invoked. All subsequently loaded mod archives receive a higher slot index in `ArchiveDatabase` and therefore higher priority, so they override core content by design.

### Expansion Base Mod Probing

`CDependencyManager__ResolveExpansionMods` iterates the `expansion_base_mods` table in order (Liberty → Swarm → Void → VoidMulti):

```c
void ResolveExpansionMods(CDependencyManager *dep_manager) {
    PathRoot *root = PathRoot__GetSingleton();
    uint32_t count = root->expansion_base_mod_count;  // PathRoot+0x3C0

    for (uint32_t i = 0; i < count; i++) {
        ExpansionBaseMod *entry = &root->expansion_base_mods[i];
        if (!CDependencyManager__IsBaseModPresent(entry))
            break;   // stop at first missing expansion

        if (ModPath__MatchAndValidate(entry->path, ...))
            break;   // found active expansion
    }

    CDependencyManager__Refresh(dep_manager, result_list, ...);
}
```

The first expansion mod whose `Base.SC2Data` sub-archive is absent on disk terminates the probe. This means a Wings of Liberty-only install loads Liberty but not Swarm or Void.

### Multi-Mod Chain Resolution

`CDependencyManager__ResolveMultiModChain` is called with the value of the `meleeMod` CVar (default `"Void"`):

1. Iterate `MultiModEntry` table **backward** (BalanceMulti → LibertyMulti).
2. Substring-match `meleeMod` value against each entry's path string.
3. On match (e.g. `"Void"` matches `"Mods/VoidMulti.SC2Mod"`): mark found.
4. For the matched entry and all entries below it: check `requires_prev` and queue for loading via `CDependencyManager__QueueModLoad`.

Example: `meleeMod=Swarm` loads `LibertyMulti` + `SwarmMulti` only. `meleeMod=Void` loads `LibertyMulti` + `SwarmMulti` + `VoidMulti`.

### Locale Dependency Chains

The 21-entry `LocaleModEntry` table provides per-mod dependency chains used when opening locale sub-archives. Each entry is a 5-pointer tuple: the mod's own path followed by up to 4 parent paths:

```c
struct LocaleModEntry {              // 40 bytes (0x28)
    /* +0x00 */ const char *mod;     // this mod's path
    /* +0x08 */ const char *parent[4]; // dependency chain (NULL-terminated)
};
```

**Full 21-entry table:**

| # | Primary Mod | Dependencies (load order) |
|---|-------------|--------------------------|
| 0 | Mods/Liberty.SC2Mod | — |
| 1 | Mods/LibertyMulti.SC2Mod | Liberty |
| 2 | Campaigns/Liberty.SC2Campaign | Liberty |
| 3 | Campaigns/LibertyStory.SC2Campaign | Liberty Campaign |
| 4 | Mods/Swarm.SC2Mod | Liberty |
| 5 | Mods/SwarmMulti.SC2Mod | Swarm |
| 6 | Campaigns/Swarm.SC2Campaign | Liberty Campaign, Swarm |
| 7 | Campaigns/SwarmStory.SC2Campaign | Swarm Campaign |
| 8 | Campaigns/SwarmDev.SC2Campaign | SwarmStory Campaign |
| 9 | Mods/Void.SC2Mod | Swarm |
| 10 | Mods/VoidMulti.SC2Mod | Void |
| 11 | Campaigns/Void.SC2Campaign | Swarm Campaign, Void |
| 12 | Campaigns/VoidStory.SC2Campaign | Void Campaign |
| 13 | Mods/War3.SC2Mod | — |
| 14 | Mods/NovaStoryAssets.SC2Mod | Void Campaign |
| 15 | Mods/Glue.SC2Mod | — |
| 16 | Mods/BalanceMulti.SC2Mod | Void |
| 17 | Mods/StarCoop/StarCoop.SC2Mod | Void Campaign |
| 18 | Mods/WarCoop/WarClassic.SC2Mod | Liberty, War3 |
| 19 | Mods/WarCoop/WarClassicSystem.SC2Mod | WarClassic |
| 20 | Mods/WarCoop/WarCoopData.SC2Mod | WarClassicSystem |

`LocaleMod__ResolveDependencyChain` finds the entry for a given mod path and walks `parent[0..3]`, building a dependency list in parent-first order (e.g. for `VoidStory`: first loads `Void Campaign`'s locale chain, then `VoidStory`'s own locale data).

`LocaleMod__HasEntry` is called before opening any archive; if the mod has no locale table entry, locale sub-archives (slots 5–6) are skipped.

### Load Pipeline (4 Phases)

`SessionMod__LoadAll` runs four phases after dependency resolution:

```
Phase 1 — Load initial mod descriptors
  For each descriptor in the mod descriptor table:
    → SessionMod__LoadDescriptor  (load descriptor file from archive)

Phase 2 — Iterate session mod list (descriptor loading)
  For each entry:
    → ArchiveManager__FindReaderForFile  (archive path match)
    → LocaleMod__HasEntry               (locale availability filter)
    → ModCatalog__HasMod                (registry check, if locale flags set)
    → SessionMod__LoadDescriptor        (load descriptor file)

Phase 3 — Iterate session mod list (mod activation)
  For each entry (same filters as Phase 2):
    → SessionMod__ActivateMod           (activate mod data / Galaxy scripts)

Phase 4 — Load additional mod-specific assets
  For each entry in additional asset table:
    → SessionMod__ActivateModAsset

→ SessionMod__PostLoadDescriptors  (if any descriptors were loaded)
→ SessionMod__PostActivation
→ SessionMod__PostActivation2
→ SessionMod__FinalizeSession
```

### Refresh Diff Algorithm

`CDependencyManager__Refresh` is called whenever the active dependency set changes (expansion probe, map load, etc.). It diffs the old and new lists to avoid unnecessary unloading:

```c
bool Refresh(CDependencyManager *self, void *new_dep_list,
             NGDP_Key *root_key, int unload_mode, int load_mode, int refresh) {

    // 1. Find last matching entry between old and new lists
    int match_point = -1;
    for (int i = 0; i < old_count && i < new_count; i++) {
        if (old_entries[i].path != new_entries[i].path) break;
        match_point = i;
    }

    // 2. Unload diverging entries from old list (reverse order)
    for (int i = old_count - 1; i > match_point; i--)
        Unload(self, &old_entries[i]);

    // 3. Update NGDP root key if changed
    // 4. Load new entries from after the match point
    for (int i = match_point + 1; i < new_count; i++)
        Load(self, &new_entries[i], is_chained, scope, check_locale);

    // 5. RefreshResourceCache if requested
}
```

Only entries that differ from the matched prefix are reloaded. Archives shared between old and new states are not touched.

### ModPath Validation Algorithm

`ModPath__MatchAndValidate` is the central validation function called for every mod path before opening:

1. Normalise the path (compute hash from `SSOString`).
2. Check if the mod is already registered — if so, return immediately.
3. Call `LocaleMod__BuildDependencyList` to resolve locale parent chain.
4. If no locale entry found, call `ModPath__ResolveFallback` (returns not-found error `537067531`).
5. If the path matches the active locale tag suffix, adjust state via `ModPath__AdjustForLocale`.
6. Collect sub-dependencies from the dependency context.
7. **Recurse** into each sub-dependency (stride 560 bytes per entry), calling `ModPath__MatchAndValidate` for each. Recursion depth is bounded by the dependency chain (typically 3–4 levels: Core → Liberty → Swarm → Void).
8. Construct `"Base.SC2Data"` path and verify it exists via `ArchiveManager__VerifyBaseArchive__Stub`.
9. On success, register the validated path into the dependency output.

### CDependencyManager::Load

```c
bool Load(CDependencyManager *self, SSOString *mod_path,
          int is_chained, NotifScope *scope, int check_locale) {

    // 1. Already loaded?
    for (uint32_t i = 0; i < self->entry_count; i++) {
        if (path_equal(self->entries[i].path, mod_path))
            return true;
    }

    // 2. Check locale availability
    bool has_locale = LocaleMod__HasEntry(mod_path);
    uint32_t flags = 0x11;
    if (check_locale && has_locale) {
        flags = 0x10;
    } else if (has_locale && NGDP__IsSessionActive()) {
        flags |= 0x20;   // locale data present on disk
    } else {
        flags &= ~0x20;  // no locale
    }

    // 3. Open archive and all sub-archives (→ Archive Priority System)
    ArchiveManager__OpenByPath(&g_ArchiveDatabase, mod_path, &handle, &flags, &name);

    // 4. Record dependency entry
    DependencyEntry *entry = &self->entries[self->entry_count++];
    entry->path = mod_path;
    entry->archive_handle = handle;
    entry->chain_flag = is_chained;

    // 5. Register and activate
    self->vtable->RegisterDependency(self, handle);
    self->vtable->ActivateDependency(self, handle, 0, is_chained, scope);
}
```

Locale flags flow into `ArchiveManager__OpenByPath` where they determine which sub-archive slots (locale slots 5–6) are attempted:
- `bit 0 clear` = locale data available → load locale sub-archives
- `bit 0 set` = no locale data → skip locale sub-archives

### Locale Flags and Archive Loading

When `LocaleMod__HasEntry` returns true for a given mod path, the engine sets flag bits on the `open_flags` parameter passed to `ArchiveManager__OpenByPath`. These bits control which sub-archive slots (locale-specific slots 5–6) are attempted:

| Source | Flag Bit | Meaning |
|--------|----------|---------|
| `CDependencyManager::Load` | `0x10` set, bit 0 clear | Locale table entry found; load locale sub-archives (slots 5–6) |
| `CDependencyManager::Load` | `0x10` + `0x20` | Locale entry found AND NGDP session active (locale data confirmed on CDN) |
| `CDependencyManager::OpenModArchives` | bit 0 clear | Locale data available → attempt locale sub-archives |
| `CDependencyManager::OpenModArchives` | bit 0 set | No locale entry → skip locale sub-archives entirely |

Mods that lack a `LocaleModEntry` (i.e. `LocaleMod__HasEntry` returns false) have locale sub-archives skipped unconditionally, even if locale files happen to exist on disk. The `LocaleModEntry` table is the authoritative gating mechanism for locale archive loading.

---

## Launch and Mod-Selection CVars

Four `CVariable` instances control game launch behavior and mod loading. Priority order for mod loading: **testmod → extramods → meleeMod**. The `run` CVariable is separate — it specifies what to launch rather than which mods to load.

### `-run`

Specifies a file path to launch directly into a game, replay, or saved game. Processed every frame by the game loop; parsed by extension:

| Extension | Mode | Action |
|-----------|------|--------|
| `.SC2Map` | 1 | Launch map/game — also reads race and difficulty CVars |
| `.SC2Replay` | 2 | Play replay |
| `.SC2Save` | 3 | Load saved game |

Default: empty string. Example: `-run "Maps/MyMap.SC2Map"`.

### `-testmod`

Highest-priority mod override. When non-empty, its paths are processed **first** in `CDependencyManager::Refresh` and `CDependencyManager::ResolveMods`, before `extramods` or `meleeMod`. Values are `;`-separated paths (e.g. `"Mods/MyTestMod.SC2Mod;Mods/AnotherMod.SC2Mod"`).

Default: empty string. Can also be set programmatically during map loading.

### `-meleeMod`

Selects which expansion's multiplayer mod stack to activate. Matched against the `MultiModEntry` table (backward iteration, substring match):

| `-meleeMod` value | Mods loaded |
|-------------------|-------------|
| `"Liberty"` | `LibertyMulti` |
| `"Swarm"` | `LibertyMulti` + `SwarmMulti` |
| `"Void"` | `LibertyMulti` + `SwarmMulti` + `VoidMulti` |
| `"Balance"` | `LibertyMulti` + `SwarmMulti` + `VoidMulti` + `BalanceMulti` |

Default: `"Void"` (the latest expansion). Can be overridden from the network during session setup (received in session message handler).

### `-extramods`

Additional mod archive paths to load (comma-separated). Consumed by `CDependencyManager::ResolveMods` as a secondary mod loading step, after `testmod` but before `meleeMod`.

Default: empty string.

---

## Archive Priority System

### Priority Formula

Every `VFS__ArchiveReader` carries a `priority` field at struct offset `+0x37C`. It is computed when each sub-archive is opened:

```
priority = 100 * (db_slot + 1) + 10 * subtype + tier
```

Where:
- `db_slot` = index of this `ArchiveHandle` in `ArchiveDatabase.handles[]` (assigned in open order)
- `subtype` = inner loop variable, range 0–8 (matches the slot table above)
- `tier` = outer loop variable, range 0–2

**Priority offsets by subtype (within one db_slot):**

| Subtype | Archive type | Offset (tier 0 / 1 / 2) |
|---------|-------------|--------------------------|
| 0 | root locale-0 | +0 / +1 / +2 |
| 1 | root locale-1 | +10 / +11 / +12 |
| 2 | root locale-2 | +20 / +21 / +22 |
| 3 | Base.SC2Assets | +30 / +31 / +32 |
| 4 | Base.SC2Data | +40 / +41 / +42 |
| 5 | `<locale>`.SC2Assets | +50 / +51 / +52 |
| 6 | `<locale>`.SC2Data | +60 / +61 / +62 |
| 7 | Teen.SC2Assets | +70 / +71 / +72 |
| 8 | Team.SC2Assets | +80 / +81 / +82 |

**Concrete example** — three archives at db_slots 0, 1, 2, tier 0:

```
Team.SC2Assets slot 2  =  300 + 80  =  380   (highest priority — searched first)
Teen.SC2Assets slot 2  =  300 + 70  =  370
<locale>.SC2Data slot 2 = 300 + 60  =  360
…
Team.SC2Assets slot 1  =  200 + 80  =  280
…
Team.SC2Assets slot 0  =  100 + 80  =  180
root locale-0 slot 0   =  100 + 0   =  100   (lowest — searched last)
```

**Key property:** the 100-point per-slot stride exceeds the maximum within-slot range (82 + 2 = 84). Therefore, **a later-loaded archive's lowest-priority sub-archive always outranks an earlier archive's highest-priority sub-archive**. A mod loaded after the base game completely overrides the base game content for every sub-archive type.

### Serial Number (Tie-Breaking)

Each reader also receives a monotonically-increasing serial number assigned by `_InterlockedIncrement` at open time. When two readers share the same `priority` value, the higher serial (opened later) wins.

### How Priority Affects File Lookup

The reader list is built in descending order: highest priority first. Walking front-to-back, the first reader where `FindFile` succeeds provides the file. This means:

- `Team.SC2Assets` / `Teen.SC2Assets` (subtype 8/7, highest offset) override locale and base content within the same archive slot.
- Locale sub-archives (`<locale>.SC2Data`, `<locale>.SC2Assets`, subtype 6/5) override the corresponding base sub-archives (subtype 4/3).
- A later-registered archive (higher `db_slot`) overrides all sub-archives of earlier archives, regardless of sub-archive type.

---

## File Resolution

### 4-Step Lookup

When any file is requested through the VFS:

1. **Build sorted reader list** — `ArchiveManager__BuildList` collects all open readers from all `ArchiveHandle` entries and sorts them descending by `priority`, then by `serial` (tie-break).
2. **Advance to first enabled reader** — disabled readers (those where `IsEnabled()` returns false) are skipped.
3. **Walk highest-priority-first** — for each enabled reader, call `vtable[4] FindFile(reader, name_hash, flags, &out)`.
4. **Return first match or error** — the first reader where `FindFile` succeeds provides the file. If no reader matches, error `537067531` ("not found") is returned.

### Reader Backends

Three concrete backends implement the `ArchiveReader` interface:

```c
struct VFS__ArchiveReader {          // 904 bytes (abstract base)
    /* +0x000 */ VFS__ArchiveReader__vtbl *vtable;
    /* +0x008 */ __int64       slot_index;
    /* +0x010 */ int           flags;        // serial number (assigned at open time)
    /* +0x018 */ SSOString260  inner_path;
    /* +0x138 */ SSOString260  archive_path;
    /* +0x258 */ SSOString260  fs_path;
    /* +0x378 */ int           open_flags2;
    /* +0x37C */ int           priority;     // sort key for file resolution
    /* +0x380 */ __int64       parent_handle;
};
```

| Backend | Class | GetType() | Size | Notes |
|---------|-------|-----------|------|-------|
| MPQ | `VFS__MPQDirReader` | 1 | 944 B | `is_mpq=1` — Storm/SFile packed archive |
| DIR | `VFS__MPQDirReader` | 1 | 944 B | `is_mpq=0` — loose filesystem directory |
| NGDP | `VFS__NGDPEntry` | 2 | 920 B | CASC/CDN content-addressed storage (see ngdp-casc.md) |

**NGDP backend:** When an active NGDP/CASC session is present, `VFS__ArchiveManager__OpenReader` first checks whether the archive path exists in the CDN index. If found, a `VFS__NGDPEntry` reader is allocated instead of `VFS__MPQDirReader`. NGDP readers extend `VFS__ArchiveReader` by 16 bytes (920 bytes total) with a `sort_key`, `state_flags`, and a `file_entry_ptr` to the CDN session node.

### Reader Selection Logic

`VFS__ArchiveManager__OpenReader` selects the backend automatically:

```c
void OpenReader(ArchiveSlot *slot, SSOString *path, int *flags,
                int priority, VFS__ArchiveReader *parent) {
    if (VFS__NGDP__GetSession() && VFS__NGDP__FindFile(session, path, &idx)) {
        // Content exists on CDN → NGDP reader
        VFS__NGDPEntry *r = alloc(920);
        VFS__NGDPEntry__Ctor(r, ...);
        VFS__NGDPEntry__Open(r, idx);
    } else {
        // Local path → SFile auto-detects MPQ vs DIR
        VFS__MPQDirReader *r = alloc(944);
        VFS__MPQDirReader__Ctor(r, ...);
        VFS__MPQDirReader__Open(r);
        // After SFileOpenArchive: SFileIsArchiveMPQ sets r->is_mpq
    }
}
```

**MPQ vs DIR distinction** (both use `VFS__MPQDirReader`, `is_mpq` byte at struct offset `+0x394`):

| Behaviour | MPQ (`is_mpq=1`) | DIR (`is_mpq=0`) |
|-----------|-----------------|-----------------|
| File lookup | SFile hash/block table search | `GetFileAttributes` + filesystem scan |
| File read | SFile sector-based decompression | Direct `ReadFile` I/O |
| File create | SFile block allocation | `CreateDirectoryW` + direct write |
| Path resolution | Archive-internal names | `MultiByteToWideChar` → Win32 path |
| Enumeration | MPQ hash table walk (144-byte enumerator) | `FindFirstFile`/`FindNextFile` (128-byte enumerator) |

### VFS__MPQDirReader struct

```c
struct VFS__MPQDirReader {           // 944 bytes (0x3B0)
    // inherited VFS__ArchiveReader (904 bytes) at +0x000..+0x387
    /* +0x388 */ __int64     sfile_handle;  // Storm archive handle
    /* +0x390 */ int         sfile_state;   // bit 0 = disabled
    /* +0x394 */ uint8_t     is_mpq;        // 1 = MPQ, 0 = DIR
    /* +0x398 */ int         buf_size;
    /* +0x39C */ int         buf_capacity;  // default 256 entries
    /* +0x3A0 */ int         buf_flags;
    /* +0x3A8 */ __int64    *read_buf;
};
```

### VFS__NGDPEntry struct

```c
struct VFS__NGDPEntry {              // 920 bytes
    // inherited VFS__ArchiveReader (904 bytes) at +0x000..+0x387
    /* +0x388 */ int         sort_key;      // priority sort key (-1 = unset)
    /* +0x38C */ int         state_flags;   // bit 1 = enabled, bit 0 = in lock list
    /* +0x390 */ __int64     file_entry_ptr;// NGDP file entry / session node
};
```

---

## Extra Mod List

Nine hardcoded paths are stored in `PathRoot` as the "extra mod list". These are optional / supplementary mods not in the base expansion chain:

| # | Path |
|---|------|
| 0 | Campaigns/SwarmStoryUtil.SC2Mod |
| 1 | Mods/Challenges.SC2Mod |
| 2 | Mods/AlliedCommanders.SC2Mod |
| 3 | Mods/VoidPrologue.SC2Mod |
| 4 | Campaigns/SwarmDev.SC2Campaign |
| 5 | Mods/War3Data.SC2Mod |
| 6 | Mods/War3Multi.SC2Mod |
| 7 | Mods/MissionPacks/CampaignCommon.SC2Mod |
| 8 | Mods/MissionPacks/NovaCampaign.SC2Mod |

These are stored at `PathRoot+0x250` (pointer to array) with count at `PathRoot+0x258` = 9.

---

## Campaign Maps

Six `CampaignMapEntry` records point to the `Base.SC2Maps` directories inside campaign archives. They also associate each campaign with its era identifier:

```c
struct CampaignMapEntry {            // 24 bytes (0x18)
    /* +0x00 */ const char *maps_path; // e.g. "Campaigns/Liberty.SC2Campaign/Base.SC2Maps"
    /* +0x08 */ const char *era_name;  // e.g. "Liberty"
    /* +0x10 */ uint64_t    era_id;    // integer era identifier
};
```

| # | Base Maps Path | Era Name | Era ID |
|---|---------------|----------|--------|
| 0 | Campaigns/Liberty.SC2Campaign/Base.SC2Maps | Liberty | 162 (0xA2) |
| 1 | Campaigns/Swarm.SC2Campaign/Base.SC2Maps | Swarm | 259 (0x103) |
| 2 | Campaigns/Void.SC2Campaign/Base.SC2Maps | Void | 261 (0x105) |
| 3 | Mods/NovaStoryAssets.SC2Mod/Base.SC2Maps | Nova1 | 0x4083 |
| 4 | Mods/NovaStoryAssets.SC2Mod/Base2.SC2Maps | Nova2 | 0x4095 |
| 5 | Mods/NovaStoryAssets.SC2Mod/Base3.SC2Maps | Nova3 | 0x4096 |

Stored at `PathRoot+0x478` (pointer) with count at `PathRoot+0x480` = 6.

---

## Key Paths and Conventions

### Directory Names

| Path string | Meaning |
|-------------|---------|
| `Base.SC2Data` | Standard sub-archive name for game data within a mod or campaign archive |
| `Base.SC2Maps` | Sub-directory for base maps within a campaign archive |
| `Base.SC2Assets` | Sub-archive name for binary assets (models, textures, sounds) |

The string `"Base.SC2Data"` is stored twice in `PathRoot`: at `+0x360` (`base_data_dir`) and at `+0x460` (`base_data_dir_2`). `CDependencyManager__IsBaseModPresent` appends this to a mod path to probe for a mod's existence.

### File Paths Loaded from Archives

| Path | Purpose |
|------|---------|
| `UI/Layout/DescIndex.SC2Layout` | Root UI layout index file (`PathRoot+0x348`) |
| `UI/FontStyles.SC2Style` | Global font style definitions (`PathRoot+0x350`) |
| `LocalizedData/FontStyles.SC2Style` | Locale-specific font style overrides (`PathRoot+0x358`) |
| `%locale%.SC2Data/LocalizedData/GameStrings.txt` | Localised game strings; `%locale%` is substituted with the active locale tag (e.g. `enUS.SC2Data/LocalizedData/GameStrings.txt`) (`PathRoot+0x368`) |

### Shader Archive

`Shaders.SC2Archive` (`PathRoot+0x470`) is a standalone archive for compiled shader binaries. It uses the `.SC2Archive` extension rather than `.SC2Mod` or `.SC2Data`.

### Key PathRoot Fields (Archive-Relevant)

```c
struct PathRoot {
  /* +0x0D0 */ LocaleModEntry* locale_mod_table;  // → 21-entry locale dependency table
  /* +0x0D8 */ uint32_t locale_mod_count;         // 21
  /* +0x0E0 */ char*    dev_mod_path;              // "Mods/Dev.SC2Mod"
  /* +0x0E8 */ char*    core_mod_path;             // "Mods/Core.SC2Mod"
  /* +0x118 */ char**   base_mod_paths;            // {"Mods/Liberty.SC2Mod","Mods/Swarm.SC2Mod","Mods/Void.SC2Mod"}
  /* +0x120 */ uint32_t base_mod_count;            // 3
  /* +0x240 */ ModDescriptor* expansion_table;     // → 22-entry ModDescriptor array
  /* +0x248 */ uint32_t expansion_count;           // 22
  /* +0x250 */ char**   extra_mod_list;            // → 9 extra mod paths
  /* +0x258 */ uint32_t extra_mod_list_count;      // 9
  /* +0x360 */ char*    base_data_dir;             // "Base.SC2Data"
  /* +0x368 */ char*    game_strings;              // "%locale%.SC2Data/LocalizedData/GameStrings.txt"
  /* +0x3B8 */ ExpansionBaseMod* expansion_base_mods; // → 4-entry probe table
  /* +0x3C0 */ uint32_t expansion_base_mod_count;  // 4
  /* +0x3D8 */ MultiModEntry* multi_mod_pairs;     // → 4-entry multiplayer mod chain
  /* +0x3E0 */ uint32_t multi_mod_pair_count;      // 4
  /* +0x400 */ char*    multi_replay;              // "Multi.SC2Replay"
  /* +0x430 */ char*    campaign_first_map;        // "Campaign/Void/PStory01.SC2Map"
  /* +0x460 */ char*    base_data_dir_2;           // "Base.SC2Data" (second reference)
  /* +0x468 */ char*    liberty_mod;               // "Mods/Liberty.SC2Mod"
  /* +0x470 */ char*    shader_archive;            // "Shaders.SC2Archive"
  /* +0x478 */ CampaignMapEntry* campaign_map_table; // → 6-entry campaign map table
  /* +0x480 */ uint32_t campaign_map_count;         // 6
};
```
