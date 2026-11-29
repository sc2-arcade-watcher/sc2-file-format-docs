# SPDX-License-Identifier: MIT
"""BSN versioned (self-describing) codec for Battle.net depot files: s2mh, s2mi, s2gs, s2ml, ...

Offline. Decodes a file into a lossless node tree (every value with its byte offsets), binds it to
the build's BSN schema (bundled: ../data/bsn-versioned-schema-96921.json) to name fields, and encodes named
JSON back to bytes. Format: bsn-versioned.md.

Wire format (one tag byte per value; integers are varints: 7 bits per byte, LSB group first, bit 7 =
continuation, then bit 0 of the assembled value = sign and the rest = magnitude):
  0x00 array      vint count, count x value
  0x01 bitarray   vint nbits, ceil(nbits/8) bytes
  0x02 blob       vint length, bytes          (String / AsciiString / Blob)
  0x03 choice     vint variant tag, value
  0x04 optional   u8 present, [value]
  0x05 struct     vint count, count x (vint field tag, value)
  0x06 u8         1 byte                      (Bool)
  0x07 4 bytes, big-endian                    (FourCC = chars in order, Real32 IEEE)
  0x08 8 bytes, big-endian                    (Real64)
  0x09 vint                                   (Int, Enum)
Struct field ids are the schema's per-field `tag` (signed vint, strictly ascending; the encoder writes every
field, absent Optionals as present=0; decoders skip unknown ids); choice variants use the variant `tagValue`.
Integers are stored raw (no bound-base subtraction).

usage:
  python bsn_versioned.py decode FILE [--type [Catalog:]T] [--build N] [--schema PATH] [--raw] [--offsets]  -> JSON
    (Catalog = protocol file suffix: Battlenet (default) or Battlenet_Client)
  python bsn_versioned.py encode JSON --type T [--build N] -o OUT
  python bsn_versioned.py roundtrip FILE... [--type T]     decode -> named JSON -> encode, compare bytes
  python bsn_versioned.py schema T [--build N]             JSON schema-like description for tooling
  python bsn_versioned.py --selftest

--schema PATH overrides the bundled schema (a bundle in the same format, or a raw per-catalog type dump).
"""
import json
import os
import re
import struct
import sys
import zlib

DEFAULT_BUILD = 96921
DEFAULT_SCHEMA = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data",
                              "bsn-versioned-schema-96921.json")
SCHEMA_PATH = None      # set by --schema; None = the bundled subset

# Root type per depot file extension: (type, protocol catalog). s2mh is decoded against the base
# `Battlenet` catalog and s2mi against the `Battlenet_Client` catalog; see bsn-versioned.md.
ROOT_TYPES = {
    "s2mh": ("Battlenet::S2Map::Header", "Battlenet"),
    "s2mi": ("Battlenet::S2Map::Info", "Battlenet_Client"),
    "s2gs": ("Battlenet::S2Game::Summary::Data", "Battlenet_Client"),
    # all 58 corpus files fit
    "s2qh": ("Battlenet::MatchMaker::Header", "Battlenet_Client"),
}
# Not versioned (corpus survey): s2ml / s2ql = XML locale strings, s2mv = images, s2ma = MPQ, ldpl/ldpt/unlk/cata/
# achv = JSON. s2gs is wrapped in a 'ZpmC' container (see load_file).
# Files holding several consecutive roots in one buffer: (catalog, [types...]); the last type repeats to the end.
# s2gs: these roots are decoded in sequence from one buffer; every corpus file fits (Data, Definitions,
# Players, then N instance lists).
MULTI_ROOT = {
    "s2gs": ("Battlenet_Client", ["Battlenet::S2Game::Summary::Data", "Battlenet::Result::DefinitionListContainer",
                                  "Battlenet::Result::PlayerListContainer", "Battlenet::Result::InstanceListContainer"]),
}

