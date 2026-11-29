#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""bnet_cache.py -- read the Battle.net depot cache that the SC2 client keeps on disk, and resolve / fetch depot files.

The client's cache is only ever read. Downloads (opt-in: `fetch`, or `Store(fetch=True)` from other scripts) go to a
separate local store in the same layout (default `./bnet_store`, or $SC2_BNET_STORE / --store), SHA-256 verified
before they are kept.

Layout (see depot-cache.md; observed on S2C 5.0.15.96921):
  <root>\\Cache\\<h[0:2]>\\<h[2:4]>\\<sha256>.<usage>
    content-addressed: the filename equals the SHA-256 of the stored bytes; bodies are stored as served
  <root>\\Cache\\TMP\\, <root>\\Cache\\Download\\
    in-flight / failed downloads
  <root>\\index
    u32 version 1, then 97-byte records to EOF:
    {u64 size, u64 lastAccess_us (Unix epoch), u32 usage FourCC (LE), char[77] path}
  <root>\\s2sites
    GameSite ping history: "<SITE>=v@unixSec[:a.b],..." and "IN_GAME_<SITE>=..."
  <root> = %ProgramData%\\Blizzard Entertainment\\Battle.net

Bodies:
- "ZpmC" container: u32 magic, u32 0, u64 size, then zlib.
- pfty: usually ZpmC around protobuf, repeated field 1 = {1 category, 2 regex}; one older plain-text variant.
- xml / s2 / s2ml / s2ql: l10n XML.
- s2mh / s2mi / s2gs / s2qh: BSN versioned, decoded with bsn_versioned.py (see bsn-versioned.md).

usage:
  python bnet_cache.py index  [ROOT]           summary of the index (counts by usage, time range)
  python bnet_cache.py verify [ROOT]           re-hash Cache\\ files; report bad, missing, unindexed
  python bnet_cache.py show FILE               unwrap / decode one cached file
  python bnet_cache.py s2sites [ROOT]          parse the GameSite ping history
  python bnet_cache.py portraits [ROOT] [--tag PORT] [--program S2] [--id N ...] [--out DIR] [--list] [--json]
                                                       [--ldpt SHA] [--locale zhCN] [--gamedata [DIR]]
                                                       unlockable id -> name + atlas cell (PNG), see depot-cache.md
  python bnet_cache.py find  HANDLE|SHA.USAGE [--cache DIR ...]   locate a file in the caches / flat dirs
  python bnet_cache.py fetch HANDLE|SHA.USAGE [--region CN] [--store DIR]
                                                       download from the depot into the store (see depot-cache.md)
  python bnet_cache.py --selftest

Resolver (`Store`, used by s2gs_summary.py): a file `<sha256>.<usage>` is looked up in each search root, as the client
layout (`<root>/Cache/<h[0:2]>/<h[2:4]>/<sha>.<usage>`, also with `<root>` = the Cache dir) or flat (`<root>/<sha>.<usage>`),
then -- only with fetch enabled -- downloaded as `<base>/<sha256>.<usage>` from the region's depot
(depot-cache.md):
  SC2 files      US / EU / KR  http://{us,eu,kr}-s2-depot.classic.blizzard.com:80   (handle region XX -> us)
                 CN            http://cn-s2-depot.necdn.leihuo.netease.com:80
  Battle.net     Global        https://prod.depot.battle.net      (distribution blobs, e.g. `.bpk`; not SC2-specific)
                 CN            https://prod.depot.battlenet.com.cn
The client's own `<region>.depot.battle.net:1119` hosts did not resolve on 2026-11-12 and are not used.
A HANDLE is the 40-byte Cache::Handle as 80 hex chars: usage FourCC, region FourCC, SHA-256 (depot-cache.md).

