# Galaxy Script Native Function Catalog

Observed on S2C 5.0.15.96921 (`SC2.5.0.c`).

SC2 registers **2,874 Galaxy natives**, the first of which is a placeholder, so map scripts can call **2,873 native functions**. Each native has a name and a
type signature: one return type plus up to 13 parameter types, each encoded as a single ASCII character. Natives are
registered by the client during startup, before any script is compiled or run.

All of them with their types: [galaxy-natives-96921.json](data/galaxy-natives-96921.json), and as a C++ table [galaxy_natives.hpp](include/sc2/catalog/galaxy_natives.hpp).

---

## Signature Encoding

Each native's signature is a return-type code plus an ordered list of parameter-type codes, one ASCII character per
type. A native without parameters has a single `-` in the first parameter slot; other unused slots are not written. The same `-`
code is the `void` return type.

The client keeps the signatures in a table of 24-byte (0x18) records, one per native, 2,874 in this build. The layout of the signature
part of a record:

<!-- generated: struct:GalaxyNativeEntry -->
```c
struct GalaxyNativeEntry {              // 24 bytes (0x18)
    /* +0x00 */ uint64_t         name_enc;
    /* +0x08 */ uint8_t          param_count;      // number of parameters (0-13)
    /* +0x09 */ char             return_type;      // ASCII type code of the return value, e.g. '-' = void, '4' = int
    /* +0x0A */ char             param_types[14];  // one ASCII type code per parameter; a lone '-' when there are none
};
```
<!-- /generated: struct:GalaxyNativeEntry -->

`name_enc` refers to the native's name; it is stored encoded and is not described here.

The first of the 2,874 records is the placeholder `GalaxyNativeInvalid` (`-`, no parameters). All counts on this page
include it, so scripts can call 2,873 natives.

Distribution of the 2,874 natives by parameter count:

| Params | Natives |
|--------|---------|
| 0 | 310 |
| 1 | 683 |
| 2 | 1,004 |
| 3 | 539 |
| 4 | 205 |
| 5 | 88 |
| 6 | 28 |
| 7 | 13 |
| 8 | 1 |
| 10 | 1 |
| 12 | 1 |
| 13 | 1 |

---

## Type Signature Alphabet

Each type code is a single ASCII character. 37 distinct codes are used across the 2,874 natives. The
"Occurrences" column counts the natives that return the type.

### Primitive Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `-` | void | 1,466 ret | `AIAddAirDanger(int, string) -> void` |
| `?` | bool | 245 ret | `AIAnyAllyAttacking(int) -> bool` |
| `4` | int | 449 ret | `PlayerAIBuildNumber(int) -> int` |
| `3` | fixed | 145 ret | `ACos(fixed) -> fixed` |
| `s` | string | 153 ret | `CatalogFieldGet(string, int) -> string` |
| `x` | text | 55 ret | `TextExpressionAssemble(string) -> text` |

### Game Object Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `U` | unit | 70 ret | `UnitFromId(int) -> unit` |
| `u` | unitgroup | 43 ret | `UnitGroup(string, int, region, unitfilter, int) -> unitgroup` |
| `p` | point | 67 ret | `Point(fixed, fixed) -> point` |
| `r` | region | 10 ret | `RegionFromId(int) -> region` |
| `o` | order | 12 ret | `Order(abilcmd) -> order` |
| `a` | abilcmd | 13 ret | `AbilityCommand(string, int) -> abilcmd` |
| `l` | playergroup | 11 ret | `PlayerGroupActive() -> playergroup` |
| `W` | wave | 7 ret | `WaveLastCreated() -> wave` |
| `m` | marker | 6 ret | `Marker(string) -> marker` |
| `t` | timer | 5 ret | `TimerCreate() -> timer` |
| `i` | actor | 14 ret | `ActorCreate(actorscope, string, string, string, string) -> actor` |
| `M` | doodad | 3 ret | `DoodadFromId(int) -> doodad` |

