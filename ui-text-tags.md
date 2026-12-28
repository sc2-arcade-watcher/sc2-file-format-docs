# SC2 Inline Text Tags (rich-text markup)

Observed on S2C `SC2.5.0.c` 5.0.15.96921. Behaviour tables marked "measured" were produced by feeding test strings
through the client's own markup evaluator (live client, 2026-08-31).

[ui-text-tags-96921.json](data/ui-text-tags-96921.json) holds the tags, data reference words, style flags and the measured examples.

The markup layer turns a tagged string (`GameStrings.txt` values, UI text properties, chat) into styled, laid-out
text: `<c val="ff0000">red</c>`, `<n/>`, `<s val="StandardTemplate">`, `<img path="..."/>`, `<d ref="..."/>`,
`<k val="..."/>`, `<lang rule="plural">`.

Related: [ui-frame-class-catalog.md](ui-frame-class-catalog.md) (the Label frame that consumes this markup).

---

## 1. Processing model

A single scanner reads the string one character at a time and reports tag events (open, close, self-close) and text
to a consumer. The consumer decides what a tag means, so the same grammar serves several uses:

| Use | Effect |
|---|---|
| Label / text-block layout | Tags style and lay out the text; the Label `Options` flags select which tags are stripped or ignored (section 4) |
| Plain-text conversion | Tags are dropped, text content is kept; `<d/>` is evaluated or dropped on request |
| HTML export | Tags map to HTML (`<br>`, `<font color=...>`, `<u>`, `<a href=...>`, `<img src=...>`); entities are escaped |

Text outside tags is emitted as-is. `\n` and `\r\n` become newline events. Bare `<` / `>` that do not form a valid tag
(`A < B`, `A<>B`) are literal text. `%Token%` and a literal `%` pass through untouched.

The markup is also **bidirectional**: UI and gameplay code build tagged strings (colour spans, no-wrap spans, `<d/>`
references, `<img/>` icons, repeated `<n/>` and `<sp/>`) and hand them to the same scanner, so every emitted string is
valid input.

---

## 2. Tag vocabulary

18 tags. Matching is **case-insensitive** for tag names and attribute names (the shipped corpus contains 339 `<IMG `
and 24 `<C ` spellings).

| Tag | Forms | Purpose |
|---|---|---|
| `s` | open/close | Apply a named font style (`val`) |
| `a` | open/close | Hyperlink (`name`, `href`) |
| `n` | any | Newline |
| `c` | open/close | Colour (`val`), solid or gradient |
| `d` | self-close | Data reference, evaluated at display time (section 9) |
| `ul` | open/close | List container |
| `li` | open / self-close / close | List item |
| `img` | self-close | Inline image |
| `h` | open/close/self-close | Header-style span |
| `w` | open/close | No-wrap span |
| `k` | self-close | Key/hotkey display |
| `u` | open/close | Underline (not in public documentation) |
| `sp` | self-close | Spaces (`count`) |
| `ignore` | open/close | Suppress tag processing for a region |
| `up` | open/close/self-close | Uppercase span (not in public documentation) |
| `info` | self-close | Info reference (`id`, `types`; not in public documentation) |
| `param` | open/close/self-close | Parameter (`name`, `val`, `display`; not in public documentation) |
| `lang` | open/close | Language-dependent word selection (section 5.2) |

`u`, `up`, `info` and `param` are accepted by the scanner: measured, `A<u>B</u>C`, `A<up>B</up>C`, `A<up/>B` and
`A<info id="X" types="Y"/>B` all parse as recognised tags. Their rendering semantics beyond `u` = underline (the HTML
export maps `<u>` to `<u>`) were not determined.

Unlike XML, a stray closing tag is a valid event: `A</n>B` and `A</sp>B` both parse and print `AB`, not literal text.
An unknown tag name is **emitted verbatim**, byte for byte (`A<None>B</None>C` stays unchanged).

---

## 3. Tag syntax

```
tag        := "<" name { ws attr } [ "/" ] ">"  |  "</" name ">"
attr       := attrname "=" '"' value '"'
name       := NameStartChar { NameChar }          (XML NameStartChar/NameChar sets)
```

- Name start characters are letters, `_` and `:`; name characters add digits, `.` and `-`.
- **Attribute values must be double-quoted.** `<c val=ff0000>` (unquoted) and `<c val='ff0000'>` (single-quoted)
  are not parsed as a tag: the open tag is emitted as raw text. Single quotes are only meaningful inside a nested
  `[d .../]` reference (section 8).
- Whitespace around `=` is tolerated: `<d ref= "Unit,Marine,Name"/>` parses the same as the well-formed form.
- At most **16 attributes** per tag. A tag with more than 16 attributes is emitted as raw text in full.
- Malformed tags are emitted verbatim rather than dropped: a missing `>` (`A<c val="ff0000"B`) and an unterminated
  quote (`A<c val="ff0000>B`) both pass through as literal text.
- Unclosed spans are absorbed to the end of the string: `A<c val="ff0000">B` yields plain `AB`; an unclosed
  `<ignore>` is likewise harmless.
- Nested spans work: `<c ...>R<c ...>G</c>R2</c>` gives `RGR2` as text.

