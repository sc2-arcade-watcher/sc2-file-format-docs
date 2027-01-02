# Frame class catalog

Scope: observed on S2C 5.0.15.96921 (`SC2.5.0.c`). Counts are for that build.

A frame **class** is the engine class behind a layout frame type (`CButton` behind
`<Frame type="Button">`). The client has **871 frame classes**: one root class plus three
registration groups. The companion document [ui-frame-type-catalog.md](ui-frame-type-catalog.md)
covers the layout-facing type names and their child-frame slots. All of them with parents, properties and child frames:
[ui-frames-96921.json](data/ui-frames-96921.json).

Some frame types are restricted: the engine instantiates them only from Blizzard-provided layouts, so they cannot be used in custom map or mod layouts.

## 1. Registration groups

<!-- generated: table:ui_class_groups -->
| Group | Classes | Character |
|---|---|---|
| root | 1 | `CFrame`, the base of every frame class |
| game | 257 | In-game and session UI, HUD (panels, ability icons, unit status, waiting-for-players) |
| secondary | 534 | Battle.net and frontend ("Glue") UI: social, clubs/groups, campaign/story, profile/achievement, generic `Glue*` widgets |
| editor | 79 | Base widget library (`CButton`, `CCheckBox`, `CContextMenu`, `CTreeView`, `CTileList`, `CEditBox`, `CLabel`, `CTooltip`) plus graph/plot debug tools |
| total | 871 |  |
<!-- /generated: table:ui_class_groups -->

`1 + 257 + 534 + 79 = 871`. No class name appears in more than one group. Two class pairs in the
secondary group are registered twice (`CUserProfileMapStatsFrame`,
`CUserProfileMapStatsTileListItem`), so there are 869 different classes; this looks like a
code-generation artifact and has no effect on layouts. In the secondary group, 109 classes use a
direct registration form and 425 a name-based one; this makes no difference to authors.

## 2. Inheritance

Every frame class derives from the single root `CFrame`. The tree is shallow: depth 1 to 7 (depth =
number of ancestors), average about 2.3.

<!-- generated: table:ui_class_depth -->
| Depth | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| Classes | 307 | 180 | 254 | 86 | 24 | 11 | 8 |
<!-- /generated: table:ui_class_depth -->

Most-subclassed bases (direct children among the 871):

<!-- generated: table:ui_class_bases -->
| Base class | Direct subclasses |
|---|---|
| `CFrame` | 307 |
| `CTileListItem` | 53 |
| `CButton` | 43 |
| `CControl` | 38 |
| `CListBoxItem` | 35 |
| `CDialog` | 27 |
| `CGlueScreen` | 26 |
| `CTooltip` | 18 |
| `CUnitStatusElement` | 18 |
| `CStandardDialog` | 17 |
<!-- /generated: table:ui_class_bases -->

Dominant immediate parents per group:

<!-- generated: table:ui_class_parents -->
| Group | Top parents |
|---|---|
| game | `CFrame` 90, `CUnitStatusElement` 18, `CButton` 16, `CPlayerFrame` 15, `CUnitStatusLabel` 14 |
| secondary | `CFrame` 191, `CTileListItem` 52, `CGlueScreen` 26, `CButton` 25, `CListBoxItem` 24 |
| editor | `CFrame` 26, `CControl` 19, `CConfirmationDialog` 3, `CGraphItemPlotFrame` 3, `CListBox` 3 |
<!-- /generated: table:ui_class_parents -->

Some abstract bases are real classes that never register a layout type (45 abstract bases and 5
leaf classes known to layout schemas are not registered by the game client).

## 3. Properties

Each class registers its own properties and inherits the rest. Across the 871 classes **1909 own
properties** are registered in 375 classes; the other 496 classes add none and only inherit.

- Corrected on 2026-12-29: this page and the data file listed 3243. About 1250 of those belong to a
  parent class, about 140 were names of value types (such as `SUISoundId` and `CRect`), and 50 properties were missing.
