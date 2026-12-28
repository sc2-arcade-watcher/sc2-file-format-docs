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
| Classes | 307 | 180 | 252 | 88 | 24 | 11 | 8 |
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

Each class registers its own properties and inherits the rest. Across the 871 classes **3243 own
properties** are registered in 579 classes; the other 292 classes add none and only inherit.

- The client registers about 1426 more own properties than published layout schemas list. These are
  mostly internal or engine-level (for example `CDesignRect`, `CRect`, `Layer`, `SUISoundId`) and not
  meant for layout authors.
- A property's `readonly` flag means the class registered no write path. Published schemas over-mark
  `readonly`; for example `ABChoice` is read-only while `NumABChoices` and `CTileListItem::Selected`
  are writable. For child-frame ("hookup") properties the flag means "no scalar setter", not "not
  settable from XML".
- 60 schema properties on 12 classes are registered through a second per-class mechanism rather than
  the normal property list; they are real. The largest sets are on `CUserProfileLadderDivisionFrame`
  (19), `CScreenScore` (17), `CScreenUserProfile` (9), `CBattleMapFrame` (3), plus 8 classes with 1
  to 3 each.
- The class of the `PortraitTimeOfDay` type, `CPortraitTimeOfDayFrame`, is listed in schemas under a
  different name (`CPortraitTimeOfDay`).

### 3.1 Value types

3223 of the 3243 properties (99.4%) have a known value type. Their distribution:

<!-- generated: table:ui_value_types -->
| Type | Properties |
|---|---|
| Boolean | 1042 |
| Uint32 | 491 |
| String | 258 |
| Real32 | 205 |
| Uint32Pair | 114 |
| Color | 104 |
| Identifier | 95 |
| Int32 | 91 |
| Sound | 88 |
| CDesignRect | 76 |
| Uint64 | 74 |
| DescInternal:CImage | 65 |
| CRect | 42 |
| Text | 40 |
| Image | 36 |
| GameContent | 35 |
| Uint16 | 35 |
| Uint8 | 28 |
| 78 further types | 304 |
<!-- /generated: table:ui_value_types -->

Boolean, Uint32 and String make up about 55% of the typed properties. The tail (`Color`, `Image`, `Sound`,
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
