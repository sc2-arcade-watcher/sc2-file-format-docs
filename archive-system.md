# SC2 Archive System

The engine organises all game content into a hierarchy of archives. A top-level archive (`.SC2Mod`, `.SC2Campaign`, etc.) has 27 sub-archive slots arranged in a 3 × 9 matrix, of which at most the nine of tier 0 are filled when it is opened. The dependency manager (`CDependencyManager`) decides which top-level archives to open and in what order; the archive manager opens each one; the VFS reader framework resolves individual files through a priority-sorted reader list.

---

## Archive Types

The file extensions used by the archive system (`.SC2Assets`, `.SC2Data`, `.SC2Mod`, `.SC2Campaign`, `.SC2Map`, `.SC2Replay`, `.SC2Save`, `.SC2Archive`, `.SC2Layout`, `.SC2Style`, and others) come from the product configuration; see the File Extension Catalog in [product-system.md](product-system.md). `.SC2Campaign` is treated identically to `.SC2Mod` at the archive layer. `.SC2Archive` is used by the standalone shader archive.

---

## Sub-Archive Structure

### The 3 × 9 = 27 Sub-Slot Layout

For every top-level archive that is opened, the engine reserves 27 sub-slots. These are arranged as an outer loop of **3 tiers** × an inner loop of **9 sub-archive types**.

The 9 sub-archive types are defined by static suffix, parent, and type tables:

| Slot (subtype) | Path Suffix | Parent Slot | Type | Required | Description |
|----------------|-------------|---------------|------|----------|-------------|
| 0 | *(root path itself)* | — | root | YES | Root archive, parent of slots 3, 4, 7 and 8 |
| 1 | *(root path itself)* | — | root | YES | Root archive, parent of slot 5 |
| 2 | *(root path itself)* | — | root | YES | Root archive, parent of slot 6 |
| 3 | `Base.SC2Assets` | → [0] | named | no | Base product asset archive |
| 4 | `Base.SC2Data` | → [0] | named | no | Base product data archive |
| 5 | `<locale>.SC2Assets` | → [1] | locale | no | Locale-specific assets |
| 6 | `<locale>.SC2Data` | → [2] | locale | no | Locale-specific data |
| 7 | `Teen.SC2Assets` | → [0] | named | no | Teen-rated content overlay |
| 8 | `Team.SC2Assets` | → [0] | named | no | Team / eSports content |


Placeholders substituted at runtime:
- `<locale>` → the client locale tag (e.g. `"enUS"`), probed when the archive is opened. The `<product>` tag substituted into other sub-archive names is the product short name (`"SC2"`), not the locale.
- So `Base.<product>Assets` becomes `Base.SC2Assets`.

**Parent slots:** the parent column is not a fallback. A named sub-archive is opened inside the archive of its parent slot in the same tier (slot 5 inside slot 1, slot 6 inside slot 2, the others inside slot 0), and only when that parent slot holds an enabled reader. A missing locale archive is not replaced by the root archive.

**Tier loop:** the routine runs the 9 types three times. The mod path is given only to the root slots of tier 0, so the root slots of tiers 1 and 2 stay empty and nothing is opened inside them.

### Sub-Archive Loading Matrix — Concrete Example

Loading `Mods/Liberty.SC2Mod` with locale `enUS` opens:

```
Mods/Liberty.SC2Mod/                     ← root (slots 0, 1, 2, tier 0 only)
Mods/Liberty.SC2Mod/Base.SC2Assets       ← base assets (slot 3)
Mods/Liberty.SC2Mod/Base.SC2Data         ← base data (slot 4)
Mods/Liberty.SC2Mod/enUS.SC2Assets       ← locale assets (slot 5)
Mods/Liberty.SC2Mod/enUS.SC2Data         ← locale data (slot 6)
Mods/Liberty.SC2Mod/Teen.SC2Assets       ← teen overlay (slot 7)
Mods/Liberty.SC2Mod/Team.SC2Assets       ← team overlay (slot 8)
= up to 9 sub-archives (tier 0; 27 slots are reserved)
```

### Numbered Variants

Within each sub-archive slot, the engine also enumerates up to **999 numbered variants** named `<stem>_%03u.<ext>`: after opening `Base.SC2Assets` it tries `Base_001.SC2Assets`, `Base_002.SC2Assets`, … `Base_999.SC2Assets`, and stops at the first one that fails to open. Each variant that opens successfully is added to a circular list hanging off the sub-slot.