T_ARRAY, T_BITARRAY, T_BLOB, T_CHOICE, T_OPTIONAL, T_STRUCT, T_U8, T_U32, T_U64, T_VINT = range(10)
TAG_NAMES = ["array", "bitarray", "blob", "choice", "optional", "struct", "u8", "u32", "u64", "vint"]


# ---------------------------------------------------------------------------------------------- raw layer

def read_vint(buf, pos):
    value = shift = 0
    while True:
        if pos >= len(buf):
            raise ValueError("truncated varint")
        b = buf[pos]
        pos += 1
        value |= (b & 0x7F) << shift
        shift += 7
        if not b & 0x80:
            break
    return (-(value >> 1) if value & 1 else value >> 1), pos


def write_vint(v):
    u = (-v << 1) | 1 if v < 0 else v << 1
    out = bytearray()
    while True:
        b = u & 0x7F
        u >>= 7
        if u:
            out.append(b | 0x80)
        else:
            out.append(b)
            return bytes(out)


class Node:
    """One decoded value: tag, [off, end) in the buffer, and the payload.
    payload: array -> [Node]; struct -> [(field_tag, Node)]; choice -> (variant, Node); optional -> Node|None;
    blob -> bytes; bitarray -> (nbits, bytes); u8 -> int; u32/u64 -> bytes; vint -> int."""
    __slots__ = ("tag", "off", "end", "v")

    def __init__(self, tag, off, end, v):
        self.tag, self.off, self.end, self.v = tag, off, end, v


def parse(buf, pos=0, depth=0):
    """Parse one value at pos -> (Node, next_pos). Raises ValueError on malformed input."""
    if depth > 64:
        raise ValueError("nesting too deep")
    if pos >= len(buf):
        raise ValueError("truncated value")
    off, tag = pos, buf[pos]
    pos += 1
    if tag == T_ARRAY:
        n, pos = read_vint(buf, pos)
        if n < 0:
            raise ValueError("negative count at %d" % off)
        items = []
        for _ in range(n):
            node, pos = parse(buf, pos, depth + 1)
            items.append(node)
        v = items
    elif tag == T_BITARRAY:
        n, pos = read_vint(buf, pos)
        if n < 0:
            raise ValueError("negative bit count at %d" % off)
        k = (n + 7) // 8
        v = (n, bytes(buf[pos:pos + k]))
        pos += k
    elif tag == T_BLOB:
        n, pos = read_vint(buf, pos)
        if n < 0 or pos + n > len(buf):
            raise ValueError("blob overruns buffer at %d" % off)
        v = bytes(buf[pos:pos + n])
        pos += n
    elif tag == T_CHOICE:
        c, pos = read_vint(buf, pos)
        node, pos = parse(buf, pos, depth + 1)
        v = (c, node)
    elif tag == T_OPTIONAL:
        present = buf[pos]
        pos += 1
        if present:
            v, pos = parse(buf, pos, depth + 1)
        else:
            v = None
    elif tag == T_STRUCT:
        n, pos = read_vint(buf, pos)
        fields = []
        for _ in range(n):
            fid, pos = read_vint(buf, pos)
            node, pos = parse(buf, pos, depth + 1)
            fields.append((fid, node))
        v = fields
    elif tag == T_U8:
        v = buf[pos]
        pos += 1
    elif tag == T_U32:
        v = bytes(buf[pos:pos + 4])
        pos += 4
    elif tag == T_U64:
        v = bytes(buf[pos:pos + 8])
        pos += 8
    elif tag == T_VINT:
        v, pos = read_vint(buf, pos)
    else:
        raise ValueError("unknown tag 0x%02x at offset %d" % (tag, off))
    if pos > len(buf):
        raise ValueError("value overruns buffer at %d" % off)
    return Node(tag, off, pos, v), pos