The scanner is a 12-state machine, one character per step:

| # | State | Transitions |
|:--:|---|---|
| 0 | `TMPS_Text` | `<` -> 3 (if parsing enabled), `&` -> 1, `\n` / `\r` -> emit newline |
| 1 | `TMPS_Entity` | scan to `;`, match the entity table; `&#NNN;` numeric form; no match -> literal |
| 2 | `TMPS_SkipToGt` | malformed-tag recovery: swallow to `>` |
| 3 | `TMPS_AfterLt` | `/` -> 7, `>` -> emit, NameStartChar -> 5 |
| 4 | `TMPS_InTag` | `/` -> 6, `>` -> lookup and dispatch, NameStartChar -> 8, whitespace stays |
| 5 | `TMPS_TagName` | NameChar continues; `>` -> dispatch(Open); `/` -> 6; whitespace -> 4 |
| 6 | `TMPS_SelfClose` | expect `>` -> dispatch(SelfClose) |
| 7 | `TMPS_CloseTagName` | `</name` then `>` -> dispatch(Close) |
| 8 | `TMPS_AttrName` | `=` -> 10, whitespace -> 9 |
| 9 | `TMPS_ExpectEquals` | `=` -> 10 |
| 10 | `TMPS_ExpectQuote` | `"` -> 11 (only `"`) |
| 11 | `TMPS_AttrValue` | closing `"` ends the value; a `'` inside sets the nested-reference flag |

The attribute buffer holds 16 `TextTagAttr` entries (section 12); exceeding it fails the tag. The name character
classes are the standard XML `NameStartChar` / `NameChar` sets (`[az][AZ]_:` and `[az][AZ][09].-_:`) plus XML whitespace.

### 3.1 XML entities

Five named entities decode: `&amp;` `&` , `&apos;` `'`, `&gt;` `>`, `&lt;` `<`, `&quot;` `"`. Numeric references use the
decimal form `&#NNN;` with a value below `0x10000` (UTF-8 encoded on output). An unknown entity (`&bogus;`) is
preserved literally, entire.

Measured: `A&amp;B&lt;C&gt;D&quot;E&apos;F` gives `A&B<C>D"E'F`; `A&#65;&#66;B` gives `AABB`.

---

## 4. Strip / ignore filter and Label `Options`

Each tag can independently be **stripped** (dropped with no output) or **ignored** (its raw source text is emitted
verbatim). Both are controlled by a 64-bit mask:

| Bits | Meaning |
|---|---|
| 0..16 | Strip bit per tag |
| 20..36 | Ignore bit per tag, same tag order shifted by 20 |

Per-tag bit order in each field (bit 0 first): `c`, `n`, `w`, `u`, `a`, `ul`+`li` (one shared bit), `h`, `img`, `s`,
`ignore`, `d`, `info`, `sp`, `k`, `up`, `param`, `lang`. Strip-all is `0x1FFFF`; ignore-all is `0x1FFFF00000`.

<!-- generated: enum:ETextMarkupFilter -->
```c
enum ETextMarkupFilter : uint64_t {
    TMF_Strip_c = 1,
    TMF_Strip_n = 2,
    TMF_Strip_w = 4,
    TMF_Strip_u = 8,
    TMF_Strip_a = 0x10,
    TMF_Strip_ul_li = 0x20,
    TMF_Strip_h = 0x40,
    TMF_Strip_img = 0x80,
    TMF_Strip_s = 0x100,
    TMF_Strip_ignore = 0x200,
    TMF_Strip_d = 0x400,
    TMF_Strip_info = 0x800,
    TMF_Strip_sp = 0x1000,
    TMF_Strip_k = 0x2000,
    TMF_Strip_up = 0x4000,
    TMF_Strip_param = 0x8000,
    TMF_Strip_lang = 0x10000,
    TMF_STRIP_ALL_MASK = 0x1ffff,
    TMF_Ignore_c = 0x100000,
    TMF_Ignore_n = 0x200000,
    TMF_Ignore_w = 0x400000,
    TMF_Ignore_u = 0x800000,
    TMF_Ignore_a = 0x1000000,
    TMF_Ignore_ul_li = 0x2000000,
    TMF_Ignore_h = 0x4000000,
    TMF_Ignore_img = 0x8000000,
    TMF_Ignore_s = 0x10000000,
    TMF_Ignore_ignore = 0x20000000,
    TMF_Ignore_d = 0x40000000,
    TMF_Ignore_info = 0x80000000,
    TMF_Ignore_sp = 0x100000000,
    TMF_Ignore_k = 0x200000000,
    TMF_Ignore_up = 0x400000000,
    TMF_Ignore_param = 0x800000000,
    TMF_Ignore_lang = 0x1000000000,
    TMF_IGNORE_ALL_MASK = 0x1ffff00000,
};
```
<!-- /generated: enum:ETextMarkupFilter -->

Precedence for a tag: ignored -> raw text; else stripped -> nothing; else it is processed normally. Tag parsing is
switched off entirely only when **every** ignore bit is set.

### 4.1 SC2Layout Label `Options`