Unlockables (portraits; see depot-cache.md): a `.unlk` catalogue (concatenated JSON: header {m_programId, m_typeTag,
m_unlockableCount}, then entries {m_unlockableId, m_name {m_id, m_fileIndex}, m_imageHandle {m_offset,
m_textureFileIndex}, m_uiOrderHint, m_flags}); an `ldpt` atlas list ({m_count, m_usage}, then per atlas {m_cacheHandle}
(hex of the 40-byte handle, usage wafl) and {m_textureFileIndex, m_textureCols, m_textureRows}); `wafl` images (DDS /
PNG, decoded with Pillow); the name table is the `s2ql` whose <e id> set equals the catalogue's name ids. The cache
does not record which stream an ldpt / s2ql came from, so both are chosen by rule; if the fitting atlas lists
disagree the command fails rather than guess.
"""
import argparse
import collections
import datetime
import hashlib
import html
import io
import json
import os
import re
import struct
import subprocess
import sys
import zlib

DEFAULT_ROOT = os.path.join(os.environ.get("ProgramData", r"C:\ProgramData"), "Blizzard Entertainment", "Battle.net")
REC = 97
STORE = os.environ.get("SC2_BNET_STORE") or os.path.abspath("bnet_store")   # download store for `fetch`
# Extra directories searched by default by find / fetch, s2gs_summary.py and map_titles.py: $SC2_CACHE_DIRS, a list
# separated by os.pathsep (":" on POSIX, ";" on Windows). Empty when unset.
LOCAL_ROOTS = [d for d in os.environ.get("SC2_CACHE_DIRS", "").split(os.pathsep) if d]


def local_roots():
    """The LOCAL_ROOTS that exist on this machine."""
    return [d for d in LOCAL_ROOTS if os.path.isdir(d)]
# Depot base URLs used for downloads (see depot-cache.md). The client's own host table also names
# `<region>.depot.battle.net:1119` primaries; those did not resolve on 2026-11-12, so only these are used.
DEPOT_HOSTS = {   # SC2 game files (s2gs, s2ml, s2mh, s2qh, unlk, ...)
    "US": ["http://us-s2-depot.classic.blizzard.com:80"],
    "EU": ["http://eu-s2-depot.classic.blizzard.com:80"],
    "KR": ["http://kr-s2-depot.classic.blizzard.com:80"],
    "CN": ["http://cn-s2-depot.necdn.leihuo.netease.com:80"],
}
REGION_ALIAS = {"XX": "US"}   # the client's default region code; its useAlt host is the US one
BLOB_HOSTS = {   # Battle.net distribution blobs, not SC2-specific
    "GLOBAL": ["https://prod.depot.battle.net"],
    "CN": ["https://prod.depot.battlenet.com.cn"],
}
BLOB_USAGES = {"bpk"}


def depot_hosts(region, usage=None):
    """Base URLs for a file of this usage in this region; ValueError for a region with no known depot."""
    region = REGION_ALIAS.get((region or "US").upper(), (region or "US").upper())
    if (usage or "").lower() in BLOB_USAGES:
        return BLOB_HOSTS["CN" if region == "CN" else "GLOBAL"]
    if region not in DEPOT_HOSTS:
        raise ValueError("no depot known for region %r (known: %s)" % (region, ", ".join(sorted(DEPOT_HOSTS))))
    return DEPOT_HOSTS[region]


def parse_handle(text):
    """'HANDLE80HEX' or 'sha.usage' -> (usage, region or None, sha). Leading NULs of the FourCCs are dropped."""
    t = text.strip().lower()
    if "." in t:
        sha, usage = t.split(".", 1)
        if not re.fullmatch(r"[0-9a-f]{64}", sha):
            raise ValueError("not a sha256: %s" % sha)
        return usage, None, sha
    if re.fullmatch(r"[0-9a-f]{64}", t):
        raise ValueError("a bare SHA-256 needs its usage: SHA.USAGE (e.g. SHA.s2gs)")
    if not re.fullmatch(r"[0-9a-f]{80}", t):
        raise ValueError("expected 80 hex chars (40-byte Cache::Handle) or SHA.USAGE")
    raw = bytes.fromhex(t)
    try:
        return (raw[:4].lstrip(b"\0").decode("ascii").lower(), raw[4:8].lstrip(b"\0").decode("ascii").upper(),
                raw[8:].hex())
    except UnicodeDecodeError:
        raise ValueError("not a Cache::Handle: usage / region FourCCs are not ASCII") from None


TIMEOUTS_BEFORE_DEAD = 3


def failure_kind(e):
    """A download exception -> 'http' (the server answered, e.g. 404), 'timeout', or 'unreachable' (DNS / refused /
    no route). urllib wraps connect errors in URLError(reason); read timeouts are raised bare.
    https://docs.python.org/3/library/urllib.error.html, https://docs.python.org/3/library/socket.html#exceptions"""
    import socket
    import urllib.error
    if isinstance(e, urllib.error.HTTPError):
        return "http"
    reason = e.reason if isinstance(e, urllib.error.URLError) else e
    if isinstance(reason, (TimeoutError, socket.timeout)):   # socket.timeout is TimeoutError since 3.10
        return "timeout"
    if isinstance(reason, (socket.gaierror, ConnectionError, OSError)):
        return "unreachable"
    return "http" if "404" in str(e) else "unreachable"


class Store:
    """Content-addressed lookup over search roots, plus an optional SHA-verified depot download into `store`."""

    def __init__(self, roots=(), store=STORE, fetch=False, opener=None, log=None):
        self.roots = [r for r in roots if r] + [store]
        self.store, self.fetch, self.log = store, fetch, log or (lambda m: print(m, file=sys.stderr))
        self.opener = opener or (lambda url: __import__("urllib.request").request.urlopen(url, timeout=20).read())
        self.fetched, self.failed, self.dead = [], [], set()   # dead: hosts skipped for the rest of this session
        self.timeouts = collections.Counter()   # consecutive timeouts per host

    def find(self, sha, usage):
        sha, usage = sha.lower(), usage.lower()
        name = "%s.%s" % (sha, usage)
        for r in self.roots:
            for p in (os.path.join(r, "Cache", sha[:2], sha[2:4], name), os.path.join(r, sha[:2], sha[2:4], name),
                      os.path.join(r, name)):
                if os.path.isfile(p):
                    return p
        return None

    def get(self, sha, usage, region=None):
        """Path of <sha>.<usage>, downloading it when allowed; None when unavailable."""
        p = self.find(sha, usage)
        if p or not self.fetch or sha == "0" * 64:
            return p
        try:
            hosts = depot_hosts(region, usage)
        except ValueError as e:
            self.log("fetch %s.%s: %s" % (sha[:12], usage, e))
            hosts = []
        for host in hosts:
            if host in self.dead:
                continue
            url = "%s/%s.%s" % (host, sha.lower(), usage.lower())
            try:
                data = self.opener(url)
            except Exception as e:  # noqa: BLE001 -- any network failure moves on to the next host
                self.log("fetch %s: %s" % (url, str(e)[:80]))
                kind = failure_kind(e)
                if kind == "timeout":
                    # Transient on 2026-11-12: every timed-out CN file fetched fine on a later run (55 / 55). Only a
                    # run of timeouts in a row disables the host.
                    self.timeouts[host] += 1
                    if self.timeouts[host] >= TIMEOUTS_BEFORE_DEAD:
                        self.dead.add(host)
                elif kind == "unreachable":
                    self.dead.add(host)
                continue
            self.timeouts[host] = 0
            if hashlib.sha256(data).hexdigest() != sha.lower():
                self.log("fetch %s: SHA-256 mismatch, dropped" % url)
                continue
            dst = os.path.join(self.store, "Cache", sha[:2], sha[2:4], "%s.%s" % (sha.lower(), usage.lower()))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "wb") as fh:
                fh.write(data)
            self.fetched.append(dst)
            return dst
        self.failed.append((sha, usage))
        return None

    def read(self, sha, usage, region=None):
        p = self.get(sha, usage, region)
        return open(p, "rb").read() if p else None
