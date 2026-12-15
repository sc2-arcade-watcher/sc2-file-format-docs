# SC2 Archive System

The engine organises all game content into a hierarchy of archives. A top-level archive (`.SC2Mod`, `.SC2Campaign`, etc.) contains up to 27 sub-archives arranged in a 3 × 9 matrix. The dependency manager (`CDependencyManager`) decides which top-level archives to open and in what order; the archive manager opens each one; the VFS reader framework resolves individual files through a priority-sorted reader list.

---

## Archive Types

The file extensions used by the archive system (`.SC2Assets`, `.SC2Data`, `.SC2Mod`, `.SC2Campaign`, `.SC2Map`, `.SC2Replay`, `.SC2Save`, `.SC2Archive`, `.SC2Layout`, `.SC2Style`, and others) come from the product configuration; see the File Extension Catalog in [product-system.md](product-system.md). `.SC2Campaign` is treated identically to `.SC2Mod` at the archive layer. `.SC2Archive` is used by the standalone shader archive.

---

## Sub-Archive Structure

### The 3 × 9 = 27 Sub-Slot Layout

For every top-level archive that is opened, the engine attempts to open up to 27 sub-archives. These are arranged as an outer loop of **3 tiers** × an inner loop of **9 sub-archive types**.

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
- `<locale>` → the client locale tag (e.g. `"enUS"`), probed when the archive is opened. The `<product>` tag substituted into other sub-archive names is the product short name (`"SC2"`), not the locale.
- The product extension suffix (`SC2Assets`, `SC2Data`) is substituted from the product extension table.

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

### Numbered Variants

Within each sub-archive slot, the engine also enumerates up to **999 numbered variants** named `<stem>_%03u.<ext>`: after opening `Base.SC2Assets` it tries `Base_001.SC2Assets`, `Base_002.SC2Assets`, … `Base_999.SC2Assets`, and stops at the first one that fails to open. Each variant that opens successfully is added to a singly-linked list hanging off the sub-slot.

- Variants are enumerated only for slots 3, 5 and 7 (`Base`, `<locale>` and `Teen` `.SC2Assets`), tier 0, and only when bit 0 of the open flags is clear (see Locale Flags below).
- A variant is opened with no parent archive, so a relative name resolves against the install root rather than the mod's folder.

Each list node is a heap-allocated `SubArchiveNode`:

```c
struct SubArchiveNode {                      // 24 bytes (heap-allocated)
    /* +0x00 */ SubArchiveNode *next;         // next node (bit 0 = terminal marker)
    /* +0x08 */ ArchiveReader  *reader;       // reader for this sub-archive variant
    /* +0x10 */ int             open_count;   // active file-open references
    /* +0x14 */ int             _pad;
};
```

The list uses **tagged pointers**: bit 0 of `next` marks the last node (`next = self | 1`, a self-referencing terminal). Walk with `next & ~1`; stop when `next & 1`. Resetting a slot walks the list, closes each node's reader and frees the node.

### Archive Handle

Each opened top-level archive is tracked as a handle holding its path, a root reader slot, 27 sub-slots (each: archive serial number, primary reader, open count, head of the numbered-variant list), the handle's index in the archive database, and a link in the path-hash cache. This is the archive manager's handle, not the Storm-internal handle described in [mpq-format.md](mpq-format.md); it is named `ModArchiveHandle` here to tell the two apart.

```c
struct ModArchiveHandle {                    // 912 bytes (0x390)
    /* +0x000 */ char              path_header[16];   // SSOString header — mod archive path
    /* +0x010 */ ReaderSlot        root_slot;  // 16 B — root archive reader
    /* +0x020 */ ArchiveSubSlot    sub_archives[27];    // 864 B — sub-archive slots (32 B × 27)
    /* +0x380 */ int               slot_index;   // index in ArchiveDatabase.handles[]
    /* +0x384 */ char              is_new;     // 1 if freshly allocated
    /* +0x385 */ char              _pad[3];
    /* +0x388 */ int64_t           hash_next;  // hash cache linked list
};

struct ReaderSlot {                          // 16 bytes — minimal reader storage (root slot)
    /* +0x00 */ ArchiveReader *reader;        // reader pointer (NULL = empty)
    /* +0x08 */ int      open_count;          // active file-open references (>0 → in use)
    /* +0x0C */ int      _pad;
};

struct ArchiveSubSlot {                      // 32 bytes — one of the 27 sub-archive entries
    /* +0x00 */ int64_t           serial;     // archive serial number
    /* +0x08 */ ArchiveReader    *reader;     // primary reader for this slot
    /* +0x10 */ int               open_count; // active file-open references
    /* +0x14 */ int               _pad;
    /* +0x18 */ SubArchiveNode   *sub_list;   // linked list of additional readers (tagged ptrs)
};
```

A `ReaderSlot` has acquire/release operations that increment and decrement `open_count`; closing a root reader whose `open_count` is above zero logs `"Archive closed while in CFile::Open"` because a file handle is still active.

All open handles are stored in one growable database in open order; that order determines priority (see Archive Priority System).

```c
struct ArchiveDatabase {                     // 32 bytes
    /* +0x00 */ int           base_tier_offset;
    /* +0x04 */ int           _pad;
    /* +0x08 */ unsigned int  count;          // number of loaded archives
    /* +0x0C */ int           _pad;
    /* +0x10 */ unsigned int  capacity;       // allocated handle slots
    /* +0x14 */ int           growth_flags;   // bit 31 = use heap allocator
    /* +0x18 */ ModArchiveHandle **handles;    // array of ModArchiveHandle*
};
```

---

## Builtin Mod Descriptors