The SC2Layout `Label` `Options` attribute is this same mask, passed unchanged to the scanner. Defaults: `Ellipsis`.

| Option value | Bit |
|---|---|
| `StripColor` | `0x1` |
| ... one strip bit per tag in the order above ... | |
| `StripUppercase` | `0x4000` |
| `StripFormatTags` (aggregate: every strip bit, including `param` and `lang`, which have no own option) | `0x1FFFF` |
| `StripEntities` | `0x20000` (bit 17) |
| `IgnoreColor` | `0x100000` |
| ... one ignore bit per tag ... | |
| `IgnoreUppercase` | `0x400000000` |
| `IgnoreFormatTags` (aggregate: disables tag parsing) | `0x1FFFF00000` |
| `IgnoreEntities` | `0x2000000000` (bit 37) |
| `Ellipsis` | `0x10000000000` |
| `NoWrapping` | `0x20000000000` |
| `TooltipIfTruncated` | `0x40000000000` |
| `NewLineIfTruncated` | `0x80000000000` |
| `ScaleToPreventTruncation` | `0x100000000000` |

Layout bits (40..44): `ScaleToPreventTruncation` retries layout with a `<style>_Truncation_<N>` style, stepping
down to font height 12; `TooltipIfTruncated` turns the label text into its tooltip when truncated. The
effect of `StripEntities` / `IgnoreEntities` was not determined.

A text block also forces `StripColor` in some configurations; the plain-text conversion path strips every tag except
`<d/>` (mask `0x1FBFF`, plus the `d` bit when data references should be stripped too).

---

## 5. Per-tag attributes and semantics

| Tag | Attributes |
|---|---|
| `s` | `val`, `validator` |
| `c` | `val`, `validator` |
| `a` | `name`, `href` |
| `img` | `path`, `width`, `height`, `color`, `texcoords`, `alignment`, `texsheet`, `texanim` |
| `k` | `val`, `count`, `pre`, `post`, `abbreviate` |
| `sp` | `count` |
| `info` | `id`, `types` |
| `param` | `name`, `val`, `display` |
| `ul` / `li` | `path`, `width`, `height`, `color`, `texcoords`, `alignment`, `indent`, `gap`, `text` |
| `lang` | `val`, `rule`, `case`, `word` |
| `ignore` | `all`, plus any attribute whose name is a tag name |
| `d` | see section 9 |

### 5.1 Behaviour per tag

- **`<c val>`**: colour is a gradient of two packed RGBA colours (matching the `.SC2Style` "Gradient Color" form).
  Both alpha values are forced opaque. A value starting with `#` is a named constant (section 6).
- **`<s val>`**: names a font style from the `.SC2Style` files; see section 7. Unknown style names fall back to
  the default style and parsing continues.
- **`validator=`** (on `<s>` and `<c>`): a condition evaluated by the running game (for example `OnCreep`). If the
  condition is not available (no game session), the validator **fails**. A leading `!` negates it; the expression is
  trimmed of whitespace first. A failing validator suppresses the span. Validators nest up to 32 levels.
- **`<img>`**: `texsheet="cols,rows,idx"` with `texanim="count,duration"` animates through a sprite sheet using the
  elapsed real time.
- **`<k>`**: `pre` defaults to the localized opening-parenthesis string and `post` to `")"`.
- **`<n/>`**: a newline. A writer that needs several newlines emits `<n/>` repeated.
- **`<sp count="N"/>`**: N spaces; writers repeat `<sp/>` as needed.
- **`<w>`**: keeps its content together (no wrap); text content is retained when stripped.
- **`<a name="..." href="...">`**: link text is retained when stripped.
- **`<h/>`**: accepted as self-close, text unaffected.
- **`<ul>` / `<li>`**: `<li/>` as a self-closing item is accepted as an opener; both items' text is retained
  (`X<ul ...><li/>one<li/>two</ul>Y` gives `XonetwoY`).
- **`<ignore>`**: with no attributes, ignores every tag **except** `ignore` itself, so `</ignore>` still ends the
  region. With attributes, `all=` sets the default and each tag-name attribute overrides it; values are `ignore`,
  `strip` or `parse`. A self-closing `<ignore/>` ends ignore mode.

### 5.2 `<lang>`

`<lang rule="...">` chooses a word form by language rule. Rule values: `declension`, `jongsung`, `plural`,
`possessive`, `preposition`, `gender`. Only `plural` is publicly documented. `jongsung` selects Korean
final-consonant particles; the rest are Slavic-family inflection rules.

When tags are stripped, `3 <lang rule="plural">PLAYER,PLAYERS</lang>` keeps the raw pair: `3 PLAYER,PLAYERS`.

---

## 6. `#Constant` substitution

If an attribute value starts with `#`, it is looked up in the active style's constant table and replaced with the
constant's value. This is how `<c val="#ColorGold">` resolves against `.SC2Style` `<Constant>` entries; keys include
the leading `#`. Plain-text and HTML conversions do not resolve constants (they have none loaded).

## 7. Font style lookup

`<s val="Name">` resolves `Name` as follows:

1. An empty name gives no style.
2. A name beginning with `@` is an indirection: one `@` is removed per level and the remainder is resolved through a
   style-name hook (the corpus uses `@Name`, `@@Name`, `@@@Name`; each `@` peels one level).
