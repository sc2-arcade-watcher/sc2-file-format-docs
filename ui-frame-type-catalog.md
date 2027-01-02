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
- `class` and `required` were taken from the engine for 2551 of the 2556 hookups. `required` differs from published schemas on 82.
  Example: for `AIGameButton` the schema marks `CooldownFinishedImage`, `ChargeLabel` and `CooldownLabel` required, but the
  engine registers them as optional.
- The engine of this build does not look up the other 5: four of `LoadingCoopCampaignPlayerFrame`, and `GlowImage` of `IdleButton`.
  They have the schema's class and no `required` flag.
- Corrected on 2027-01-02: 59 hookups had no `required` flag, 2 had a wrong one, and 42 had another class than in the engine.
