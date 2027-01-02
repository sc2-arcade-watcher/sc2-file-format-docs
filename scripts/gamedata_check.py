#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""gamedata_check.py -- checks the game data (GameData/*.xml) of a StarCraft II map or mod against the schema of the game client.

usage:
  python gamedata_check.py PATH... [--deps FOLDER...] [--links] [--ignore FILE] [--json] [--errors-only] [--schema FILE]
  python gamedata_check.py --selftest

PATH is a map or mod saved as a folder ("StarCraft II Component Folder" in the editor), a GameData folder, or single XML files. The files
that GameData.xml includes are checked too. Nothing is ever written.

It finds names that the client build of the schema does not have (classes, fields, attributes, enum values, index names), numbers that are
no numbers or outside the limits, too many elements for a fixed array, ids that occur twice in a file, ##parameters## that nothing declares,
and broken XML. Each finding has file, line, entry, field and, if there is a close name, a suggestion.
  error  the schema has no such name, or the value does not fit the field
  note   allowed but odd, or not decidable without the files of a dependency

  --deps FOLDER...  mods that the map depends on, as folders. Their names become known, and a parent that exists nowhere is an error
  --links           with --deps: also note links to entries that exist nowhere. Expect false alarms: some ids are not in the XML files
  --ignore FILE     known findings: lines "KIND ENTRY PATH TEXT" with * and ? as wildcards, or the output of an earlier run with --json