3. Otherwise the name is looked up in the loaded `.SC2Style` font styles.

A miss shows an error dialog with the text `UI/TextError/InlineStyleNotFound` plus the offending style name, then the
default style is used and **parsing continues**. (7 style names in the shipped corpus resolve to no `<Style>` entry.)

### 7.1 `.SC2Style` `styleflags`

`styleflags="A|B|!C"` parses to a 16-bit mask: split on `|` or space, then match each name. A leading `!` negates the
flag, which lets a style drop a flag inherited through `template=` (for example `"!Shadow|Glow|Uppercase|Bold"`).

| Flag | Value | Flag | Value |
|---|---|---|---|
| `Shadow` | `0x0001` | `HintingAuto` | `0x0400` |
| `Glow` | `0x0002` | (unused) | `0x0800` |
| `InlineJustification` | `0x0004` | `HintStyleNormal` | `0x1000` |
| `Uppercase` | `0x0008` | `HintStyleLight` | `0x2000` |
| `TightGradient` | `0x0010` | `HintStyleLCD` | `0x4000` |
| `Outline` | `0x0020` | `HintStyleLCDVertical` | `0x8000` |
| `Bold` | `0x0040` | `HintingOff` | `0x0100` |
| `Italic` | `0x0080` | `HintingNative` | `0x0200` |

<!-- generated: enum:EStyleFlags -->
```c
enum EStyleFlags : uint16_t {
    StyleFlag_Shadow = 1,
    StyleFlag_Glow = 2,
    StyleFlag_InlineJustification = 4,
    StyleFlag_Uppercase = 8,
    StyleFlag_TightGradient = 0x10,
    StyleFlag_Outline = 0x20,
    StyleFlag_Bold = 0x40,
    StyleFlag_Italic = 0x80,
    StyleFlag_HintingOff = 0x100,
    StyleFlag_HintingNative = 0x200,
    StyleFlag_HintingAuto = 0x400,
    StyleFlag_HintStyleNormal = 0x1000,
    StyleFlag_HintStyleLight = 0x2000,
    StyleFlag_HintStyleLCD = 0x4000,
    StyleFlag_HintStyleLCDVertical = 0x8000,
};
```
<!-- /generated: enum:EStyleFlags -->

`0x0800` is deliberately unused; the values are not a dense sequence, so do not derive a bit from a flag's position in
a name list.

The style record fields are named in the engine's own debug output as `FontGroup`, `Height`, `Justify`, `ShadowOffset`,
`OutlineWidth`, `OutlineColor`, `LineSpacing`, `CharSpacing`, `Colors`. The `.SC2Style` element grammar and
`template=` inheritance semantics are otherwise not covered here.

---

## 8. Nested `[d .../]` references

Inside an attribute value, `[d ...]` is an escape for a `<d .../>` tag, since an attribute value cannot contain `<`
or `"`. Three substitutions are applied, then the value is evaluated as markup:

| Written | Becomes |
|---|---|
| `[d ` | `<d ` |
| `/]` | `/>` |
| `'` | `"` |

Example: `<c val="[d ref='...'/]">B</c>`. The result is evaluated and its output used as the attribute value.

---

## 9. The `<d .../>` data-reference tag

`<d/>` is the second-most-used tag in the shipped corpus (9,168 occurrences) and the only one whose value is computed
at display time. All results below are measured against a running client with a game session loaded (173 distinct
probes over four rounds). A game session must be loaded for catalog lookups to resolve; outside a game they evaluate
to `0`.

### 9.1 Attributes

Two attributes are **modifiers** (they change formatting, never selection); the rest are **selectors**. Only the first
matching selector is used, tried in the fixed order below, **regardless of the order the attributes are written**.

| # | Attribute | Kind | Value grammar |
|:-:|---|---|---|
| - | `Player` | modifier | integer `0..15`, `Current`, `Index`, `SelectedUnit`, `Left`, `Right`; default is the local player |
| - | `Precision` | modifier | integer, decimal places (section 9.4) |
| - | `IsRacial` | modifier | `true` / `false`; stringref only (section 9.5) |
| 1 | `Ref` | selector | arithmetic expression (section 9.3) |
| 2 | `StringRef` | selector | `Ns,Entity,Field` |
| 3 | `Score` | selector | arithmetic expression, evaluated against score values |
| 4 | `GameValue` | selector | `PlayerName`, `PlayerClanTag`, `PlayerColor`, `PlayerFoodCap`, `PlayerRace`, `PlayerHero`, `MapName` |
| 5 | `UnitCount` | selector | `UnitType[,CountType]` |
| 6 | `Time` | selector | a time-type name or a raw number |
| 7 | `GalaxyVar` | selector | Galaxy constant name |

Allowed names by group: time types `GameTime`, `MissionTime`, `AITime`, `DateTime`, `TimeOfDay`; unit-count types
`Queued`, `InProgress`, `Complete`, `Revivable`, `Peak`, `Total`, `Killed`, `Kills`; `$Fn$` forms (section 9.3)
`AbilChargeCount`, `AttackDamage`, `BehaviorRemainingDuration`, `BehaviorStackCount`, `Damage`, `GalaxyVar`,
`UpgradeEffectArrayValue`, `UpgradeLevel`, `RunAccumulators`, `AccumulatedValue`. `IsRacial` and `PlayerHero` are not in
public documentation.