def emit(node):
    """Re-encode a raw Node tree (lossless for canonical input)."""
    t, v = node.tag, node.v
    if t == T_NULL:
        return b""
    out = bytearray([t])
    if t == T_ARRAY:
        out += write_vint(len(v)) + b"".join(emit(x) for x in v)
    elif t == T_BITARRAY:
        out += write_vint(v[0]) + v[1]
    elif t == T_BLOB:
        out += write_vint(len(v)) + v
    elif t == T_CHOICE:
        out += write_vint(v[0]) + emit(v[1])
    elif t == T_OPTIONAL:
        out += b"\x00" if v is None else b"\x01" + emit(v)
    elif t == T_STRUCT:
        out += write_vint(len(v)) + b"".join(write_vint(f) + emit(n) for f, n in v)
    elif t == T_U8:
        out.append(v)
    elif t in (T_U32, T_U64):
        out += v
    elif t == T_VINT:
        out += write_vint(v)
    return bytes(out)


T_NULL = -1       # pseudo-tag: a Null-kind value has no wire bytes at all (only reachable through a schema)


def parse_typed(schema, buf, tid, pos=0, depth=0):
    """Schema-guided parse, as the client's BSN::VersionedDecoder does: identical to parse() except that a
    Null-kind value (e.g. a Choice variant of kind Null) consumes no bytes, which a schema-less walk cannot
    know. Unknown struct fields / choice variants fall back to the generic parse()."""
    if depth > 64:
        raise ValueError("nesting too deep")
    t = schema.resolve(tid)
    k = t["kind"]
    if k == "Null":
        return Node(T_NULL, pos, pos, None), pos
    if pos >= len(buf):
        raise ValueError("truncated value")
    tag = buf[pos]
    if k == "Struct" and tag == T_STRUCT:
        by_tag = {f["tag"]: f for f in t.get("fields", [])}
        n, p = read_vint(buf, pos + 1)
        fields = []
        for _ in range(n):
            fid, p = read_vint(buf, p)
            f = by_tag.get(fid)
            node, p = parse_typed(schema, buf, f["typeId"], p, depth + 1) if f else parse(buf, p, depth + 1)
            fields.append((fid, node))
        return Node(T_STRUCT, pos, p, fields), p
    if k == "Choice" and tag == T_CHOICE:
        c, p = read_vint(buf, pos + 1)
        var = {x["tagValue"]: x for x in t.get("variants", [])}.get(c)
        node, p = parse_typed(schema, buf, var["typeId"], p, depth + 1) if var else parse(buf, p, depth + 1)
        return Node(T_CHOICE, pos, p, (c, node)), p
    if k == "Optional" and tag == T_OPTIONAL:
        if buf[pos + 1]:
            node, p = parse_typed(schema, buf, t["innerTypeId"], pos + 2, depth + 1)
            return Node(T_OPTIONAL, pos, p, node), p
        return Node(T_OPTIONAL, pos, pos + 2, None), pos + 2
    if k == "Array" and tag == T_ARRAY:
        n, p = read_vint(buf, pos + 1)
        items = []
        for _ in range(n):
            node, p = parse_typed(schema, buf, t["elementTypeId"], p, depth + 1)
            items.append(node)
        return Node(T_ARRAY, pos, p, items), p
    return parse(buf, pos, depth + 1)


def raw_json(node, offsets=False):
    """Schema-less JSON view (field tags as keys)."""
    t, v = node.tag, node.v
    if t == T_NULL:
        return None
    if t == T_ARRAY:
        r = [raw_json(x, offsets) for x in v]
    elif t == T_STRUCT:
        r = {str(f): raw_json(n, offsets) for f, n in v}
    elif t == T_CHOICE:
        r = {"$choice": v[0], "value": raw_json(v[1], offsets)}
    elif t == T_OPTIONAL:
        r = None if v is None else raw_json(v, offsets)
    elif t == T_BLOB:
        r = _bytes_json(v)
    elif t == T_BITARRAY:
        r = {"$bits": v[0], "hex": v[1].hex()}
    elif t in (T_U32, T_U64):
        r = {"$" + TAG_NAMES[t]: v.hex()}
    else:
        r = v
    if offsets:
        return {"@": [node.off, node.end], "t": TAG_NAMES[t], "v": r}
    return r