- Variants are enumerated only for slots 3, 5 and 7 (`Base`, `<locale>` and `Teen` `.SC2Assets`), tier 0, and only when bit 0 of the open flags is clear (see Locale Flags below).
- A variant is opened with no parent archive, so a relative name resolves against the install root rather than the mod's folder.

Each list node is a heap-allocated `SubArchiveNode`:

<!-- generated: struct:SubArchiveNode -->
```c
struct SubArchiveNode {                 // 24 bytes (0x18)
    /* +0x00 */ SubArchiveNode * next;        // next variant in a circular list; bit 0 set marks the link back to the owning slot
    /* +0x08 */ void *           reader;      // reader of this numbered variant
    /* +0x10 */ int32_t          open_count;  // open-file count of this variant
    /* +0x14 */ int32_t          _pad;
};
```
<!-- /generated: struct:SubArchiveNode -->

The list is circular and goes through the slot itself: the first 8 bytes of the sub-slot are its `next` link, and the slot's list field points at the last node. Bit 0 is set on the link that leads back to the slot (on the slot's own link, pointing at itself, when there are no variants). Resetting a slot walks the list, closes each node's reader and frees the node.

### Archive Handle

Each opened top-level archive is tracked as a handle holding its path, a reader slot for an outer container archive, 27 sub-slots (each: list link, primary reader, open count, last node of the numbered-variant list), the handle's index in the archive database, and a link in the path-hash cache. This is the archive manager's handle, not the Storm-internal handle described in [mpq-format.md](mpq-format.md); it is named `ModArchiveHandle` here to tell the two apart.

<!-- generated: struct:ModArchiveHandle -->
```c
struct ModArchiveHandle {               // 912 bytes (0x390)
    /* +0x000 */ char             path_header[16];   // mod archive path
    /* +0x010 */ ReaderSlot       root_slot;         // reader for the outer container archive; opened only when the caller passes a container path
    /* +0x020 */ ArchiveSubSlot   sub_archives[27];  // 27 sub-archive slots, index 9*tier+type
    /* +0x380 */ int32_t          slot_index;        // index of this handle in the archive database; selects the priority band
    /* +0x384 */ char             is_new;            // if set, the next open that reuses the handle reassigns the slot index to the database count and clears it
    /* +0x385 */ char             _pad[3];
    /* +0x388 */ int64_t          hash_next;         // cleared when the handle is created; no other use found (unverified)
};
```
<!-- /generated: struct:ModArchiveHandle -->

<!-- generated: struct:ReaderSlot -->
```c
struct ReaderSlot {                     // 16 bytes (0x10)
    /* +0x00 */ void *           reader;      // reader pointer (null = empty slot)
    /* +0x08 */ int32_t          open_count;  // open-file count; above 0 the reader is in use
    /* +0x0C */ int32_t          _pad;
};
```
<!-- /generated: struct:ReaderSlot -->

<!-- generated: struct:ArchiveSubSlot -->
```c
struct ArchiveSubSlot {                 // 32 bytes (0x20)
    /* +0x00 */ int64_t          next;        // list link to the first numbered variant; points back to the slot, bit 0 set, when there is none
    /* +0x08 */ void *           reader;      // primary reader of this slot
    /* +0x10 */ int32_t          open_count;  // open-file count of the primary reader
    /* +0x14 */ int32_t          _pad;
    /* +0x18 */ SubArchiveNode * sub_list;    // tail of the circular list of numbered variants; points at the slot itself when empty
};
```
<!-- /generated: struct:ArchiveSubSlot -->

A `ReaderSlot` has acquire/release operations that increment and decrement `open_count`; closing a reader whose `open_count` is above zero logs `"Archive closed while in CFile::Open"` because a file handle is still active.

All open handles are stored in one growable database in open order; that order determines priority (see Archive Priority System).

<!-- generated: struct:ArchiveDatabase -->
```c
struct ArchiveDatabase {                // 32 bytes (0x20)
    /* +0x00 */ int32_t          base_tier_offset;
    /* +0x04 */ int32_t          _pad_4;
    /* +0x08 */ uint32_t         count;         // number of loaded archive handles
    /* +0x0C */ int32_t          _pad_C;
    /* +0x10 */ uint32_t         capacity;      // allocated handle slots
    /* +0x14 */ int32_t          growth_flags;  // low 31 bits: minimum growth step; bit 31: use the alternate allocator
    /* +0x18 */ ModArchiveHandle ** handles;    // array of archive handle pointers
};
```
<!-- /generated: struct:ArchiveDatabase -->