Exit code: 0 no errors (notes may exist), 1 errors, 2 the check could not run.
Schema: data/gamedata-schema-<build>.json of this repository. Docs: gamedata-check.md, gamedata-schema.md.
"""
import argparse
import contextlib
import difflib
import fnmatch
import io
import json
import os
import re
import sys
import tempfile
from xml.parsers import expat

HERE = os.path.dirname(os.path.abspath(__file__))
SCHEMA_NAME = "gamedata-schema-96921.json"
ERROR, NOTE = "error", "note"
ENTRY_ATTRIBUTES = ("id", "default", "parent")
NUMBERS = ("signed", "unsigned", "fixed", "real")
VALUE_STRUCTS = "SAccumulated"                       # these structs also hold a number of their own
NUMBER = re.compile(r"[+-]?([0-9]+\.?[0-9]*|\.[0-9]+)([eE][+-]?[0-9]{1,3})?")
INTEGER = re.compile(r"[+-]?[0-9]{1,30}")
INDEX = re.compile(r"[0-9]{1,30}")
PARAMETER = re.compile(r"##(\w+)##")
SIZED = re.compile(r"u?int(8|16|32|64)")
HEROES = re.compile(r"\.storm(mod|data|map)$", re.I)  # Heroes of the Storm: the same XML with other classes
PACKED = re.compile(r"\.sc2(map|mod|campaign|archive)$", re.I)

# Names that the game's own mods and campaigns declare (client 5.0.16.97364), so that a map can be checked without their files:
# parameters of entries that a map can have as parent, and constants with a path.
STANDARD_PARAMETERS = frozenset("""
Actor COOP Line Portrait Prefix Race Speaker SubPath Subtitle abil actorCreate airicon alt art assetname baseKey behavior behaviorCloak buff
collection deco effectAttack effectHit effectImpact effectLaunch effectPickup fileindex icon iconfile license low maxVitals minVitals n nLast nNext
name num prefix preview race sight sprayIndex terranairarmor thumbnail type unit unitAlter unitLink unitName unitNameAlt unitSound upgradedActorCreate
voicepack weapon weaponid
""".split())
STANDARD_CONSTANTS = {("CUnit.Collide.index", ""): dict(x.split("=") for x in """
Burrow=Land1 Colossus=Land5 CreepTumor=Land10 DisruptorPhased=Land15 Flying=Air1 FlyingEscorts=Air3 FlyingImmobile=Air2 ForceField=Land9 Ground=Land2
Larva=Land3 Locust=Land11 LocustForceField=Land12 Phased=Land14 RoachBurrow=Land7 Small=Land16 Structure=Land6 Swarm=Land4 TinyCritter=Land8
""".split())}


class Schema:
    """The JSON with base classes resolved."""

    def __init__(self, data):
        self.build = data["build"]
        self.enums = {e["name"]: e["members"] for e in data["enums"]}
        self.kinds = {t["name"]: t["kind"] for t in data["types"]}
        self.classes = {c["name"]: c for c in data["classes"]}
        self.structs = {c["name"]: c for c in data["structs"]}
        self._fields = {}

    def fields(self, name):
        """{field name: field} of a class or struct, inherited ones included."""
        if name not in self._fields:
            c = self.classes.get(name) or self.structs[name]
            self._fields[name] = {**(self.fields(c["base"]) if "base" in c else {}), **{f["name"]: f for f in c["fields"]}}
        return self._fields[name]

    def chain(self, name):
        """The class or struct itself and its base classes."""
        while name:
            yield name
            name = (self.classes.get(name) or self.structs[name]).get("base")

    def index_enum(self, f):
        """Enum whose members may stand in index=".."; an array of enum values without an index enum takes the names of its own type."""
        return f.get("index") or (f["type"] if "array" in f and f["type"] in self.enums else None)

    def size(self, f):
        """Number of elements, or None if there is no fixed number."""
        if f.get("array") in (None, "dynamic"):
            return None
        return f["count"] if "count" in f else max(self.enums[f["index"]].values()) + 1

    def removable(self, f):
        """Whether the client reads removed="1" on an element. An older file does not tell it for arrays with a fixed size: then nothing is reported."""
        return f.get("removable", f.get("array") not in (None, "flags"))

    def struct(self, f):
        return f["type"] if self.kinds[f["type"]] == "struct" else None

    def takes_value(self, f):
        return not self.struct(f) or f["type"].startswith(VALUE_STRUCTS)

    # ---- one text; -> None if it fits, else (kind, severity, message, names for a suggestion)
    def check_index(self, f, text):
        if "array" not in f:
            return "index", ERROR, "is no array and takes no index", ()
        enum = self.index_enum(f)
        if INDEX.fullmatch(text):
            size = self.size(f)
            if size is not None and int(text) >= size:
                return "limit", ERROR, "index %s, but the array has %d elements (0 to %d)" % (text, size, size - 1), ()
        elif enum is None:
            return "index", ERROR, "index %s, but the elements of this array have numbers and no names" % text, ()
        elif text not in self.enums[enum]:
            return "index", ERROR, "%s is no member of %s in client build %s" % (text or "an empty text", enum, self.build), self.enums[enum]
        return None

    def check_value(self, f, text):
        kind, plain = self.kinds[f["type"]], text.strip()
        if kind == "enum":
            if text not in self.enums[f["type"]]:
                return "enum", ERROR, "%s is no member of %s in client build %s" % (text or "an empty text", f["type"], self.build), self.enums[f["type"]]
            return None
        if kind not in NUMBERS and kind != "bool" and f.get("array") != "flags" and not f["type"].startswith(VALUE_STRUCTS):
            return self.limits(f, numbers(text))
        if not NUMBER.fullmatch(plain):
            return "number", ERROR, "%s is not a number" % (text or "an empty text"), ()
        if kind not in NUMBERS and not f["type"].startswith(VALUE_STRUCTS):
            return None if float(plain) in (0, 1) else ("number", NOTE, "%s for a switch that is 0 or 1" % text, ())
        if kind in ("signed", "unsigned"):
            if not INTEGER.fullmatch(plain):
                return "number", NOTE, "%s for a whole number" % text, ()
            size = SIZED.fullmatch(f["type"])
            bits = int(size[1]) if size else 64
            low, high = (0, 2 ** bits - 1) if kind == "unsigned" else (-2 ** (bits - 1), 2 ** (bits - 1) - 1)
            if not low <= int(plain) <= high:
                return "limit", ERROR, "%s does not fit the type %s" % (text, f["type"]), ()
        return self.limits(f, [float(plain)])

    def limits(self, f, values):
        """Limits of vectors are compared part by part. Limits that are names of constants are not checked."""
        for key, sign, word in (("min", 1, "below the minimum"), ("max", -1, "above the maximum")):
            limit = numbers(f[key]) if values and key in f else None
            if limit and len(limit) == len(values) and any((v - m) * sign < 0 for v, m in zip(values, limit)):
                return "limit", ERROR, "%s is %s %s" % (",".join("%.10g" % v for v in values), word, f[key].strip()), ()
        return None


def printable(text):
    """Names come from files of other people: no control characters, no endless lines."""
    text = "".join(c if c.isprintable() else c.encode("unicode_escape", "surrogatepass").decode("ascii") for c in text)
    return text if len(text) <= 200 else text[:197] + "..."


def closest(name, names):
    """The one name that is probably meant, or None."""
    names = sorted(names)
    if len(name) > 100:
        return None
    same = [n for n in names if n.lower() == name.lower()]
    return (same or difflib.get_close_matches(name, names, 1, 0.75 if len(name) > 4 else 0.6) or [None])[0]


def numbers(text):
    """'1,2.5' -> [1.0, 2.5]; None if a part is no number, as in limits that are names of constants."""
    parts = [p.strip() for p in (text or "").split(",")]
    return [float(p) for p in parts] if all(NUMBER.fullmatch(p) for p in parts) else None


class Element:
    """An open element. kind: root, entry (class, or struct directly below the root), field, skip (nothing known about the inside).
    owner: class or struct whose fields may follow; path: for the reader, with indexes; tags: Class.Field.Field, for constants."""
    __slots__ = ("kind", "owner", "entry", "path", "tags", "seen", "text")

    def __init__(self, kind, owner=None, entry=None, path="", tags=""):
        self.kind, self.owner, self.entry, self.path, self.tags = kind, owner, entry, path, tags
        self.seen, self.text = {}, False


class Entry:
    __slots__ = ("cls", "label", "parent", "parameters", "catalog")

    def __init__(self, cls, label, parent=None, catalog=None):
        self.cls, self.label, self.parent, self.catalog, self.parameters = cls, label, parent, catalog, set()


class Checker:
    """read() every file, then finish(). What a later file can declare is decided in finish()."""

    def __init__(self, schema, cross=False, links=False):
        self.s, self.cross, self.links = schema, cross, links     # cross: check parents; links: check links as well
        self.findings, self.later = [], []
        self.tokens = set(STANDARD_PARAMETERS)          # parameters declared with <?token id=".."?>
        self.used = set()                               # parameters used as ##name##
        self.given = {"id"}                             # attributes of entries that are no fields
        self.constants = {place: dict(names) for place, names in STANDARD_CONSTANTS.items()}    # (path, type) -> {name: text}
        self.entries = {}                               # (catalog, id) -> [Entry, ...]
        self.files = self.dependency_files = 0
        self.passed = set()                             # (field, text) that fits; most values repeat

    def add(self, kind, severity, entry, path, text, message, suggestion=None, line=None, file=None):
        self.findings.append({
            "file": file or self.path, "line": line or self.p.CurrentLineNumber, "severity": severity, "kind": kind,
            "entry": entry.label if isinstance(entry, Entry) else entry, "path": path, "text": text, "message": message, "suggestion": suggestion})

    def postpone(self, what, entry, path, text, *more):
        self.later.append((what, self.path, self.p.CurrentLineNumber, entry, path, text, more))

    # ---- one file
    def read(self, path, data, check=True):
        self.path, self.check, self.stack, self.ids = path, check, [], {}
        self.p = p = expat.ParserCreate()
        p.buffer_text = True
        p.StartElementHandler, p.EndElementHandler = self.start, self.end
        p.ProcessingInstructionHandler, p.StartDoctypeDeclHandler = self.instruction, self.doctype
        if check:
            p.CharacterDataHandler = self.characters
            self.files += 1
        else:
            self.dependency_files += 1
        severity = ERROR if check else NOTE
        try:
            p.Parse(data, True)
        except expat.ExpatError as e:
            self.add("xml", severity, "", "", "", "broken XML, the rest of the file is not checked: %s" % expat.ErrorString(e.code), line=e.lineno)
        except (ValueError, LookupError) as e:          # DOCTYPE, or an encoding that the parser does not have
            self.add("xml", severity, "", "", "", "the rest of the file is not checked: %s" % e)

    def doctype(self, *_):
        raise ValueError("DOCTYPE is not supported")    # game data has none, and its entities can blow up a file

    def instruction(self, target, data):
        m = re.search(r'\bid\s*=\s*["\']([^"\']+)', data) if target == "token" else None
        if m and self.stack:
            self.tokens.add(m[1])
            if self.stack[-1].entry:
                self.stack[-1].entry.parameters.add(m[1])

    def characters(self, text):
        if self.stack and text.strip():
            self.stack[-1].text = True

    def end(self, tag):
        e = self.stack.pop()
        if e.text and e.kind != "skip":
            self.add("shape", NOTE, e.entry or "", e.path, "", "holds text between the tags; a value stands in value=\"..\"")

    def start(self, tag, attrs):
        if not self.stack:
            if tag != "Catalog":
                self.add("xml", ERROR if self.check else NOTE, "", "", tag, "the outermost element is %s and not Catalog; the file is not checked" % tag)
            self.stack.append(Element("root" if tag == "Catalog" else "skip"))
            return
        top = self.stack[-1]
        if top.kind == "skip":
            self.stack.append(top)
        elif top.kind == "root":
            self.stack.append(self.const(attrs) if tag == "const" else self.entry(tag, attrs))
        else:
            self.stack.append(self.field(top, tag, attrs))

    def uses(self, entry, path, text):
        for name in PARAMETER.findall(text):
            if self.check:
                self.postpone("parameter", entry, path, name)
            entry.parameters.add(name)
            self.used.add(name)

    def const(self, attrs):
        """<const id="name" value="text"/>, optional path="Class.Field[.index]" and type="..": name stands for text in that place."""
        path, name, text = attrs.get("path", ""), attrs.get("id"), attrs.get("value", "")
        if name is None:
            if self.check:
                self.add("const", ERROR, "const", "", "", "has no id")
            return Element("skip")
        self.constants.setdefault((path, attrs.get("type", "")), {})[name] = text
        if path and self.check:
            f, owner, parts = None, path.split(".")[0], path.split(".")[1:]
            index = parts[-1:] == ["index"]
            for part in parts[:-1] if index else parts:
                f = self.s.fields(owner).get(part) if owner in self.s.classes or owner in self.s.structs else None
                if f is None:
                    break
                owner = self.s.struct(f)
            if f is None:
                self.add("const", NOTE, "const/" + name, path, path, "the path names no field")
            elif "$" not in text and "##" not in text and (index or self.s.takes_value(f)):
                bad = self.s.check_index(f, text) if index else self.s.check_value(f, text)
                if bad:
                    self.add("const", NOTE, "const/" + name, path, text, bad[2], closest(text, bad[3]))
        return Element("skip")

    def entry(self, tag, attrs):
        if tag in self.s.structs and tag not in self.s.classes:     # sets the defaults of that struct type
            out = Element("entry", tag, Entry(tag, tag), "", tag)
            for a, text in attrs.items():
                self.member(out, a, text)
            return out
        id_, parent = attrs.get("id"), attrs.get("parent")
        c = self.s.classes.get(tag)
        e = Entry(tag, tag if id_ is None else "%s/%s" % (tag, id_), parent, c and c["catalog"])
        if c is None:
            if self.check:
                self.add("class", ERROR, e, "", tag, "class %s is not known to client build %s; the entry is not checked" % (tag, self.s.build), closest(tag, self.s.classes))
            return Element("skip")
        self.entries.setdefault((e.catalog, id_), []).append(e)
        out = Element("entry", tag, e, "", tag)
        if self.check:
            key = (e.catalog, id_) if id_ is not None else (tag, None)
            if key in self.ids and id_ is not None:
                self.add("duplicate", ERROR, e, "", id_, "the same id is already in line %d of this file" % self.ids[key])
            elif key in self.ids and "default" in attrs:
                self.add("duplicate", NOTE, e, "", tag, "the defaults of this class are already in line %d of this file" % self.ids[key])
            self.ids.setdefault(key, self.p.CurrentLineNumber)
            if parent and "##" not in parent:
                self.postpone("parent", e, "parent", parent)
        fields = self.s.fields(tag)
        for a, text in attrs.items():
            if a in fields:
                self.member(out, a, text)
                continue
            if a not in ENTRY_ATTRIBUTES:
                self.given.add(a)
                if self.check:
                    self.postpone("attribute", e, a, a, fields)
            if "##" in text:
                self.uses(e, a, text)
        return out

    def member(self, parent, name, text):
        """A field written as an attribute of its owner."""
        path = parent.path + "." + name if parent.path else name
        f = self.s.fields(parent.owner).get(name)
        if f is not None:
            if f.get("array") is None:
                parent.seen[name] = parent.seen.get(name, 0) + 1    # an element with the same field is the second value
            self.value(parent.entry, path, parent.tags + "." + name, parent.owner + "." + name, f, text)
        elif self.check and name == "value":
            self.add("attribute", ERROR, parent.entry, path, name, "%s is a struct and takes no value of its own" % parent.owner)
        elif self.check:
            self.unknown_field(parent, path, name)

    def unknown_field(self, parent, path, name):
        if parent.owner is None:
            self.add("name", ERROR, parent.entry, path, name, "%s holds a plain value and has no fields" % parent.path)
        else:
            self.add("name", ERROR, parent.entry, path, name, "%s has no field %s in client build %s" % (parent.owner, name, self.s.build), closest(name, self.s.fields(parent.owner)))

    def field(self, parent, tag, attrs):
        f = self.s.fields(parent.owner).get(tag) if parent.owner else None
        index = attrs.get("index")
        plain = parent.path + "." + tag if parent.path else tag
        if f is None:
            if self.check:
                self.unknown_field(parent, plain, tag)
            return Element("skip")
        struct, tags, local = self.s.struct(f), parent.tags + "." + tag, parent.owner + "." + tag
        path = plain if index is None else "%s[%s]" % (plain, index)
        out = Element("field", struct, parent.entry, path, tags)
        if self.check:
            self.shape(parent, plain, tag, f, attrs)
        for a, text in attrs.items():
            if a == "index":
                self.value(parent.entry, plain, tags + ".index", local + ".index", f, text)
            elif a == "value" and self.s.takes_value(f):
                self.value(parent.entry, plain, tags, local, f, text)
            elif a == "removed":
                if self.check and not self.s.removable(f):
                    self.add("attribute", ERROR, parent.entry, path + "." + a, a, "removed is for elements of a list" if f.get("array") in (None, "flags")
                             else "the client does not read removed here: no element can be taken out of this array")
            elif struct:
                self.member(out, a, text)
            elif self.check:
                self.add("attribute", ERROR, parent.entry, path + "." + a, a, "a plain field takes only value, index and removed", closest(a, ("value", "index", "removed")))
        return out

    def shape(self, parent, path, tag, f, attrs):
        """How often and in which form a field is given."""
        array = f.get("array")
        if "index" not in attrs:
            n = parent.seen[tag] = parent.seen.get(tag, 0) + 1
            if array is None and n == 2:
                self.add("shape", NOTE, parent.entry, path, tag, "given twice, but holds one value")
            elif array == "fixed" and n == f["count"] + 1:
                self.add("count", ERROR, parent.entry, path, tag, "more than %d elements" % f["count"])
            elif array in ("enum", "flags"):
                self.add("shape", NOTE, parent.entry, path, tag, "an array with names, but no index is given")
        if "value" not in attrs and "removed" not in attrs and not self.s.struct(f):
            self.add("shape", NOTE, parent.entry, path, tag, "has no value")

    def value(self, entry, path, tags, local, f, text):
        """A text in value="..", in an attribute that is a field, or in index=".." (tags and local then end with .index)."""
        if "##" in text:
            self.uses(entry, path, text)
        elif self.check and (local, text) not in self.passed:
            if self.links and text and self.s.kinds[f["type"]] == "link" and not local.endswith(".index"):
                self.postpone("link", entry, path, text, tags, local, f)
            elif (self.s.check_index if local.endswith(".index") else self.s.check_value)(f, text):
                self.postpone("value", entry, path, text, tags, local, f)
            else:
                self.passed.add((local, text))

    # ---- after the last file
    def constant(self, tags, local, f, text):
        """-> (text that a constant of this name stands for, or None; all names that would have been possible).
        Looked up without path and type, by type, by path, by both. A path can name the class, a base class, or the struct of the field."""
        cls, _, rest = tags.partition(".")
        paths = ["%s.%s" % (c, rest) for c in self.s.chain(cls)] + [local]
        types = [f["type"]] + ([self.s.index_enum(f)] if local.endswith(".index") and self.s.index_enum(f) else [])
        names = set()
        for place in [("", "")] + [("", t) for t in types] + [(p, "") for p in paths] + [(p, t) for p in paths for t in types]:
            found = self.constants.get(place, {})
            if text in found:
                return found[text], names
            names.update(found if place[0] else ())
        return None, names

    def inherited(self, entry):
        """-> (parameters of the entry, its class and its parents, True if every parent is among the files)."""
        names, seen, queue, complete = set(), set(), [entry], True
        while queue:
            e = queue.pop()
            names |= e.parameters
            for d in self.entries.get((e.catalog, None), []):
                if e.catalog and d.cls in self.s.chain(e.cls):      # the defaults of the class
                    names |= d.parameters
            if e.parent and (e.catalog, e.parent) not in seen:
                seen.add((e.catalog, e.parent))
                parents = self.entries.get((e.catalog, e.parent), [])
                complete = complete and bool(parents)
                queue += parents
        return names, complete

    def finish(self):
        """-> findings in the order of the files."""
        by_catalog = {}
        if self.cross:
            for catalog, id_ in self.entries:
                if id_:
                    by_catalog.setdefault(catalog, {}).setdefault(id_.lower(), id_)
        for what, file, line, entry, path, text, more in self.later:
            def add(kind, severity, message, suggestion=None):
                self.add(kind, severity, entry, path, text, message, suggestion, line, file)
            if what == "attribute":
                self.attribute(add, entry, text, more[0])
            elif what == "parameter":
                if text not in self.given and text not in self.tokens:
                    add("parameter", NOTE, "##%s## is used, but no file declares it and no entry gives it" % text,
                        closest(text, self.given | self.tokens))
            elif what == "value":
                tags, local, f = more
                check = self.s.check_index if local.endswith(".index") else self.s.check_value
                meant, names = self.constant(tags, local, f, text)
                bad = check(f, text if meant is None else meant)
                if bad and not (meant and ("##" in meant or "$" in meant)):
                    add(bad[0], bad[1], bad[2] + ("" if meant is None else " (the constant %s stands for it)" % text), closest(meant or text, set(bad[3]) | names) if bad[3] else None)
            elif self.cross:
                if what == "link":
                    tags, local, f = more
                    text = self.constant(tags, local, f, text)[0] or text
                    if "$" in text or "##" in text:
                        continue
                catalog = entry.catalog if what == "parent" else re.sub(r"^C|Link$", "", more[2]["type"])
                if (catalog, text) not in self.entries:
                    known = by_catalog.get(catalog, {})
                    same = known.get(text.lower())
                    if what == "parent":
                        add("parent", ERROR, "no %s entry %s in the files and dependencies" % (catalog, text), same or closest(text, known.values()))
                    else:
                        add("link", NOTE, "the %s entry has the same id in other upper and lower case" % catalog if same else "no %s entry %s in the files and dependencies" % (catalog, text), same)
        order = {}
        for f in self.findings:
            order.setdefault(f["file"], len(order))
        self.findings.sort(key=lambda f: (order[f["file"]], f["line"]))
        return self.findings

    def attribute(self, add, entry, name, fields):
        """An attribute of an entry that is no field. The format allows it, as a parameter; it is odd if nothing uses it."""
        own, complete = self.inherited(entry)
        if name in own or name in STANDARD_PARAMETERS:
            return
        if name in self.tokens or name in self.used:
            if complete:
                add("unused", NOTE, "%s is a parameter of other entries, but not of this one%s" % (name, " or its parents" if entry.parent else ""))
            return
        add("unused", NOTE, "%s has no field %s, and no ##%s## uses it%s" % (entry.cls, name, name, "" if complete else " here; the parent is not in the files (see --deps)"),
            closest(name, set(fields) | self.tokens | self.used | set(ENTRY_ATTRIBUTES)))


# ---- files

def children(folder):
    try:
        with os.scandir(folder) as entries:
            return sorted(entries, key=lambda e: e.name.lower())
    except OSError:
        return []


def resolve(folder, path):
    """An include of GameData.xml, upper and lower case ignored; None if it does not exist or leaves the folder."""
    at = folder
    for part in re.split(r"[\\/]+", path):
        if part == "..":
            return None
        if part not in ("", "."):
            at = next((e.path for e in children(at) if e.name.lower() == part.lower() and not e.is_symlink()), None)
            if at is None:
                return None
    return at if os.path.isfile(at) else None


def includes(path):
    """-> [(path in the file, line)] of <Includes><Catalog path=".."/>; [] if it is no such file."""
    found, depth = [], []
    p = expat.ParserCreate()

    def start(tag, attrs):
        if depth == ["Includes"] and tag == "Catalog" and attrs.get("path"):
            found.append((attrs["path"], p.CurrentLineNumber))
        depth.append(tag)

    def doctype(*_):
        raise ValueError
    p.StartElementHandler, p.EndElementHandler, p.StartDoctypeDeclHandler = start, lambda tag: depth.pop(), doctype
    try:
        with open(path, "rb") as f:
            p.Parse(f.read(), True)
    except (expat.ExpatError, ValueError, LookupError):
        pass                                            # broken: what was read so far counts
    return found


def find_files(paths):
    """-> (catalog files, [(GameData.xml, line, include that does not exist)]); each file once."""
    files, missing, seen = [], [], set()

    def take(path):
        key = os.path.realpath(path)
        if key not in seen:
            seen.add(key)
            files.append(path)

    def walk(folder, inside):
        entries = children(folder)
        for e in entries:
            if e.is_dir(follow_symlinks=False):
                if not HEROES.search(e.name):
                    walk(e.path, inside or e.name.lower() == "gamedata")
            elif inside and e.name.lower().endswith(".xml") and e.is_file():
                take(e.path)
        for e in entries:
            if not inside and e.name.lower() == "gamedata.xml" and e.is_file():
                for name, line in includes(e.path):
                    target = resolve(folder, name)
                    take(target) if target else missing.append((e.path, line, name))

    for path in paths:
        if os.path.isdir(path):
            parts = os.path.abspath(path).replace("\\", "/").split("/")
            if not any(HEROES.search(p) for p in parts):
                walk(path, "gamedata" in [p.lower() for p in parts])
        elif PACKED.search(path) and os.path.isfile(path):
            raise OSError("%s is a packed archive; save it in the editor as a component folder first" % path)
        elif os.path.isfile(path):
            take(path)
        else:
            raise OSError("%s does not exist" % path)
    return files, missing


def key_of(finding):
    return " ".join(printable(finding[k]) or "-" for k in ("kind", "entry", "path", "text"))


def known_findings(path):
    """-> a function that tells whether a finding is listed in the file."""
    with open(path, encoding="utf-8") as f:
        text = f.read()
    try:
        exact = {key_of(x) for x in json.loads(text)["findings"]}
        return lambda finding: key_of(finding) in exact
    except (ValueError, KeyError, TypeError):
        lines = [line.strip() for line in text.splitlines()]
        patterns = re.compile("|".join(fnmatch.translate(x.replace("[", "[[]")) for x in lines if x and not x.startswith("#")) or r"(?!)")
        return lambda finding: patterns.match(key_of(finding)) is not None


def default_schema():
    return next((p for p in (os.path.join(HERE, "..", "data", SCHEMA_NAME), os.path.join(HERE, SCHEMA_NAME)) if os.path.isfile(p)), None)


# ---- self-test: every rule once on a small schema of its own; no game file needed

SAMPLE = {
    "build": 1,
    "types": [{"name": n, "kind": k} for n, k in (
        ("CFixed", "fixed"), ("int32", "signed"), ("uint8", "unsigned"), ("bool8", "bool"), ("ERes", "enum"), ("CFlags", "flags"),
        ("SCost", "struct"), ("SAccumulatedFixed", "struct"), ("CUnitLink", "link"), ("CString", "text"), ("CRange", "other"))],
    "enums": [{"name": "ERes", "members": {"Unknown": -1, "Gas": 0, "Ore": 1}}],
    "classes": [
        {"name": "CUnit", "catalog": "Unit", "fields": [
            {"name": "LifeMax", "type": "CFixed", "min": "1", "max": "500"}, {"name": "Kind", "type": "ERes"},
            {"name": "Flags", "type": "CFlags", "array": "flags", "index": "ERes"}, {"name": "Rates", "type": "int32", "array": "enum", "index": "ERes", "removable": False},
            {"name": "Costs", "type": "SCost", "array": "fixed", "count": 2, "removable": True}, {"name": "On", "type": "bool8"}, {"name": "Small", "type": "uint8"},
            {"name": "Label", "type": "CString"}, {"name": "Range", "type": "CRange", "min": "0,0", "max": "9,9"}, {"name": "Copies", "type": "int32", "max": " = c_maxCopies"}]},
        {"name": "CUnitX", "catalog": "Unit", "base": "CUnit", "fields": [
            {"name": "Links", "type": "CUnitLink", "array": "dynamic"}, {"name": "Bonus", "type": "SAccumulatedFixed", "max": "50"}]}],
    "structs": [
        {"name": "SCost", "fields": [{"name": "Resource", "type": "ERes"}, {"name": "Amount", "type": "int32", "max": "9"}]},
        {"name": "SAccumulatedFixed", "fields": [{"name": "Extra", "type": "int32"}]}]}

GOOD = """<?xml version="1.0" encoding="utf-8"?>
<Catalog>
<const path="CUnit.Rates.index" id="Mineral" value="Ore"/>
<const path="CUnit.Kind" id="Steam" value="Gas"/>
<const path="CUnit.Costs.Resource" id="Rock" value="Ore"/>
<const id="$Name" type="CString" value="x"/>
<SCost Amount="3"/>
<CUnit default="1"><?token id="tier" type="int32"?><LifeMax value="##tier##"/></CUnit>
<CUnitX id="Base" tier="2" Kind="Gas"><Label value="##loose## ##id##"/></CUnitX>
<CUnitX id="A" parent="Base" loose="7">
<LifeMax value="500"/>
<Flags index="Ore" value="1"/>
<Flags index="1" value="0"/>
<Rates index="Mineral" value="-7"/>
<Kind value="Steam"/>
<Costs Resource="Rock"><Amount value="9"/></Costs>
<Costs index="1" removed="1"/>
<Links value="A"/>
<Links index="7" value="Base"/>
<On value="1"/>
<Small value="255"/>
<Range value="0,9"/>
<Bonus value="50" Extra="1"/>
<Copies value="99"/>
<Label value="$Name"/>
</CUnitX>
</Catalog>
"""

# (text in GOOD, its replacement, kind, severity, line, entry, path, suggestion): exactly this one finding must appear
PLANTED = [
    ('<LifeMax value="500"', '<LifeMx value="500"', "name", ERROR, 11, "CUnitX/A", "LifeMx", "LifeMax"),
    ('<LifeMax value="500"', '<lifemax value="500"', "name", ERROR, 11, "CUnitX/A", "lifemax", "LifeMax"),
    ('<CUnitX id="Base" tier="2" Kind="Gas">', '<CUnitX id="Base" tear="2">', "unused", NOTE, 9, "CUnitX/Base", "tear", "tier"),
    ('<CUnitX id="Base" tier="2" Kind="Gas">', '<CUnitX id="Base" parent="Far" tear="2">', "unused", NOTE, 9, "CUnitX/Base", "tear", "tier"),
    ('</Catalog>', '<CUnitXX id="Q"><What/></CUnitXX></Catalog>', "class", ERROR, 27, "CUnitXX/Q", "", "CUnitX"),
    ('<Amount value="9"/>', '<Amout value="9"/>', "name", ERROR, 16, "CUnitX/A", "Costs.Amout", "Amount"),
    ('Resource="Rock"', 'Recource="Rock"', "name", ERROR, 16, "CUnitX/A", "Costs.Recource", "Resource"),
    ('<On value="1"/>', '<On value="1" Extra="1"/>', "attribute", ERROR, 20, "CUnitX/A", "On.Extra", None),
    ('<On value="1"/>', '<On valu="1" value="1"/>', "attribute", ERROR, 20, "CUnitX/A", "On.valu", "value"),
    ('<On value="1"/>', '<On value="1"><Extra/></On>', "name", ERROR, 20, "CUnitX/A", "On.Extra", None),
    ('<Costs index="1" removed="1"/>', '<Costs index="1" value="1"/>', "attribute", ERROR, 17, "CUnitX/A", "Costs[1].value", None),
    ('Kind="Gas"', 'Kind="Gaz"', "enum", ERROR, 9, "CUnitX/Base", "Kind", "Gas"),
    ('loose="7"', 'loose="7" Kind="Gas"', "shape", NOTE, 15, "CUnitX/A", "Kind", None),
    ('<Kind value="Steam"/>', '<Kind value="Steem"/>', "enum", ERROR, 15, "CUnitX/A", "Kind", "Steam"),
    ('<On value="1"/>', '<On removed="1"/>', "attribute", ERROR, 20, "CUnitX/A", "On.removed", None),
    ('<Rates index="Mineral" value="-7"/>', '<Rates index="Mineral" removed="1"/>', "attribute", ERROR, 14, "CUnitX/A", "Rates[Mineral].removed", None),
    ('<Flags index="Ore" value="1"/>', '<Flags index="Ore" removed="1"/>', "attribute", ERROR, 12, "CUnitX/A", "Flags[Ore].removed", None),
    ('<Kind value="Steam"/>', '<Kind value="gas"/>', "enum", ERROR, 15, "CUnitX/A", "Kind", "Gas"),
    ('<Kind value="Steam"/>', '<Kind value="1"/>', "enum", ERROR, 15, "CUnitX/A", "Kind", None),
    ('Flags index="Ore"', 'Flags index="Oar"', "index", ERROR, 12, "CUnitX/A", "Flags", "Ore"),
    ('Links index="7"', 'Links index="Ore"', "index", ERROR, 19, "CUnitX/A", "Links", None),
    ('<On value="1"/>', '<On index="0" value="1"/>', "index", ERROR, 20, "CUnitX/A", "On", None),
    ('Flags index="1"', 'Flags index="2"', "limit", ERROR, 13, "CUnitX/A", "Flags", None),
    ('Costs index="1"', 'Costs index="2"', "limit", ERROR, 17, "CUnitX/A", "Costs", None),
    ('LifeMax value="500"', 'LifeMax value="500.5"', "limit", ERROR, 11, "CUnitX/A", "LifeMax", None),
    ('LifeMax value="500"', 'LifeMax value="0"', "limit", ERROR, 11, "CUnitX/A", "LifeMax", None),
    ('Small value="255"', 'Small value="256"', "limit", ERROR, 21, "CUnitX/A", "Small", None),
    ('Range value="0,9"', 'Range value="0,10"', "limit", ERROR, 22, "CUnitX/A", "Range", None),
    ('Bonus value="50"', 'Bonus value="51"', "limit", ERROR, 23, "CUnitX/A", "Bonus", None),
    ('SCost Amount="3"', 'SCost Amount="10"', "limit", ERROR, 7, "SCost", "Amount", None),
    ('LifeMax value="500"', 'LifeMax value="5OO"', "number", ERROR, 11, "CUnitX/A", "LifeMax", None),
    ('LifeMax value="500"', 'LifeMax value=""', "number", ERROR, 11, "CUnitX/A", "LifeMax", None),
    ('LifeMax value="500"', 'LifeMax value="nan"', "number", ERROR, 11, "CUnitX/A", "LifeMax", None),
    ('Small value="255"', 'Small value="2.5"', "number", NOTE, 21, "CUnitX/A", "Small", None),
    ('On value="1"', 'On value="yes"', "number", ERROR, 20, "CUnitX/A", "On", None),
    ('On value="1"', 'On value="2"', "number", NOTE, 20, "CUnitX/A", "On", None),
    ('<Costs index="1" removed="1"/>', '<Costs Amount="1"/><Costs Amount="2"/>', "count", ERROR, 17, "CUnitX/A", "Costs", None),
    ('</CUnitX>\n</Catalog>', '</CUnitX>\n<CUnit id="A"/></Catalog>', "duplicate", ERROR, 27, "CUnit/A", "", None),
    ('</Catalog>', '<CUnit default="1"/></Catalog>', "duplicate", NOTE, 27, "CUnit", "", None),
    ('$Name"/>\n</CUnitX>', '##lose##"/>\n</CUnitX>', "parameter", NOTE, 25, "CUnitX/A", "Label", "loose"),
    ('path="CUnit.Rates.index"', 'path="CUnit.Rate.index"', "const", NOTE, 3, "const/Mineral", "CUnit.Rate.index", None),
    ('id="Mineral" value="Ore"', 'id="Mineral" value="Oar"', "const", NOTE, 3, "const/Mineral", "CUnit.Rates.index", "Ore"),
    ('id="Mineral" value="Ore"', 'value="Ore"', "const", ERROR, 3, "const", "", None),
    # the text that a constant stands for is checked like a text of its own: without path and type, by type, by path, by both
    ('<const id="$Name" type="CString" value="x"/>', '<const id="$Name" value="x"/><const id="Half" value="501"/><CUnit id="H"><LifeMax value="Half"/></CUnit>', "limit", ERROR, 6, "CUnit/H", "LifeMax", None),
    ('<const id="$Name" type="CString" value="x"/>', '<const id="Half" type="CFixed" value="501"/><CUnit id="H"><LifeMax value="Half"/></CUnit>', "limit", ERROR, 6, "CUnit/H", "LifeMax", None),
    ('<const id="$Name" type="CString" value="x"/>', '<const id="Half" type="int32" value="5"/><CUnit id="H"><LifeMax value="Half"/></CUnit>', "number", ERROR, 6, "CUnit/H", "LifeMax", None),
    ('<const id="$Name" type="CString" value="x"/>', '<const id="Mineral" value="Oar"/>', "index", ERROR, 14, "CUnitX/A", "Rates", "Ore"),
    ('<On value="1"/>', '<On/>', "shape", NOTE, 20, "CUnitX/A", "On", None),
    ('<On value="1"/>', '<On value="1"/><On value="0"/>', "shape", NOTE, 20, "CUnitX/A", "On", None),
    ('Flags index="1" ', 'Flags ', "shape", NOTE, 13, "CUnitX/A", "Flags", None),
    ('<On value="1"/>', '<On value="1">0</On>', "shape", NOTE, 20, "CUnitX/A", "On", None),
    ('</CUnitX>\n</Catalog>\n', '</CUnitX>\n</Catalogue>\n', "xml", ERROR, 27, "", "", None),
    ('<Catalog>', '<!DOCTYPE x [<!ENTITY a "b">]><Catalog>', "xml", ERROR, 2, "", "", None),
]


def _selftest():
    schema = Schema(SAMPLE)

    def run(text, deps=None, links=False, name="GameData/UnitData.xml"):
        c = Checker(schema, cross=bool(deps), links=links)
        for t in [deps] if deps else []:
            c.read("dep.xml", t.encode("utf-8"), check=False)
        c.read(name, text.encode("utf-8"))
        return c.finish()

    assert run(GOOD) == [], run(GOOD)
    for old, new, kind, severity, line, entry, path, suggestion in PLANTED:
        assert GOOD.count(old) == 1, old
        found = [f for f in run(GOOD.replace(old, new))
                 if not (kind == "const" and f["kind"] in ("index", "enum"))]
        assert len(found) == 1, (new, found)
        f = found[0]
        got = (f["kind"], f["severity"], f["line"], f["entry"], f["path"], f["suggestion"])
        assert got == (kind, severity, line, entry, path, suggestion), (new, f)
    # a schema file without the key "removable": a fixed or named array passes, a flag set is still an error
    older = json.loads(json.dumps(SAMPLE))
    for f in older["classes"][0]["fields"]:
        f.pop("removable", None)
    c = Checker(Schema(older))
    c.read("x.xml", b'<Catalog><CUnit id="Z"><Rates index="Ore" removed="1"/><Costs index="1" removed="1"/><Flags index="Ore" removed="1"/></CUnit></Catalog>')
    assert [f["path"] for f in c.finish()] == ["Flags[Ore].removed"]
    # every form of a constant, in value and in index
    for form in ('', ' type="ERes"', ' path="CUnit.Kind"', ' path="CUnit.Kind" type="ERes"'):
        const = '<Catalog><const id="K" value="Ore"%s/>' % form
        assert run(const + '<CUnitX id="Z"><Kind value="K"/></CUnitX></Catalog>') == [], form
        found = run(const + '<CUnitX id="Z"><LifeMax value="K"/></CUnitX></Catalog>')
        assert [f["kind"] for f in found] == ["number"], (form, found)
        const = const.replace(".Kind", ".Rates.index")
        assert run(const + '<CUnitX id="Z"><Rates index="K" value="1"/></CUnitX></Catalog>') == [], form
        found = run(const.replace('path="CUnit', 'path="CUnitX') + '<CUnit id="Z"><Rates index="K" value="1"/></CUnit></Catalog>')
        assert [f["kind"] for f in found] == (["index"] if "path" in form else []), (form, found)
    assert run('<Catalog><CUnit id="Z"><LifeMax value="1.5e2"/></CUnit></Catalog>') == []
    # a root that is no catalog, and names that only the dependency declares
    assert [f["kind"] for f in run("<Units/>")] == ["xml"]
    own = '<Catalog><CUnitX id="B" parent="A" loose="1"><Kind value="Steam"/><Links value="Base"/></CUnitX></Catalog>'
    assert [f["kind"] for f in run(own)] == ["unused", "enum"]
    assert run(own, deps=GOOD, links=True) == []
    # cross-file checks run only with dependencies, links only on request
    lost = own.replace('parent="A" loose="1"', 'parent="Aa"').replace('"Base"', '"base"')
    assert [(f["kind"], f["severity"], f["suggestion"]) for f in run(lost, deps=GOOD, links=True)] == [("parent", ERROR, "A"), ("link", NOTE, "Base")]
    assert [f["kind"] for f in run(lost, deps=GOOD)] == ["parent"]
    # a parameter that belongs to another entry
    other = GOOD.replace('</Catalog>', '<CUnitX id="C" loose="1"/></Catalog>')
    assert [(f["kind"], f["severity"], f["entry"]) for f in run(other)] == [("unused", NOTE, "CUnitX/C")]

    with tempfile.TemporaryDirectory() as tmp:
        def put(name, text):
            p = os.path.join(tmp, *name.split("/"))
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "w", encoding="utf-8") as f:
                f.write(text)
            return p

        def call(*argv):
            out = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                try:
                    code = main([str(a) for a in argv], schema)
                except SystemExit as e:
                    code = e.code
            return code, out.getvalue()

        bad = GOOD.replace("<LifeMax value=\"500\"", "<LifeMx value=\"500\"")
        put("m.SC2Map/Base.SC2Data/GAMEDATA/unitdata.XML", GOOD)
        put("m.SC2Map/Base.SC2Data/GameData.xml", '<Includes><Catalog path="gamedata/UnitData.xml"/><Catalog path="More/Extra.xml"/><Catalog path="../../../out.xml"/><Catalog path="GameData/None.xml"/></Includes>')
        extra = put("m.SC2Map/Base.SC2Data/more/extra.xml", bad)
        put("m.SC2Map/Base.SC2Data/UI/Other.xml", "<Desc/>")
        put("out.xml", bad)
        put("h.stormmod/GameData/UnitData.xml", bad)
        files, missing = find_files([os.path.join(tmp, "m.SC2Map")])
        assert [os.path.basename(f) for f in files] == ["unitdata.XML", "extra.xml"] and [m[2] for m in missing] == ["../../../out.xml", "GameData/None.xml"]
        assert find_files([os.path.join(tmp, "m.SC2Map", "Base.SC2Data", "GAMEDATA")])[0] == files[:1]
        code, text = call(os.path.join(tmp, "m.SC2Map"))
        assert code == 1 and "extra.xml:11: error: CUnitX/A LifeMx:" in text and "did you mean LifeMax?" in text and "client build 1" in text, text
        code, text = call(extra, "--json")
        report = json.loads(text)
        assert code == 1 and report["schema_build"] == 1 and report["errors"] == 1 and report["findings"][0]["line"] == 11
        # known findings: a list of patterns, or the report of an earlier run
        for name, content in (("k.txt", "# known\nname CUnitX/A LifeM? *\n"), ("k.json", text)):
            assert call(extra, "--ignore", put(name, content))[0] == 0
        assert call(extra, "--ignore", put("k2.txt", "name CUnitX/B *\n"))[0] == 1
        # not runnable: 2
        assert call(os.path.join(tmp, "nothing"))[0] == 2 and call(os.path.join(tmp, "h.stormmod"))[0] == 2 and call()[0] == 2
        assert call(extra, "--links")[0] == 2 and call(extra, "--deps", os.path.join(tmp, "nothing"))[0] == 2
        assert call(put("packed.SC2Map", "MPQ\x1a"))[0] == 2 and call(extra, "--ignore", os.path.join(tmp, "nothing"))[0] == 2
        # a dependency folder that holds the checked files as well still turns the cross-file checks on
        alone = put("one/GameData/x.xml", '<Catalog><CUnit id="A" parent="Nobody"/></Catalog>')
        assert call(alone)[0] == 0 and call(alone, "--deps", os.path.join(tmp, "one"))[0] == 1
        # text from the file cannot control the terminal
        code, text = call(put("GameData/x.xml", '<Catalog><CUnit id="\u009b31m&#10;x"><Nope/></CUnit></Catalog>'))
        assert code == 1 and "\u009b" not in text and "\\x9b31m\\nx" in text, text
    print("gamedata_check selftest ok")
    return 0


def main(argv, schema=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("path", nargs="*", metavar="PATH")
    ap.add_argument("--deps", nargs="+", action="extend", default=[], metavar="FOLDER")
    ap.add_argument("--links", action="store_true")
    ap.add_argument("--ignore", action="append", default=[], metavar="FILE")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--errors-only", action="store_true", help="leave out the notes")
    ap.add_argument("--schema", help="another gamedata-schema-<build>.json")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return _selftest()
    if not a.path:
        ap.error("PATH or --selftest")
    if a.links and not a.deps:
        ap.error("--links needs --deps: without the files of the dependencies nearly every link looks lost")
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(errors="backslashreplace")
    try:
        files, missing = find_files(a.path)
        if not files:
            raise OSError("no GameData XML files in %s" % ", ".join(a.path))
        dependencies = find_files(a.deps)[0]
        if a.deps and not dependencies:
            raise OSError("no GameData XML files in %s" % ", ".join(a.deps))
        ignored = [known_findings(p) for p in a.ignore]
        if schema is None:
            path = a.schema or default_schema()
            if not path:
                raise OSError("%s not found; get it from the data folder of the repository or name it with --schema" % SCHEMA_NAME)
            with open(path, encoding="utf-8") as f:
                schema = Schema(json.load(f))
        checker = Checker(schema, bool(a.deps), a.links)
        own = {os.path.realpath(p) for p in files}
        for group, check in ((dependencies, False), (files, True)):
            for p in group:
                if check or os.path.realpath(p) not in own:
                    with open(p, "rb") as f:
                        checker.read(p, f.read(), check)
    except (OSError, ValueError, KeyError) as e:
        print("gamedata_check: %s" % printable(str(e)), file=sys.stderr)
        return 2
    for path, line, name in missing:
        checker.add("include", NOTE, "Includes", "Catalog", name, "the included file %s does not exist here" % name, line=line, file=path)
    found = checker.finish()
    shown = [f for f in found if not any(known(f) for known in ignored) and not (a.errors_only and f["severity"] == NOTE)]
    errors = sum(f["severity"] == ERROR for f in shown)
    if a.json:
        print(json.dumps({"schema_build": schema.build, "files": checker.files, "dependency_files": checker.dependency_files, "errors": errors,
                          "notes": len(shown) - errors, "hidden": len(found) - len(shown), "findings": shown}, indent=1))
        return 1 if errors else 0
    for f in shown:
        place = " ".join(printable(x) for x in (f["entry"], f["path"]) if x)
        print("%s:%d: %s: %s%s%s [%s]" % (printable(f["file"]), f["line"], f["severity"], place + ": " if place else "", printable(f["message"]),
                                          "; did you mean %s?" % printable(f["suggestion"]) if f["suggestion"] else "", f["kind"]))
    print("%d files: %d errors, %d notes%s. Schema: client build %s; names that a later build added are reported as unknown." % (
        checker.files, errors, len(shown) - errors, ", %d not shown" % (len(found) - len(shown)) if len(found) > len(shown) else "", schema.build))
    return 1 if errors else 0


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except BrokenPipeError:                             # output cut by head or a pager
        os.dup2(os.open(os.devnull, os.O_WRONLY), 1)
        sys.exit(1)