Precedence by code order (measured):

| Input | Output |
|---|---|
| `<d ref="Unit,Marine,LifeMax" GameValue="MapName"/>` | `45` |
| `<d GameValue="MapName" ref="Unit,Marine,LifeMax"/>` | `45` |
| `<d stringref="Unit,Marine,Name" ref="Unit,Marine,LifeMax"/>` | `45` |
| `<d GameValue="MapName" Time="GameTime"/>` | `Just Another StarCraft II Map` |

### 9.2 Failure behaviour

An unresolvable reference yields the literal text `0`; it does not error and does not leave the tag in place.

| Input | Output |
|---|---|
| `<d ref="NoSuchNs,Nope,Field"/>` | `0` |
| `<d ref="Unit,NoSuchUnit,LifeMax"/>` | `0` |
| `<d ref="Unit,Marine,NoSuchField"/>` | `0` |
| `<d ref=""/>` | `0` |
| `<d/>` (no attributes) | (empty string) |

A `0` is not proof of failure: `Unit,Marine,LifeArmor` legitimately is `0`. `.sub` and `[index]` path syntax is
supported: `Upgrade,TerranInfantryWeaponsLevel1,EffectArray[0].Value` gives `1`.

### 9.3 Expression evaluation: left to right, no operator precedence

`Ref` and `Score` values are evaluated in a single left-to-right pass with the operators `+ - * /`. Each operand is
resolved, then the pending operator is applied immediately. **There is no operator precedence.**

| Expression | Actual | C precedence would give |
|---|:--:|:--:|
| `1+2*3` | **9** | 7 |
| `10-2*3` | **24** | 4 |
| `2+3*4+5` | **25** | 19 |
| `2+10/2` | **6** | 7 |
| `2*3+1` | 7 | 7 (control) |
| `100/2+3` | 53 | 53 (control) |

`<d ref="A+B*C"/>` therefore does not mean what it looks like. Any shipped string that mixes `+`/`-` with `*`/`/`
without full parentheses computes something other than the usual arithmetic reading.

- **Parentheses** are supported and are the only way to get precedence: `1+(2*3)` gives `7`, `((1+2)*(3+4))` gives
  `21`, `(Unit,Marine,LifeMax+10)*2` gives `110`.
- **Division by zero** skips the division and leaves the accumulator untouched: `45/0` gives `45`, `45/0+1` gives `46`.
  No error.
- **Operands** may be numeric literals, `Ns,Entity,FieldPath` catalog paths, or `$Fn:arg$` forms. Several field paths
  can appear in one expression (commas inside a path are ordinary operand characters; spaces around operators are
  optional). Negative results work: `<d ref="0-5"/>` gives `-5`.

| Input | Output |
|---|---|
| `<d ref="Unit,Marine,LifeMax"/>` | `45` |
| `<d ref="Unit,Marine,LifeMax * Unit,Marine,LifeMax"/>` | `2025` |
| `<d ref="Unit,Marine,LifeMax/Unit,SCV,LifeMax"/>` | `1` |
| `<d ref="Unit,Marauder,LifeMax"/>` | `125` |
| `<d ref="Unit,Marine,LifeMax + 5"/>` | `50` |
| `<d ref="42"/>` | `42` |

**Catalog references are player-adjusted, not raw catalog values.** `<d ref="Ns,Entity,Field"/>` returns the field as
modified by the current player's upgrades, which is what a tooltip needs. Measured before and after cheating in
upgrades:

| ref | value in the XML | no upgrades | 3 upgrade levels |
|---|:--:|:--:|:--:|
| `Effect,GuassRifle,Amount` | 6 | - | **9** |
| `Unit,Marine,LifeMax` | 45 | **45** | **55** |
| `Unit,Marauder,LifeArmor` | 1 | - | **4** |

Do not compare a `<d ref>` result against the catalog XML and conclude the lookup is wrong. Values are 32-bit
fixed-point scaled by 4096, so fractional fields survive (`Unit,Marine,Speed` gives `2.25` at `precision="2"`,
`Unit,Marine,Radius` gives `0.375` at `precision="3"`).

`$Fn:arg$` operand forms and measured results are in section 9.7.

### 9.4 `Precision`

Decimal places. Default 0 (truncation); negative values behave as 0; **trailing zeros are never emitted**, so an
integral result never grows a `.00`.

| Input | Output |
|---|---|
| `<d ref="Unit,Marine,LifeMax/2"/>` | `22` |
| `... precision="0"/>` | `22` |
| `... precision="1"/>` | `22.5` |
| `... precision="2"/>` | `22.5` |
| `<d ref="Unit,Marine,LifeMax" precision="2"/>` | `45` |
| `<d ref="100/3" precision="2"/>` | `33.33` |
| `<d ref="100/3" precision="4"/>` | `33.3333` |
| `<d ref="100/3" precision="-1"/>` | `33` |