---

## Builtin Mod Descriptors

The 22-entry mod descriptor table (names, paths, `type_flags`, era index, FourCC brand tags), the expansion eras, the extra mod list, the locale dependency table, the campaign base maps and the multiplayer mod stacking chain are product configuration. They are documented in [product-system.md](product-system.md) (sections *Expansion Eras* and *Mod and Campaign Structure*). The sections below describe how the dependency manager uses them.

---

## Dependency Ordering

The dependency manager keeps a list of entries — one per loaded mod archive, each with its path, a chain flag (set when the mod and the next requested one belong to one chain), the NGDP CDN root key and the archive handle. It decides which archives to load, in what order, and delegates the actual opening to the archive manager.

<!-- generated: struct:CDependencyManager -->
```c
struct CDependencyManager {             // 72 bytes (0x48)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint32_t         entry_count;     // loaded mod count
    /* +0x0C */ uint32_t         _pad_C;
    /* +0x10 */ int64_t          field_10;
    /* +0x18 */ DependencyEntry * entries;        // array of loaded mod entries, 352 bytes each
    /* +0x20 */ char             field_20;
    /* +0x21 */ char             ngdp_flag;       // when nonzero, a non-empty testmod setting is applied during dependency refresh
    /* +0x22 */ char             _pad_22[6];
    /* +0x28 */ char             dep_notif[16];   // two listener lists, notified before a mod is loaded and before it is unloaded
    /* +0x38 */ char             load_notif[16];  // two listener lists, notified after a mod is loaded and after it is unloaded
};
```
<!-- /generated: struct:CDependencyManager -->

The same `ngdp_flag` also gates the `testmod` and `extramods` steps of mod resolution.

<!-- generated: struct:DependencyEntry -->
```c
struct DependencyEntry {                // 352 bytes (0x160)
    /* +0x000 */ SSOString260     path;             // mod archive path
    /* +0x110 */ uint32_t         path_byte_len;    // path length in bytes
    /* +0x114 */ int32_t          path_dir_end;     // length of the path's root prefix; -1 = not computed
    /* +0x118 */ int32_t          path_file_start;  // offset of the file name within the path
    /* +0x11C */ int32_t          path_ext_start;   // offset of the extension dot, or the path length
    /* +0x120 */ int64_t          field_120;        // flags from the requested dependency; bit 0 marks a chain member; passed to the load task
    /* +0x128 */ int32_t          chain_flag;       // nonzero when this mod and the next requested one are both chain members
    /* +0x12C */ char             ngdp_key[16];     // NGDP root key of the mod (16 bytes)
    /* +0x13C */ char             _pad[4];
    /* +0x140 */ uint64_t         archive_handle;   // mod archive handle returned by open-by-path
    /* +0x148 */ char             post_data[24];    // array of sub-entries (count, capacity, flags, pointer), filled after the archive loads
};
```
<!-- /generated: struct:DependencyEntry -->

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

<!-- generated: struct:DepEntryBase -->
```c
struct DepEntryBase {                   // 32 bytes (0x20)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ int64_t          link_next;  // next link of the task list; bit 0 set on the link back to the list head
    /* +0x10 */ int64_t          link_prev;  // previous link of the task list; bit 0 set when it refers to the list head
    /* +0x18 */ int64_t          list_head;  // list this entry is queued on
};
```
<!-- /generated: struct:DepEntryBase -->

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

<!-- generated: struct:DepLoadEntry -->
```c
struct DepLoadEntry {                   // 336 bytes (0x150)
    /* +0x000 */ (object header, 8 bytes)           // entry interface table; the first 32 bytes are the common queue-entry header
    /* +0x008 */ int64_t          link_next;
    /* +0x010 */ int64_t          link_prev;
    /* +0x018 */ int64_t          list_head;
    /* +0x020 */ SSOString260     path;             // copy of the mod archive path
    /* +0x130 */ uint32_t         path_byte_len;
    /* +0x134 */ int32_t          path_dir_end;     // copied from the source entry: length of the path's root prefix
    /* +0x138 */ int32_t          path_file_start;  // copied from the source entry: offset of the file name
    /* +0x13C */ int32_t          path_ext_start;   // copied from the source entry: offset of the extension dot
    /* +0x140 */ int32_t          load_flags;       // copied from the dependency entry's flags
    /* +0x144 */ char             _pad_144[4];
    /* +0x148 */ int32_t          mode;             // chain argument given when the load task was created
    /* +0x14C */ char             _pad_14C[4];
};
```
<!-- /generated: struct:DepLoadEntry -->