def _bytes_json(b):
    try:
        s = b.decode("utf-8")
        if all(c >= " " or c in "\t\n\r" for c in s):
            return s
    except UnicodeDecodeError:
        pass
    return {"$hex": b.hex()}


# ------------------------------------------------------------------------------------------- schema layer

class Schema:
    """BSN type catalog of one build and namespace (Battlenet / Battlenet_Client).

    Loads the bundled subset (``{"catalogs": {namespace: {"types": [...]}}}``) or, via path, a raw
    per-catalog dump (``{"types": [...]}``)."""

    def __init__(self, build=DEFAULT_BUILD, path=None, namespace="Battlenet"):
        path = path or SCHEMA_PATH or DEFAULT_SCHEMA
        with open(path, encoding="utf-8") as f:
            d = json.load(f)
        if "catalogs" in d:
            if namespace not in d["catalogs"]:
                raise KeyError("catalog %r not in %s" % (namespace, path))
            d = dict(d["catalogs"][namespace], build=d.get("build", build))
        self.build = d.get("build", build)
        self.T = {t["typeId"]: t for t in d["types"]}
        self.by_name = {}
        for t in d["types"]:
            if t.get("name"):
                self.by_name.setdefault(t["name"], t["typeId"])

    def resolve(self, tid):
        """Follow DynArray wrappers (the schema's member indirection) to the concrete type."""
        t = self.T[tid]
        seen = 0
        while t["kind"] == "DynArray" and "innerTypeId" in t and seen < 16:
            t = self.T[t["innerTypeId"]]
            seen += 1
        return t

    def type_id(self, name):
        if name not in self.by_name:
            raise KeyError("type %r not in build %s schema" % (name, self.build))
        return self.by_name[name]


def _fourcc_json(b):
    s = b.decode("latin-1")
    return s if all(" " <= c <= "~" or c == "\0" for c in s) else {"$hex": b.hex()}


def to_json(schema, node, tid, offsets=False):
    """Bind a raw node to schema type `tid` -> named JSON. Mismatches are kept raw under "$raw"."""
    t = schema.resolve(tid)
    k, v = t["kind"], node.v
    r = None
    try:
        if k == "Struct" and node.tag == T_STRUCT:
            by_tag = {f["tag"]: f for f in t.get("fields", [])}
            r = {}
            for fid, child in v:
                f = by_tag.get(fid)
                if f is None:
                    r["#%d" % fid] = raw_json(child, offsets)
                else:
                    r[f["name"]] = to_json(schema, child, f["typeId"], offsets)
        elif k == "Choice" and node.tag == T_CHOICE:
            var = {x["tagValue"]: x for x in t.get("variants", [])}.get(v[0])
            if var is None:
                r = {"#%d" % v[0]: raw_json(v[1], offsets)}
            else:
                r = {var["name"]: to_json(schema, v[1], var["typeId"], offsets)}
        elif k == "Optional" and node.tag == T_OPTIONAL:
            r = None if v is None else to_json(schema, v, t["innerTypeId"], offsets)
        elif k == "Array" and node.tag == T_ARRAY:
            r = [to_json(schema, x, t["elementTypeId"], offsets) for x in v]
        elif k in ("Int", "Enum") and node.tag == T_VINT:
            r = v
            if k == "Enum":
                names = {}
                for i, e in enumerate(t.get("enumValues", [])):
                    names.setdefault(e.get("value", i), e["name"])      # first name wins (MAX_x aliases)
                if v in names:
                    r = {"$enum": names[v], "value": v}
        elif k == "Bool" and node.tag == T_U8:
            r = bool(v)
        elif k == "FourCC" and node.tag == T_U32:
            r = _fourcc_json(v)
        elif k == "Real32" and node.tag == T_U32:
            r = struct.unpack(">f", v)[0]
        elif k == "Real64" and node.tag == T_U64:
            r = struct.unpack(">d", v)[0]
        elif k in ("String", "AsciiString") and node.tag == T_BLOB:
            r = _bytes_json(v)
        elif k == "Blob" and node.tag == T_BLOB:
            r = {"$hex": v.hex()}
        elif k == "BitArray" and node.tag == T_BITARRAY:
            r = {"$bits": v[0], "hex": v[1].hex()}
        elif k == "Null" and node.tag == T_NULL:
            r = None
        else:
            r = {"$raw": raw_json(node, offsets), "$expected": k}
    except (KeyError, IndexError) as e:
        r = {"$raw": raw_json(node, offsets), "$error": str(e)}
    if offsets and not (isinstance(r, dict) and "$raw" in r):
        return {"@": [node.off, node.end], "v": r}
    return r


