# Galaxy Script Native Function Catalog

Observed on S2C 5.0.15.96921 (`SC2.5.0.c`).

SC2's Galaxy scripting language exposes **2,857 native functions** to map scripts. Each native has a name and a
type signature: one return type plus up to 6 parameter types, each encoded as a single ASCII character. Natives are
registered by the client during startup, before any script is compiled or run.

---

## Signature Encoding

Each native's signature is a return-type code plus an ordered list of parameter-type codes, one ASCII character per
type. Unused trailing parameter slots are padded with `-`. The same `-` code is the `void`
return type.

The client keeps the signatures in a table of 24-byte (0x18) records, 2,874 in this build. The layout of the signature
part of a record:

```c
struct GalaxyNativeEntry {          /* stride 0x18 */
  /* +0x00 */ (8 bytes: reference to the native's name; stored encoded, not described here)
  /* +0x08 */ uint8   param_count;    // native's arity
  /* +0x09 */ char    return_type;    // ASCII type code (e.g., '-' = void, '4' = int)
  /* +0x0A */ char    param_types[];  // 1-8 ASCII type codes, one per parameter ('-' pads unused slots)
};
```

Distribution of the 2,857 natives by parameter count:

| Params | Natives |
|--------|---------|
| 1 | 993 |
| 2 | 1,004 |
| 3 | 539 |
| 4 | 205 |
| 5 | 88 |
| 6 | 28 |

---

## Type Signature Alphabet

Each type code is a single ASCII character. 37 distinct codes are used across the 2,857 natives. The
"Occurrences" column counts natives that use the type as a return type (`ret`) or, for types that are never returned,
as a parameter (`param`).

### Primitive Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `-` | void | 1,456 ret | `AIAddAirDanger(int, string) -> void` |
| `?` | bool | 245 ret | `AIAnyAllyAttacking(int) -> bool` |
| `4` | int | 445 ret | `PlayerAIBuildNumber(int) -> int` |
| `3` | fixed | 145 ret | `ACos(fixed) -> fixed` |
| `s` | string | 151 ret | `CatalogFieldGet(string, string) -> string` |
| `x` | text | 55 ret | `TextExpressionAssemble(string) -> text` |

### Game Object Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `U` | unit | 70 ret | `UnitFromId(int) -> unit` |
| `u` | unitgroup | 43 ret | `UnitGroup(string, int, region, unitfilter, int) -> unitgroup` |
| `p` | point | 66 ret | `Point(fixed, fixed) -> point` |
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
| `c` | camerainfo | 4 param | `CameraApplyInfo(int, camerainfo, fixed, fixed, fixed, bool)` |
| `b` | bank | 5 param | `BankBackup(bank, int)` |
| `d` | soundlink | 3 ret | `SoundLink(string, int) -> soundlink` |
| `n` | sound | 3 ret | `SoundCreate(soundlink, ...) -> sound` |
| `T` | trigger | 6 param | `TriggerAddEventAbortMission(trigger, int)` |
| `j` | aifilter | 3 ret | `AIFilter(int) -> aifilter` |
| `e` | actorscope | 10 param | `ActorCreate(actorscope, string, string, string, string) -> actor` |

### Data / Utility Types

| Char | Galaxy Type | Occurrences | Example |
|------|-------------|-------------|---------|
| `v` | unitref | 4 ret | `DataTableGetUnitRef(bool, string) -> unitref` |
| `q` | animquery | 3 ret | `AnimLengthQueryLastCreated() -> animquery` |
| `y` | transmissionsource | 7 ret | `DataTableGetTransmissionSource(bool, string) -> transmissionsource` |
| `R` | revealer | 4 ret | `DataTableGetRevealer(bool, string) -> revealer` |
| `1` | byte | 2 ret | `DataTableGetByte(bool, string) -> byte` |
| `k` | effecthistory | 1 param | `EffectHistoryCount(effecthistory) -> int` |
| `{` | datetime | 4 ret | `CurrentDateTimeGet() -> datetime` |
| `z` | bitmask | 1 param | `BitMaskAddBitMask(bitmask, bitmask)` |
| `g` | wavetarget | 23 param | `AIGetUnitsInWavesWithTarget(int, wavetarget) -> unitgroup` |
| `w` | waveinfo | 4 param | `AIWaveCreate(waveinfo, int, point) -> wave` |

---

## Distribution by Return Type

| Return | Count | Meaning |
|--------|-------|---------|
| `-` (void) | 1,456 | 51%: majority are side-effect-only |
| `4` (int) | 445 | 16%: integer queries |
| `?` (bool) | 245 | 9%: predicate checks |
| `s` (string) | 151 | 5%: string accessors |
| `3` (fixed) | 145 | 5%: math/distance/timing |
| `U` (unit) | 70 | 2%: unit lookups |
| `p` (point) | 66 | 2%: geometry |
| `x` (text) | 55 | 2%: rich text |
| Other | 224 | 8%: 29 specialized types |

---

## Functional Categories (2,857 natives)

Categories are grouped by the name prefix of each native.

| Category | Count | Scope |
|----------|-------|-------|
| **Other/Misc** | 492 | Math, conversion, geometry, game loop, misc helpers |
| **AI** | 447 | AI scripting: build orders, attack waves, scouting, threat assessment |
| **Unit** | 330 | Unit state, abilities, orders, properties, movement |
| **Data** | 187 | DataTable key-value storage (per-type Get/Set for all 37 types) |
| **Trigger** | 174 | Trigger creation, evaluation, event registration |
| **TriggerAddEvent** | 110 | Event registration (110 distinct event types) |
| **Dialog** | 115 | Dialog UI creation and manipulation |
| **Player** | 110 | Player state, resources, alliance, tech |
| **Conversation** | 68 | Campaign conversation/dialogue system |
| **UI** | 67 | In-game UI alerts, frames, layouts |
| **UserData** | 54 | Data-driven user data field access |
| **Bank** | 52 | Persistent player storage (save/load) |
| **Planet** | 46 | Campaign planet/mission selection |
| **Actor** | 43 | Actor system (visual effects, models) |
| **Board** | 39 | Leaderboard/scoreboard display |
| **Purchase** | 39 | Campaign purchase/unlock UI |
| **UnitGroup** | 38 | Unit collection operations |
| **Camera** | 37 | Camera control and animation |
| **Sound** | 40 | Sound playback and control |
| **TechTree** | 35 | Tech requirements, ability/unit allows |
| **Ping** | 32 | Minimap ping creation |
| **Portrait** | 32 | 3D portrait rendering |
| **Timer** | 28 | Timer creation and queries |
| **Math/Convert** | 26 | Trigonometry, type conversion, random |
| **TextTag** | 26 | Floating text display on units |
| **Order** | 23 | Order creation and inspection |
| **Objective** | 23 | Mission objective display |
| **Region** | 21 | Region creation and manipulation |
| **PlayerGroup** | 19 | Player group operations |
| **Point** | 19 | Point creation and math |
| **String** | 18 | String manipulation |
| **Transmission** | 16 | Campaign transmission/comm display |
| **Catalog** | 27 | Data catalog field queries |