`Precision` has no effect on `Time` (`<d Time="GameTime" precision="2"/>` gives `17`).

### 9.5 `IsRacial`

`IsRacial` is a `stringref`-only modifier acting as an `@`-indirection switch. The fetched field value is used as
a string key prefixed with `@`; with `IsRacial="true"` it is prefixed with `@@` instead, which is one more level of the
same `@`-peeling scheme font-style names use (section 7) and selects a race-specific variant of a key. Where no racial
variant exists the result is unchanged: `<d ref="Unit,Marine,Food" IsRacial="true"/>` gives `-1` and
`<d stringref="Unit,SCV,Name" IsRacial="true"/>` gives `SCV` either way.

### 9.6 `Player`, `GameValue`, `Time`, `UnitCount`, `Score`

**`Player`** defaults to the local player's slot. An index that names no player appends nothing and does not error.
Measured in a 1-player game where the local player is slot 1:

| Input | Output |
|---|---|
| `<d Player="1" GameValue="PlayerName"/>` | `Local Player` |
| `<d Player="Current" GameValue="PlayerName"/>` | `Local Player` |
| `<d Player="0" GameValue="PlayerName"/>` | `Neutral` |
| `<d Player="Index" GameValue="PlayerName"/>` | `Neutral` |
| `<d Player="SelectedUnit" GameValue="PlayerName"/>` | `Neutral` (nothing selected) |

`Left` and `Right` are accepted `Player` values (not exercised).

**`GameValue`** (all seven resolve). The name value expands into further markup, not plain text.

| Input | Output |
|---|---|
| `<d GameValue="MapName"/>` | `Just Another StarCraft II Map` (no player needed) |
| `<d Player="1" GameValue="PlayerRace"/>` | `Terran` |
| `<d Player="1" GameValue="PlayerColor"/>` | `255,180,20,30` (A,R,G,B decimal) |
| `<d Player="1" GameValue="PlayerFoodCap"/>` | `0` |
| `<d Player="1" GameValue="PlayerClanTag"/>` | (empty) |
| `<d Player="1" GameValue="PlayerHero"/>` | (empty; no hero in a melee game) |

**`Time`**: two results differ from the community wiki.

| Input | Output | Note |
|---|---|---|
| `<d Time="GameTime"/>` | `17` | raw seconds at 17 s elapsed |
| `<d Time="MissionTime"/>` | `17` | |
| `<d Time="AITime"/>` | `0` | |
| `<d Time="DateTime"/>` | `2026:08:31:11:46:47` | matches the wiki |
| `<d Time="TimeOfDay"/>` | `06:23:10` | not wall-clock (real time was 11:46); it is the in-game day/night clock |
| `<d Time="60"/>` | `60 seconds` | a numeric `Time` renders with the literal word "seconds" and is never formatted `MM:SS` (checked at 0, 59, 60, 3661) |

**`UnitCount`**: value is `UnitType[,CountType]`, split on `,`. With no count type the default is `Complete`. With
5 Marines, 2 Marauders and 1 SCV spawned for player 1:

| Input | Output |
|---|:--:|
| `<d Player="1" UnitCount="Marine,Complete"/>` | 5 |
| `<d Player="1" UnitCount="Marine"/>` | 5 |
| `<d Player="1" UnitCount="Marauder,Complete"/>` | 2 |
| `<d Player="1" UnitCount="SCV,Complete"/>` | 1 |
| `<d Player="1" UnitCount="Marine,Total"/>` / `,Peak` | 5 / 5 |
| `<d Player="1" UnitCount="Marine,Queued"/>` / `,Killed` | 0 / 0 |

**`Score`**: `<d Score="FoodUsed" Player="1"/>` gave `10` (5x1 + 2x2 + 1x1); `<d Score="APMAverage" Player="1"/>` gave
`6`; `<d Score="NoSuchScore" Player="1"/>` gave `0`.

### 9.7 `$Fn:arg$` operand forms and `GalaxyVar`

`$Name:arg1:arg2$` forms can appear as operands inside a `Ref` or `Score` expression. Measured in a game with all
upgrades granted, units spawned and a Marine stimmed and selected. Several forms read the **selected** unit.

| Form | Result | Note |
|---|:--:|---|
| `$UpgradeLevel:TerranInfantryWeaponsLevel1$` | 1 | works |
| `$UpgradeLevel:TerranInfantryArmorsLevel1$` | 1 | works |
| `$UpgradeLevel:TerranShipWeaponsLevel1$` | 1 | works |
| `$UpgradeLevel:...$*10` | 10 | composes with arithmetic |
| `$UpgradeLevel:NoSuchUpgrade$` | 0 | negative control |
| `$UpgradeEffectArrayValue:TerranInfantryWeaponsLevel1:Effect,GuassRifle,Amount$` | 1 | the per-level bonus |
| `$AccumulatedValue:Effect,GuassRifle,Amount$` | 9 | matches the upgraded weapon value |
| `$BehaviorStackCount:Stimpack$` | 1 | reads the selected unit |
| `$BehaviorRemainingDuration:Stimpack$` | 10.75 | counting down from a 15 s duration |
| `$BehaviorStackCount:NoSuchBehavior$` | 0 | negative control |
| `$GalaxyVar:c_gameCatalogActor$` | 3 | works (below) |
| `$AccumulatedValue:Behavior,Stimpack,Modification.MoveSpeedMultiplier$` | 0 | no value |
| `$Damage:GuassRifle$` / `$Damage:Marine$` | 0 | no value in this context |
| `$AttackDamage$` | 0 | no value even with a weapon-armed unit selected |
| `$AbilChargeCount:Stimpack,0$` | 0 | correct (Stimpack has no charge system) |
| `$RunAccumulators:...$` | 0 | the base game defines no accumulators |