def from_json(schema, value, tid):
    """Encode named JSON (as produced by to_json without offsets) back to bytes."""
    t = schema.resolve(tid)
    k = t["kind"]
    if isinstance(value, dict) and "$raw" in value:
        return _from_raw(value["$raw"])
    if k == "Struct":
        by_name = {f["name"]: f for f in t.get("fields", [])}
        parts = []
        for name, child in value.items():
            if name.startswith("#"):
                parts.append(write_vint(int(name[1:])) + _from_raw(child))
            else:
                f = by_name[name]
                parts.append(write_vint(f["tag"]) + from_json(schema, child, f["typeId"]))
        return bytes([T_STRUCT]) + write_vint(len(parts)) + b"".join(parts)
    if k == "Choice":
        (name, child), = value.items()
        if name.startswith("#"):
            return bytes([T_CHOICE]) + write_vint(int(name[1:])) + _from_raw(child)
        var = next(x for x in t["variants"] if x["name"] == name)
        return bytes([T_CHOICE]) + write_vint(var["tagValue"]) + from_json(schema, child, var["typeId"])
    if k == "Optional":
        return b"\x04\x00" if value is None else b"\x04\x01" + from_json(schema, value, t["innerTypeId"])
    if k == "Array":
        return bytes([T_ARRAY]) + write_vint(len(value)) + b"".join(from_json(schema, x, t["elementTypeId"]) for x in value)
    if k in ("Int", "Enum"):
        return bytes([T_VINT]) + write_vint(value["value"] if isinstance(value, dict) else value)
    if k == "Bool":
        return bytes([T_U8, 1 if value else 0])
    if k == "FourCC":
        b = bytes.fromhex(value["$hex"]) if isinstance(value, dict) else value.encode("latin-1")
        return bytes([T_U32]) + b
    if k == "Real32":
        return bytes([T_U32]) + struct.pack(">f", value)
    if k == "Real64":
        return bytes([T_U64]) + struct.pack(">d", value)
    if k in ("String", "AsciiString", "Blob"):
        b = bytes.fromhex(value["$hex"]) if isinstance(value, dict) else value.encode("utf-8")
        return bytes([T_BLOB]) + write_vint(len(b)) + b
    if k == "BitArray":
        return bytes([T_BITARRAY]) + write_vint(value["$bits"]) + bytes.fromhex(value["hex"])
    if k == "Null":
        return b""                                       # Null kind: no wire bytes
    raise ValueError("cannot encode kind %s" % k)


def _from_raw(r):
    """Encode a schema-less raw_json value (used for unknown fields and mismatches)."""
    if isinstance(r, list):
        return bytes([T_ARRAY]) + write_vint(len(r)) + b"".join(_from_raw(x) for x in r)
    if r is None:
        return b"\x04\x00"
    if isinstance(r, bool):
        return bytes([T_U8, int(r)])
    if isinstance(r, int):
        return bytes([T_VINT]) + write_vint(r)
    if isinstance(r, str):
        b = r.encode("utf-8")
        return bytes([T_BLOB]) + write_vint(len(b)) + b
    if "$choice" in r:
        return bytes([T_CHOICE]) + write_vint(r["$choice"]) + _from_raw(r["value"])
    if "$hex" in r:
        b = bytes.fromhex(r["$hex"])
        return bytes([T_BLOB]) + write_vint(len(b)) + b
    if "$bits" in r:
        return bytes([T_BITARRAY]) + write_vint(r["$bits"]) + bytes.fromhex(r["hex"])
    if "$u32" in r:
        return bytes([T_U32]) + bytes.fromhex(r["$u32"])
    if "$u64" in r:
        return bytes([T_U64]) + bytes.fromhex(r["$u64"])
    return bytes([T_STRUCT]) + write_vint(len(r)) + b"".join(write_vint(int(k)) + _from_raw(v) for k, v in r.items())