VERSIONED = {"s2mh", "s2mi", "s2gs", "s2qh"}


def parse_index(data):
    if len(data) < 4 or (len(data) - 4) % REC:
        raise ValueError("index size %d is not 4 + n*%d" % (len(data), REC))
    ver = struct.unpack_from("<I", data, 0)[0]
    out = []
    for p in range(4, len(data), REC):
        size, t, u = struct.unpack_from("<QQI", data, p)
        path = data[p + 20:p + REC].split(b"\0")[0].decode("ascii", "replace")
        usage = u.to_bytes(4, "big").lstrip(b"\0").decode("ascii", "replace")
        out.append({"size": size, "lastAccess_us": t, "usage": usage, "path": path})
    return ver, out


def unwrap(body):
    if body[:4] == b"ZpmC":
        _, ver, n = struct.unpack_from("<4sIQ", body, 0)
        if ver != 0:
            raise ValueError("ZpmC version %d" % ver)
        out = zlib.decompress(body[16:])
        if len(out) != n:
            raise ValueError("ZpmC size %d != %d" % (len(out), n))
        return out, True
    return body, False


def _pb_varint(b, p):
    v = s = 0
    while True:
        x = b[p]
        p += 1
        v |= (x & 0x7F) << s
        s += 7
        if not x & 0x80:
            return v, p


def _pb_fields(b):
    p = 0
    while p < len(b):
        key, p = _pb_varint(b, p)
        fn, wt = key >> 3, key & 7
        if wt == 2:
            n, p = _pb_varint(b, p)
            yield fn, b[p:p + n]
            p += n
        elif wt == 0:
            v, p = _pb_varint(b, p)
            yield fn, v
        else:
            raise ValueError("protobuf wire type %d unsupported" % wt)


def decode_pfty(body):
    """-> list of (category, regex). Handles ZpmC+protobuf and the plain '<category> <regex>' variant."""
    data, _ = unwrap(body)
    if data[:1] == b"\x0a":
        out = []
        for fn, entry in _pb_fields(data):
            if fn != 1:
                continue
            d = dict(_pb_fields(entry))
            out.append((d.get(1, b"").decode("utf-8", "replace"), d.get(2, b"").decode("utf-8", "replace")))
        return out
    cat, _, rx = data.decode("utf-8", "replace").partition(" ")
    return [(cat, rx)]


def parse_s2sites(text):
    out = {}
    for line in text.splitlines():
        if "=" not in line:
            continue
        k, v = line.split("=", 1)
        samples = []
        for s in filter(None, v.split(",")):
            val, _, rest = s.partition("@")
            ts, _, tag = rest.partition(":")
            samples.append({"value": int(val), "time": int(ts), "tag": tag or None})
        out[k] = samples
    return out


# --- unlockables / portraits (see depot-cache.md) ---

UNLOCKABLE_FLAGS = {1: "UNLOCKED_BY_DEFAULT", 2: "HIDDEN_UNTIL_AWARDED", 4: "HIDDEN_IN_ACHIEVEMENT_UI"}  # schema enum


def fourcc(v):
    return (v & 0xFFFFFFFF).to_bytes(4, "big").lstrip(b"\0").decode("latin-1")


def read_concat_json(data):
    """Concatenated JSON values (unlk / ldpt / ldpl) -> list."""
    text, dec, i, out = data.decode("utf-8"), json.JSONDecoder(), 0, []
    while True:
        while i < len(text) and text[i].isspace():
            i += 1
        if i >= len(text):
            return out
        v, i = dec.raw_decode(text, i)
        out.append(v)


def scan_cache(root):
    """-> {usage: {sha: path}}; ROOT may be ...\\Battle.net or its Cache\\ directory."""
    cache = os.path.join(root, "Cache") if os.path.isdir(os.path.join(root, "Cache")) else root
    out = collections.defaultdict(dict)
    for d, dirs, files in os.walk(cache):
        dirs[:] = [x for x in dirs if x not in ("TMP", "Download")]
        for fn in files:
            stem, _, usage = fn.rpartition(".")
            if stem:
                out[usage.lower()][stem.lower()] = os.path.join(d, fn)
    return out


def load_catalogue(files, program="S2", tag="PORT"):
    """All `.unlk` files with this {program, tag} header, oldest first; newer entries win by id."""
    found = []
    for sha, path in files.get("unlk", {}).items():
        vals = read_concat_json(open(path, "rb").read())
        h = vals[0] if vals else {}
        if fourcc(h.get("m_typeTag", 0)) == tag and fourcc(h.get("m_programId", 0)) == program:
            if h.get("m_unlockableCount") != len(vals) - 1:
                raise ValueError("unlk %s: header counts %s, file lists %d" % (sha[:12], h.get("m_unlockableCount"),
                                                                              len(vals) - 1))
            found.append((os.path.getmtime(path), sha, vals[1:]))
    entries = {}
    for _t, _sha, ents in sorted(found):
        for e in ents:
            entries[e["m_unlockableId"] & 0xFFFFFFFF] = e
    return entries, [sha for _t, sha, _e in sorted(found)]


def parse_ldpt(data):
    vals = read_concat_json(data)
    if not vals or "m_count" not in vals[0] or (len(vals) - 1) % 2:
        raise ValueError("not an ldpt list")
    atlases = {}
    for i in range(1, len(vals), 2):
        g = vals[i + 1]
        atlases[g["m_textureFileIndex"]] = (vals[i]["m_cacheHandle"][16:].lower(), g["m_textureCols"],
                                            g["m_textureRows"])
    if len(atlases) != vals[0]["m_count"]:
        raise ValueError("ldpt: header counts %d, file lists %d" % (vals[0]["m_count"], len(atlases)))
    return atlases