<!-- generated: struct:DepExpansionUnloadEntry -->
```c
struct DepExpansionUnloadEntry {        // 384 bytes (0x180)
    /* +0x000 */ (object header, 8 bytes)           // entry interface table; the first 32 bytes are the common queue-entry header
    /* +0x008 */ int64_t          link_next;
    /* +0x010 */ int64_t          link_prev;
    /* +0x018 */ int64_t          list_head;
    /* +0x020 */ SSOString260     path;             // copy of the mod archive path
    /* +0x130 */ uint32_t         path_byte_len;
    /* +0x134 */ int32_t          path_dir_end;
    /* +0x138 */ int32_t          path_file_start;
    /* +0x13C */ int32_t          path_ext_start;
    /* +0x140 */ int32_t          load_flags;       // copied from the dependency entry's flags
    /* +0x144 */ char             _pad_144[4];
    /* +0x148 */ int32_t          field_148;        // copied from the dependency entry's chain flag
    /* +0x14C */ char             ngdp_key[16];     // copied from the dependency entry's NGDP root key
    /* +0x15C */ char             _pad_15C[4];
    /* +0x160 */ int64_t          field_160;        // copied from the dependency entry's archive handle
    /* +0x168 */ int32_t          num_sub_entries;  // number of copied sub-entries
    /* +0x16C */ char             _pad_16C[4];
    /* +0x170 */ int32_t          sub_capacity;     // allocated sub-entry slots, set to the source count
    /* +0x174 */ int32_t          sub_flags;        // copied from the source array's flags word
    /* +0x178 */ void *           sub_entries;      // heap array of sub-entries, 296 bytes each: 8-byte value and a path
};
```
<!-- /generated: struct:DepExpansionUnloadEntry -->

<!-- generated: struct:DepNGDPEntry -->
```c
struct DepNGDPEntry {                   // 48 bytes (0x30)
    /* +0x00 */ (object header, 8 bytes)        // entry interface table; the first 32 bytes are the common queue-entry header
    /* +0x08 */ int64_t          link_next;
    /* +0x10 */ int64_t          link_prev;
    /* +0x18 */ int64_t          list_head;
    /* +0x20 */ uint8_t          ngdp_key[16];  // 16-byte NGDP root key
};
```
<!-- /generated: struct:DepNGDPEntry -->

The queue is processed by inserting at the list head and by a filter that walks the list, calls `CheckFlag` on each entry and destroys the matches through `Dtor`.

### Archive Lookup Cache

The archive manager keeps a hash cache keyed by a Jenkins hash of the archive path. The open routine consults it after loading the sub-archives: per slot it reports an expected archive that is missing and disables readers that should be off. An existing handle is reused only when the caller passes it in with open flag bit 3.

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
4. From the matched entry downward, queue only the first entry that passes the `requires_prev` check, then stop. Its dependencies bring in the rest.

Example: `meleeMod=Swarm` loads `LibertyMulti` + `SwarmMulti` only. `meleeMod=Void` loads `LibertyMulti` + `SwarmMulti` + `VoidMulti`.

### Locale Dependency Chains