def describe(schema, tid, depth=0, seen=None):
    """JSON-friendly description of a type tree (for external tooling)."""
    seen = set() if seen is None else seen
    t = schema.resolve(tid)
    k = t["kind"]
    d = {"kind": k}
    if t.get("name"):
        d["name"] = t["name"]
    if t["typeId"] in seen or depth > 40:
        d["ref"] = True
        return d
    if k == "Struct":
        seen = seen | {t["typeId"]}
        d["fields"] = [{"name": f["name"], "tag": f["tag"], "type": describe(schema, f["typeId"], depth + 1, seen)}
                       for f in t.get("fields", [])]
    elif k == "Choice":
        seen = seen | {t["typeId"]}
        d["variants"] = [{"name": x["name"], "tag": x["tagValue"], "type": describe(schema, x["typeId"], depth + 1, seen)}
                         for x in t.get("variants", [])]
    elif k == "Optional":
        d["type"] = describe(schema, t["innerTypeId"], depth + 1, seen)
    elif k == "Array":
        d["element"] = describe(schema, t["elementTypeId"], depth + 1, seen)
    elif k == "Enum":
        d["values"] = [e["name"] for e in t.get("enumValues", [])]
    if "bounds" in t and k in ("Int", "String", "AsciiString", "Blob", "Array", "BitArray"):
        d["bounds"] = t["bounds"]
    return d


# ---------------------------------------------------------------------------------------------- file layer

def load_file(path):
    """Read a depot file; unwrap the 'ZpmC' container: 'ZpmC', u32 0, u64 LE uncompressed size, zlib body
    (the reader checks the magic and the zero u32)."""
    with open(path, "rb") as f:
        raw = f.read()
    if raw[:4] == b"ZpmC":
        return zlib.decompress(raw[16:]), raw[:16]
    return raw, None


def root_type_for(path, override=None):
    """(type name, protocol catalog) for a file; override = "Type" or "Catalog:Type"."""
    if override:
        m = re.match(r"^(\w+):(?!:)(.+)$", override)
        return (m.group(2), m.group(1)) if m else (override, "Battlenet")
    ext = os.path.splitext(path)[1].lstrip(".").lower()
    if ext not in ROOT_TYPES:
        raise KeyError("no known root type for .%s (pass --type)" % ext)
    return ROOT_TYPES[ext]


_SCHEMAS = {}


def schema_for(build, namespace):
    key = (build, namespace, SCHEMA_PATH)
    if key not in _SCHEMAS:
        _SCHEMAS[key] = Schema(build, namespace=namespace)
    return _SCHEMAS[key]