def _when(path):
    return datetime.datetime.fromtimestamp(os.path.getmtime(path), datetime.timezone.utc).strftime("%Y-%m-%d %H:%M:%S")


def pick_atlas_list(files, entries, prefer=None):
    """The ldpt whose atlas count equals the texture indices the entries use, every offset inside its grid and every
    wafl present. Several fitting lists must agree, else ValueError (the cache cannot tell which stream is current);
    `prefer` (a sha prefix) selects one of the fitting lists explicitly."""
    used = {e["m_imageHandle"]["m_textureFileIndex"] for e in entries.values()}
    fits = []
    for sha, path in files.get("ldpt", {}).items():
        try:
            at = parse_ldpt(open(path, "rb").read())
        except (ValueError, KeyError):
            continue
        if len(at) != len(used) or not used <= set(at):
            continue
        if all(e["m_imageHandle"]["m_offset"] < at[e["m_imageHandle"]["m_textureFileIndex"]][1] *
               at[e["m_imageHandle"]["m_textureFileIndex"]][2] for e in entries.values()) \
                and all(a[0] in files.get("wafl", {}) for a in at.values()):
            fits.append((sha, at))
    if not fits:
        raise ValueError("no cached ldpt fits the catalogue (%d texture indices) with all wafl present" % len(used))
    if prefer:
        chosen = [f for f in fits if f[0].startswith(prefer.lower())]
        if len(chosen) != 1:
            raise ValueError("--ldpt %s matches %d of the fitting lists" % (prefer, len(chosen)))
        return chosen[0][1], [chosen[0][0]]
    if any(at != fits[0][1] for _sha, at in fits[1:]):
        diff = sorted(t for t in fits[0][1] if any(at.get(t) != fits[0][1][t] for _s, at in fits[1:]))
        raise ValueError("fitting ldpt lists disagree on texture index %s; pick one with --ldpt SHA "
                         "(cached at; a list fetched with the catalogue is cached seconds after it):\n%s" % (
                             ", ".join(map(str, diff)), "\n".join("  %s  %s" % (sha[:12], _when(files["ldpt"][sha]))
                                                                for sha, _ in sorted(fits, key=lambda f: _when(files["ldpt"][f[0]])))))
    return fits[0][1], [sha for sha, _ in fits]


def pick_name_table(files, entries, locale=None):
    """The s2ql whose <e id> set equals the entries' name ids (and, if given, whose locale is `locale`)
    -> ({id: text}, sha, locale); None if absent."""
    want = {e["m_name"]["m_id"] for e in entries.values()}
    for sha, path in sorted(files.get("s2ql", {}).items()):
        text = open(path, "rb").read().decode("utf-8", "replace")
        pairs = re.findall(r'<e id="(\d+)">(.*?)</e>', text, re.S)
        if {int(i) for i, _ in pairs} == want:
            loc = re.search(r'<Locale region="([^"]+)"', text)
            if locale and (not loc or loc.group(1) != locale):
                continue
            names = {int(i): re.sub(r"\s*<br\s*/?>\s*", " ", html.unescape(t)).strip() for i, t in pairs}
            return names, sha, loc.group(1) if loc else None
    return None


def gamedata_root(explicit=None):
    """SC2GameData checkout: explicit, else $SC2_GAME_DATA; None if absent."""
    cands = [explicit, os.environ.get("SC2_GAME_DATA")]
    return next((c for c in cands if c and os.path.isdir(os.path.join(c, "mods", "liberty.sc2mod"))), None)


def load_rewards(root):
    """liberty.sc2mod RewardData.xml -> ({class: [(reward id, IconSlot or None), ...]} in file order,
    {reward id: enUS name}). See depot-cache.md (m_uiOrderHint)."""
    mod = os.path.join(root, "mods", "liberty.sc2mod")
    xml = open(os.path.join(mod, "base.sc2data", "GameData", "RewardData.xml"), encoding="utf-8").read()
    classes = collections.defaultdict(list)
    for m in re.finditer(r'<CReward(\w+)\b[^>]*\bid="([^"]+)"[^>]*?(/?)>', xml):
        body = "" if m.group(3) else xml[m.end():xml.find("</CReward", m.end())]
        slot = re.search(r'<IconSlot value="(\d+)"', body)
        classes[m.group(1)].append((m.group(2), int(slot.group(1)) if slot else None))
    names = {}
    for line in open(os.path.join(mod, "enus.sc2data", "LocalizedData", "GameStrings.txt"), encoding="utf-8-sig"):
        if line.startswith("Reward/Name/"):
            k, _, v = line.rstrip("\r\n").partition("=")
            names[k[len("Reward/Name/"):]] = v.strip()
    return classes, names


