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

## 6. Node layout

Observed on 96921. A description node is about 120 bytes (0x78):

```c
struct DescNode {                   // 0x78 bytes
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uintptr_t   sibling_prev;     // tagged pointer: previous sibling in the parent's child list
    /* +0x10 */ uintptr_t   sibling_next;     // tagged pointer: next sibling in the parent's child list
    /* +0x18 */ DescNode   *parent;           // parent node (walked by $parent, $layer)
    /* +0x20 */ uintptr_t   children_head_a;  // tagged pointer: child list A (sparse)
    /* +0x28 */ uintptr_t   children_head_b;  // tagged pointer: child list B, the list holding the children (file nodes under the root)
    /* +0x30 */ void       *type_info;        // pre-resolved frame type; its first field is the interned type-name handle
    /* +0x38 */ DescNode   *base_desc;        // template inheritance chain (template= attribute)
    /* +0x40 */ uint32_t    prop_count;       // property entries set by this node itself
    /* +0x50 */ DescProp  **props;            // array of pointers to property entries
    /* +0x58 */ void       *name_signal;      // pointer to the name handle (the name string is at +0x18 of that object)
    /* +0x70 */ uint32_t    node_state;       // state flags (bit meanings not described here)
};
```

**Tagged pointers.** The low 2 bits of a list link encode its state: `0` = plain pointer, `1` = end of chain,
`2` = redirect. A plain link points 8 bytes into the target, so `node = link - 8`. Decoding the children list at
`+0x28`: `0` means no children; `(v & 3) == 0` means the first node is `v - 8`; `v & 1` ends the list; otherwise
`v = *((v & ~3) + 8)` and the test repeats. The next-sibling link is at `+0x10`.

**Name access.** A node's name is not stored inline. `+0x58` points to a handle object and the name string sits at
`+0x18` of it; a null handle means the empty name. The string uses the small-string layout shared with other engine
strings: `sso[0] >> 2` is the length, `sso[1] & 2` marks a heap buffer, data starts at `sso + 2`.

**Property entries.** `props` lists entries, each a typed value object:

```c
struct DescPropEntry {              // partial
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ void       *name_signal;  // name handle; string at +0x18 of the handle
    /* +0x10 */ uint16_t    flags;        // bit0 set, bit4 bound / reference (the binding text is kept in a side table)
    /* +0x18 */ value;                    // string types: interned handle; numeric types: stored inline
};
```

Operations shared by the value types: type id (must equal the property class's descriptor id), parse from XML
attributes, serialize, set from text (strips a shortcut prefix, then notifies the owner of the change), append text, and
apply to a frame (the typed setter with pre- and post-change notification).

A property is applied to a live frame by looking up the frame's descriptor for it (type id check, read-only flag), handling
bindings, then calling its apply-to-frame operation. Animation controllers use the same path at runtime.

The registry that indexes file nodes for the `$Name` lookup (section 4) stores 40-byte entries chained through an
intrusive list:

```c
struct FileDescRegistryEntry {      // 40 bytes
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint32_t key_hash;     // Jenkins hash of the key node
    /* +0x0C */ uint32_t _pad;
    /* +0x10 */ void    *key_node;     // the key node (reference counted)
    /* +0x18 */ void    *list_next;    // intrusive chain; bit 0 = sentinel
    /* +0x20 */ void    *file_desc;    // the file node (the value)
};
```

The registry's bucket count is a power of two (mask = count - 1); lookup is by (hash, node). The layer class that
terminates `$layer` is 584 bytes.