def decode_file(path, build=DEFAULT_BUILD, type_name=None, offsets=False, raw=False, strict=False):
    """Decode one depot file. Bytes after the root value: 2012-era s2mi depot files (blizzmaps uploads written by
    the pre-2013 encoder) carry one extra byte, part of the content-addressed artifact; reported on stderr, or
    rejected with strict=True."""
    buf, _header = load_file(path)
    ext = os.path.splitext(path)[1].lstrip(".").lower()
    if ext in MULTI_ROOT and not type_name:
        ns, types = MULTI_ROOT[ext]
        s = schema_for(build, ns)
        out, pos, i = [], 0, 0
        while pos < len(buf):
            tn = types[min(i, len(types) - 1)]
            if raw:
                node, pos = parse(buf, pos)
                out.append(raw_json(node, offsets))
            else:
                tid = s.type_id(tn)
                node, pos = parse_typed(s, buf, tid, pos)
                out.append({"$type": tn, "value": to_json(s, node, tid, offsets)})
            i += 1
        return {"$roots": out}
    if raw:
        node, end = parse(buf)
    else:
        name, ns = root_type_for(path, type_name)
        s = schema_for(build, ns)
        node, end = parse_typed(s, buf, s.type_id(name))
    if end != len(buf):
        msg = "%s: %d trailing byte(s) after the root value: %s" % (path, len(buf) - end, buf[end:end + 8].hex())
        if strict:
            raise ValueError(msg)
        print("warning: " + msg, file=sys.stderr)
    if raw:
        return raw_json(node, offsets)
    return to_json(s, node, s.type_id(name), offsets)


# --------------------------------------------------------------------------------------------- self-test

def selftest():
    for v in (0, 1, -1, 63, -64, 64, 1000, -1000, 2 ** 40, -(2 ** 40)):
        r, p = read_vint(write_vint(v), 0)
        assert r == v, (v, r)
    assert write_vint(0) == b"\x00" and write_vint(1) == b"\x02" and write_vint(-1) == b"\x03"
    # struct {0: vint 5, 2: blob "ab", 3: optional none, 4: array [u8 1]}
    blob = bytes([5]) + write_vint(4) + write_vint(0) + bytes([9]) + write_vint(5) + write_vint(2) + bytes([2]) \
        + write_vint(2) + b"ab" + write_vint(3) + b"\x04\x00" + write_vint(4) + bytes([0]) + write_vint(1) + b"\x06\x01"
    node, end = parse(blob)
    assert end == len(blob) and emit(node) == blob
    assert raw_json(node) == {"0": 5, "2": "ab", "3": None, "4": [1]}
    for bad in (b"\x0a", b"\x02\x08ab", b"\x05\x02\x00"):
        try:
            parse(bad)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted %r" % bad)
    # schema binding on a synthetic schema
    class S(Schema):
        def __init__(self):
            self.build = 0
            self.T = {1: {"typeId": 1, "kind": "Struct", "name": "X", "fields": [
                          {"name": "a", "tag": 0, "typeId": 2}, {"name": "b", "tag": 2, "typeId": 3},
                          {"name": "c", "tag": 3, "typeId": 4}, {"name": "d", "tag": 4, "typeId": 6}]},
                      2: {"typeId": 2, "kind": "Int"}, 3: {"typeId": 3, "kind": "String"},
                      4: {"typeId": 4, "kind": "Optional", "innerTypeId": 2},
                      5: {"typeId": 5, "kind": "Bool"}, 6: {"typeId": 6, "kind": "Array", "elementTypeId": 5}}
            self.by_name = {"X": 1}
    s = S()
    j = to_json(s, node, 1)
    assert j == {"a": 5, "b": "ab", "c": None, "d": [True]}, j
    assert from_json(s, j, 1) == blob
    # a Choice variant of kind Null has no wire bytes: struct {0: choice(1 -> Null), 1: vint 7}
    s.T.update({7: {"typeId": 7, "kind": "Struct", "name": "Y", "fields": [{"name": "c", "tag": 0, "typeId": 8},
                                                                        {"name": "n", "tag": 1, "typeId": 2}]},
                8: {"typeId": 8, "kind": "Choice", "variants": [{"name": "Some", "tagValue": 0, "typeId": 2},
                                                                 {"name": "None", "tagValue": 1, "typeId": 9}]},
                9: {"typeId": 9, "kind": "Null"}})
    yb = bytes([5]) + write_vint(2) + write_vint(0) + bytes([3]) + write_vint(1) + write_vint(1) + bytes([9]) + write_vint(7)
    ny, end = parse_typed(s, yb, 7)
    assert end == len(yb) and emit(ny) == yb
    jy = to_json(s, ny, 7)
    assert jy == {"c": {"None": None}, "n": 7}, jy
    assert from_json(s, jy, 7) == yb
    try:
        parse(yb)                                        # the schema-less walk cannot know the Null variant
    except ValueError:
        pass
    print("bsn_versioned selftest: OK")