def map_rewards(entries, en_names, classes, reward_names):
    """Unlockable -> GameData reward. A unique exact enUS name match wins (source "name"); otherwise
    m_uiOrderHint = offset + index in the reward class (file order; source "order"). The (class, offset) pair is
    calibrated on the name matches. Recently added rewards sit out of order at the top of RewardData.xml, so an
    order-only result is checked against IconSlot. Returns ({unlockable id: (reward id, source, IconSlot matches the
    atlas cell or None)}, calibration dict or None)."""
    by_name = collections.defaultdict(list)
    for cls, lst in classes.items():
        for i, (rid, _slot) in enumerate(lst):
            if rid in reward_names:
                by_name[reward_names[rid]].append((cls, i))
    votes, named = collections.Counter(), {}
    for uid, e in entries.items():
        cand = by_name.get(en_names.get(e["m_name"]["m_id"]), [])
        if len(cand) == 1:
            named[uid & 0xFFFFFFFF] = cand[0]
            if "m_uiOrderHint" in e:
                votes[(cand[0][0], e["m_uiOrderHint"] - cand[0][1])] += 1
    if not votes:
        return {}, None
    (cls, off), n = votes.most_common(1)[0]
    if n < 3 or n * 2 < sum(votes.values()):
        return {}, {"class": cls, "offset": off, "votes": n, "paired": sum(votes.values()), "used": False}
    out = {}
    for uid, e in entries.items():
        u = uid & 0xFFFFFFFF
        if u in named and named[u][0] == cls:
            (c, i), src = named[u], "name"
        else:
            c, i, src = cls, e.get("m_uiOrderHint", -1) - off, "order"
        if 0 <= i < len(classes[c]):
            rid, slot = classes[c][i]
            out[u] = (rid, src, None if slot is None else slot == e["m_imageHandle"]["m_offset"])
    return out, {"class": cls, "offset": off, "votes": n, "paired": sum(votes.values()), "used": True}


