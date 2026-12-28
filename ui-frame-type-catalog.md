# Frame type catalog

Scope: observed on S2C 5.0.15.96921 (`SC2.5.0.c`). Counts are for that build.

A frame **type** is the SC2Layout element name used in `<Frame type="Button">`. It sits on top of a
frame class (`CButton`, see [ui-frame-class-catalog.md](ui-frame-class-catalog.md)) and adds
**hookups**: the named child-frame slots the type declares. The whole list as JSON: [ui-frames-96921.json](data/ui-frames-96921.json).

## 1. Counts

The client registers **870 types**; with the special root type `Frame` (the base class `CFrame`,
which is not registered like the others) the total is **871**, equal to the number of classes.

<!-- generated: table:ui_type_groups -->
| Group | Types | With hookups |
|---|---|---|
| root (`Frame`) | 1 | 0 |
| game | 257 | 208 |
| secondary (Glue / frontend) | 534 | 429 |
| editor | 79 | 41 |
| total | 871 | 678 |
<!-- /generated: table:ui_type_groups -->

Published layout schemas list 874 types. The two agree closely: 7 schema types are not registered
by the game client but exist in the editor build, and 50 schema classes (45 abstract bases and 5
leaves) never register a layout type, because they are abstract.

## 2. Type name and class

- The 870 registrations carry 868 different names: `UserProfileMapStatsFrame` and
  `UserProfileMapStatsTileListItem` are each registered twice. There are no aliases and no overlap
  between groups.
- The type name is the class name without the leading `C` in all but five cases:

<!-- generated: table:ui_type_names -->
| Type name | Class |
|---|---|
| `Model` | `CModelFrame` |
| `ObjectivePanelListBox` | `CObjectiveListBox` |
| `ObjectivePanelListBoxItem` | `CObjectiveListBoxItem` |
| `Portrait` | `CPortraitFrame` |
| `PortraitTimeOfDay` | `CPortraitTimeOfDayFrame` |
<!-- /generated: table:ui_type_names -->

- The secondary group is the Glue/frontend family: `GlueUI`, `GlueButton`, `GlueClock`,
  `GlueOptionsButton`, `GlueCheckBox`, and the Battle.net, club, campaign, profile and achievement
  screens.

## 3. Hookups

A hookup is a child-frame slot: a `path` (relative name), a child `class`, and a `required` flag.
Hookups are the class's `DescInternal:*` properties. A layout fills them by declaring a child
frame with the matching name; a slot marked required must be present, otherwise the frame is
incomplete.

- Hookup ownership is per type: each type lists its own slots; inherited ones come from parent
  types.
- `required` was taken from the engine, not from published schemas. It differs from the schema on 88
  hookups. Example: for `AIGameButton` the schema marks `CooldownFinishedImage`, `ChargeLabel` and
  `CooldownLabel` required, but the engine registers them as optional.
- The child class of a hookup is known for 99.2% of the 2556 hookups from the engine; the remaining
  0.8% (21), on 19 types, use the schema value.
- 59 hookups on 36 types have no known `required` flag, because their paths are generated at
  run time from a prefix and an index (for example `StatusBar0`, `StatusBar1`, ...) or because the
  flag is computed from run-time state. For these the schema flag is shown as unverified.