The 22-entry mod descriptor table (names, paths, `type_flags`, era index, FourCC brand tags), the expansion eras, the extra mod list, the locale dependency table, the campaign base maps and the multiplayer mod stacking chain are product configuration. They are documented in [product-system.md](product-system.md) (sections *Expansion Eras* and *Mod and Campaign Structure*). The sections below describe how the dependency manager uses them.

---

## Dependency Ordering

The dependency manager keeps a list of entries — one per loaded mod archive, each with its path, a chain flag (0 = standalone, 1 = chained), the NGDP CDN root key and the archive handle. It decides which archives to load, in what order, and delegates the actual opening to the archive manager.

```c
struct CDependencyManager {                      // 72 bytes (0x48)
    /* +0x00 */ (object header, 8 bytes)         // 15 virtual methods (see below)
    /* +0x08 */ unsigned int         entry_count;  // loaded mod count
    /* +0x0C */ unsigned int         _pad;
    /* +0x10 */ int64_t              field_10;
    /* +0x18 */ DependencyEntry     *entries;      // array, 352 bytes per entry
    /* +0x20 */ char                 field_20;
    /* +0x21 */ char                 ngdp_flag;    // checked in Refresh for NGDP key
    /* +0x22 */ char                 _pad[6];
    /* +0x28 */ char                 dep_notif[16]; // notification list — dependency notifications
    /* +0x38 */ char                 load_notif[16]; // notification list — load notifications
};

struct DependencyEntry {                         // 352 bytes (0x160)
    /* +0x000 */ SSOString260        path;         // 272 bytes — mod archive path (see sso-string.md)

    // --- Path metadata ---
    /* +0x110 */ unsigned int        path_byte_len;  // actual byte length
    /* +0x114 */ int                 path_dir_end;    // root-prefix end; -1 = not computed
    /* +0x118 */ int                 path_file_start; // filename start; -1 = not computed
    /* +0x11C */ int                 path_ext_start;  // extension dot (or length); -1 = not computed

    /* +0x120 */ int64_t             field_120;       // load flags (copied into the load task, below)

    // --- Dependency metadata ---
    /* +0x128 */ int                 chain_flag;      // 0 = standalone, 1 = chained on previous
    /* +0x12C */ char                ngdp_key[16];    // NGDP CDN root key (16 bytes)
    /* +0x13C */ char                _pad[4];

    // --- Archive ---
    /* +0x140 */ uint64_t    archive_handle;  // handle returned by the archive manager's open-by-path
    /* +0x148 */ char                post_data[24];   // filled after load
};
```

The `path` member is an [SSOString260](sso-string.md).