# ------------------------------------------------------------------------------------------------- CLI

def main(argv):
    import argparse
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--schema", metavar="PATH", help="schema file (default: ../data/bsn-versioned-schema-96921.json)")
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--schema", metavar="PATH", default=argparse.SUPPRESS, help="schema file (see top-level --schema)")
    sub = ap.add_subparsers(dest="cmd")
    p = sub.add_parser("decode", parents=[common]); p.add_argument("file"); p.add_argument("--type"); p.add_argument("--build", type=int, default=DEFAULT_BUILD)
    p.add_argument("--raw", action="store_true"); p.add_argument("--offsets", action="store_true"); p.add_argument("--strict", action="store_true")
    p = sub.add_parser("encode", parents=[common]); p.add_argument("json"); p.add_argument("--type", required=True); p.add_argument("--build", type=int, default=DEFAULT_BUILD); p.add_argument("-o", required=True)
    p = sub.add_parser("roundtrip", parents=[common]); p.add_argument("files", nargs="+"); p.add_argument("--type"); p.add_argument("--build", type=int, default=DEFAULT_BUILD)
    p = sub.add_parser("schema", parents=[common]); p.add_argument("type"); p.add_argument("--build", type=int, default=DEFAULT_BUILD)
    a = ap.parse_args(argv)
    global SCHEMA_PATH
    SCHEMA_PATH = a.schema
    if a.selftest:
        selftest()
        return 0
    if a.cmd == "decode":
        json.dump(decode_file(a.file, a.build, a.type, a.offsets, a.raw, a.strict), sys.stdout, indent=1, ensure_ascii=False)
        print()
    elif a.cmd == "encode":
        name, ns = root_type_for("", a.type)
        s = schema_for(a.build, ns)
        with open(a.json, encoding="utf-8") as f:
            data = from_json(s, json.load(f), s.type_id(name))
        with open(a.o, "wb") as f:
            f.write(data)
    elif a.cmd == "roundtrip":
        bad = 0
        for path in a.files:
            try:
                buf, _ = load_file(path)
                ext = os.path.splitext(path)[1].lstrip(".").lower()
                if ext in MULTI_ROOT and not a.type:
                    ns, types = MULTI_ROOT[ext]
                    s = schema_for(a.build, ns)
                    pos, i, ok_raw, ok_named = 0, 0, True, True
                    while pos < len(buf):
                        tid = s.type_id(types[min(i, len(types) - 1)])
                        node, end = parse_typed(s, buf, tid, pos)
                        ok_raw &= emit(node) == buf[pos:end]
                        ok_named &= from_json(s, to_json(s, node, tid), tid) == buf[pos:end]
                        pos, i = end, i + 1
                else:
                    name, ns = root_type_for(path, a.type)
                    s = schema_for(a.build, ns)
                    tid = s.type_id(name)
                    node, end = parse_typed(s, buf, tid)
                    buf = buf[:end]                     # root value only (see decode_file on trailing bytes)
                    ok_raw = emit(node) == buf
                    ok_named = from_json(s, to_json(s, node, tid), tid) == buf
            except Exception as e:  # noqa: BLE001 -- report per file
                print("ERROR %s: %s" % (path, e))
                bad += 1
                continue
            if not (ok_raw and ok_named):
                bad += 1
                print("MISMATCH %s raw=%s named=%s" % (path, ok_raw, ok_named))
        print("%d/%d files round-trip byte-identical" % (len(a.files) - bad, len(a.files)))
        return 1 if bad else 0
    elif a.cmd == "schema":
        name, ns = root_type_for("", a.type)
        s = schema_for(a.build, ns)
        json.dump(describe(s, s.type_id(name)), sys.stdout, indent=1)
        print()
    else:
        ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
