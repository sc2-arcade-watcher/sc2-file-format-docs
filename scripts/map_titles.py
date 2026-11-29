#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""map_titles.py -- Battle.net map id -> title table, built from map header (s2mh) handles found in wire captures.

A game summary (.s2gs) or a GameHistory record names its map only by handle {m_id, m_version} (m_mapLink, PRIMARY /
entryType 0); Blizzard maps carry no title string. The map header file (.s2mh, BSN versioned) has the handle in
m_bnet.m_handle and a title ref m_bnet.m_workingSet.m_name {m_fileIndex, m_id} into its per-locale string file (.s2ml).
The s2mh Cache::Handles come from S2Mp-routed BSN replies (map info); captured timelines carry them in raw payload hex,
so they are found by their FourCC prefix ('s2mh' = 73326d68) instead of by a payload schema.
Docs: s2gs.md, bsn-versioned.md (s2mh), depot-cache.md.

usage:
  python map_titles.py build [CAPTURE...] [--cache-dir DIR ...] [--table FILE] [--fetch] [--locale enUS,zhCN]
                                    [--cache DIR ...]
        scan captures (jsonl / ndjson / log / any text) for s2mh handles, and / or read every .s2mh file under a
        Battle.net cache directory (--cache-dir; the region comes from the header's m_archiveCacheHandle), resolve
        header + titles, merge into the table
  python map_titles.py lookup ID [VERSION] [--region CN] [--table FILE]
  python map_titles.py --selftest

Table (default $SC2_MAP_TITLES, else ./map_titles.json): {"<REGION>": {"<id>": {"<version>": {"archive", "s2mh",
"titles": {locale: text}}}}}. Lookup prefers the exact version and falls back to the nearest one (titles rarely change
across versions); the result says which version it used.
"""
import argparse
import html
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bnet_cache  # noqa: E402  (Store: cache lookup + optional depot fetch)

TABLE = os.environ.get("SC2_MAP_TITLES") or os.path.abspath("map_titles.json")
DEFAULT_CACHES = bnet_cache.LOCAL_ROOTS   # $SC2_CACHE_DIRS
HANDLE_RE = re.compile(r"73326d68([0-9a-f]{8})([0-9a-f]{64})", re.I)   # usage 's2mh', region FourCC, sha256


def scan_handles(text):
    """Text -> {(region, sha)} of every s2mh Cache::Handle written as hex."""
    out = set()
    for m in HANDLE_RE.finditer(text):
        region = bytes.fromhex(m.group(1)).lstrip(b"\0").decode("ascii", "replace").upper()
        out.add((region, m.group(2).lower()))
    return out


def cache_headers(root):
    """Every .s2mh under a cache dir -> {(region, sha): path}; region from the header's archive handle."""
    import bsn_versioned
    out = {}
    for d, _dirs, files in os.walk(root):
        for fn in files:
            if fn.lower().endswith(".s2mh"):
                p = os.path.join(d, fn)
                try:
                    arch = bsn_versioned.decode_file(p)["m_bnet"].get("m_archiveCacheHandle") or {}
                    region = bytes.fromhex(arch["$hex"][8:16]).lstrip(b"\0").decode("ascii").upper()
                except (KeyError, ValueError, TypeError):
                    continue
                out[(region, fn.split(".")[0].lower())] = p
    return out


def header_entry(dec):
    """Decoded s2mh -> (id, version, {archive, title_ref, s2ml: {locale: handle hex}})."""
    b = dec["m_bnet"]
    ws = b.get("m_workingSet") or {}
    s2ml = {l["m_locale"]: l["m_stringFileTable"][0]["$hex"]
            for l in ws.get("m_locales") or [] if l.get("m_stringFileTable")}
    return b["m_handle"]["m_id"], b["m_handle"]["m_version"], {"archive": b.get("m_name"), "title_ref": ws.get("m_name"),
                                                               "s2ml": s2ml}


def title_from_s2ml(text, ref):
    """<e id="N">text</e> for ref {m_id, ...}; None when absent."""
    if not ref:
        return None
    m = re.search(r'<e id="%d">(.*?)</e>' % ref["m_id"], text, re.S)
    return html.unescape(m.group(1)).strip() if m else None


def lookup(table, region, mid, version=None):
    """-> (entry, version used) or (None, None). Exact version first, else the nearest version."""
    vers = (table.get((region or "CN").upper()) or {}).get(str(mid)) or {}
    if not vers:
        return None, None
    if version is not None and str(version) in vers:
        return vers[str(version)], int(version)
    v = min((int(k) for k in vers), key=lambda k: (abs(k - int(version)) if version is not None else -k, -k))
    return vers[str(v)], v


def pick_title(entry, locales=("enUS", "zhCN")):
    t = entry.get("titles") or {}
    return next((t[l] for l in locales if t.get(l)), None) or next(iter(t.values()), None)


def load_table(path=TABLE):
    """The title table, or {} when the file is absent. A file that is not valid JSON raises ValueError."""
    if not path or not os.path.isfile(path):
        return {}
    try:
        return json.load(open(path, encoding="utf-8"))
    except ValueError as e:
        raise ValueError("%s: not a map_titles table (%s)" % (path, e)) from None


def build(captures, table_path, store, locales, cache_dirs=()):
    import bsn_versioned
    handles = {}
    for f in captures:
        for h in scan_handles(open(f, encoding="utf-8", errors="replace").read()):
            handles.setdefault(h, None)
    for d in cache_dirs:
        handles.update(cache_headers(d))
    table, added, missing = load_table(table_path), 0, []
    for (region, sha), known in sorted(handles.items()):
        p = known or store.get(sha, "s2mh", region)
        if not p:
            missing.append(sha)
            continue
        mid, ver, h = header_entry(bsn_versioned.decode_file(p))
        titles = {}
        for loc in locales:
            if loc in h["s2ml"]:
                u, r, s = bnet_cache.parse_handle(h["s2ml"][loc])
                text = store.read(s, u, r or region)
                t = title_from_s2ml(text.decode("utf-8", "replace"), h["title_ref"]) if text else None
                if t:
                    titles[loc] = t
        slot = table.setdefault(region, {}).setdefault(str(mid), {})
        added += str(ver) not in slot
        slot[str(ver)] = {"archive": h["archive"], "s2mh": sha, "titles": titles}
    os.makedirs(os.path.dirname(os.path.abspath(table_path)), exist_ok=True)
    with open(table_path, "w", encoding="utf-8") as fh:
        json.dump(table, fh, ensure_ascii=False, indent=1, sort_keys=True)
    n = sum(len(v) for r in table.values() for v in r.values())
    print("%d s2mh handles from %d capture(s) + %d cache dir(s); %d new versions; table %s: %d map versions; %d header(s) unavailable%s"
          % (len(handles), len(captures), len(cache_dirs), added, table_path, n, len(missing), "" if store.fetch or not missing
             else " (add --fetch to download)"))
    return 1 if missing else 0


def selftest():
    sha = "ab" * 32
    text = 'x "m_payload": "00ff73326D680000434E%s99" y' % sha.upper()
    assert scan_handles(text) == {("CN", sha)}
    dec = {"m_bnet": {"m_handle": {"m_id": 10877, "m_version": 5}, "m_name": "Blackrock_Blizz_Compressed.SC2Map",
                      "m_workingSet": {"m_name": {"m_fileIndex": 0, "m_id": 1},
                                       "m_locales": [{"m_locale": "enUS", "m_stringFileTable": [{"$hex": "73326d6c" + "0" * 72}]}]}}}
    mid, ver, h = header_entry(dec)
    assert (mid, ver, h["archive"]) == (10877, 5, "Blackrock_Blizz_Compressed.SC2Map") and "enUS" in h["s2ml"]
    assert title_from_s2ml('<Locale><e id="1">Blackrock LE</e><e id="2">d &amp; e</e></Locale>', h["title_ref"]) == "Blackrock LE"
    assert title_from_s2ml('<e id="2">x</e>', {"m_id": 1}) is None and title_from_s2ml("", None) is None
    table = {"CN": {"9480": {"5": {"titles": {"enUS": "Lockdown LE"}}, "7": {"titles": {"zhCN": "封锁"}}}}}
    assert lookup(table, "cn", 9480, 5)[1] == 5 and lookup(table, "CN", 9480, 4)[1] == 5   # nearest version
    assert lookup(table, "CN", 9480)[1] == 7 and lookup(table, "CN", 1, 1) == (None, None)
    assert pick_title(lookup(table, "CN", 9480, 7)[0]) == "封锁"
    import tempfile
    import bsn_versioned
    real = bsn_versioned.decode_file
    with tempfile.TemporaryDirectory() as td:
        os.makedirs(os.path.join(td, "Cache", "ab", "cd"))
        open(os.path.join(td, "Cache", "ab", "cd", sha + ".s2mh"), "wb").write(b"x")
        open(os.path.join(td, "Cache", "ab", "cd", sha + ".s2ml"), "wb").write(b"x")
        try:
            bsn_versioned.decode_file = lambda p: {"m_bnet": {"m_archiveCacheHandle": {"$hex": "73326d610000434e" + "0" * 64}}}
            assert cache_headers(td) == {("CN", sha): os.path.join(td, "Cache", "ab", "cd", sha + ".s2mh")}
        finally:
            bsn_versioned.decode_file = real
    print("selftest: OK")
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", nargs="?", choices=["build", "lookup"])
    ap.add_argument("args", nargs="*")
    ap.add_argument("--table", default=TABLE, help="table JSON (default $SC2_MAP_TITLES or ./map_titles.json)")
    ap.add_argument("--fetch", action="store_true", help="download missing s2mh / s2ml from the depot (SHA-256 verified)")
    ap.add_argument("--locale", default="enUS,zhCN", help="title locales to resolve (default enUS,zhCN)")
    ap.add_argument("--cache", action="append", default=[], help="extra search root for s2mh / s2ml (repeatable)")
    ap.add_argument("--cache-dir", action="append", default=[], help="build: read every .s2mh under this Battle.net cache dir (repeatable; also searched for s2ml)")
    ap.add_argument("--region", default="CN", help="lookup: region (default CN)")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    if a.cmd == "build":
        if not a.args and not a.cache_dir:
            ap.error("build CAPTURE... and / or --cache-dir DIR")
        roots = a.cache + a.cache_dir + [d for d in DEFAULT_CACHES if os.path.isdir(d)]
        return build(a.args, a.table, bnet_cache.Store(roots, fetch=a.fetch), a.locale.split(","), a.cache_dir)
    if a.cmd == "lookup":
        if not a.args:
            ap.error("lookup ID [VERSION]")
        try:
            ids = [int(x) for x in a.args[:2]]
            table = load_table(a.table)
        except ValueError as e:
            ap.error(str(e) if "map_titles" in str(e) else "lookup ID [VERSION]: integers expected")
        if not table:
            print("no table at %s (build one: map_titles.py build ... / --cache-dir DIR)" % a.table, file=sys.stderr)
            return 1
        e, v = lookup(table, a.region, ids[0], ids[1] if len(ids) > 1 else None)
        if not e:
            print("not in table")
            return 1
        print(json.dumps({"version": v, **e}, ensure_ascii=False, indent=1))
        return 0
    ap.error("command required")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