The four path-metadata fields are the same path cache as in the file handle (see [Reader Backends](#reader-backends)):
byte length, root-prefix end (not the last directory separator), filename start, and extension-dot index (the path length
when there is no extension). Each position is -1 only while not computed. When the manager loads a dependency, it
normalizes the new entry's path, which computes all positions at once; a lazy getter is also used on the dependency array.
The [load and expansion-unload tasks](#deferred-task-queue-depentry-objects) copy the four fields from the source entry
without recomputing them.

The manager's 15 methods fall into groups: the initial-load entry point, **factory methods** that create task objects and append them to the engine's shared deferred task queue, expansion/mod resolution and queue filtering, and **delegate wrappers** (activate dependency, activate mod entry, register, unregister, refresh archive cache) that forward to subsystem implementations. One more returns the resource-cache version.

| Method | Role |
|--------|------|
| `InitialLoad(path, mode, ngdp, check_locale)` | Calls the queue filter (`FilterEntries`), then the load-or-refresh core |
| `CreateLoadEntry(dep_entry, chained)` | Factory: 336-byte DepLoadEntry |
| `CreatePostLoadEntry()` | Factory: 32-byte DepPostLoadEntry |
| `CreatePostRefreshEntry()` | Factory: 320-byte DepPostRefreshEntry |
| `ResolveExpansionMods()` | Iterates the expansion base mod table, feeds Refresh |
| `CreateExpansionUnloadEntry(dep_entry)` | Factory: 384-byte DepExpansionUnloadEntry |
| `CreateNGDPEntry(ngdp_key)` | Factory: 48-byte DepNGDPEntry; gated on an active NGDP session |
| `GetResourceCacheVersion()` | Forwards to the resource-cache subsystem |
| `ResolveMods(context)` | Core mod resolution: path matching, Jenkins hashing, `extramods`/`meleeMod` |
| `FilterEntries()` | Filters and destroys processed entries in the task queue |
| `ActivateDependency`, `ActivateModEntry`, `RegisterDependency`, `UnregisterDependency`, `RefreshArchiveCache` | Delegate wrappers |

### Deferred Task Queue (DepEntry objects)

The factory methods create **DepEntry** command objects and insert them into a shared doubly-linked list with low-bit pointer tagging that serves as an engine-wide deferred task queue. Other subsystems add their own entry types to the same queue at startup (Battle.net, NGDP state, and others).

Every DepEntry starts with a common header:

```c
struct DepEntryBase {                             // 32 bytes (0x20)
    /* +0x00 */ (object header, 8 bytes)          // entry interface (below)
    /* +0x08 */ int64_t             link_next;      // linked list next (low-bit tagged)
    /* +0x10 */ int64_t             link_prev;      // linked list prev (low-bit tagged)
    /* +0x18 */ int64_t             list_head;      // backpointer to list head
};
```

The entry interface:

| Method | Behaviour |
|--------|-----------|
| `Dtor(free_mem)` | Cleans up strings, unlinks from the queue, frees |
| `Execute(context)` | Dispatches to the dependency manager core operation (pure virtual in the base) |
| `CheckFlag(flag)` | Returns `*flag & 1` (0 for the NGDP entry) |
| `HasError()` | Returns 0 |
| `GetPriority(out)` | Load-ordering weight (higher = later) |
| `OnComplete()` | No-op |
| `GetResult(out)` | Writes 0 to the result |

Five entry types exist:

| Type | Size | Priority | Execute action |
|------|------|----------|----------------|
| DepLoadEntry | 336 | 102400 | Load one dependency (the single-load path) |
| DepPostLoadEntry | 32 | 0 | Post-load finalization |
| DepPostRefreshEntry | 320 | 40960 | Post-refresh step |
| DepExpansionUnloadEntry | 384 | 40960 | Unload an expansion's dependency entry |
| DepNGDPEntry | 48 | 0 | NGDP-specific load |

```c
struct DepLoadEntry {                              // 336 bytes (0x150)
    /* +0x000 */ DepEntryBase        base;           // 32 bytes
    /* +0x020 */ SSOString260        path;            // 272 bytes — mod archive path
    /* +0x130 */ unsigned int        path_byte_len;
    /* +0x134 */ int                 path_dir_end;    // root-prefix end; -1 = not computed
    /* +0x138 */ int                 path_file_start; // filename start; -1 = not computed
    /* +0x13C */ int                 path_ext_start;  // extension dot (or length); -1 = not computed
    /* +0x140 */ int                 load_flags;      // from DependencyEntry +0x120
    /* +0x144 */ char                _pad[4];
    /* +0x148 */ int                 mode;            // chain_flag from the factory argument
    /* +0x14C */ char                _pad[4];
};

struct DepExpansionUnloadEntry {                    // 384 bytes (0x180)
    /* +0x000 */ DepEntryBase        base;           // 32 bytes
    /* +0x020 */ SSOString260        path;            // 272 bytes
    /* +0x130 */ unsigned int        path_byte_len;
    /* +0x134 */ int                 path_dir_end;
    /* +0x138 */ int                 path_file_start;
    /* +0x13C */ int                 path_ext_start;
    /* +0x140 */ int                 load_flags;      // from source +0x120
    /* +0x144 */ char                _pad[4];
    /* +0x148 */ int                 field_148;       // from source +0x128
    /* +0x14C */ char                ngdp_key[16];    // NGDP key from source +0x12C
    /* +0x15C */ char                _pad[4];
    /* +0x160 */ int64_t             field_160;       // from source +0x140
    /* +0x168 */ int                 num_sub_entries; // copied from source +0x148
    /* +0x16C */ char                _pad[4];
    /* +0x170 */ int                 sub_capacity;    // from source +0x148
    /* +0x174 */ int                 sub_flags;       // from source +0x154
    /* +0x178 */ void               *sub_entries;     // heap-allocated array (296 bytes/entry)
};

struct DepNGDPEntry {                               // 48 bytes (0x30)
    /* +0x000 */ DepEntryBase        base;           // 32 bytes
    /* +0x020 */ uint8_t             ngdp_key[16];       // 16-byte NGDP root key
};
```

The queue is processed by inserting at the list head and by a filter that walks the list, calls `CheckFlag` on each entry and destroys the matches through `Dtor`.

### Archive Lookup Cache

The archive manager keeps a hash cache (keyed by Jenkins hash of the archive path) to locate previously opened handles without re-scanning the database. When the same mod path is opened a second time, the cache hit returns the existing handle immediately.

### Core Always First

Startup opens the initial core archive (`Mods/Core.SC2Mod`) before the dependency manager is invoked. All subsequently loaded mod archives receive a higher slot index in the archive database and therefore higher priority, so they override core content by design.

### Expansion Base Mod Probing

The dependency manager's expansion resolver iterates the 4-entry expansion base mod table (Liberty → Swarm → Void → VoidMulti; see [product-system.md](product-system.md)):

```c
void ResolveExpansionMods(CDependencyManager *dep_manager) {
    for (uint32_t i = 0; i < expansion_base_mod_count; i++) {      // 4
        ExpansionBaseMod *entry = &expansion_base_mods[i];
        if (!IsBaseModPresent(entry))      // probes "<mod_path>/Base.SC2Data" on disk
            break;                         // stop at first missing expansion

        if (MatchAndValidate(entry->path, &list, ...))   // appends the mod's dependency closure, deps first
            break;                         // nonzero = resolve/verify error; the partial list is still used
    }
    Refresh(dep_manager, &list, &ngdp_key, 0, 1, 1);     // replaces the mounted list (diff)
}
```

The first expansion mod whose `Base.SC2Data` sub-archive is absent on disk terminates the probe. This means a Wings of Liberty-only install loads Liberty but not Swarm or Void. The refresh replaces the mounted list rather than adding to it. The UI re-runs the resolver when the mounted list no longer matches the expansion base mod table. Map loads instead build a fresh list from the map's own dependencies.

### Multi-Mod Chain Resolution

The multi-mod chain resolver is called with the value of the `meleeMod` CVar (default `"Void"`):

1. Iterate the multiplayer mod stacking chain **backward** (BalanceMulti → LibertyMulti).
2. Substring-match the `meleeMod` value against each entry's path string.
3. On match (e.g. `"Void"` matches `"Mods/VoidMulti.SC2Mod"`): mark found.
4. For the matched entry and all entries below it: check `requires_prev` and queue the mod for loading.

Example: `meleeMod=Swarm` loads `LibertyMulti` + `SwarmMulti` only. `meleeMod=Void` loads `LibertyMulti` + `SwarmMulti` + `VoidMulti`.

### Locale Dependency Chains

The 21-entry locale dependency table (see [product-system.md](product-system.md)) provides per-mod dependency chains used when opening locale sub-archives. The resolver finds the entry for a given mod path and walks its parents (up to 4), building a dependency list in parent-first order (e.g. for `VoidStory`: first the locale chain of `Void Campaign`, then `VoidStory`'s own locale data).

The table is checked before opening any archive; if the mod has no entry, locale sub-archives (slots 5–6) are skipped.

### Load Pipeline (4 Phases)

After dependency resolution the session mod loader runs four phases:

1. **Load initial mod descriptors** — for each entry in the mod descriptor table, load the descriptor file from its archive.
2. **Descriptor loading** — for each session mod: match its archive path, filter by locale availability (and the mod catalog, if locale flags are set), then load its descriptor file.
3. **Mod activation** — for each session mod (same filters as phase 2): activate the mod data and Galaxy scripts.
4. **Additional assets** — for each entry in the additional asset table: activate the mod-specific assets.

Post-processing then runs in order: post-descriptor-load (only if any descriptors were loaded), two post-activation steps, and session finalization.

### Refresh Diff Algorithm

The refresh routine is called whenever the active dependency set changes (expansion probe, map load, etc.). It diffs the old and new lists to avoid unnecessary unloading:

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

    // 5. Refresh the resource cache if requested
}
```

Only entries that differ from the matched prefix are reloaded. Archives shared between old and new states are not touched.

### Mod Path Validation Algorithm

Every mod path is validated before opening:

1. Normalise the path (compute hash from the string).
2. Check if the mod is already registered — if so, return immediately.
3. Resolve the locale parent chain.
4. If no locale entry is found, fall back to a plain lookup (not found returns error `537067531`).
5. If the path matches the active locale tag suffix, adjust state accordingly.
6. Collect sub-dependencies from the dependency context.
7. **Recurse** into each sub-dependency. Recursion depth is bounded by the dependency chain (typically 3–4 levels: Core → Liberty → Swarm → Void).
8. Construct the `"Base.SC2Data"` path and verify it exists.
9. On success, register the validated path into the dependency output.

### Loading One Dependency

```c
bool Load(CDependencyManager *self, string mod_path,
          int is_chained, NotifScope *scope, int check_locale) {

    // 1. Already loaded?
    for (uint32_t i = 0; i < self->entry_count; i++) {
        if (path_equal(self->entries[i].path, mod_path))
            return true;
    }

    // 2. Check locale availability
    bool has_locale = LocaleTableHasEntry(mod_path);
    uint32_t flags = 0x11;
    if (check_locale && has_locale) {
        flags = 0x10;
    } else if (has_locale && NGDPSessionActive()) {
        flags |= 0x20;   // locale data present on disk
    } else {
        flags &= ~0x20;  // no locale
    }

    // 3. Open archive and all sub-archives (see Archive Priority System)
    OpenByPath(&archive_database, mod_path, &handle, &flags, &name);

    // 4. Record dependency entry (path, archive handle, chain flag)
    // 5. Register and activate the dependency
}
```

Locale flags flow into the open-by-path call, where they determine which sub-archive slots (locale slots 5–6) are attempted:
- `bit 0 clear` = locale data available → load locale sub-archives
- `bit 0 set` = no locale data → skip locale sub-archives

### Locale Flags and Archive Loading

When the locale table has an entry for a mod path, the engine sets flag bits on the open flags passed to the open-by-path call. These bits control which sub-archive slots (locale-specific slots 5–6) are attempted:

| Source | Flag Bit | Meaning |
|--------|----------|---------|
| Load (above) | `0x10` set, bit 0 clear | Locale table entry found; load locale sub-archives (slots 5–6) |
| Load (above) | `0x10` + `0x20` | Locale entry found AND NGDP session active (locale data confirmed on CDN) |
| Opening a mod's archives | bit 0 clear | Locale data available → attempt locale sub-archives |
| Opening a mod's archives | bit 0 set | No locale entry → skip locale sub-archives entirely |

Mods that lack a locale table entry have locale sub-archives skipped unconditionally, even if locale files happen to exist on disk. The locale table is the authoritative gating mechanism for locale archive loading.

---

## Launch and Mod-Selection CVars

Four CVars control game launch behavior and mod loading. Priority order for mod loading: **testmod → extramods → meleeMod**. The `run` CVar is separate — it specifies what to launch rather than which mods to load. For the full CVar list see [cvariable-list.md](cvariable-list.md).

### `-run`

Specifies a file path to launch directly into a game, replay, or saved game. Processed every frame by the game loop; parsed by extension:

| Extension | Mode | Action |
|-----------|------|--------|
| `.SC2Map` | 1 | Launch map/game — also reads race and difficulty CVars |
| `.SC2Replay` | 2 | Play replay |
| `.SC2Save` | 3 | Load saved game |

Default: empty string. Example: `-run "Maps/MyMap.SC2Map"`.

### `-testmod`

Highest-priority mod override. When non-empty, it is processed **first** by the dependency refresh and mod resolution, before `extramods` or `meleeMod`. The value is **at most two** `;`-separated tokens `A;B` (e.g. `"Mods/MyTestMod.SC2Mod;Mods/AnotherMod.SC2Mod"`).

- In the refresh, when an NGDP session is active and testmod is non-empty, the first token acts as a forced match override in the old-vs-new dependency diff, affecting what gets unloaded and reloaded.
- In mod resolution, only tokens 1 and 2 are read. If both are valid paths, the map's dependency array is searched for a dependency matching B; on a match, that dependency is **replaced in place with A** (unless a conflict check refuses). Otherwise (no B, invalid B, or no match) A is **appended** to the load queue. Further tokens are ignored. The `extramods` step then runs.

Default: empty string. A map load request sets it during map loading — the request **replaces** the CVar, and an empty request field clears it. It is read per map load, never at boot.

### `-meleeMod`

Selects which expansion's multiplayer mod stack to activate. Matched against the multiplayer mod stacking chain (backward iteration, substring match):

| `-meleeMod` value | Mods loaded |
|-------------------|-------------|
| `"Liberty"` | `LibertyMulti` |
| `"Swarm"` | `LibertyMulti` + `SwarmMulti` |
| `"Void"` | `LibertyMulti` + `SwarmMulti` + `VoidMulti` |
| `"Balance"` | `LibertyMulti` + `SwarmMulti` + `VoidMulti` + `BalanceMulti` |

Default: `"Void"` (the latest expansion). Can be overridden from the network during session setup (received in a session setup message).

### `-extramods`

Additional mod archive paths to load (`;`-separated). Consumed by mod resolution as a secondary step, after `testmod` but before `meleeMod`: every non-empty token is appended to the load queue in order (no pairing). It is a process-global CVar; no map load request field carries it. The step is applied for map launches.

Default: empty string.

---

## Archive Priority System

### Priority Formula

Every archive reader carries a `priority` sort key. It is computed when each sub-archive is opened:

```
priority = 100 * (db_slot + 1) + 10 * subtype + tier
```

Where:
- `db_slot` = index of this archive handle in the archive database (assigned in open order)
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

Each reader also receives a monotonically-increasing serial number assigned at open time. When two readers share the same `priority` value, the higher serial (opened later) wins.

### How Priority Affects File Lookup

The reader list is built in descending order: highest priority first. Walking front-to-back, the first reader where `FindFile` succeeds provides the file. This means:

- A later-registered archive (higher `db_slot`) overrides all sub-archives of earlier archives, regardless of sub-archive type.

---

## File Resolution

### 4-Step Lookup

When any file is requested through the VFS:

1. **Build sorted reader list** — collect all open readers from all archive handles and sort them descending by `priority`, then by `serial` (tie-break).
2. **Advance to first enabled reader** — disabled readers are skipped.
3. **Walk highest-priority-first** — for each enabled reader, ask it to find the file by path (`FindFile` takes the path as a `{ptr, len}` pair; see [mpq-format.md](mpq-format.md#reader-base-class)).
4. **Return first match or error** — the first reader that finds the file provides it. If no reader matches, error `537067531` ("not found") is returned.

### Reader Backends

Every archive reader carries a serial number (assigned at open time) and a `priority` sort key (see above). Three backends implement the reader interface:

| Backend | Reader type | Size | Notes |
|---------|-------------|------|-------|
| MPQ | MPQ directory reader (`is_mpq=1`) | 944 B | Storm/SFile packed archive |
| DIR | MPQ directory reader (`is_mpq=0`) | 944 B | loose filesystem directory |
| NGDP | NGDP archive entry | 920 B | CASC/CDN content-addressed storage (see [ngdp-casc.md](ngdp-casc.md)) |

**NGDP backend:** When an active NGDP/CASC session is present, the archive manager first checks whether the archive path exists in the CDN index. If found, an NGDP reader is created instead of an MPQ/DIR reader. NGDP readers extend the base reader (904 bytes) by 16 bytes (920 bytes total) with a `sort_key` (-1 = unset), `state_flags` (bit 1 = enabled, bit 0 = in lock list) and a pointer to the CDN session node.

```c
struct NGDPEntry {                           // 920 bytes
    // --- inherited ArchiveReader base (904 bytes; see mpq-format.md) ---
    // --- NGDP-specific ---
    /* +0x388 */ int         sort_key;       // priority sort key (-1 = unset)
    /* +0x38C */ int         state_flags;    // bit 1 = enabled, bit 0 = in lock list
    /* +0x390 */ int64_t     file_entry_ptr; // NGDP file entry / session node
};
```

The base reader layout (904 bytes) is described in [mpq-format.md](mpq-format.md#reader-base-class). Actual data delivery for NGDP content goes through the NGDP streaming coordinator.

Per-file handles for NGDP content are 400 bytes and share the 308-byte file-handle prefix with the MPQ/DIR handle (see [mpq-format.md](mpq-format.md#file-handles)). Layout (authoritative for the NGDP read handle):

The per-open read handle embeds one content reference (`NGDPMndxContentRef`) copied whole from the MNDX root lookup (see [mndx-root.md](mndx-root.md)): the 16-byte content key, the content size and the tier.

```c
struct NGDPMndxContentRef {             // 32 bytes (0x20)
    /* +0x000 */ uint8_t          ckey[16];
    /* +0x010 */ uint64_t         content_size;
    /* +0x018 */ uint8_t          tier;
    /* +0x019 */ uint8_t          _pad[7];
};
```

The handle itself:

```c
struct CFileHandleNGDP {                // 400 bytes (0x190)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ void *           owner_out;
    /* +0x010 */ char             path[272];
    /* +0x120 */ uint32_t         path_byte_len;
    /* +0x124 */ int32_t          path_dir_end;
    /* +0x128 */ int32_t          path_file_start;
    /* +0x12C */ int32_t          path_ext_start;
    /* +0x130 */ CFileOpenFlags   open_flags;
    /* +0x134 */ int32_t          _pad;
    /* +0x138 */ void *           package_ref;
    /* +0x140 */ NGDPMndxContentRef content_ref;
    /* +0x160 */ int64_t          ngdp_handle;
    /* +0x168 */ uint64_t         session_content_size;
    /* +0x170 */ uint64_t         read_pos;
    /* +0x178 */ int32_t          last_page_idx;
    /* +0x17C */ int32_t          _pad;
    /* +0x180 */ uint8_t *        mem_data;
    /* +0x188 */ uint8_t          auto_download;
    /* +0x189 */ uint8_t          no_cache_hint;
    /* +0x18A */ char             _pad[6];
};
```

The path metadata of the shared base (`PathMeta16 path_meta`, 16 bytes at `+0x120`, see [mpq-format.md](mpq-format.md#file-handles)) appears in this handle as `path_byte_len` and three cached ints, copied verbatim from the open's path view. They are a lazy path-meta cache over the path string (-1 means "not computed"): `path_dir_end` (`+0x124`) is the end of the root prefix (`X:`, `X:\`, `\\server\share\`), 0 for an ordinary relative path; `path_file_start` (`+0x128`) is the filename start index; `path_ext_start` (`+0x12C`) is the extension-dot index, or the path length if there is no extension. `auto_download` is seeded from `!(open_flags & 0x4000)` and cleared by the open; it is a prefetch flag.

**Open.** The open step fills `content_ref` from the MNDX root lookup, acquires a refcounted NNGDP session handle (`ngdp_handle`) and reads a second, session-sourced size into `session_content_size` (a separate source from `content_ref.content_size`).

**Read path.** The read is clamped to `content_ref.content_size` given `read_pos`; at end of content it returns 0. If `mem_data` is set the read is a `memmove` from `mem_data + read_pos` (resident content); on the streaming path observed here `mem_data` is always 0, so the read goes to the NGDP streaming store (see [ngdp-casc.md](ngdp-casc.md)) using `ngdp_handle`. `read_pos` advances and `read_pos >> 14` (16 KB page) is cached in `last_page_idx`. `no_cache_hint` is persistent: set by read-flag bit 0 and, at open, by a `.ogg` or `.wav` path. The per-read hint passed to the streaming read is `no_cache_hint`, or, for a non-`.dds` path only, true when the read stays within the current 16 KB page; a `.dds` path suppresses that same-page shortcut. The streaming read maps the hint to request flag `0x80`.


The file-handle interface has 11 slots, shared with the MPQ/DIR handle (the base interface implements only the destructor; slots 1 to 10 are pure virtual). Slot names follow behaviour; the NGDP implementations carry these names (former names in brackets):

| Slot | Name | Behaviour |
|---|---|---|
| 0 | `Dtor(free_mem)` | releases `ngdp_handle` and `package_ref`, frees the path block |
| 1 | `GetType()` [GetLength] | the constant 2 (NGDP; the MPQ/DIR handle returns 1) |
| 2 | `ReadImpl(dest, io_size*, flags, log_str, err_str)` | returns bool; see Read path above; the log and error arguments are SSO strings |
| 3 | `GetPosition()` | `read_pos` |
| 4 | `Seek(pos)` | sets `read_pos = pos`, returns 0 |
| 5 | `SeekToEnd()` [Write] | `read_pos = content_ref.content_size` (a seek-to-end, not a write) |
| 6 | `IsWritable()` [GetPath] | false (MPQ/DIR: `is_writable`) |
| 7 | `GetNormalizedPath(out)` [Close] | copies and normalises the path into `out` (not a close) |
| 8 | `GetOwnerSlot()` [GetDownloadProgress] | the owner slot of the package object (`package_ref` + 0x10); not download progress |
| 9 | `GetSizeInfo(which)` [GetStreamInfo] | 0: `content_ref.content_size`, 1: `session_content_size` |
| 10 | `GetContentKey(out_ckey)` [GetContentState] | copies the 16-byte `content_ref.ckey` out, returns true |

The MPQ/DIR handle's slots have the same contracts and are listed in [mpq-format.md](mpq-format.md#file-handles). No caller of slots 5 and 7 was found; their contracts rest on the NGDP implementation and the MPQ/DIR sibling.

### Reader Selection Logic

```c
void OpenReader(ArchiveSlot *slot, string path, int *flags,
                int priority, ArchiveReader *parent) {
    if (NGDPSession() && NGDPFindFile(session, path, &idx)) {
        // Content exists on CDN → NGDP reader
        NGDPEntry *r = alloc(920);
        r->Open(idx);
    } else {
        // Local path → SFile auto-detects MPQ vs DIR
        MPQDirReader *r = alloc(944);
        r->Open();
        // After SFileOpenArchive: SFileIsArchiveMPQ sets r->is_mpq
    }
}
```

**MPQ vs DIR distinction** (both use the MPQ directory reader, with an `is_mpq` byte set after the open):

| Behaviour | MPQ (`is_mpq=1`) | DIR (`is_mpq=0`) |
|-----------|-----------------|-----------------|
| File lookup | SFile hash/block table search | `GetFileAttributes` + filesystem scan |
| File read | SFile sector-based decompression | Direct `ReadFile` I/O |
| File create | SFile block allocation | `CreateDirectoryW` + direct write |
| Path resolution | Archive-internal names | `MultiByteToWideChar` → Win32 path |
| Enumeration | MPQ hash table walk (144-byte enumerator) | `FindFirstFile`/`FindNextFile` (128-byte enumerator) |

The MPQ directory reader's read buffer defaults to 256 entries.

---

## Functions (5.0.15.96921)

Reader, file-handle and path helpers of the VFS. The four `Path_Get*AppDir` getters copy a system folder (temp, local application data, documents, roaming application data, as obtained from the OS folder-path and temp-path calls) and, with `*flags & 8`, append `Blizzard Entertainment\` (local and roaming only) and the product directory; `*flags & 1` creates it. `NGDPEntry_FindFile` keeps the minimal `{ptr, len}` path contract of the reader base interface (callers pass a `PathView`; see [mpq-format.md](mpq-format.md#reader-base-class)).

| Public name | Internal name | Prototype |
|---|---|---|
| `Path_GetTempAppDir` | `Path__GetTempAppDir` | `void Path_GetTempAppDir(PathStr288 * out, const uint32_t * flags);` |
| `Path_MakeUniqueFilename` | `Path__MakeUniqueFilename` | `bool Path_MakeUniqueFilename(PathStr288 * path);` |
| `Path_GetLocalAppDataAppDir` | `Path__GetLocalAppDataAppDir` | `void Path_GetLocalAppDataAppDir(PathStr288 * out, const uint32_t * flags);` |
| `Path_GetDocumentsAppDir` | `Path__GetDocumentsAppDir` | `void Path_GetDocumentsAppDir(PathStr288 * out, const uint32_t * flags);` |
| `Path_GetRoamingAppDataAppDir` | `Path__GetRoamingAppDataAppDir` | `void Path_GetRoamingAppDataAppDir(PathStr288 * out, const uint32_t * flags);` |
| `Path_GetCurrentDirectoryNormalized` | `Path__GetCurrentDirectoryNormalized` | `void Path_GetCurrentDirectoryNormalized(PathStr288 * out);` |
| `Path_CopyCachedCurrentDirectory` | `Path__CopyCachedCurrentDirectory` | `void Path_CopyCachedCurrentDirectory(PathStr288 * dst);` |
| `Path_SetCurrentDirectoryCached` | `Path__SetCurrentDirectoryCached` | `void Path_SetCurrentDirectoryCached(const PathView * dir);` |
| `PathEntryArray_GrowAndOpenGap` | `VFS__PathEntryArray__GrowAndOpenGap` | `void PathEntryArray_GrowAndOpenGap(PathEntryArray * arr, uint32_t new_cap, uint32_t gap_index, uint32_t gap_count);` |
| `Filesystem_DirWatcher_SetPath` | `Filesystem__DirWatcher__SetPath` | `uint32_t Filesystem_DirWatcher_SetPath(FilesystemDirWatcher * watcher, const PathView * path, bool recursive, bool force);` |
| `Filesystem_DirWatcher_OnChange` | `Filesystem__DirWatcher__OnChange` | `void Filesystem_DirWatcher_OnChange(FilesystemDirWatcher * watcher, uint8_t timer_or_wait_fired);` |
| `StreamReader_Open` | `VFS__StreamReader__Open` | `int32_t StreamReader_Open(VFSStreamReader * self, const PathView * path, ReaderSlot * reader_slot);` |
| `NGDPReader_GetFirst` | `VFS__NGDPReader__GetFirst` | `ArchiveReader ** NGDPReader_GetFirst(ArchiveReader ** out_iter);` |
| `NGDPEntry_Ctor` | `VFS__NGDPEntry__Ctor` | `NGDPEntry * NGDPEntry_Ctor(NGDPEntry * this, ReaderSlot * slot, int32_t serial_flags, const PathView * inner_path, const PathView * archive_path, const PathView * fs_path, const int32_t * open_flags2, int32_t priority, ReaderSlot * parent);` |
| `NGDPEntry_Dtor` | `VFS__NGDPEntry__Dtor` | `void NGDPEntry_Dtor(NGDPEntry * self, char free_mem);` |
| `NGDPEntry_FindFile` | `VFS__NGDPEntry__FindFile` | `bool NGDPEntry_FindFile(NGDPEntry * this, const MndxPathRange * path);` |
| `NGDPReader_GetReaderSlot` | `VFS__NGDPReader__GetReaderSlot` | `ReaderSlot * NGDPReader_GetReaderSlot(ArchiveReader ** it);` |
| `NGDPEntry_SetEnabled` | `VFS__NGDPEntry__SetEnabled` | `void NGDPEntry_SetEnabled(NGDPEntry * this, bool enabled);` |
| `VfsNGDP_ResolvePathIndex` | `VFS__NGDP__ResolvePathIndex` | `uint32_t * VfsNGDP_ResolvePathIndex(uint32_t * out_index, const PathView * path, ReaderSlot * parent);` |
| `NGDPEntry_GetType` | `VFS__NGDPEntry__GetType` | `int32_t NGDPEntry_GetType(NGDPEntry * this);` |
| `NGDPEntry_IsEnabled` | `VFS__NGDPEntry__IsEnabled` | `bool NGDPEntry_IsEnabled(NGDPEntry * this);` |
| `NGDPEntry_Open` | `VFS__NGDPEntry__Open` | `uint32_t NGDPEntry_Open(NGDPEntry * self, uint32_t package_index);` |
| `NGDPReader_Next` | `VFS__NGDPReader__Next` | `void NGDPReader_Next(ArchiveReader ** iter);` |
| `MPQDirReader_AddFileFromCFile` | `VFS__MPQDirReader__AddFileFromCFile` | `int32_t MPQDirReader_AddFileFromCFile(MPQDirReader * this, const char ** name, VFSCFileHandleBase ** cfile, int64_t unused, uint8_t extra_flags);` |
| `CFileHandleNGDP_Ctor` | `VFS__CFileHandle__NGDP__Ctor` | `CFileHandleNGDP * CFileHandleNGDP_Ctor(CFileHandleNGDP * self, VFSCFileHandleBase ** owner_out, const PathView * path_info, CFileOpenFlags flags);` |
| `CFileHandleNGDP_Dtor` | `VFS__CFileHandle__NGDP__Dtor` | `void CFileHandleNGDP_Dtor(CFileHandleNGDP * self, char free_mem);` |
| `CFileHandleNGDP_GetNormalizedPath` | `VFS__CFileHandle__NGDP__GetNormalizedPath` | `SSOPath288 * CFileHandleNGDP_GetNormalizedPath(CFileHandleNGDP * this, SSOPath288 * out);` |
| `CFileHandleNGDP_GetContentKey` | `VFS__CFileHandle__NGDP__GetContentKey` | `bool CFileHandleNGDP_GetContentKey(CFileHandleNGDP * this, uint8_t * out_ckey);` |
| `CFileHandleNGDP_GetType` | `VFS__CFileHandle__NGDP__GetType` | `int32_t CFileHandleNGDP_GetType(CFileHandleNGDP * this);` |
| `CFileHandleNGDP_IsWritable` | `VFS__CFileHandle__NGDP__IsWritable` | `bool CFileHandleNGDP_IsWritable(CFileHandleNGDP * this);` |
| `CFileHandleNGDP_ReadFromStream` | `VFS__CFileHandle__NGDP__ReadFromStream` | `bool CFileHandleNGDP_ReadFromStream(const uint8_t * content_key, const uint64_t * offset, uint64_t * io_size, uint8_t * dest, SSOStringHeader * err_str, int64_t * nngdp_handle_slot, bool no_cache, const VFSNGDPReadArg8 * unused, SSOStringHeader * log_str);` |
| `CFileHandleNGDP_Open` | `VFS__CFileHandle__NGDP__Open` | `int32_t CFileHandleNGDP_Open(CFileHandleNGDP * this, VFSNGDPPackageRef ** package_ref, const NGDPMndxContentRef * content_ref);` |
| `CFileHandleNGDP_GetOwnerSlot` | `VFS__CFileHandle__NGDP__GetOwnerSlot` | `ReaderSlot * CFileHandleNGDP_GetOwnerSlot(CFileHandleNGDP * this);` |
| `CFileHandleNGDP_GetPosition` | `VFS__CFileHandle__NGDP__GetPosition` | `uint64_t CFileHandleNGDP_GetPosition(CFileHandleNGDP * this);` |
| `CFileHandleNGDP_ReadImpl` | `VFS__CFileHandle__NGDP__ReadImpl` | `bool CFileHandleNGDP_ReadImpl(CFileHandleNGDP * this, uint8_t * dest, uint64_t * io_size, uint8_t flags, SSOStringHeader * log_str, SSOStringHeader * err_str);` |
| `CFileHandleNGDP_Seek` | `VFS__CFileHandle__NGDP__Seek` | `int32_t CFileHandleNGDP_Seek(CFileHandleNGDP * this, uint64_t pos);` |
| `CFileHandleNGDP_SeekToEnd` | `VFS__CFileHandle__NGDP__SeekToEnd` | `int32_t CFileHandleNGDP_SeekToEnd(CFileHandleNGDP * this);` |
| `CFileHandleNGDP_GetSizeInfo` | `VFS__CFileHandle__NGDP__GetSizeInfo` | `uint64_t CFileHandleNGDP_GetSizeInfo(CFileHandleNGDP * this, int32_t which);` |

### Path and helper types

The path metadata is computed lazily; `-1` means not computed yet. `root_end` is the end of the drive or UNC root prefix (`X:`, `X:\`, `\\srv\share\`), not the last directory separator. `PathEntry312` is the element layout of `PathEntryArray` (the array holds a pointer to them). The 16-byte metadata quad and the 288-byte path string that embeds it are in [sso-string.md](sso-string.md#path-helpers). Types known by name only (layout not documented here): the stream reader (104 bytes, partly mapped), the polymorphic file-handle base in a CFile slot, the NGDP package reference (24 bytes: refcount `u32` at +0x08, owner `ReaderSlot` pointer at +0x10; body deferred), an 8-byte NGDP read argument, the directory watcher and the tagged-list head.

```c
struct PathView {                       // 24 bytes (0x18)
    /* +0x000 */ const char *     ptr;
    /* +0x008 */ uint32_t         byte_len;
    /* +0x00C */ int32_t          root_end;
    /* +0x010 */ int32_t          file_start;
    /* +0x014 */ int32_t          ext_start;
};

struct PathEntry312 {                   // 312 bytes (0x138)
    /* +0x000 */ PathStr288       path;
    /* +0x120 */ uint32_t         attrs;
    /* +0x124 */ uint32_t         _pad;
    /* +0x128 */ uint64_t         field_128;
    /* +0x130 */ uint64_t         field_130;
};

struct PathEntryArray {                 // 24 bytes (0x18)
    /* +0x000 */ uint32_t         count;
    /* +0x004 */ uint32_t         _pad;
    /* +0x008 */ uint32_t         capacity;
    /* +0x00C */ uint32_t         grow_quantum;
    /* +0x010 */ PathEntry312 *   data;
};
```

---

## Key Paths and Conventions

### Directory Names

| Path string | Meaning |
|-------------|---------|
| `Base.SC2Data` | Standard sub-archive name for game data within a mod or campaign archive |
| `Base.SC2Maps` | Sub-directory for base maps within a campaign archive |
| `Base.SC2Assets` | Sub-archive name for binary assets (models, textures, sounds) |

The string `"Base.SC2Data"` is appended to a mod path to probe for a mod's existence.

### File Paths Loaded from Archives

| Path | Purpose |
|------|---------|
| `UI/Layout/DescIndex.SC2Layout` | Root UI layout index file |
| `UI/FontStyles.SC2Style` | Global font style definitions |
| `LocalizedData/FontStyles.SC2Style` | Locale-specific font style overrides |
| `%locale%.SC2Data/LocalizedData/GameStrings.txt` | Localised game strings; `%locale%` is substituted with the active locale tag (e.g. `enUS.SC2Data/LocalizedData/GameStrings.txt`) |

Other configured paths: `Mods/Dev.SC2Mod` and `Mods/Core.SC2Mod` (the core mod), `Multi.SC2Replay`, and `Campaign/Void/PStory01.SC2Map` (first campaign map).

### Shader Archive

`Shaders.SC2Archive` is a standalone archive for compiled shader binaries. It uses the `.SC2Archive` extension rather than `.SC2Mod` or `.SC2Data`.
