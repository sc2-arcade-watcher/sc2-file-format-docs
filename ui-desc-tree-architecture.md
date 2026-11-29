# SC2Layout description tree and path resolution

Scope: observed on S2C 5.0.15.96921. Other builds are expected to behave the same; not checked.

This document describes what a layout author can observe about how SC2Layout files are organised
once loaded and how the path strings used throughout layouts (`$root/...`, `$parent`, `$this`, ...)
are resolved.

## 1. Two trees

The UI keeps two parallel hierarchies:

| | Description tree | Frame tree |
|---|---|---|
| Built when | `.SC2Layout` files are parsed | a frame is constructed from a description |
| Node | lightweight description node, one per XML element | live frame object |
| Lifetime | static after parsing, lives until the session ends | created and destroyed as screens and dialogs open and close |
| Holds | declared hierarchy, property values, `template=` links, type | layout, rendering state, signals, scripting callbacks |

Several frame trees can come from one description tree: a template used N times produces N frame
subtrees from one description subtree. Every frame remembers the description it came from; a
description may have no frame yet (declared but not instantiated).

**Path tokens navigate the description tree, not the frame tree.** `$root/GameUI/WorldPanel` is
resolved through descriptions, so it works whether or not the frames exist yet.

## 2. Root and file nodes

- A single invisible root holds one **file node** per loaded `.SC2Layout` file, named after the file
  (`GameUI`, `StandardTemplates`, `StandardBattlenetTemplates`, `Editor`, ...). Roughly 350 were
  present on a running client.
- The children of a file node are the top-level `<Frame>` elements of that file; nested elements
  become children of their parent node.
- Each element's name is its `name=` attribute. Names are the path segments.

```
(root)
  |- GameUI                  (file node)
  |    |- UIContainer
  |    |    |- ConsoleUIContainer ...
  |- StandardTemplates
  |- Editor
  ...
```

Cross-file references use a full path, for example:

```xml
<ScrollBar val="$root/StandardTemplates/StandardScrollBarTemplate"/>
<BackgroundImage val="$root/Editor/EditorPanelBackground"/>
```

## 3. Template inheritance

A node can name a **base description** with `template="File/Path"`. Name lookups and property
lookups follow the chain: the node itself first, then its template, then the template's template.

- Effective properties of a node: walk the chain from the most derived node to the base; for each
  property name the first entry found wins. Example: a button that sets `Anchor` itself and inherits
  `Width`, `Height` and `DisplayType` from its template gets its own `Anchor` and the template's rest.
- A description is a shared blueprint: a template's values apply to every frame later created from
  it.
- Child lookup in default mode also searches the template chain (section 5).

## 4. Path syntax

A path is a `/`-separated list of segments. Each segment is either a **token** starting with `$`
or a plain child name. With no explicit starting node (for example a path given in a property value
or `file=`), the first segment is a file node, as in `ScreenLoginUnified/ScreenLoginUnified` or
`GameUI/GameUI/UIContainer`.

| Token | Meaning |
|---|---|
| `$this` | The current node; no movement |
| `$parent` | The parent node |
| `$root` | The next segment names a file node under the root, e.g. `$root/GameUI`. Found by a linear walk of the root's children |
| `$layer` | The nearest ancestor that is a layer (a dialog or screen-level container); see below |
| `$sibling[+N]`, `$sibling[-N]` | The Nth following or preceding sibling |
| `$Name` | Bare dollar prefix: a file node looked up by name through the file index (constant time) |
| `$ancestor[@name=X]` | Nearest ancestor whose name is `X` |
| `$ancestor[@type=X]` | Nearest ancestor whose frame type is exactly `X` |
| `$ancestor[@oftype=X]` | Nearest ancestor whose class is `X` or derives from `X` |

`$layer` is equivalent to `$ancestor[@oftype=CLayer]`. The layer class sits between the generic
control class and the dialog class in the frame hierarchy and is not usable as an XML frame type.
No shipped layout uses `$layer`; the engine uses it internally.

`$this` and `$parent` also appear in the `frame=` attribute of animation controllers (see
[ui-animation-layer.md](ui-animation-layer.md)).

### 4.1 Child lookup modes

When a plain name is resolved the engine can use one of four lookup modes. The default is the one
used by layout paths.

| Mode | Behaviour |
|---|---|
| 0 (default) | Find child by name; if absent, search the base-description (`template=`) chain |
| 1 | First child with that name in sibling order |
| 2 | Last child with that name in sibling order |
| 3 | Direct children only, no template chain |

### 4.2 Enclosing file

The resolver can also report which file node a resolved node belongs to, by walking up to the first
ancestor that is a file node. If none is found it reports `DescNotFoundWithinFileDesc`.

## 5. Practical consequences

- `$root/<File>/...` is the portable way to reference a template defined in another layout file; the
  file name is the layout file's base name.
- Two files may define the same frame name; the file node segment disambiguates them.
- Because the default lookup follows `template=`, a path can name a child that is only defined in a
  base description.
- Attaching new frames to an existing frame of another file uses
  `<Frame type="Frame" name="GameUI/UIContainer/..." file="GameUI">` with the included layout
  registered through the layout index file (`DescIndex.SC2Layout`, `<Include path="..."/>`).