`TerranInfantryWeaponsLevel1/2/3` are three separate one-level upgrades, so `$UpgradeLevel$` returning `1` is correct.

**`$AttackDamage$` and `$Damage:X$` produced `0` in every measured case**, even though other selected-unit forms in
the same batch read the unit correctly. Treat both as unreliable for tooltips; the cause was not established. Bound
`$Fn$` forms read `0` in a game with no units, upgrades or behaviours active.

**`GalaxyVar` resolves Galaxy constants and enum values, not map variables.** A game depending only on the base game
mod had 6,690 registered names, none of them `gv_` map globals: every one was either a `c_*` constant
(`c_gameCatalogAbil`, `c_gameCatalogActor`, ...) or a `libNtve_ge_*` enum value.

| Input | Output | |
|---|:--:|---|
| `<d GalaxyVar="c_gameCatalogActor"/>` | 3 | registered constant |
| `<d GalaxyVar="c_gameCatalogAlert"/>` | 5 | registered constant |
| `<d ref="$GalaxyVar:c_gameCatalogActor$*10"/>` | 30 | composes with arithmetic |
| `<d GalaxyVar="gv_dreftestInt"/>` | 0 | a map global (value `1234`) is not addressable this way |
| `<d GalaxyVar="totallyNotAName"/>` | 0 | unregistered |

Whether a mod dependency chain can register `gv_` names was not tested.

---

## 10. Behaviour ledger (measured)

Each row feeds `IN` to a plain-text conversion that strips every tag except `<d>`. Surviving text is therefore the
text content, and anything appearing verbatim was emitted raw.

| # | Question | Input | Output | Verdict |
|:--:|---|---|---|---|
| 1 | stray `</n>` (463 in corpus) | `A</n>B` | `AB` | parsed as a valid `n` close event |
| 2 | stray `</sp>` | `A</sp>B` | `AB` | accepted as an `sp` close event |
| 3 | unclosed `<c>` | `A<c val="ff0000">B` | `AB` | absorbed to end of string |
| 4 | unclosed `<ignore>` | `A<ignore>B<c ...>C` | `ABC` | no crash |
| 5 | `<li/>` implicit opener | `X<ul ...><li/>one<li/>two</ul>Y` | `XonetwoY` | both items retained |
| 6 | mixed case | `A<IMG .../>B` / `A<C ...>B</C>D` | `AB` / `ABD` | case-insensitive |
| 7 | unknown tag | `A<None>B</None>C` | `A<None>B</None>C` | emitted verbatim |
| 7b | unknown self-close | `A<Bogus/>B` | `A<Bogus/>B` | verbatim |
| 8 | malformed `ref= "..."` | `A<d ref= "Unit,Marine,Name"/>B` | `A0B` | parses like the well-formed form |
| 9 | nested bracket ref | `A<c val="[d ref='...'/]">B</c>C` | `ABC` | handled, no leakage |
| 10 | `%Token%` / literal `%` | `A%Token%B 100% done` | unchanged | passed through |
| 11 | all five entities | `A&amp;B&lt;C&gt;D&quot;E&apos;F` | `A&B<C>D"E'F` | all decode |
| 12 | numeric entity | `A&#65;&#66;B` | `AABB` | decimal form works |
| 13 | unknown entity | `A&bogus;B` | `A&bogus;B` | whole entity kept literally |
| 14 | nested spans | `<c ...>R<c ...>G</c>R2</c>` | `RGR2` | nesting works |
| 15 | `<w>` no-wrap | `A<w>keep together</w>B` | `Akeep togetherB` | content retained |
| 16 | `<lang>` | `3 <lang rule="plural">PLAYER,PLAYERS</lang>` | `3 PLAYER,PLAYERS` | raw pair retained when stripped |
| 17 | `<a>` | `A<a name="WebsiteUrl" href="...">link</a>B` | `AlinkB` | link text retained |
| 18 | `<h/>` self-close | `<h/>Restart Mission` | `Restart Mission` | accepted |
| 19 | `<u>`, `<up>`, `<up/>` | `A<u>B</u>C`, `A<up>B</up>C`, `A<up/>B` | `ABC`, `ABC`, `AB` | all three parse |
| 20 | `<info/>`, `<param/>` | `A<info id="X" types="Y"/>B` | `AB` | recognised tags |
| 21 | `<ignore/>` self-close | `A<ignore/>B` | `AB` | clean |
| 22 | unquoted attr value | `A<c val=ff0000>B</c>C` | `A<c val=ff0000>BC` | open tag emitted raw; value must be double-quoted |
| 23 | single-quoted attr | `A<c val='ff0000'>B</c>C` | `A<c val='ff0000'>BC` | rejected |
| 24 | more than 16 attributes | `<img a1..a18 path="p.dds"/>` | entire tag verbatim | 16-attribute cap; overflow passes through raw |
| 25 | no closing `>` | `A<c val="ff0000"B` | verbatim | raw |
| 26 | unterminated quote | `A<c val="ff0000>B` | verbatim | raw |
| 27 | `A<>B`, `A < B`, `A > B` | - | unchanged | bare `<`/`>` and empty tags are literal |
| 28 | CRLF / LF | `A\r\nB`, `A\nB` | `AB` | both become newline events |

