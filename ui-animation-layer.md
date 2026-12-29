# SC2Layout animations and state groups

Scope: observed on S2C 5.0.15.96921. Other builds are expected to match but were not checked.

[ui-animations-96921.json](data/ui-animations-96921.json) lists the animation classes with their parents.

`<Animation>` and `<StateGroup>` are the two SC2Layout elements that never become frames. They are
parsed into the layout's description tree (see [ui-desc-tree-architecture.md](ui-desc-tree-architecture.md))
and, when a frame is built from its description, they are applied to that frame afterwards: an
`<Animation>` becomes a set of timed controllers attached to the frame, a `<StateGroup>` becomes a
named set of states with conditions and actions.

## 1. Processing overview

1. The layout parser reads `<Animation>` / `<StateGroup>` children of a `<Frame>` and stores them in
   the description tree. The `name`, `template`, `file` and related attributes follow the same rules
   as for frames.
2. After a frame is constructed, its animation and state-group descriptions (including those
   inherited through `template=`) are applied to it.
3. At run time every UI scene ticks its animations once per frame. An animation advances each of its
   controllers by `delta * speed` milliseconds (or by the driver's output, see section 9); a
   controller moves its key cursor and writes a value into the target frame.

Layout parse errors are written to `Documents/StarCraft II/GameLogs/<timestamp> UI.txt` (message
keys such as `UI/DescError/MissingName`, `InvalidName`, `InvalidParent`, `ChildAlreadyExists`,
`TemplateNotFound`, `TemplateNotCompatible`, `TemplateIdentical`, `MissingAttribute`,
`AttributeParseError`, `UI/Error/FrameNotFound`, `UI/Error/IncorrectKeyType`,
`UI/Error/KeyTimeNotZero`). The message includes file, line, column and the offending attribute.
Check this log first when a custom layout misbehaves, but a missing `UI.txt` does not prove that
the layout is correct ([log-files.md](log-files.md#1-log-channels)).

## 2. `<Animation>`

Attributes:

| Attribute | Meaning |
|---|---|
| `name` | Animation name, unique within its frame. Used by `Animation` controllers/keys, `SetAnimationProperty` actions and Galaxy-side animation natives. |
| `template`, `file` | Standard desc-tree template and file-scoping attributes. |
| `speed` | Real; clock multiplier. Default 1. |
| `flags` | Flag list, see section 2.1. |

Child elements, in any order:

| Element | Purpose |
|---|---|
| `Event` | Binds a named UI event on a frame to an animation action (section 4). |
| `Controller` | One animated target/property (section 5). |
| `Key` | Child of `Controller`: a time-stamped value (section 6). |
| `Driver` | Replaces the clock with an input source (section 9). |

### 2.1 Enumerations

| Enum | Values (in order) |
|---|---|
| `EAnimationFlags` (bit mask) | `Log`=1, `NoEventsWhileHidden`=2, `Disabled`=4 |
| `EAnimationEndAction` | `Stop`=0, `Pause`=1, `Clamp`=2, `Loop`=3, `PingPong`=4, `Reset`=5 (a `Default` entry follows in the engine's name table) |
| `EAnimationDirection` | `Both`, `Forward`, `Reverse` |
| `EAnimationEasing` | `Auto`=0, `Linear`=1, `Slow`=2, `Fast`=3, `Smooth`=4, `Step`=5, `Slower`=6, `Faster`=7 |

`Slower` and `Faster` are accepted by the engine but are missing from published layout schemas that
list only six easing values. The `EAnimationFlags` bit order is `Log`, `NoEventsWhileHidden`,
`Disabled` (not the order some schemas list them).

The `Log` flag, together with the `debugAnimations` CVar, makes the animation write
`<anim>::<controller>::<frame>  OnActiveKeyChanged - <property>=` lines whenever a controller's active
key changes. `debugAnimationControllers`, `debugAnimationLastEvent`, `debugStateGroups` and
`debugStateGroupFrameRects` are related switches; only `debugAnimations` and `debugStateGroups`
default to off. `debugStateGroups` can be flipped at run time but is not read from `Variables.txt`;
the state transition log it is meant to produce was not observed.

## 3. Class model

The engine groups these elements into eight independent type families. Every family has a parse-side
description class and a run-time class; this document uses the layout `type=` names.

```
Controller            Key                       StateAction                 StateCondition
 |- ActorMsg           |- Animation, Bool,       |- ApplyTemplate            |- AnimationState
 |- Animation          |  Command, Cutscene,     |- CreateFromTemplate       |- Option
 |- Command            |  Event, Identifier,     |- PlaySound                |- Property
 |- Cutscene           |  Image, Sound, Text     |- SendEvent                |- StateGroup
 |- CutsceneProperty   |- Curve                  |- SetAnchor
 |- Desaturation       |   |- CurveColor         |- SetAnimationProp          Driver
 |- Enabled            |   |- CurveReal          |- SetProperty                |- Mouse
 |- Event              |       |- Property       |- SetState                   |- MousePosition
 |- Sound
 |- State
 |- Text, Texture, Tooltip, Visibility
 |- Curve (abstract)
     |- CurveColor: AdjustmentColor, Color, LayerColor
     |- CurveReal: Anchor, AnimationSpeed, Blur, Counter, CutscenePropertyReal,
        Dimension, EndAngleOffset, Fade, FontStyle (type Style), ImageRotation (type Rotation),
        Property, Skew (+ HSkew, VSkew), StartingAngle, UV (type LayerUV)
```

Controller `type=` values that differ from the class-name suffix: `LayerUV` (class suffix `UV`),
`Rotation` (`ImageRotation`), `Style` (`FontStyle`). `Curve`, `CurveReal` and `CurveColor` on the
controller side are abstract interpolation bases; the key-side `Curve*` types are separate classes.

`CStateDesc`, the type the schema gives to the `<State>` element, has no engine class of its own; a
`<State>` is a generic node holding `When` and `Action` children.

## 4. `<Event>`

An `Event` ties a UI event name (for example `OnShown`, `OnMouseDown`, `OnClick`, or a custom name
fired by a `SendEvent` action, a `Event` controller or Galaxy) to an action on this animation. The
target frame is given by the `frame` attribute (a desc path, default the owner; an unresolved path
reports `UI/Error/FrameNotFound`).

`EAnimationEventAction`:

| Value | Action | Value | Action |
|---|---|---|---|
| 0 | Play | 6 | TogglePause |
| 1 | Stop | 7 | DirectionForward |
| 2 | Pause | 8 | DirectionReverse |
| 3 | ToggleDirection | 9 | Restart |
| 4 | RefreshBaseValue | 10 | Breakpoint |
| 5 | Reset | | |

## 5. `<Controller>`

A controller animates one thing on one frame. Its `<Key>` children give the values over time.

Attribute vocabulary of the engine (22 names, flat across all controller types): `name`, `type`,
`end`, `relative`, `side`, `layer`, `style1`, `style2`, `unclip`, `frame`, `animation`, `sidelock`,
`dimension`, `percentage`, `relativeFrame`, `pos`, `property`, `stateGroup`, `color`, `index`,
`curve`, `forceSet`. Only some apply to each controller type; layout schemas list per-type subsets.

| Attribute | Meaning |
|---|---|
| `type` | Controller type, section 5.1 |
| `name` | Controller name (used in log output) |
| `frame` | Desc path of the frame the controller drives. Default `$this`. It is a path, not a name; `$parent/...` and `$this/...` forms are common. |
| `end` | `EAnimationEndAction` applied when the last key is reached; when omitted the schema default applies |

Behavioural facts:

- Every controller has a key list; the first key must have time 0, otherwise `UI/Error/KeyTimeNotZero`.
- Writes only take effect while the target frame exists and is enabled.
- A controller is "active" while its animation plays; only animations whose playing state is set tick,
  and each controller additionally has its own active flag. Both must be on for values to change.
- A key added with a time of 0 or less after the first key is treated as relative to the previous key
  (the `timeinc` semantics).

### 5.1 Controller types

Two execution models:

- **Continuous**: a new interpolated value is written on every tick while active. These are the
  `Curve*` controllers (numbers and colours).
- **Discrete**: the work is done once when the playhead crosses a key. These carry values that
  cannot be blended (text, textures, booleans, sounds, messages).

| `type=` | Model | Effect |
|---|---|---|
| `Fade` | continuous | Writes frame opacity (0-255 scale, not 0-1) |
| `Color` | continuous | Writes ARGB colour |
| `AdjustmentColor` | continuous | Colour-adjustment matrix on an image or label |
| `LayerColor` | continuous | Per-layer colour of an image |
| `Blur` | continuous | Blur amount |
| `Desaturation` | continuous | Desaturation amount |
| `Dimension` | continuous | `Width` / `Height` |
| `Anchor` | continuous | Anchor offsets; invalidates layout |
| `Skew`, `HSkew`, `VSkew` | continuous | Horizontal / vertical skew |
| `LayerUV` | continuous | UV offset/scale of an image layer per `index` |
| `Rotation` | continuous | Normalised image rotation |
| `StartingAngle` | continuous | Start angle of an arc/radial image |
| `EndAngleOffset` | continuous | Sweep (radians) of an arc/radial image |
| `Style` | continuous | Font style components (Bold, Italic, shadow colour, ...) |
| `Property` | continuous | Any frame property by name (`property=`), through the normal property setter |
| `Counter` | continuous | Ratio signal to a counter actor |
| `AnimationSpeed` | continuous | Writes `speed` of another animation |
| `CutscenePropertyReal` | continuous | Real property message to a cutscene |
| `Text` | discrete | Sets label text from the key's string |
| `Texture` | discrete | Sets an image texture |
| `Visibility` | discrete | Shows/hides the frame |
| `Enabled` | discrete | Enables/disables the frame |
| `State` | discrete | Sets an animation state on the frame (state-group system); logs old and new state when logging is on |
| `Tooltip` | discrete | Sets tooltip text |
| `Sound` | discrete | Plays a sound |
| `Event` | discrete | Fires a named UI event |
| `Animation` | discrete | Controls another animation (play/pause/stop and so on) |
| `ActorMsg` | discrete | Resolves an actor path and queues an actor message |
| `Cutscene`, `CutsceneProperty` | discrete | Cutscene control / property messages |
| `Command` | discrete | Does nothing, see section 8 |

Seven controllers reach outside the frame system: `ActorMsg` and `Counter` (3D actors), `Cutscene*`
(cutscenes), `Sound`, `Animation`/`AnimationSpeed` (other animations, so animations can compose and
sequence without script), `State` (state groups) and `Property` (the generic property system). The
effects of rarely used controllers were not all independently re-checked.

## 6. `<Key>`

Attribute vocabulary (12 names): `Key`, `type`, `time`, `timeinc`, `value`, `in`, `out`, `inout`,
`sound`, `image`, `text`, `direction`. The payload attribute depends on the key type (`value`,
`sound`, `image`, `text`, `command`, ...).

- `time` is written in **seconds**; the runtime stores integer milliseconds (`time="2.0"` becomes
  2000). `timeinc` gives the time relative to the previous key.
- `in`, `out`, `inout` give the easing in and out of the key (`EAnimationEasing`, section 2.1).
- `direction` restricts the key to a playback direction (`EAnimationDirection`).
- Key types: `Animation`, `Bool`, `Command`, `Cutscene`, `Event`, `Identifier`, `Image`, `Sound`,
  `Text`, plus the curve keys `Curve`, `CurveColor`, `CurveReal`, `Property`. A controller rejects a
  key of the wrong type: the key is dropped and `UI/Error/IncorrectKeyType` is logged.
- The first key of a controller must be at time 0.

### 6.1 Interpolation

Curve controllers convert authored keys to baked segments with float times, a value and two tangent
handles per end. The interpolator uses three modes, and both end keys of a segment must agree on the
mode:

- **step / hold**: the value of one endpoint is emitted;
- **linear**: `s = (t - A.time) / (B.time - A.time)`, `value = A.value + (B.value - A.value) * s`;
- **cubic Bezier**: `value = A.value*u^3 + 3*A.out_y*u^2*s + 3*B.in_y*u*s^2 + B.value*s^3`, `u = 1 - s`.

For Bezier segments the time axis is itself a cubic, so the parameter is found by numerically
inverting `x(t) = t_query` (bisection / false position, at most 50 iterations, tolerance 1e-7), the
same technique as CSS `cubic-bezier` and Blender F-curves. Time-axis coefficients:

```
c1 = 3*(A.out_x - A.time)
c2 = 3*(B.in_x - A.out_x) - c1
c3 = (B.time - A.time) - c1 - c2
```

If the inversion overshoots (`t > 1`) the derivative quadratic is solved; if no root lies in `[0, 1]`
the result is 0.0 and marked invalid.

The authored easing names collapse into these modes when the baked curve is built: `Linear` and
`Step` keep their own modes, `Slow` / `Fast` / `Smooth` / `Slower` / `Faster` become Bezier segments
whose handles encode the shape, and `Auto` is computed from the neighbouring keys. The exact
authored-to-baked table was not extracted; treat this mapping as unconfirmed.

With `end="Loop"` the baked cache gains wrap-around segments (six authored keys produced eight baked
points in an observed Fade controller).

## 7. State groups

```xml
<StateGroup name="..." DefaultState="..." log="...">
  <State name="...">
    <When type="Property|AnimationState|StateGroup|Option" .../>
    <Action type="SetState|SetProperty|SetAnimationProp|SetAnchor|SendEvent|PlaySound|ApplyTemplate|CreateFromTemplate" .../>
  </State>
</StateGroup>
```

A state group holds a default state, a current state and a list of states. Each state has a list of
conditions (`When`) and actions (`Action`). Handles are interned names compared by identity.

### 7.1 Evaluation

- Entering a state executes its actions in order; leaving a state reverts them.
- A group without any `When` conditions is switched explicitly (a `SetState` action, a `State`
  controller, or Galaxy). The target state must exist.
- A group with `When` conditions chooses its own state by re-evaluation: the first state whose
  conditions are all true wins, otherwise the default state. An empty condition list evaluates to
  false. Explicit switching of such a group is refused (`UI/Error/StateAction/CannotAlterStateGroupWithConditions`).
- A group without conditions that is re-evaluated stays in its current state, else falls back to the
  default. A missing default reports `UI/DescError/InvalidDefaultState`.
- Switching sets current = new, leaves the old state, enters the new one and signals the frame.

### 7.2 Conditions

All conditions of a state must hold. Comparison operators: `==`, `!=`, `>`, `>=`, `<`, `<=`
(codes 0..5).

| `When type=` | Compares |
|---|---|
| `Property` | A property of a frame (frame path, operator, property, value) |
| `AnimationState` | The animation state of a frame (key, value) |
| `StateGroup` | The current state of another state group on a frame (group, state) |
| `Option` | An option variable against a value |

### 7.3 Actions

Every action has a target frame path (resolved relative to the owner).

| `Action type=` | Effect |
|---|---|
| `SetState` | Switch a state group on the frame to a state (optionally forced) |
| `SendEvent` | Fire a named animation event on the frame |
| `SetAnimationProp` | Enable or disable a named animation on the frame (`animation`, `enabled`); disabling sets the `Disabled` flag |
| `SetAnchor` | Set one anchor (side, relative path, pos, offset) |
| `SetProperty` | Re-apply a frame property |
| `PlaySound` | Play a sound |
| `ApplyTemplate` | Apply a template (desc path) to the frame |
| `CreateFromTemplate` | Create a child from a template (desc path) |

Observed quirk: a cloned `SetAnimationProp` action description loses its animation name (the clone
step copies `enabled` but not the name), so the action then disables nothing. It was seen on a map
layout; which clone path a layout goes through is inferred. No shipped layout uses this action.

## 8. The `Command` controller and key

`<Controller type="Command">` with `<Key type="Command" command="..."/>` parses (the `command`
attribute is required), is stored and round-trips through the editor, but nothing consumes it: the
controller has no per-tick or key-change behaviour, and the key's text is never copied into the
run-time key. No shipped layout uses it. Treat it as unfinished and do not rely on it.

## 9. `<Driver>`

A driver replaces the clock: the animation's delta comes from the driver (for example mouse motion)
instead of `frame delta * speed`. Types: `Mouse` (attribute `axis`, values `X` or `Y` only) and
`MousePosition`. An invalid `axis` value is rejected with a logged `AttributeParseError`. The driver
element parses and its animation is created, but no active driver was observed at run time on a test
map, so its behaviour is not established.

## 10. Frame property and Galaxy boundary

- Many controllers do not write a field directly; they push a named signal (for example `Alpha`,
  `Color`, `Width`, `Height`) to the target frame, which applies it through its normal property
  system.
- The Galaxy `DialogControlSendAnimationEvent` native fires the event on the control's frame through
  the same engine call as the `SendEvent` state action, so it is not a separate event system.
  `SetAnimationTime`, `SetAnimationSpeed` and `AdvanceAnimation` were not traced to `<Animation>`
  controllers.
- `DialogControlSetAnimationState` stores the state per player (as `name<state`) and applies it for
  the local player. `DialogControlSendAnimationEvent` fires the event only when the local player is
  in the target player group; the event is transient and not stored.

## 11. Authoring tips from observation

- Put `<Animation>`/`<StateGroup>` in a frame whose layout attaches to existing frames with
  `<Frame type="Frame" name="GameUI/UIContainer/..." file="GameUI">`; a loose directory map works
  without packing.
- An animation whose scene stops ticking (a hidden or parked scene) stays frozen with its clock
  unchanged.
- Fade values are on a 0-255 scale.

## 12. Runtime object layouts

Observed on 96921. Offsets are byte offsets in the live objects; sizes were confirmed on a running client. Padding fields
are named after their offset.

### 12.1 Controller

```c
struct CFrameController                 // 0x60
{
  /* +0x00 */ (object header, 8 bytes)
  /* +0x08 */ char _pad_08[8];
  /* +0x10 */ void *name_slot;        // interned controller name (string at +0x18 of the handle); reference counted
  /* +0x18 */ void *owner_anim;       // the owning CFrameAnimation; its flags are at owner+96
  /* +0x20 */ char _pad_20[8];
  /* +0x28 */ void *target_frame;     // resolved target frame
  /* +0x30 */ void *frame_ref_slot;   // interned 'frame' attribute: a PATH, not a name
  /* +0x38 */ int current_time_ms;
  /* +0x3C */ EAnimationEndAction end_action;
  /* +0x40 */ unsigned int key_count;
  /* +0x44 */ char _pad_44[4];
  /* +0x48 */ unsigned int key_capacity;
  /* +0x4C */ int keys_owned;         // < 0 => the array is owned and freed with the controller
  /* +0x50 */ void **keys;            // key pointers, key_count of them
  /* +0x58 */ unsigned int state_flags;   // bit0 active/playing, bit1 direction (set = forward)
  /* +0x5C */ int active_key_index;   // -1 = before the first key
};

struct CFrameControllerCurve            // 0x88
{
  /* +0x00 */ CFrameController base;
  /* +0x60 */ unsigned int cache_flags;   // bit0 = baked curve cache dirty
  /* +0x64 */ char _pad_64[4];
  /* +0x68 */ unsigned int cache_count;
  /* +0x6C */ char _pad_6C[0xC];
  /* +0x78 */ CFrameCurveKey **cache_points;
  /* +0x80 */ char _pad_80[8];
};
```

- `+0x30` is the `frame` attribute (a path), not the controller `name`; the name handle is at `+0x10`.
- `end_action` at `+0x3C` holds the `EAnimationEndAction` values of section 2.1 (`end_action - 3 <= 1` selects the
  Loop and PingPong behaviour in the curve code).
- The curve cache belongs to the Curve controller, not the base. Two arrays exist: `keys` holds the raw `<Key>` objects
  (integer millisecond times), `cache_points` the baked curve records of section 12.2. The cache is rebuilt from the
  keys whenever `cache_flags` bit0 is set, which clears the bit; an idle controller sits at `cache_flags = 1`,
  `cache_count = 0`, `cache_points = NULL` (dirty, not yet baked).

### 12.2 Keys and baked curve records

Every runtime key of any type carries its time (integer milliseconds) at `key+0x08` and its payload at `key+0x10`
(`CFrameKeyCurveReal`: an f32 at `+0x18`; `CFrameKeyBool`: a u8 at `+0x10`; `CFrameKeyText`: a string at `+0x10`;
image and sound keys: a handle at `+0x10`). The baked form the interpolator consumes:

```c
struct CFrameCurveKey            // 32 bytes
{
  /* +0x00 */ int easing_in;     // runtime code: 3 = Linear, 5 = Bezier, 6 = Step
  /* +0x04 */ int easing_out;
  /* +0x08 */ float in_ctrl_x;   // incoming tangent handle, time axis
  /* +0x0C */ float in_ctrl_y;   // incoming tangent handle, value axis
  /* +0x10 */ float out_ctrl_x;  // outgoing tangent handle, time axis
  /* +0x14 */ float out_ctrl_y;  // outgoing tangent handle, value axis
  /* +0x18 */ float time;
  /* +0x1C */ float value;
};
struct CFrameCurveSample { float time; float value; };
```

### 12.3 Animation, events, controllers

A frame keeps its animations in a list: head at `frame+0x100`, tail at `frame+0x108`. In each animation `+0x00` is the
next and `+0x08` the previous link (tagged: bit 0 = end of list, a link to the list head carries bit 0; bit 1 = a
transient iterator node, skipped).

```c
struct CFrameAnimation                 // 104 bytes, no object header: +0x00 / +0x08 are list links
{
  /* +0x00 */ int64_t next, prev;      // the frame's animation list
  /* +0x10 */ void *name_slot;         // interned <Animation name> (string at +0x18 of the handle)
  /* +0x18 */ void *owner_frame;
  /* +0x20 */ void *controller_list;   // tail of the controller list (intrusive, tagged)
  /* +0x28 */ void *event_list;        // tail of the event list
  /* +0x30 */ void *driver;            // NULL => clock-driven
  /* +0x50 */ void *last_event_slot;   // last fired event
  /* +0x58 */ int   elapsed_ms;
  /* +0x5C */ float speed;             // the 'speed' attribute
  /* +0x60 */ unsigned int state_flags;// low bits EAnimationFlags (1 Log, 2 NoEventsWhileHidden, 4 Disabled);
                                       // bit29 configured, bit30 PLAYING, bit31 dispatching
};
```

Ticking: while bit30 of `state_flags` is set, the animation advances each controller by `dt`, where `dt` comes from
the driver if there is one and is `frame delta * speed` otherwise, then adds `dt` to `elapsed_ms`. **Two gates must both
be open:** the animation's bit30 and each controller's `state_flags` bit0; opening only the animation gate leaves every
controller frozen. Animations tick per UI scene: a scene that stops updating leaves its animations frozen with the gate
still open.

Lists are circular from the tail: a controller's list node is at controller `+0x08`, an event's at record `+0x08`; bit 0
of the last `next` marks the end. The event record:

```c
struct CFrameAnimationEvent            // 48 bytes
{
  /* +0x10 */ void *name_slot;         // event name (OnShown, OnMouseDown, OnClick, custom ...)
  /* +0x18 */ void *owner_animation;
  /* +0x20 */ void *target_frame;      // the 'frame=' target
  /* +0x28 */ int   action;            // EAnimationEventAction (section 4)
  /* +0x2C */ unsigned int flags;      // bit0 = input-class event
};
```

A driver is attached with `animation+0x30 = driver` and
`driver+0x08 = animation`.

### 12.4 State groups

```c
struct CFrameStateGroup                // 112 bytes, a node of the list at frame+0x118
{
  /* +0x20 */ void *owner_frame;
  /* +0x30 */ void *name_handle;
  /* +0x38 */ void *default_state;     // state handle
  /* +0x40 */ void *current_state;     // state handle
  /* +0x48 */ void *state_list;        // tail of the state list (node = state +8)
  /* +0x68 */ unsigned int flags;      // 1 initialised, 2 switching, 4 has 'When' conditions, 8 'log'
};

struct CFrameState                     // 56 bytes
{
  /* +0x10 */ void *owner_group;
  /* +0x18 */ void *name_handle;
  /* +0x20 */ unsigned int entered;    // bit0 entered
  /* +0x28 */ void *action_list;       // tail of the action list (node = object +8)
  /* +0x30 */ void *condition_list;    // tail of the condition list (node = object +8)
};
```

Handles compare by pointer; the text is the string at `+0x18` of the handle. Conditions and actions live on the state at
run time.

Condition objects (base 0x28 bytes; each has a boolean evaluate function). The operator at `+0x20` is 0 `==`, 1 `!=`,
2 `>`, 3 `>=`, 4 `<`, 5 `<=`.

| Condition | Size | Fields |
|---|---|---|
| Property | 0x78 | `+0x18` frame path, `+0x20` operator, `+0x28` property key, `+0x60` frame, `+0x70` value |
| AnimationState | 0x50 | `+0x30` frame, `+0x40` key handle, `+0x48` value handle |
| StateGroup | 0x50 | `+0x30` frame, `+0x40` group handle, `+0x48` state handle |
| Option | | `+0x28` option variable, `+0x30` compare value |

Action objects (base 0x30 bytes; common fields `+0x10` frame path, `+0x20` resolved frame, `+0x28` flags; each has an
execute function):

| Action | Size | Fields |
|---|---|---|
| SetState | 0x48 | `+0x30` group, `+0x38` state, `+0x40` force |
| SendEvent | 0x38 | `+0x30` event |
| SetAnimationProp | 0x40 | `+0x30` animation name, `+0x38` enable byte (0 sets `Disabled`, flags bit 2, on the named animation; else clears it); defaults name null, enable 1 |
| SetAnchor | 0x48 | `+0x30` side, `+0x38` relative path, `+0x40` position, `+0x44` offset |
| SetProperty | | `+0x30` property id (unverified) |
| PlaySound | | `+0x30` sound |
| ApplyTemplate, CreateFromTemplate | 0x38 | `+0x30` desc path |

Entering a state runs its actions, leaving reverts them; a state's conditions hold when all of them are true (an empty
list is false).