### Compound / Filter Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `2` | color | 9 ret | `Color(fixed, fixed, fixed) -> color` |
| `f` | unitfilter | 4 ret | `UnitFilter(int, int, int, int) -> unitfilter` |
| `c` | camerainfo | 4 ret | `CameraApplyInfo(int, camerainfo, fixed, fixed, fixed, bool)` |
| `b` | bank | 5 ret | `BankBackup(bank, int)` |
| `d` | soundlink | 3 ret | `SoundLink(string, int) -> soundlink` |
| `n` | sound | 3 ret | `SoundLastPlayed() -> sound` |
| `T` | trigger | 6 ret | `TriggerAddEventAbortMission(trigger, int)` |
| `j` | aifilter | 3 ret | `AIFilter(int) -> aifilter` |
| `e` | actorscope | 10 ret | `ActorCreate(actorscope, string, string, string, string) -> actor` |

### Data / Utility Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `v` | unitref | 4 ret | `DataTableGetUnitRef(bool, string) -> unitref` |
| `q` | generichandle | 3 ret | `DataTableGetGenericHandle(bool, string) -> generichandle` |
| `y` | transmissionsource | 7 ret | `DataTableGetTransmissionSource(bool, string) -> transmissionsource` |
| `R` | revealer | 4 ret | `DataTableGetRevealer(bool, string) -> revealer` |
| `1` | byte | 2 ret | `DataTableGetByte(bool, string) -> byte` |
| `k` | effecthistory | 1 ret | `EffectHistoryCount(effecthistory) -> int` |
| `{` | datetime | 4 ret | `CurrentDateTimeGet() -> datetime` |
| `z` | bitmask | 1 ret | `BitMaskAddBitMask(bitmask, bitmask)` |
| `g` | wavetarget | 23 ret | `AIGetUnitsInWavesWithTarget(int, wavetarget) -> unitgroup` |
| `w` | waveinfo | 4 ret | `AIWaveCreate(waveinfo, int, point) -> wave` |

---

## Distribution by Return Type

| Return | Count | Meaning |
|--------|-------|---------|
| `-` (void) | 1,466 | 51%: majority are side-effect-only |
| `4` (int) | 449 | 16%: integer queries |
| `?` (bool) | 245 | 9%: predicate checks |
| `s` (string) | 153 | 5%: string accessors |
| `3` (fixed) | 145 | 5%: math/distance/timing |
| `U` (unit) | 70 | 2%: unit lookups |
| `p` (point) | 67 | 2%: geometry |
| `x` (text) | 55 | 2%: rich text |
| Other | 224 | 8%: 29 specialized types |

---

## Functional Categories (2,874 natives)

Each native is counted once, under the longest of these name prefixes that it starts with.

| Category | Count | Scope |
|----------|-------|-------|
| **AI** | 450 | AI scripting: build orders, attack waves, scouting, threat assessment |
| **Unit** | 293 | Unit state, abilities, orders, properties, movement |
| **Data** | 187 | DataTable key-value storage (Get for 33 value types) |
| **Dialog** | 118 | Dialog UI creation and manipulation |
| **TriggerAddEvent** | 111 | Event registration |
| **Player** | 110 | Player state, resources, alliance, tech |
| **Conversation** | 68 | Campaign conversation/dialogue system |
| **UI** | 68 | In-game UI alerts, frames, layouts |
| **UserData** | 54 | Data-driven user data field access |
| **Bank** | 52 | Persistent player storage (save/load) |
| **Planet** | 46 | Campaign planet/mission selection |
| **Actor** | 43 | Actor system (visual effects, models) |
| **Sound** | 42 | Sound playback and control |
| **Board** | 39 | Leaderboard/scoreboard display |
| **Purchase** | 39 | Campaign purchase/unlock UI |
| **Camera** | 38 | Camera control and animation |
| **UnitGroup** | 38 | Unit collection operations |
| **TechTree** | 35 | Tech requirements, ability/unit allows |
| **Portrait** | 33 | 3D portrait rendering |
| **Trigger** | 33 | Trigger creation and evaluation |
| **Ping** | 32 | Minimap ping creation |
| **Timer** | 28 | Timer creation and queries |
| **Catalog** | 27 | Data catalog field queries |
| **TextTag** | 27 | Floating text display on units |
| **Objective** | 23 | Mission objective display |
| **Order** | 23 | Order creation and inspection |
| **Region** | 21 | Region creation and manipulation |
| **PlayerGroup** | 19 | Player group operations |
| **Point** | 19 | Point creation and math |
| **String** | 18 | String manipulation |
| **Transmission** | 18 | Campaign transmission/comm display |
| **Other** | 722 | Every name with none of these prefixes |