Two results contradict reasonable expectations:

- **Attribute values must use double quotes.** Unquoted and single-quoted values make the tag literal text.
- **Unrecognised or malformed tags are preserved verbatim, never dropped.** A broken tag becomes visible text rather
  than disappearing.

---

## 11. Out of scope / open

- **Countdown-timer grammar.** `<daytotal/>`, `<hour2/>`, `<min2/>`, `<sec2/>` appear in `.SC2Layout` `FormatText`
  properties only. They are not among the 18 tags and do not appear in `GameStrings.txt`; they belong to a separate
  formatter.
- **Rendering of `u`, `up`, `info`, `param`.** Confirmed to parse with the attribute sets above; their visual effect
  was not determined.
- **`.SC2Style` loading.** `styleflags` is decoded (section 7.1); the full `<Style>` element grammar and `template=`
  inheritance are not documented here.
- **`$AttackDamage$` / `$Damage$`** return `0` (section 9.7); the cause is unresolved.
- Exact colour formatting of tagged strings that the client itself builds (one colour or full gradient pair) was not
  confirmed.

---

## 12. Type reference

Layouts of the records the scanner passes around (build 96921):

```c
struct StrView            { const char *begin; const char *end; };          /* 16 B */
struct TextTagAttr        { StrView name; StrView value; };                 /* 32 B */
struct XmlEntityPair      { StrView name; StrView ch; };                    /* 32 B; 5 entries: amp, apos, gt, lt, quot */
struct SSOString24        { unsigned int len_x4; unsigned int flags; char inline_or_ptr[16]; };
struct TextMarkupConstant { SSOString24 name; SSOString24 value; char _pad_30[16]; };  /* 64 B */
enum ETextTag;                 /* 18 values, in the section 2 order */
enum ETextMarkupParserState;   /* 12 states (section 3) */
enum ETextTagEvent;            /* Open = 0, Close = 1, SelfClose = 2 */
enum ETextMarkupFilter : uint64_t;   /* strip 0..16, ignore 20..36 */
enum EDataRefOp : uint32_t;          /* Add = 0, Sub = 1, Mul = 2, Div = 3 -- IDs, NOT precedence */
enum EStyleFlags : uint16_t;         /* 15 flags; 0x800 unused */
```

String layout (the consumer's text accumulator): `len = *(u32 *)p >> 2`, `flags = *(u32 *)(p + 4)`,
`data = (flags & 2) ? *(char **)(p + 8) : p + 8`.

Consumer state read by the scanner:

<!-- generated: struct:TextMarkupSink -->
```c
struct TextMarkupSink {                 // 96 bytes (0x60)
    /* +0x00 */ (object header, 8 bytes)
    /* +0x08 */ uint64_t         filterMask;  // ETextMarkupFilter; written from the caller's mask at the start of every parse
    /* +0x10 */ uint8_t          text[24];
    /* +0x28 */ uint8_t          _pad_28[16];
    /* +0x38 */ uint32_t         validatorStack;
    /* +0x3C */ uint32_t         remainingLength;
    /* +0x40 */ uint32_t         constantCount;
    /* +0x44 */ uint8_t          _pad_44[12];
    /* +0x50 */ void *           constants;
    /* +0x58 */ uint8_t          suppressText;
    /* +0x59 */ uint8_t          _pad_59[7];
};
```
<!-- /generated: struct:TextMarkupSink -->

The layout is partial: the offsets and meanings below are what the scanner uses.

| Member | Meaning |
|---|---|
| `text` | accumulated output string |
| `validatorStack` | 1-bit shift register, 32 levels: open does `x = bit \| (2*x)`, close does `x >>= 1`; bit 0 suppresses the span |
| `remainingLength` | input length left, counted down per character |
| `constantCount` | entries in the `#Constant` table |
| `constants` | pointer to the entries, 64 B each; keys include the leading `#` |
| `suppressText` | while non-zero, text is not appended (the name is descriptive, unverified) |

Each tag event maps to one consumer callback: `<ignore>` open (sets the filter mask) and close; open and close for
`<s>`, `<c>`, `<w>`, `<u>`, `<a>`, `<ul>`, `<param>` and `<lang>`; open, close and self-closing forms for `<up>` and `<h>`;
begin, attributes and close for `<li>`; single events for `<n/>`, `<img/>`, `<d/>`, `<info/>`, `<sp/>`, `<k/>` and
`<param/>`; plus one hook for nested data references and dynamic values.