The 21-entry locale dependency table (see [product-system.md](product-system.md)) provides per-mod dependency chains used when opening locale sub-archives. The resolver finds the entry for a given mod path and walks its parents (up to 4), building a dependency list in parent-first order (e.g. for `VoidStory`: first the locale chain of `Void Campaign`, then `VoidStory`'s own locale data).

The table is checked before opening any archive and selects the open flags (see Locale Flags below). It does not remove slots 5 and 6 from the open routine.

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
        if (old_entries[i].path != new_entries[i].path || ngdp_key_changed(i)) break;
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

Entries after the matched prefix are reloaded. The prefix also ends at a changed NGDP root key, the testmod match is forced to reload, and the prefix is shortened by one when it would split a chain.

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
    if (check_locale && has_locale)
        flags = 0x10;
    if (has_locale && NGDPSessionActive())
        flags |= 0x20;   // NGDP session active

    // 3. Open archive and all sub-archives (see Archive Priority System)
    OpenByPath(&archive_database, mod_path, &handle, &flags, &name);

    // 4. Record dependency entry (path, archive handle, chain flag)
    // 5. Register and activate the dependency
}
```

The open flags built above change how the open-by-path call works, but none of them removes the locale slots (5-6); they are always attempted.

### Locale Flags and Archive Loading

| Flag bit | Effect in the open routine |
|----------|----------------------------|
| bit 0 clear | Numbered variants are enumerated, some loose-folder sub-archives without a packed parent are dropped, and the root slots are closed after each tier |
| bit 0 set | No variant enumeration; the root slots stay open |
| `0x20` | Tiers 0 and 1 are opened without falling back to a local file when NGDP has no entry |

In the load step above, bit 0 is clear only when the caller asks for the locale check and the mod has a locale table entry.

---

## Launch and Mod-Selection CVars

Four CVars control game launch behavior and mod loading. Mod resolution queues the `meleeMod` chain first, then applies `testmod`, then appends `extramods`. The `run` CVar is separate — it specifies what to launch rather than which mods to load. For the full CVar list see [cvariable-list.md](cvariable-list.md).

### `-run`

Specifies a file path to launch directly into a game, replay, or saved game. Processed every frame by the game loop; parsed by extension:

| Extension | Mode | Action |
|-----------|------|--------|
| `.SC2Map` | 1 | Launch map/game — also reads race and difficulty CVars |
| `.SC2Replay` | 2 | Play replay |
| `.SC2Save` | 3 | Load saved game |

Default: empty string. Example: `-run "Maps/MyMap.SC2Map"`.

### `-testmod`

Mod override, applied when the manager's override flag is set: by the dependency refresh, and by mod resolution after the `meleeMod` chain and before `extramods`. The value is **at most two** `;`-separated tokens `A;B` (e.g. `"Mods/MyTestMod.SC2Mod;Mods/AnotherMod.SC2Mod"`).

- In the refresh, when the manager's override flag is set and testmod is non-empty, the first token acts as a forced match override in the old-vs-new dependency diff, affecting what gets unloaded and reloaded.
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

Additional mod archive paths to load (`;`-separated). Consumed by mod resolution after the `meleeMod` chain and `testmod`: every non-empty token is appended to the load queue in order (no pairing). It is a process-global CVar; no map load request field carries it. The step is applied for map launches, when the manager's override flag is set.

Default: empty string.

---

## Archive Priority System

### Priority Formula

Every archive reader carries a `priority` sort key. It is computed when each sub-archive is opened:

```
priority = 100 * (db_slot + 1) + 10 * subtype + tier
```

The archive database also holds a base offset that is added to every priority; it is 0 by default (unverified).

Where:
- `db_slot` = index of this archive handle in the archive database (assigned in open order)
- `subtype` = inner loop variable, range 0–8 (matches the slot table above)
- `tier` = outer loop variable, range 0–2

**Priority offsets by subtype (within one db_slot).** The tier columns follow from the formula; the open routine itself opens nothing in tiers 1 and 2 (see *Tier loop*):

| Subtype | Archive type | Offset (tier 0 / 1 / 2) |
|---------|-------------|--------------------------|
| 0 | root (slot 0) | +0 / +1 / +2 |
| 1 | root (slot 1) | +10 / +11 / +12 |
| 2 | root (slot 2) | +20 / +21 / +22 |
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
root (slot 0) slot 0   =  100 + 0   =  100   (lowest — searched last)
```

**Key property:** the 100-point per-slot stride exceeds the maximum within-slot range (82, the Team.SC2Assets offset at tier 2). Therefore, **a later-loaded archive's lowest-priority sub-archive always outranks an earlier archive's highest-priority sub-archive**. A mod loaded after the base game completely overrides the base game content for every sub-archive type.

### Serial Number (Tie-Breaking)

Each reader also receives a monotonically-increasing serial number assigned at open time. When two readers share the same `priority` value, the higher serial (opened later) wins.

### How Priority Affects File Lookup

The reader list is built in descending order: highest priority first. Walking front-to-back, the first reader where `FindFile` succeeds provides the file. This means:

- A later-registered archive (higher `db_slot`) overrides all sub-archives of earlier archives, regardless of sub-archive type.

---

## File Resolution

### 4-Step Lookup

When a file is requested by path without naming an archive:

1. **Ask Storm** — one search over all open MPQ archives and folders. A hit is a reader, or a loose file on disk without a reader; a loose file is taken at once.
2. **Ask the content index** — one lookup in the NGDP root, if an NGDP session is active. Open flag `0x08` skips this step.
3. **Compare the two hits** — if both found the file, the reader with the higher `priority` wins, and of two equal ones the reader that was opened later (`serial`).
4. **Open or fail** — the winner gets an NGDP or an MPQ / folder file handle. Without a hit, error `537067531` ("not found") is returned.