def crop_cell(img, cols, rows, offset):
    """The client's rule: reject an empty grid or offset >= cols*rows;
    column = offset % cols, row = offset // cols; cell = (W // cols) x (H // rows)."""
    if cols <= 0 or rows <= 0 or not 0 <= offset < cols * rows:
        raise ValueError("offset %d outside a %d x %d grid" % (offset, cols, rows))
    w, h = img.size[0] // cols, img.size[1] // rows
    x, y = (offset % cols) * w, (offset // cols) * h
    return img.crop((x, y, x + w, y + h))


def cmd_portraits(root, tag, program, ids, out, list_only, as_json, ldpt=None, locale=None, gamedata=None):
    files = scan_cache(root)
    entries, unlk = load_catalogue(files, program, tag)
    if not entries:
        print("no %s/%s .unlk in %s" % (program, tag, root), file=sys.stderr)
        return 1
    try:
        atlases, ldpts = pick_atlas_list(files, entries, ldpt)
    except ValueError as e:
        if list_only:              # names only: a cache without the atlas images still lists
            atlases, ldpts = {}, ["(atlas list not resolved: %s)" % str(e).splitlines()[0]]
        else:
            raise ValueError("%s\ncatalogue (newest) %s cached %s" % (e, unlk[-1][:12], _when(files["unlk"][unlk[-1]])))
    nt = pick_name_table(files, entries, locale)
    names = nt[0] if nt else {}
    rewards, calib = {}, None
    if gamedata:
        classes, reward_names = load_rewards(gamedata)
        en = nt if nt and nt[2] == "enUS" else pick_name_table(files, entries, "enUS")
        rewards, calib = map_rewards(entries, en[0] if en else {}, classes, reward_names)
    rows = []
    for uid in (ids or sorted(entries, key=lambda k: entries[k].get("m_uiOrderHint", 0))):
        e = entries.get(uid & 0xFFFFFFFF)
        if e is None:
            rows.append({"id": uid, "error": "not in catalogue"})
            continue
        t, o = e["m_imageHandle"]["m_textureFileIndex"], e["m_imageHandle"]["m_offset"]
        if t not in atlases:   # types without atlases (voice packs, announcers, ...): name only
            rows.append({"id": uid & 0xFFFFFFFF, "name": names.get(e["m_name"]["m_id"]), "flags": e["m_flags"],
                         "flagNames": [n for b, n in UNLOCKABLE_FLAGS.items() if e["m_flags"] & b], "texture": None,
                         "offset": None, "atlas": None, "grid": None, "uiOrder": e.get("m_uiOrderHint")})
            continue
        sha, c, r = atlases[t]
        rows.append({"id": uid & 0xFFFFFFFF, "name": names.get(e["m_name"]["m_id"]), "flags": e["m_flags"],
                     "flagNames": [n for b, n in UNLOCKABLE_FLAGS.items() if e["m_flags"] & b],
                     "texture": t, "offset": o, "atlas": sha, "grid": [c, r], "uiOrder": e.get("m_uiOrderHint")})
    for row in rows:
        if gamedata and "error" not in row:
            rid, src, ok = rewards.get(row["id"], (None, None, None))
            row["reward"], row["rewardSource"], row["rewardSlotOk"] = rid, src, ok
    meta = {"tag": tag, "program": program, "unlk": unlk, "ldpt": ldpts, "s2ql": nt[1] if nt else None,
            "locale": nt[2] if nt else None, "entries": len(entries), "rewardCalibration": calib}
    if not list_only:
        from PIL import Image  # Pillow decodes the DDS (DXT1/5, RGBA) and PNG atlases
        os.makedirs(out, exist_ok=True)
        cache = {}
        for row in rows:
            if "error" in row or row.get("atlas") is None:
                continue
            if row["atlas"] not in cache:
                cache[row["atlas"]] = Image.open(files["wafl"][row["atlas"]])
                cache[row["atlas"]].load()
            cell = crop_cell(cache[row["atlas"]], row["grid"][0], row["grid"][1], row["offset"])
            row["px"] = list(cell.size)
            row["png"] = "%d.png" % row["id"]
            cell.save(os.path.join(out, row["png"]))
        with open(os.path.join(out, "portraits.json"), "w", encoding="utf-8") as f:
            json.dump({"meta": meta, "items": rows}, f, ensure_ascii=False, indent=1)
    if as_json:
        print(json.dumps({"meta": meta, "items": rows}, ensure_ascii=False, indent=1))
    else:
        print("%s/%s: %d entries, unlk %s, ldpt %s, names %s (%s)" % (
            program, tag, len(entries), ",".join(x[:12] for x in unlk), ",".join(x[:12] for x in ldpts),
            meta["s2ql"][:12] if meta["s2ql"] else "-", meta["locale"]))
        if gamedata:
            print("  reward calibration: %s" % (json.dumps(calib) if calib else "none (no enUS name pairs)"))
        for row in rows:
            rew = ""
            if gamedata and "error" not in row:
                rew = "  reward=%s%s%s" % (row["reward"] or "-", " (by order)" if row["rewardSource"] == "order" else "",
                                           {True: "", False: " (slot mismatch)", None: ""}[row["rewardSlotOk"]])
            print("  %10s  %-44s %s%s" % (row["id"], (row.get("name") or row.get("error") or "?")[:44],
                                          "" if "error" in row else ("flags=%d (no image)" % row["flags"] if row["atlas"] is None
                                          else "flags=%d tex=%d cell=%d" % (row["flags"], row["texture"], row["offset"])), rew))
    return 1 if any("error" in r for r in rows) else 0


def cmd_index(root):
    ver, ents = parse_index(open(os.path.join(root, "index"), "rb").read())
    c = collections.Counter(e["usage"] for e in ents)
    ts = [e["lastAccess_us"] for e in ents]
    f = lambda v: datetime.datetime.fromtimestamp(v / 1e6, datetime.timezone.utc).strftime("%Y-%m-%d %H:%M:%S")
    print("version %d, %d entries, %.3f GiB" % (ver, len(ents), sum(e["size"] for e in ents) / 2 ** 30))
    if ts:
        print("lastAccess %s .. %s UTC" % (f(min(ts)), f(max(ts))))
    for u, n in c.most_common():
        print("  %-6s %6d" % (u, n))
    return 0


def cmd_verify(root):
    cache = os.path.join(root, "Cache")
    try:
        _, ents = parse_index(open(os.path.join(root, "index"), "rb").read())
    except FileNotFoundError:
        ents = []
    indexed = {e["path"].lstrip("\\").replace("\\", os.sep).lower() for e in ents}
    seen, bad = set(), []
    for d, _dirs, files in os.walk(cache):
        rel = os.path.relpath(d, cache)
        if rel.split(os.sep)[0] in ("TMP", "Download"):
            continue
        for fn in files:
            relp = os.path.normpath(os.path.join(rel, fn)).lower()
            seen.add(relp)
            h = hashlib.sha256(open(os.path.join(d, fn), "rb").read()).hexdigest()
            if h != os.path.splitext(fn)[0].lower():
                bad.append(relp)
    print("files %d, hash mismatches %d, indexed-but-missing %d, unindexed %d" % (
        len(seen), len(bad), len(indexed - seen), len(seen - indexed) if ents else 0))
    for p in bad[:20]:
        print("  BAD", p)
    return 1 if bad else 0


def cmd_show(path):
    body = open(path, "rb").read()
    usage = os.path.splitext(path)[1].lstrip(".").lower()
    h = hashlib.sha256(body).hexdigest()
    print("sha256 %s (%s)" % (h, "matches name" if h == os.path.splitext(os.path.basename(path))[0].lower()
                                 else "name mismatch"))
    if usage == "pfty":
        for cat, rx in decode_pfty(body):
            print("[%s] %d chars: %s..." % (cat, len(rx), rx[:120]))
        return 0
    if usage in VERSIONED:
        here = os.path.dirname(os.path.abspath(__file__))
        return subprocess.call([sys.executable, os.path.join(here, "bsn_versioned.py"), "decode", path])
    data, z = unwrap(body)
    print("(%s, %d bytes)" % ("ZpmC-unwrapped" if z else "raw", len(data)))
    sys.stdout.write(data[:4000].decode("utf-8", "replace") + ("\n..." if len(data) > 4000 else "\n"))
    return 0


def _selftest_store():
    import tempfile
    body = b"<Locale><e id=\"1\">x</e></Locale>"
    sha = hashlib.sha256(body).hexdigest()
    h = (b"s2ml" + b"\0\0CN" + bytes.fromhex(sha)).hex()
    assert parse_handle(h) == ("s2ml", "CN", sha) and parse_handle(sha + ".S2ML") == ("s2ml", None, sha)
    assert depot_hosts("CN") == ["http://cn-s2-depot.necdn.leihuo.netease.com:80"]
    assert depot_hosts("EU") == ["http://eu-s2-depot.classic.blizzard.com:80"] and depot_hosts("XX") == depot_hosts("US")
    assert depot_hosts("CN", "bpk") == ["https://prod.depot.battlenet.com.cn"]
    assert depot_hosts("KR", "BPK") == ["https://prod.depot.battle.net"]
    try:
        depot_hosts("DEV")
        raise AssertionError("unknown region accepted")
    except ValueError:
        pass
    with tempfile.TemporaryDirectory() as d:
        flat = os.path.join(d, "flat")
        os.makedirs(flat)
        calls = []

        def opener(url):
            calls.append(url)
            if "dead.invalid" in url:
                raise OSError("no such host")
            return body
        DEPOT_HOSTS["TST"] = ["http://dead.invalid", "http://live.invalid"]
        st = Store([flat], store=os.path.join(d, "store"), fetch=False, opener=opener, log=lambda m: None)
        assert st.get(sha, "s2ml", "TST") is None and not calls         # fetch disabled: no network
        st.fetch = True
        p = st.get(sha, "s2ml", "TST")
        assert p and p.endswith(os.path.join(sha[:2], sha[2:4], sha + ".s2ml")) and len(calls) == 2, calls
        assert calls[1] == "http://live.invalid/%s.s2ml" % sha and st.dead == {"http://dead.invalid"}
        del DEPOT_HOSTS["TST"]
        assert Store([os.path.join(d, "store")], store=d).find(sha, "s2ml") == p   # client layout found again
        open(os.path.join(flat, "%s.s2ml" % ("ab" * 32)), "wb").write(b"z")
        assert st.find("ab" * 32, "s2ml").startswith(flat)
        import socket
        import urllib.error
        assert failure_kind(urllib.error.HTTPError("u", 404, "nf", {}, None)) == "http"
        assert failure_kind(urllib.error.URLError(socket.gaierror(-2, "x"))) == "unreachable"
        assert failure_kind(urllib.error.URLError(TimeoutError())) == "timeout" and failure_kind(socket.timeout()) == "timeout"
        DEPOT_HOSTS["TST"] = ["http://slow.invalid"]
        n = {"c": 0}

        def slow(url):
            n["c"] += 1
            if n["c"] <= 2:
                raise socket.timeout("timed out")
            return body
        st3 = Store([], store=os.path.join(d, "s3"), fetch=True, opener=slow, log=lambda m: None)
        assert st3.get(sha, "s2ml", "TST") is None and st3.get(sha, "s2ml", "TST") is None and not st3.dead
        assert st3.get(sha, "s2ml", "TST") and st3.timeouts["http://slow.invalid"] == 0   # 2 timeouts, then served
        st3.timeouts["http://slow.invalid"] = TIMEOUTS_BEFORE_DEAD - 1
        st3.opener = lambda u: (_ for _ in ()).throw(socket.timeout())
        assert st3.get("cd" * 32, "s2ml", "TST") is None and st3.dead == {"http://slow.invalid"}
        del DEPOT_HOSTS["TST"]
        st2 = Store([], store=os.path.join(d, "s2"), fetch=True, opener=lambda u: b"wrong", log=lambda m: None)
        assert st2.get(sha, "s2ml", "CN") is None and st2.failed == [(sha, "s2ml")]   # opener stubbed, no network


def selftest():
    _selftest_store()
    for bad in ("xyz", "ab" * 32, "nofile.s2gs", "ab" * 40):
        try:
            parse_handle(bad)
            raise AssertionError("parse_handle accepted %r" % bad)
        except ValueError:
            pass
    assert parse_handle("AB" * 32 + ".S2GS") == ("s2gs", None, "ab" * 32)
    path = "\\ab\\cd\\" + "ab" * 32 + ".xml"
    rec = struct.pack("<QQI", 123, 1791423031280715, int.from_bytes(b"\0xml", "big")) + path.encode().ljust(77, b"\0")
    ver, ents = parse_index(struct.pack("<I", 1) + rec)
    assert ver == 1 and ents == [{"size": 123, "lastAccess_us": 1791423031280715, "usage": "xml", "path": path}]
    pb = b"\x0a" + bytes([2 + 10 + 2 + 5]) + b"\x0a\x0ahatespeech" + b"\x12\x05a|b|c"
    z = zlib.compress(pb)
    zp = b"ZpmC" + struct.pack("<IQ", 0, len(pb)) + z
    assert decode_pfty(zp) == [("hatespeech", "a|b|c")]
    assert decode_pfty(b"s2maps (x|y)") == [("s2maps", "(x|y)")]
    s = parse_s2sites("US10-S2=297@1791423031:178.43\r\nIN_GAME_US10-S2=\r\n")
    assert s == {"US10-S2": [{"value": 297, "time": 1791423031, "tag": "178.43"}], "IN_GAME_US10-S2": []}
    # unlockables: concatenated JSON, ldpt, catalogue selection, name table, crop
    import tempfile
    with tempfile.TemporaryDirectory() as td:
        def put(sha, usage, body):
            d = os.path.join(td, "Cache", sha[:2], sha[2:4])
            os.makedirs(d, exist_ok=True)
            open(os.path.join(d, sha + "." + usage), "wb").write(body)
        port, s2 = int.from_bytes(b"PORT", "big"), int.from_bytes(b"\0\0S2", "big")
        ent = lambda i, n, t, o: json.dumps({"m_unlockableId": i, "m_name": {"m_id": n, "m_fileIndex": 0},
                                             "m_imageHandle": {"m_offset": o, "m_textureFileIndex": t},
                                             "m_uiOrderHint": n, "m_flags": 6})
        put("aa" * 32, "unlk", (json.dumps({"m_programId": s2, "m_typeTag": port, "m_unlockableCount": 2}) +
                                ent(-1, 3, 0, 0) + ent(7, 4, 0, 3)).encode())
        wafl = "bb" * 32
        put("cc" * 32, "ldpt", ('{"m_count": 1, "m_usage": 1818521716}{"m_cacheHandle": "7761666c0000555%s"}'
                                '{"m_textureFileIndex": 0, "m_textureCols": 2, "m_textureRows": 2}' % ("3" + wafl)).encode())
        put("dd" * 32, "ldpt", b'{"m_count": 1, "m_usage": 1818521716}{"m_cacheHandle": "7761666c00005553' +
            b"ee" * 32 + b'"}{"m_textureFileIndex": 0, "m_textureCols": 9, "m_textureRows": 9}')  # wafl missing
        put(wafl, "wafl", b"stub")
        put("ff" * 32, "s2ql", b'<?xml version="1.0"?><Locale region="enUS"><e id="3">A&lt;br&gt;B</e><e id="4">C</e></Locale>')
        put("11" * 32, "s2ql", b'<Locale region="enUS"><e id="3">x</e><e id="4">y</e><e id="5">z</e></Locale>')
        fs = scan_cache(td)
        cat, unlk = load_catalogue(fs)
        assert sorted(cat) == [7, 0xFFFFFFFF] and unlk == ["aa" * 32], (cat, unlk)
        at, l = pick_atlas_list(fs, cat)
        assert at == {0: (wafl, 2, 2)} and l == ["cc" * 32], (at, l)
        names, sha, loc = pick_name_table(fs, cat)
        assert names == {3: "A B", 4: "C"} and sha == "ff" * 32 and loc == "enUS"
        put("22" * 32, "s2ql", '<Locale region="zhCN"><e id="3">甲</e><e id="4">乙</e></Locale>'.encode())
        fs = scan_cache(td)
        assert pick_name_table(fs, cat, "zhCN")[0] == {3: "甲", 4: "乙"} and pick_name_table(fs, cat, "koKR") is None
    classes = {"Icon": [("i0", 0), ("i1", 1)], "Portrait": [("pA", 5), ("pB", 6), ("pC", 7), ("pD", 8)]}
    rnames = {"pA": "Alpha", "pB": "Beta", "pC": "Gamma", "pD": "Delta", "i0": "Alpha"}
    ents = {10 + k: {"m_name": {"m_id": k}, "m_uiOrderHint": 100 + k, "m_imageHandle": {"m_offset": 5 + k}} for k in range(4)}
    got, cal = map_rewards(ents, {0: "Alpha", 1: "Beta", 2: "Gamma", 3: "Delta"}, classes, rnames)
    assert cal == {"class": "Portrait", "offset": 100, "votes": 3, "paired": 3, "used": True}, cal
    assert got[10] == ("pA", "order", True) and got[13] == ("pD", "name", True), got   # "Alpha" is ambiguous (icon i0)
    ents[14] = {"m_name": {"m_id": 9}, "m_uiOrderHint": 102, "m_imageHandle": {"m_offset": 7}}   # unnamed -> by order
    assert map_rewards(ents, {0: "Alpha", 1: "Beta", 2: "Gamma", 3: "Delta"}, classes, rnames)[0][14] == ("pC", "order", True)
    try:
        from PIL import Image
        img = Image.new("RGB", (4, 4))
        img.putpixel((2, 2), (255, 0, 0))
        c = crop_cell(img, 2, 2, 3)
        assert c.size == (2, 2) and c.getpixel((0, 0)) == (255, 0, 0)
    except ImportError:
        pass
    for bad in (4, -1):
        try:
            crop_cell(type("I", (), {"size": (4, 4)})(), 2, 2, bad)
            raise AssertionError("offset %d accepted" % bad)
        except ValueError:
            pass
    print("selftest: OK")
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", nargs="?", choices=["index", "verify", "show", "s2sites", "portraits", "find", "fetch"])
    ap.add_argument("arg", nargs="?")
    ap.add_argument("--tag", default="PORT", help="unlockable type tag (portraits)")
    ap.add_argument("--program", default="S2", help="catalogue program id (portraits)")
    ap.add_argument("--id", type=int, nargs="*", help="unlockable ids (portraits; default: all)")
    ap.add_argument("--out", default="portraits", help="PNG + portraits.json directory (default ./portraits)")
    ap.add_argument("--list", action="store_true", help="portraits: resolve only, no images")
    ap.add_argument("--json", action="store_true", help="portraits: print JSON")
    ap.add_argument("--ldpt", help="portraits: sha prefix of the atlas list to use when the fitting lists disagree")
    ap.add_argument("--gamedata", nargs="?", const="", default=None,
                    help="portraits: add the SC2GameData reward id (m_uiOrderHint join); optional DIR, else $SC2_GAME_DATA")
    ap.add_argument("--locale", help="portraits: name table locale (e.g. zhCN): exact id-set match in that locale")
    ap.add_argument("--cache", action="append", default=[], help="find / fetch: extra search root (repeatable)")
    ap.add_argument("--no-default-caches", action="store_true", help="find / fetch: do not search the $SC2_CACHE_DIRS directories")
    ap.add_argument("--store", default=STORE, help="fetch: download store (default $SC2_BNET_STORE or ./bnet_store)")
    ap.add_argument("--region", help="fetch: depot region when ARG is SHA.USAGE (a HANDLE carries its own)")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    if not a.cmd:
        ap.error("command required")
    if a.cmd in ("find", "fetch"):
        if not a.arg:
            ap.error("%s HANDLE|SHA.USAGE" % a.cmd)
        try:
            usage, region, sha = parse_handle(a.arg)
        except ValueError as e:
            print("%s: %s" % (a.arg, e), file=sys.stderr)
            return 2
        roots = a.cache + ([] if a.no_default_caches else local_roots()) + ([DEFAULT_ROOT] if os.path.isdir(DEFAULT_ROOT) else [])
        st = Store(roots, store=a.store, fetch=a.cmd == "fetch")
        p = st.get(sha, usage, a.region or region)
        print(p or "not found")
        return 0 if p else 1
    if a.cmd == "show":
        if not a.arg:
            ap.error("show FILE")
        return cmd_show(a.arg)
    root = a.arg or DEFAULT_ROOT
    if a.cmd == "index":
        return cmd_index(root)
    if a.cmd == "verify":
        return cmd_verify(root)
    if a.cmd == "portraits":
        try:
            gd = None
            if a.gamedata is not None:
                gd = gamedata_root(a.gamedata or None)
                if not gd:
                    ap.error("--gamedata: no SC2GameData checkout found (pass DIR or set SC2_GAME_DATA)")
            return cmd_portraits(root, a.tag, a.program, a.id, a.out, a.list, a.json, a.ldpt, a.locale, gd)
        except ValueError as e:
            print("portraits: %s" % e, file=sys.stderr)
            return 2
    for k, v in parse_s2sites(io.open(os.path.join(root, "s2sites"), encoding="utf-8").read()).items():
        print("%-20s %s" % (k, ", ".join("%d@%d%s" % (x["value"], x["time"], ":" + x["tag"] if x["tag"] else "")
                                         for x in v) or "-"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