- 49 of the properties are not in published layout schemas; 30 of them belong to the two player items of the
  multiplayer loading screen. 6 properties of these schemas are not registered by this build.
- 20 base classes without a frame type register 61 further properties; the data file has them under
  `abstract_class_properties`.
- A few classes register a property again that an ancestor already has (32 in all, 23 of them in
  `CMultiplayerLoadingTandemPlayerTileListItem`).
- `readonly` means that the client refuses a value for the property in a layout file and logs an error; 913 of the 1909
  properties have it. **Corrected on 2027-01-02:** this page and the data file took "no setter function" as read-only, which
  is wrong, because the client then writes the field itself. 623 properties listed as writable are read-only, and 66 listed
  as read-only are writable, for example `CButton.Text`. Check: 542 of Blizzard's layout files set known properties 19814 times,
  never a read-only one. Published schemas agree, so the remark that they over-mark `readonly` was wrong.
- Corrected on the same day: 5 properties were missing (such as `URL` of `CLaunchURLButton`), and about 110 value types were wrong or missing.
- The class of the `PortraitTimeOfDay` type, `CPortraitTimeOfDayFrame`, is listed in schemas under a
  different name (`CPortraitTimeOfDay`).

### 3.1 Value types

All 1909 properties have a known value type; the names of 6 come from a layout schema. Their distribution:

<!-- generated: table:ui_value_types -->
| Type | Properties |
|---|---|
| Boolean | 510 |
| Uint32 | 386 |
| String | 260 |
| Identifier | 96 |
| Real32 | 91 |
| Int32 | 67 |
| Uint32Pair | 54 |
| Uint64 | 50 |
| Color | 39 |
| GameContent | 28 |
| Image | 27 |
| Text | 27 |
| 101 further types | 274 |
<!-- /generated: table:ui_value_types -->

Boolean, Uint32 and String make up about 61% of the typed properties. The tail (`Color`, `Image`, `Sound`,
`GameContent`, `DataLink.Commander`, `DescInternal:CImage`) is where the SC2Layout type system
carries domain meaning beyond primitives. The `DescInternal:*` types are child-frame slots, see
[ui-frame-type-catalog.md](ui-frame-type-catalog.md).

## 4. `descType` classes

A frame type may carry a `descType` in layout schemas. It names a secondary property set that is
attached to the type in addition to the class's own properties. 60 frame types use one of these 14
description classes:

<!-- generated: table:ui_desc_types -->
| descType | Frame types using it |
|---|---|
| `CUnitStatusLabelDesc` | 15 |
| `CUnitStatusElementDesc` | 14 |
| `CUnitStatusBarDesc` | 10 |
| `CUnitStatusBehaviorDesc` | 4 |
| `CUnitStatusNameDesc` | 3 |
| `CImageDesc` | 2 |
| `CModelFrameDesc` | 2 |
| `CPortraitFrameDesc` | 2 |
| `CUnitStatusFrameDesc` | 2 |
| `CUnitStatusValidatorAnimElementDesc` | 2 |
| `CGameResultDialogDesc` | 1 |
| `CGlueUIDesc` | 1 |
| `CSegmentedBarDesc` | 1 |
| `CUnitStatusBehaviorLabelDesc` | 1 |
<!-- /generated: table:ui_desc_types -->

Inheritance: `CUnitStatusElementDesc` is the base of all unit-status description classes
(`CUnitStatusBarDesc`, `CUnitStatusLabelDesc`, ...); `CUnitStatusBehaviorLabelDesc` chains through
`CUnitStatusBehaviorDesc` to `CUnitStatusElementDesc`; `CPortraitFrameDesc` extends `CImageDesc`.
Each class's properties are the union along its chain.

Two further description classes exist that layout schemas do not list under `descType`:
`CFrameAnimationDesc` and `CFrameStateGroupDesc`. They back the `<Animation>` and `<StateGroup>`
elements, see [ui-animation-layer.md](ui-animation-layer.md).