If the caller names a reader, only that reader is used. The client also builds a list of all readers sorted by the same rule, but only to print it to the log.

### Reader Backends

Every archive reader carries a serial number (assigned at open time) and a `priority` sort key (see above). Three backends implement the reader interface:

| Backend | Reader type | Size | Notes |
|---------|-------------|------|-------|
| MPQ | MPQ directory reader (`is_mpq=1`) | 944 B | Storm/SFile packed archive |
| DIR | MPQ directory reader (`is_mpq=0`) | 944 B | loose filesystem directory |
| NGDP | NGDP archive entry | 920 B | CASC/CDN content-addressed storage (see [ngdp-casc.md](ngdp-casc.md)) |

**NGDP backend:** When an active NGDP/CASC session is present, the archive manager first checks whether the archive path exists in the CDN index. If found, an NGDP reader is created instead of an MPQ/DIR reader. NGDP readers extend the base reader (904 bytes) by 16 bytes (920 bytes total) with a content package index (-1 = none), `state_flags` (bit 1 = enabled, bit 0 = in lock list) and a pointer to a reference-counted package record.

<!-- generated: struct:NGDPEntry -->
```c
struct NGDPEntry {                      // 920 bytes (0x398)
    /* +0x000 */ (object header, 8 bytes)
    /* +0x008 */ int64_t          slot_index;
    /* +0x010 */ int32_t          flags;
    /* +0x014 */ int32_t          _pad;
    /* +0x018 */ SSOPath288       inner_path;
    /* +0x138 */ SSOPath288       archive_path;
    /* +0x258 */ SSOPath288       fs_path;
    /* +0x378 */ int32_t          open_flags2;
    /* +0x37C */ int32_t          priority;
    /* +0x380 */ int64_t          parent_handle;
    /* +0x388 */ int32_t          package_index;   // package index of the path in the content index; -1 = none
    /* +0x38C */ int32_t          state_flags;     // bit 0: registered in the reader list; bit 1: enabled
    /* +0x390 */ int64_t          file_entry_ptr;  // reference-counted record linking this reader to its package
};
```
<!-- /generated: struct:NGDPEntry -->

The base reader layout (904 bytes) is described in [mpq-format.md](mpq-format.md#reader-base-class). Actual data delivery for NGDP content goes through the NGDP streaming coordinator.

Per-file handles for NGDP content are 400 bytes and share the 308-byte file-handle prefix with the MPQ/DIR handle (see [mpq-format.md](mpq-format.md#file-handles)). Layout (authoritative for the NGDP read handle):

The per-open read handle embeds one content reference (`NGDPMndxContentRef`) copied whole from the MNDX root lookup (see [mndx-root.md](mndx-root.md)): the 16-byte content key, the content size and the tier.

<!-- generated: struct:NGDPMndxContentRef -->
```c
struct NGDPMndxContentRef {             // 32 bytes (0x20)
    /* +0x00 */ uint8_t          ckey[16];
    /* +0x10 */ uint64_t         content_size;
    /* +0x18 */ uint8_t          tier;
    /* +0x19 */ uint8_t          _pad[7];
};
```
<!-- /generated: struct:NGDPMndxContentRef -->

The handle itself:

<!-- generated: struct:CFileHandleNGDP -->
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
    /* +0x134 */ int32_t          _pad_134;
    /* +0x138 */ void *           package_ref;
    /* +0x140 */ NGDPMndxContentRef content_ref;
    /* +0x160 */ int64_t          ngdp_handle;
    /* +0x168 */ uint64_t         session_content_size;
    /* +0x170 */ uint64_t         read_pos;
    /* +0x178 */ int32_t          last_page_idx;
    /* +0x17C */ int32_t          _pad_17C;
    /* +0x180 */ uint8_t *        mem_data;
    /* +0x188 */ uint8_t          auto_download;
    /* +0x189 */ uint8_t          no_cache_hint;
    /* +0x18A */ char             _pad_18A[6];
};
```
<!-- /generated: struct:CFileHandleNGDP -->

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
| Enumeration | walk of the archive's name list (112-byte enumerator, 144 bytes if sorted) | `FindFirstFile`/`FindNextFile` (128-byte enumerator) |

The MPQ directory reader's read buffer is a growable array with a growth step of 256.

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

<!-- generated: struct:PathView -->
```c
struct PathView {                       // 24 bytes (0x18)
    /* +0x00 */ const char *     ptr;
    /* +0x08 */ uint32_t         byte_len;
    /* +0x0C */ int32_t          root_end;
    /* +0x10 */ int32_t          file_start;
    /* +0x14 */ int32_t          ext_start;
};
```
<!-- /generated: struct:PathView -->

<!-- generated: struct:PathEntry312 -->
```c
struct PathEntry312 {                   // 312 bytes (0x138)
    /* +0x000 */ PathStr288       path;
    /* +0x120 */ uint32_t         attrs;
    /* +0x124 */ uint32_t         _pad;
    /* +0x128 */ uint64_t         field_128;
    /* +0x130 */ uint64_t         field_130;
};
```
<!-- /generated: struct:PathEntry312 -->

<!-- generated: struct:PathEntryArray -->
```c
struct PathEntryArray {                 // 24 bytes (0x18)
    /* +0x00 */ uint32_t         count;
    /* +0x04 */ uint32_t         _pad;
    /* +0x08 */ uint32_t         capacity;
    /* +0x0C */ uint32_t         grow_quantum;
    /* +0x10 */ PathEntry312 *   data;
};
```
<!-- /generated: struct:PathEntryArray -->

### Open, look up and read

Client functions, build 5.0.15.96921, in addition to the table above. The stream functions at the end of the list work on `StreamContext`.

<!-- generated: functions:archive-system -->
| Prototype | Purpose |
|---|---|
| `const void * StreamReader_ReadBytes(StreamContext * stream, uint32_t size)` | Advances by size and returns a pointer to the bytes, or null when they pass the end; the stream then stays failed. |
| `void StreamReader_Read(StreamContext * stream, void * dst, uint32_t size)` | Copies size bytes to dst. |
| `void StreamReader_ReadDwords(StreamContext * stream, uint32_t * dst, uint32_t count)` | Copies count 32-bit values to dst. |
| `StreamContext * StreamReader_ReadDword(StreamContext * stream, uint32_t * value)` | Reads one 32-bit value; past the end value keeps what it had. |
| `StreamContext * StreamReader_ReadDwordOrZero(StreamContext * stream, uint32_t * value)` | Reads one 32-bit value; past the end value becomes 0. |
| `void StreamReader_ReadString(StreamContext * stream, SSOStringHeader * str)` | Reads a string into str; the capacity flags of str select a NUL-terminated or a length-prefixed string. |
| `StreamContext * StreamReader_ReadPath(StreamContext * stream, SSOPath288 * path)` | Reads a path string, stores its length and marks the three cached offsets as not computed. |
| `void StreamWriter_WriteString(StreamContext * stream, const SSOStringHeader * str)` | Writes a string in the form that the reader expects for the same capacity flags. |
| `void StreamWriter_WriteBytes(StreamContext * stream, const void * src, uint32_t size)` | Appends size bytes. |
| `void StreamWriter_WriteDwords(StreamContext * stream, const uint32_t * src, uint32_t count)` | Appends count 32-bit values. |
| `void * StreamWriter_Reserve(StreamContext * stream, uint32_t size)` | Appends size bytes and returns where the caller must store them. |
| `int32_t ArchiveManager_OpenReader(ReaderSlot * slot, PathView * path, const int32_t * flags, int32_t priority, ReaderSlot * parent)` | Closes the reader in a slot and opens a new one: an NGDP reader if the path is in the content index, otherwise an MPQ / folder reader. |
| `int32_t ArchiveManager_OpenByPath(ArchiveDatabase * db, PathView * path, ModArchiveHandle ** io_handle, const uint32_t * flags, PathView * container_path)` | Opens a mod, campaign or map with all its sub-archives: three tiers of nine types, each with its priority. |
| `int32_t ModArchiveHandle_LoadSubArchive(ArchiveSubSlot * slot, PathView * path, const int32_t * flags, int32_t priority, ReaderSlot * parent, bool numbered_variants)` | Opens one sub-archive and, if asked, its numbered variants 1 to 999 until the first one that fails. |
| `void PathRoot_BuildArchiveNameFromTemplate(SSOStringHeader * out, int32_t tier, int32_t type, const uint32_t * variant_tag)` | Appends the name of a sub-archive for a tier and a type, with the locale and an optional four-character tag filled in. |
| `int32_t ArchiveReader_SortCompare(const ArchiveReader * a, const ArchiveReader * b)` | Search order of two readers: higher priority first, then the one opened later. |
| `bool Vfs_LookupReaderByPath(ReaderSlot ** out_slot, NGDPMndxContentRef * out_content, PathView * path, CFileOpenFlags open_flags)` | The lookup across all archives: asks Storm and the content index, and takes the hit that sorts first. |
| `bool Vfs_FindArchiveForPath(ReaderSlot ** out_slot, PathView * path, CFileOpenFlags open_flags)` | Storm's half of the lookup: the MPQ or folder reader that holds the file. |
| `int32_t Vfs_ResolveFileWithCache(PathView * path, const uint32_t * flags, ReaderSlot * reader, bool use_cache)` | Says whether a file can be opened, with an optional cache: 0 no, 1 yes, 2 found without a reader, 3 indexed but its data is not local. |
| `int32_t CFile_Open(VFSCFileHandleBase ** out_handle, PathView * path, const CFileOpenFlags * flags, ReaderSlot * reader)` | Opens a file by path, in one reader or in all archives, and creates the NGDP or the MPQ / folder file handle. |
| `int32_t CFile_Read(VFSCFileHandleBase ** file, void * buffer, uint64_t * io_size, uint32_t flags)` | Reads from the current position; on a failure builds the error text and records it. |
| `int32_t CFile_ReadAll(PathView * path, DynBuffer * out, const CFileOpenFlags * flags, ReaderSlot * reader)` | Opens a file, reads all of it into a buffer and closes it. |
| `int32_t MPQDirReader_Open(MPQDirReader * self, uint32_t user_data_size)` | Opens the archive of a reader through Storm: create, view inside the parent, or open from disk; then sets `is_mpq`. |
| `bool MPQDirReader_FindFile(MPQDirReader * self, const MndxPathRange * path)` | Says whether this archive or folder holds a file. |
| `int32_t CFileHandleMPQDir_Open(CFileHandleMPQDir * self, ReaderSlot * reader)` | Opens the file through Storm for reading, or creates it (with its folders on disk) for writing. |
| `bool CFileHandleMPQDir_Read(CFileHandleMPQDir * self, uint8_t * dest, uint64_t * io_size, uint8_t flags, SSOStringHeader * log_str, SSOStringHeader * err_str)` | Read method of the MPQ / folder handle; only the low 32 bits of the size are used. |
| `int32_t CFileHandleMPQDir_Seek(CFileHandleMPQDir * self, uint64_t pos)` | Sets the absolute position; 0 or an error code. There is no origin argument. |
| `bool CFileHandleMPQDir_IsWritable(CFileHandleMPQDir * self)` | Returns the writable flag of the handle. |
| `SSOPath288 * CFileHandleMPQDir_GetNormalizedPath(CFileHandleMPQDir * self, SSOPath288 * out)` | Copies the full name of the open file into a path string and normalizes it. Nothing is closed. |
| `ReaderSlot * CFileHandleMPQDir_GetOwnerSlot(CFileHandleMPQDir * self)` | Returns the slot of the reader that the file came from, or null for a loose file. |
<!-- /generated: functions:archive-system -->

### Stream functions

The binary readers of the client (MapInfo, DocumentHeader, painted layers) read through one stream type. A read past the end sets `flags` bit `0x10` and leaves `read_pos` larger than `write_pos`, so every later read fails too and a reader can check once at the end. The `Serialize` functions work in both directions: `flags` bit 0 says that the stream is being read.

<!-- generated: struct:StreamContext -->
```c
struct StreamContext {                  // 56 bytes (0x38)
    /* +0x00 */ (object header, 8 bytes)       // slot 4 (+32): bytes available at a position; slot 5 (+40): make a range readable; slot 6 (+48): make a range writable
    /* +0x08 */ uint8_t *        data;         // buffer that holds the bytes window_start..window_end
    /* +0x10 */ uint32_t         window_start;
    /* +0x14 */ uint32_t         window_end;
    /* +0x18 */ uint32_t         field_18;     // set to the file size when a file is opened (unverified)
    /* +0x1C */ uint32_t         dirty_start;  // lowest position written
    /* +0x20 */ uint32_t         dirty_end;    // highest position written
    /* +0x24 */ uint32_t         flags;        // 1 = reading, else the serializers write; 0x10 = a read went past the end
    /* +0x28 */ uint32_t         read_pos;     // larger than write_pos = the stream has failed
    /* +0x2C */ uint32_t         write_pos;    // end of the data when reading
    /* +0x30 */ uint32_t         size;         // highest value of write_pos
    /* +0x34 */ uint32_t         _pad;
};
```
<!-- /generated: struct:StreamContext -->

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
