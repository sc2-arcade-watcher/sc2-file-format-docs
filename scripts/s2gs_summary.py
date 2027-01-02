#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""s2gs_summary.py -- read a Battle.net game summary (`.s2gs`): match summary, score screen, build order, graphs.

Format (see s2gs.md):
- root 0 `S2Game::Summary::Data`: map link, instance handle, end time, `m_simulationTime`, 16 player slots,
  `m_workingSet` (map name; `m_locales[locale].m_stringFileTable` = Cache::Handles of the `s2ml` string files);
- root 1 `Result::DefinitionListContainer`: the stat catalog. Each definition has a handle {m_nameSpace, m_id}
  (999 = built-in; other namespaces = defined by the map / mod, e.g. arcade custom units), a form (SCORE / GRAPH /
  BUILD_ORDER / PERFORMANCE / EXPERIENCE templates, HEADING, VALUE, EVENT), its parent containers with an order hint,
  and a display string ref {m_fileIndex, m_id} into the s2ml table;
- roots 3+ `Result::InstanceListContainer`: per stat, `m_values[slot]` = samples {m_value, m_maxValue, m_time}.
The templates are the score-screen tabs; the BUILD ORDER template's children are EVENT stats (unit / structure / upgrade
types), whose samples are the build-order entries (at most 64 per player: the first 64); the GRAPHS template's VALUE
stats have ~32 samples in the seconds of `m_simulationTime`, the last one at or before it. EVENT `m_time` is in 1/4096
of those seconds (CONFIRMED: the client shows `m_time >> 12`); `m_value` of a build-order event is the supply
count at that moment, `m_maxValue` packs supply cap (low u16) and a game-wide sequence number (high u16, the sort key).

Map titles: the summary's own title ref resolves for arcade and co-op maps. For Blizzard melee maps it points at a slot
that is zero in every locale; the PRIMARY `m_mapLink` entry {m_id, m_version} is then looked up in the
map_titles.py table (`--maps`, default $SC2_MAP_TITLES or ./map_titles.json). Order: exact table version, else the
summary's own slot below the title slot, id 1 (INFERRED: equals the exact table title in 71 / 71 covered melee summaries of 72), else the
nearest table version.

History (`--history REC.bin ...`): GameHistory records (record type 1049; decoded by a `profile_record` module that is not part of this repository) list a
player's recent games; each game is joined with its summary (`Game.summary` = the .s2gs handle) and printed newest
first: date, type (`gameFilterId`), result, point / MMR deltas, map title, players. Games
whose summary is not local are still listed from the record alone (add --fetch to download them).

Reading rules (s2gs.md, "Reading a file"): an empty instance list ends the result; lists after it are a second copy and are
not used. A statistic handle that repeats before it is a continuation (files of 2012 and 2013): the samples of a repeated
EVENT handle are appended per slot in file order, if the order number (high u16 of `m_maxValue`) rises strictly over every
joined list; otherwise, and for any other form, the last instance is kept and a warning goes to stderr. Build-order
entries whose handle has no definition are listed by handle (the client names them from its game data). `--as-client` reads
as the 96921 client does instead: every list is read and the last instance of a handle wins. `--flag-repeats` lists
repeated handles with the samples per slot of each stored instance and what was done with them.

Score-value labels (`--gamedata`): every built-in definition may carry `m_uniqueTag`, the FourCC `UniqueTag` of a
`CScoreValue*` entry in the game data (`ScoreValueData.xml`), named by GameStrings `ScoreValue/Name/<id>`. Co-op rows
have no usable text of their own (ALLIED COMMANDERS rows all resolve to the tab title; the commander-stat template has
none), so a tagged row whose text is missing or equals its tab title is labelled from the game data; value rows that
hold a FourCC (co-op rows 45-49: which commander / mission stats the screen shows) print the tag's name. Game data
root: --gamedata, else $SC2_GAME_DATA (an SC2GameData checkout, recognised by mods/liberty.sc2mod); without it rows
keep their raw text.

Files are resolved through bnet_cache.py `Store`: search roots (`--cache`, $SC2_CACHE_DIRS, the client cache when present,
the download store $SC2_BNET_STORE or ./bnet_store), then -- only with `--fetch` -- the depot (SHA-256 verified). A SRC can be a
path, a 40-byte Cache::Handle as 80 hex chars (e.g. a GameHistory `Game.summary`), or `SHA` / `SHA.s2gs` with --region.

usage:
  python s2gs_summary.py SRC [...] [--view summary|score|build|all] [--stats N] [--json]
                                 [--cache DIR ...] [--fetch] [--region CN] [--locale enUS,zhCN] [--maps FILE]
                                 [--gamedata DIR]
                                 [--timeline OUT.csv] [--plot OUT.png] [--as-client] [--flag-repeats]
  python s2gs_summary.py --history REC.bin [...] [--fetch] [--view ...] [--json]
  python s2gs_summary.py --selftest
examples:
  python s2gs_summary.py summaries/*.s2gs --cache DIR_WITH_S2ML --stats 10
  python s2gs_summary.py <80-hex summary handle> --fetch --view all --plot game.png
"""
import argparse
import collections
import csv
import datetime
import html
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bnet_cache  # noqa: E402  (Store: cache lookup + optional depot fetch)
import map_titles  # noqa: E402  (map id -> title table)

RESULT = {0: "WIN", 1: "LOSS", 2: "TIE", 3: "UNDECIDED", 4: "BAILER", 5: "DISAGREE", 6: "WATCHER", 7: "LEAVER"}
ZERO_SHA = "0" * 64
EVENT_TIME_SCALE = 4096          # EVENT m_time units per second (CONFIRMED: the client shows m_time >> 12)
DEFAULT_CACHES = bnet_cache.LOCAL_ROOTS   # $SC2_CACHE_DIRS, shared with bnet_cache.py find / fetch
VIEWS = ("summary", "score", "build")
# Untagged rows with no text whose values equal a named row in every summary seen (2026-11-14, 345 / 345 non-zero
# summaries): shown under that row's name. INFERRED duplicates, not client labels.
ALIAS_ROWS = {(999, 51): (999, 15)}
# Untagged co-op XP rows of template 67108874, named from the co-op score panel's ScoreValueLinks (SC2GameData
# CoopCampaignScoreSummaryPanel.SC2Layout: MissionXP, BonusObjectiveXP; GameStrings "Main Objective XP" / "Optional
# Objective XP") and their values (43 = 20000 on every co-op win, 0 on loss; 44 = 2000 / partial / 0). INFERRED pairing.
STATIC_ROW_NAMES = {(999, 43): "Main Objective XP", (999, 44): "Optional Objective XP"}


def load_s2ml(text):
    """s2ml XML -> {id: text}. Entities (&lt;br&gt; etc.) are unescaped once, as the client shows them."""
    return {int(m.group(1)): html.unescape(m.group(2))
            for m in re.finditer(r'<e id="(\d+)">(.*?)</e>', text, re.S)}


_S2ML = {}   # sha -> parsed s2ml (None = unavailable), per process


class Strings:
    """String-ref resolver: a summary's m_locales handles -> s2ml files via a bnet_cache.Store, in locale order."""

    def __init__(self, locales, store=None, order=("enUS", "zhCN")):
        self.tables = []                       # [(locale, [dict or None per file index])]
        self.missing = []
        by = {entry["m_locale"]: entry["m_stringFileTable"] for entry in locales or []}
        nonzero = set()
        for table in by.values():
            for i, h in enumerate(table):
                if bnet_cache.parse_handle(h["$hex"] if isinstance(h, dict) else h)[2] != ZERO_SHA:
                    nonzero.add(i)
        self.zero_slots = {i for i in range(max((len(t) for t in by.values()), default=0)) if i not in nonzero}
        for loc in order:
            files = []
            for h in by.get(loc, []):
                hexh = h["$hex"] if isinstance(h, dict) else h
                usage, region, sha = bnet_cache.parse_handle(hexh)
                if sha == ZERO_SHA or not store:
                    files.append(None)
                    continue
                if sha not in _S2ML:            # string files are shared across summaries: parse each once per run
                    data = store.read(sha, usage, region)
                    _S2ML[sha] = load_s2ml(data.decode("utf-8", "replace")) if data else None
                if _S2ML[sha] is None:
                    self.missing.append((loc, sha))
                files.append(_S2ML[sha])
            self.tables.append((loc, files))

    def get(self, ref):
        if not isinstance(ref, dict):
            return None
        i, k = ref.get("m_fileIndex"), ref.get("m_id")
        if i is None or k is None:
            return None
        for _loc, files in self.tables:
            if i < len(files) and files[i] and k in files[i]:
                return files[i][k]
        return None


def toon(obj):
    p = ((obj or {}).get("m_playerObjectType") or {}).get("Player")
    if not p:
        return None
    h = p["m_toonHandle"]
    prog = h["m_programId"].strip("\x00") if isinstance(h["m_programId"], str) else h["m_programId"]
    return "%d-%s-%d-%d" % (h["m_region"], prog, h["m_realm"], h["m_id"])


def _key(h):
    return (h["m_nameSpace"], h["m_id"])


gamedata_root = bnet_cache.gamedata_root   # SC2GameData checkout lookup, shared with bnet_cache portraits --gamedata


def load_score_labels(root):
    """{UniqueTag: (score value id, enUS name or None)} from the SC2 mods / campaigns (Heroes data excluded: its tags
    may collide). ScoreValueData.xml: <CScoreValue<Kind> id="..."><UniqueTag value="TAG"/>."""
    import glob
    tags, names = {}, {}
    if not root:
        return {}
    for f in sorted(glob.glob(os.path.join(root, "**", "ScoreValueData.xml"), recursive=True)):
        if ".storm" in f.lower():
            continue
        x = open(f, encoding="utf-8", errors="replace").read()
        for _kind, sid, body in re.findall(r'<CScoreValue(\w+) id="([^"]+)"(.*?)(?=<CScoreValue|</Catalog>)', x, re.S):
            m = re.search(r'<UniqueTag value="([^"]+)"', body)
            if m:
                tags.setdefault(m.group(1), sid)
    for f in sorted(glob.glob(os.path.join(root, "**", "enus.sc2data", "LocalizedData", "GameStrings.txt"), recursive=True)):
        for line in open(f, encoding="utf-8-sig", errors="replace"):
            if line.startswith("ScoreValue/Name/"):
                k, _, v = line.rstrip("\r\n").partition("=")
                names.setdefault(k[len("ScoreValue/Name/"):], v)
    return {t: (sid, names.get(sid)) for t, sid in tags.items()}


def tag_label(labels, tag):
    sid, name = labels.get(tag, (None, None))
    return name or sid


def fourcc_tag(v, labels):
    """An int value that spells a known UniqueTag -> the tag, else None."""
    try:
        t = int(v).to_bytes(4, "big").decode("ascii")
    except (ValueError, OverflowError, TypeError, UnicodeDecodeError):
        return None
    return t if t in labels else None


def apply_score_labels(a, labels):
    """Label tagged rows whose text is missing or just repeats a parent tab's title; keep the labels for value display."""
    a["tagLabels"] = labels
    parent_titles = collections.defaultdict(set)
    for t, kids in a["children"].items():
        if a["defs"].get(t, {}).get("name"):
            for c in kids:
                parent_titles[c].add(a["defs"][t]["name"])
    for k, d in a["defs"].items():
        if d.get("tag") and (not d["name"] or d["name"] in parent_titles.get(k, ())):
            lab = tag_label(labels, d["tag"])
            if lab:
                d["name"], d["labelFrom"] = lab, "gamedata"


GAME_FILTER = {0: "1V1", 1: "2V2", 2: "3V3", 3: "4V4", 5: "VS_AI", 6: "CUSTOM", 12: "ARCHON", 15: "COOP",
               250: "UNKNOWN"}   # the client's game-mode enum


def toon_str(t):
    return "%s-%s-%s-%s" % (t["region"], t["programId"], t["realm"], t["id"]) if t else None


def _int(v):
    """Record deltas decode as f64; they hold whole numbers."""
    return int(v) if isinstance(v, float) and v.is_integer() else v


def history_games(tree):
    """Decoded 1049 record -> its games, newest first, each with the fields the listing needs."""
    out = []
    for key, g in (tree.get("games") or {}).items():
        prim = next(((e["handle"]["id"], e["handle"]["version"]) for e in (g.get("mapLink") or {}).get("entries", {}).values()
                     if e.get("entryType") == 0), None)
        out.append({"key": key, "ended": g.get("ended"), "filter": g.get("gameFilterId"),
                    "type": GAME_FILTER.get(g.get("gameFilterId"), g.get("gameFilterId")), "result": g.get("decisionName"),
                    "points": _int(g.get("deltaSeasonPoints")), "bonus": _int(g.get("deltaBonusPoints")),
                    "mmr": _int(g.get("scaled")),
                    "map": prim, "summary": g.get("summary") or {},
                    "players": [{"toon": toon_str(p.get("toon")), "team": p.get("teamIndex"), "race": p.get("actualRace")}
                                for p in (g.get("matchInfo") or {}).get("players", []) if p.get("toon")]})
    return sorted(out, key=lambda x: -(x["ended"] or 0))


def history_line(g, an, table, region, locales):
    """One listing line; `an` is the analyzed summary or None."""
    when = datetime.datetime.fromtimestamp(g["ended"], datetime.timezone.utc).strftime("%Y-%m-%d %H:%M") if g["ended"] else "-"
    if an:
        title = an["map"]
        players = ", ".join("%s %s%s %s" % (p["toon"], p["race"], "/" + p["commander"] if p["commander"] else "", p["result"])
                            for p in an["players"] if p["kind"] == "Player")
    else:
        entry, _v = map_titles.lookup(table, region, *g["map"]) if g["map"] else (None, None)
        title = map_titles.pick_title(entry, locales) if entry else None
        players = ", ".join("%s %s t%s" % (p["toon"], p["race"], p["team"]) for p in g["players"])
    delta = "".join(" %s%+d" % (k, g[f]) for k, f in (("pts", "points"), ("bonus", "bonus")) if g[f] is not None)
    if g["mmr"] is not None:
        delta += " mmr %d" % g["mmr"]
    return "%s  %-6s %-9s%s  %s  %s%s" % (when, g["type"], g["result"] or "-", delta,
                                         title or ("map %d v%d" % g["map"] if g["map"] else "?"), players,
                                         "" if an else "  (summary not local)")


def primary_map(data):
    """Summary root 0 -> (m_id, m_version) of the PRIMARY m_mapLink entry, or None."""
    for e in (data.get("m_mapLink") or {}).get("m_extraEntries") or []:
        if (e.get("m_type") or {}).get("$enum") == "PRIMARY":
            return e["m_handle"]["m_id"], e["m_handle"]["m_version"]
    return None


def apply_map_title(a, table, region, locales):
    """Fill a['map'] when the summary's title ref is empty: exact table version, else the summary's slot below the
    title slot (a['titleFallback'], INFERRED), else the nearest table version. Records where it came from."""
    a["mapSource"] = "summary" if a["map"] else None
    if a["map"]:
        return
    entry, ver = map_titles.lookup(table, region, *a["mapHandle"]) if a.get("mapHandle") else (None, None)
    title = map_titles.pick_title(entry, locales) if entry else None
    if title and ver == a["mapHandle"][1]:
        a["map"], a["mapSource"] = title, "table"
    elif a.get("titleFallback"):
        a["map"], a["mapSource"] = a["titleFallback"], "summary slot %d" % a["titleFallbackSlot"]
    elif title:
        a["map"], a["mapSource"] = title, "table v%d" % ver


def map_label(a):
    h = a.get("mapHandle")
    src = a.get("mapSource") or ""
    note = ", title from %s" % src[6:] if src.startswith("table v") else ", title from %s" % src if src.startswith("summary slot") else ""
    tag = " [map %d v%d%s]" % (h[0], h[1], note) if h else ""
    return (a["map"] or "(map title not in summary)") + tag


def is_event_key(k):
    """Built-in build-order handles: 0x01...... = a unit type, 0x02...... = an upgrade (also when nothing defines them)."""
    return k[0] == 999 and isinstance(k[1], int) and k[1] >> 24 in (1, 2)


def join_instances(form, instances):
    """The {slot: samples} of every instance of one handle, appended per slot in file order -> (values, None), or
    (None, reason) when the handle is not an EVENT stat or an order number does not rise strictly."""
    if form != "EVENT":
        return None, "form is %s, not EVENT" % (form or "unknown")
    joined = collections.defaultdict(list)
    for values in instances:
        for s, v in values.items():
            joined[s] += v
    for s, v in sorted(joined.items()):
        packed = [(x or {}).get("m_maxValue") for x in v]
        if not all(isinstance(m, int) for m in packed):
            return None, "slot %d has a sample without an order number" % s
        if any(p >> 16 >= q >> 16 for p, q in zip(packed, packed[1:])):
            return None, "order number does not rise strictly in slot %d" % s
    return dict(sorted(joined.items())), None


def repeat_warnings(name, a):
    """One line per repeated handle that could not be joined."""
    return ["%s: repeated handle %d/%d not joined: %s; last instance kept" % ((name,) + tuple(r["handle"]) + (r["reason"],))
            for r in a["repeatedHandles"] if "reason" in r]


def analyze(roots, strings, as_client=False):
    """Decoded $roots -> {header, players, defs, children, values} (the data every view uses), by the reading rules above;
    as_client: as the client reads it. "repeatedHandles" records the sample counts of every stored instance, with
    "secondCopy" = how many of them stand after the empty list and "joined" / "reason" for the others."""
    data = roots[0]["value"]
    ws = data.get("m_workingSet") or {}
    end = data.get("m_endTime")
    ref = ws.get("m_name") or {}
    out = {"map": strings.get(ref), "endTime": end,
           "endTimeUtc": datetime.datetime.fromtimestamp(end, datetime.timezone.utc).isoformat()
           if isinstance(end, int) else None,
           "instance": data.get("m_instanceHandle"), "speed": (data.get("m_mapLink") or {}).get("m_speed"),
           "simulationTime": data.get("m_simulationTime"), "mapHandle": primary_map(data), "players": [],
           "asClient": as_client}
    for slot, p in enumerate(data.get("m_playerList") or []):
        obj = p.get("m_playerObject") or {}
        kind = next(iter(obj.get("m_playerObjectType") or {}), None)
        if kind is None or kind == "Empty":          # open slots carry no player
            continue
        role = p.get("m_role") or {}
        part = role.get("Participant") or {}
        rc = (part.get("m_resultCode") or {}).get("value")
        game = (p.get("m_game") or {}).get("gameSC2") or {}
        race = p.get("m_actualRace")
        race = (race.strip("\x00") or None) if isinstance(race, str) else race    # an unset race is four NULs
        out["players"].append({"slot": slot, "kind": kind, "toon": toon(obj), "race": race,
                               "commander": game.get("m_commander"),
                               "result": RESULT.get(rc, rc) if part else next(iter(role), None)})
    defs, children, values = {}, collections.defaultdict(list), {}
    stored = collections.defaultdict(list)       # handle -> one {slot: samples} per instance, in file order
    second = collections.Counter()               # handle -> instances after the empty list that ends the result
    ended = False
    for r in roots[1:]:
        if r["$type"].endswith("DefinitionListContainer"):
            for de in r["value"].get("m_definitionList") or []:
                k = _key(de["m_handle"])
                defs[k] = {"name": strings.get((de.get("m_visual") or {}).get("m_text")), "tag": de.get("m_uniqueTag"),
                           "form": (de.get("m_form") or {}).get("$enum"), "custom": k[0] != 999}
                for c in de.get("m_containers") or []:
                    children[_key(c["m_handle"])].append((c.get("m_orderHint") or 0, k))
        elif r["$type"].endswith("InstanceListContainer"):
            ended = ended or not r["value"].get("m_instanceList")
            for inst in r["value"].get("m_instanceList") or []:
                k = _key(inst["m_handle"])
                stored[k].append({s: v for s, v in enumerate(inst.get("m_values") or []) if v})
                second[k] += ended
                if as_client or not ended:
                    values[k] = stored[k][-1]    # last wins; continuations are joined below
    for k, nm in STATIC_ROW_NAMES.items():
        if k in defs and not defs[k]["name"] and not defs[k]["tag"]:
            defs[k]["name"], defs[k]["labelFrom"] = nm, "layout"
    for k, src in ALIAS_ROWS.items():
        if k in defs and not defs[k]["name"] and not defs[k]["tag"] and (defs.get(src) or {}).get("name"):
            defs[k]["name"], defs[k]["labelFrom"] = "%s (= %d/%d)" % ((defs[src]["name"],) + src), "alias"
    i = ref.get("m_fileIndex")
    if out["map"] is None and isinstance(i, int) and i in getattr(strings, "zero_slots", ()) and i > 0:
        out["titleFallback"] = strings.get({"m_fileIndex": i - 1, "m_id": 1})
        out["titleFallbackSlot"] = i - 1
    out["defs"], out["values"] = defs, values
    out["undefinedValueKeys"] = sorted(list(k) for k in values if k not in defs)
    out["repeatedHandles"] = []
    for k, instances in sorted(stored.items()):
        if len(instances) < 2:
            continue
        r = {"handle": list(k), "name": defs.get(k, {}).get("name"),
             "samples": [{s: len(v) for s, v in x.items()} for x in instances]}
        if second[k]:
            r["secondCopy"] = second[k]
        first = instances[:len(instances) - second[k]]
        if not as_client and len(first) > 1:
            joined, why = join_instances(defs[k]["form"] if k in defs else "EVENT" if is_event_key(k) else None, first)
            r["joined"] = why is None
            if why is None:
                values[k] = joined
            else:
                r["reason"] = why
        out["repeatedHandles"].append(r)
    out["children"] = {k: [c for _, c in sorted(v)] for k, v in children.items()}
    return out


def final(values, key, slots):
    return {s: (v[-1] or {}).get("m_value") for s, v in values.get(key, {}).items() if s in slots}


def view_top(a, n):
    slots = {p["slot"] for p in a["players"]}
    rows = []
    for k, d in a["defs"].items():
        f = final(a["values"], k, slots)
        if any(f.values()) and d["form"] == "VALUE" and d["name"]:     # unnamed rows (FourCC holders etc.) only in score
            rows.append({"handle": list(k), "name": d["name"], "final": f})
    rows.sort(key=lambda x: -max(abs(v or 0) for v in x["final"].values()))
    return rows[:n]


def view_score(a):
    """Score-screen templates (forms *_TEMPLATE except BUILD_ORDER / GRAPH) with their stats' final values."""
    slots = {p["slot"] for p in a["players"]}
    tabs = []
    for k, d in sorted(a["defs"].items(), key=lambda kv: kv[0][1]):
        if not (d["form"] or "").endswith("TEMPLATE") or d["form"] in ("BUILD_ORDER_TEMPLATE", "GRAPH_TEMPLATE"):
            continue
        rows = []
        for c in a["children"].get(k, []):
            f = final(a["values"], c, slots)
            if f and any(v for v in f.values()):
                row = {"handle": list(c), "name": a["defs"][c]["name"], "final": f}
                labels = a.get("tagLabels") or {}
                if labels and not a["defs"][c].get("tag") and all(fourcc_tag(v, labels) for v in f.values() if v):
                    row["display"] = {s: "%s %s" % (fourcc_tag(v, labels), tag_label(labels, fourcc_tag(v, labels)))
                                      for s, v in f.items() if v}
                rows.append(row)
        if rows:
            tabs.append({"template": list(k), "name": d["name"], "form": d["form"], "rows": rows})
    return tabs


def view_build(a):
    """Build order per player: every sample of the EVENT stats, as the client shows it
    (the score screen's build-order tiles): time = m_time >> 12 (whole game seconds), supply =
    m_value / (m_maxValue & 0xFFFF) (cap), and m_maxValue >> 16 = the event's position in the build order (sort key;
    raw m_time when absent). Entries without a definition have the name None; the client takes names from its unit and
    upgrade catalogs, not from the definitions."""
    events = {k for k, d in a["defs"].items() if d["form"] == "EVENT"}    # by form, also if the template does not list it
    events |= {k for k in a["values"] if k not in a["defs"] and is_event_key(k)}
    per = collections.defaultdict(list)
    for k in events:
        for slot, samples in a["values"].get(k, {}).items():
            for s in samples:
                t, mx = s.get("m_time"), s.get("m_maxValue")
                per[slot].append({"time": t, "seconds": round(t / EVENT_TIME_SCALE, 1) if isinstance(t, int) else None,
                                  "clock": t >> 12 if isinstance(t, int) else None,
                                  "supply": s.get("m_value"), "cap": mx & 0xFFFF if isinstance(mx, int) else None,
                                  "order": mx >> 16 if isinstance(mx, int) else None, "handle": list(k),
                                  "name": a["defs"].get(k, {}).get("name"), "custom": k[0] != 999, "defined": k in a["defs"]})
    key = lambda e: (e["time"] is None, e["order"] if e["order"] is not None else 1 << 20, e["time"] or 0)  # noqa: E731
    return {slot: sorted(v, key=key) for slot, v in sorted(per.items())}


def view_graphs(a):
    """GRAPHS template series (+ any other multi-sample VALUE stat): {name: {slot: [(time, value)]}}."""
    keys = [c for k, d in a["defs"].items() if d["form"] == "GRAPH_TEMPLATE" for c in a["children"].get(k, [])]
    keys += [k for k, v in a["values"].items() if k not in keys and a["defs"].get(k, {}).get("form") == "VALUE"
             and any(len(x) > 1 for x in v.values())]
    slots = {p["slot"] for p in a["players"]}
    out = {}
    for k in keys:
        name = a["defs"].get(k, {}).get("name") or "%d/%d" % k
        if name in out:                                   # two stats may share a display string
            name = "%s (%d/%d)" % ((name,) + k)
        out[name] = {s: [(x.get("m_time"), x.get("m_value")) for x in v]
                     for s, v in a["values"].get(k, {}).items() if s in slots}
    return out


def plot(graphs, players, path, title):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    names = [n for n, v in graphs.items() if v]
    fig, axes = plt.subplots(len(names) or 1, 1, figsize=(9, 2.6 * max(1, len(names))), squeeze=False)
    label = {p["slot"]: "%d %s %s" % (p["slot"], p["toon"] or p["kind"], p["race"] or "") for p in players}
    for ax, n in zip(axes[:, 0], names):
        for slot, pts in sorted(graphs[n].items()):
            ax.plot([t for t, _ in pts], [v for _, v in pts], label=label.get(slot, str(slot)))
        ax.set_title(n, fontsize=9)
        ax.set_xlabel("seconds (m_time; real time at Faster, see s2gs.md)", fontsize=8)
    if names:
        axes[0, 0].legend(fontsize=7, loc="upper left")
    fig.suptitle(title, fontsize=10)
    fig.tight_layout()
    fig.savefig(path, dpi=110)
    plt.close(fig)


def resolve_src(src, store, region):
    """SRC -> local path of the .s2gs (fetching when the store allows), or None. ValueError for a SRC that is neither
    a file, a Cache::Handle nor a SHA."""
    if os.path.isfile(src):
        return src
    t = os.path.basename(src).lower()
    if re.fullmatch(r"[0-9a-f]{64}(\.s2gs)?", t):
        t = t.split(".")[0] + ".s2gs"
    try:
        usage, reg, sha = bnet_cache.parse_handle(t)
    except ValueError as e:
        raise ValueError("no such file, and not a summary handle or SHA (%s)" % e) from None
    return store.get(sha, usage, reg or region)


DECODE_ERRORS = (ValueError, KeyError, IndexError, TypeError, EOFError, OSError, __import__("zlib").error,
                 __import__("struct").error)


DECODE_CACHE = os.environ.get("SC2_S2GS_DECODE_CACHE") or os.path.join(
    os.environ.get("XDG_CACHE_HOME") or os.path.expanduser("~/.cache"), "sc2-s2gs-decoded")   # gzip JSON per summary SHA-256 (immutable)
USE_DECODE_CACHE = True


def _cached_decode(path):
    """bsn_versioned.decode_file with a content-addressed cache: a summary is immutable, so its decode is keyed by the
    file's SHA-256 and reused across runs (the pure-Python decoder takes ~0.3 s per summary)."""
    import bsn_versioned
    import gzip
    import hashlib
    if not USE_DECODE_CACHE:
        return bsn_versioned.decode_file(path)
    data = open(path, "rb").read()
    # Key = file SHA-256 + decoder identity, so a change to bsn_versioned.py or its protocol tables invalidates entries.
    ver = hashlib.sha256(open(bsn_versioned.__file__, "rb").read()).hexdigest()[:12]
    key = os.path.join(DECODE_CACHE, "%s.%s.json.gz" % (hashlib.sha256(data).hexdigest(), ver))
    if os.path.isfile(key):
        try:
            with gzip.open(key, "rt", encoding="utf-8") as fh:
                return json.loads(fh.read())
        except (OSError, ValueError, EOFError):
            pass                                  # damaged / truncated cache entry: decode again and overwrite
    dec = bsn_versioned.decode_file(path)
    try:
        os.makedirs(DECODE_CACHE, exist_ok=True)
        tmp = key + ".tmp%d" % os.getpid()
        with gzip.open(tmp, "wt", encoding="utf-8") as fh:
            json.dump(dec, fh, ensure_ascii=False, default=str)
        os.replace(tmp, key)
    except (OSError, TypeError, ValueError):
        pass                                      # caching is best effort
    return dec


def decode_summary(path):
    """A .s2gs path -> its decoded $roots; ValueError when the file is not a decodable summary."""
    try:
        dec = _cached_decode(path)
    except DECODE_ERRORS as e:
        raise ValueError("not a decodable .s2gs (%s: %s)" % (type(e).__name__, str(e)[:80])) from None
    roots = dec.get("$roots") if isinstance(dec, dict) else None
    if not roots or not str(roots[0].get("$type", "")).endswith("Summary::Data"):
        raise ValueError("not a game summary (root 0 is %s)" % (roots[0].get("$type") if roots else "missing"))
    return roots


def text_report(name, a, views, n, flag_repeats=False):
    print("%s  %s  %s  speed %s  simulationTime %s s" % (name, a["endTimeUtc"], map_label(a), a["speed"], a["simulationTime"]))
    for p in a["players"]:
        print("  slot %-2d %-8s %-18s %-5s %-9s%s" % (p["slot"], p["kind"], p["toon"] or "-", p["race"] or "-", p["result"],
                                                   " commander %s" % p["commander"] if p["commander"] else ""))
    fmt = lambda f: " ".join("%d:%s" % kv for kv in sorted(f.items()))  # noqa: E731
    if "summary" in views:
        for r in view_top(a, n):
            print("  %-40s %s" % ((r["name"] or "?%s" % r["handle"])[:40], fmt(r["final"])))
    if "score" in views:
        for tab in view_score(a):
            print("  [%s] %s" % (tab["form"], tab["name"] or tab["template"]))
            for r in tab["rows"]:
                print("    %-38s %s" % ((r["name"] or "?%s" % r["handle"])[:38], fmt(r.get("display") or r["final"])))
    if "build" in views:
        for slot, ev in view_build(a).items():
            print("  build order, slot %d (%d entries): time (as the client: m_time >> 12), supply / cap, item" % (slot, len(ev)))
            for e in ev:
                sup = "%s / %s" % (e["supply"], e["cap"]) if e["cap"] is not None else str(e["supply"])
                print("    %6s  %9s  %s%s" % ("%d:%02d" % divmod(e["clock"], 60) if e["clock"] is not None else "?", sup,
                                             e["name"] or "%s %d/%d" % (("unit" if e["handle"][1] >> 24 == 1 else "upgrade", *e["handle"])
                                                                        if is_event_key(tuple(e["handle"])) else ("?", *e["handle"])),
                                             "  (custom)" if e["custom"] else "" if e["defined"] else "  (no definition)"))
    named = sum(1 for d in a["defs"].values() if d["name"])
    print("  definitions %d (%d named, %d custom-namespace)%s" % (
        len(a["defs"]), named, sum(1 for d in a["defs"].values() if d["custom"]),
        "; values without a definition: %s" % " ".join("%d/%d" % tuple(k) for k in a["undefinedValueKeys"])
        if a.get("undefinedValueKeys") else ""))
    if flag_repeats:
        for r in a["repeatedHandles"]:
            kept = "only the last is kept"
            if "joined" in r:
                kept = "joined in file order" if r["joined"] else "not joined (%s), %s" % (r["reason"], kept)
            elif "secondCopy" in r and not a["asClient"]:
                kept = "the first is kept"
            if "secondCopy" in r:
                kept += " (the last %d: second copy of the result)" % r["secondCopy"]
            print("  repeated handle %d/%d (%s): %d instances, samples per slot %s; %s" % (
                tuple(r["handle"]) + (r["name"] or "?", len(r["samples"]),
                                      " then ".join(fmt(x) or "none" for x in r["samples"]), kept)))


def selftest():
    s2ml = '<?xml version="1.0"?><Locale region="enUS"><e id="1">Test Map</e><e id="7">Minerals &amp; Gas</e>' \
           '<e id="8">SCORE SUMMARY</e><e id="9">Marine</e><e id="10">GRAPHS</e></Locale>'
    assert load_s2ml(s2ml)[7] == "Minerals & Gas"
    st = Strings(None)
    st.tables = [("enUS", [None, load_s2ml(s2ml)]), ("zhCN", [{9: "zh only"}, None])]
    assert st.get({"m_fileIndex": 0, "m_id": 9}) == "zh only" and st.get({"m_fileIndex": 5, "m_id": 1}) is None
    txt = lambda i: {"m_text": {"m_fileIndex": 1, "m_id": i}}  # noqa: E731
    player = {"m_playerObject": {"m_playerObjectType": {"Player": {
        "m_toonHandle": {"m_region": 5, "m_programId": "\x00\x00S2", "m_realm": 1, "m_id": 42}}}},
        "m_role": {"Participant": {"m_resultCode": {"$enum": "WIN", "value": 0}}}, "m_actualRace": "Terr"}
    empty = {"m_playerObject": {"m_playerObjectType": {"Empty": None}}, "m_role": {"Participant": {}}}
    d = lambda ns, i, form, text, parent=None: {"m_handle": {"m_nameSpace": ns, "m_id": i}, "m_visual": txt(text) if text else {},  # noqa: E731
                                                "m_form": {"$enum": form}, "m_containers": [{"m_handle": {"m_nameSpace": 999, "m_id": parent}, "m_orderHint": 0}] if parent else []}
    roots = [{"$type": "Battlenet::S2Game::Summary::Data", "value": {
                "m_endTime": 0, "m_simulationTime": 30, "m_mapLink": {"m_speed": "Fasr"},
                "m_playerList": [player, {"m_playerObject": {}}, empty], "m_workingSet": {"m_name": {"m_fileIndex": 1, "m_id": 1}}}},
             {"$type": "Battlenet::Result::DefinitionListContainer", "value": {"m_definitionList": [
                 d(999, 100, "SCORE_TEMPLATE", 8), d(999, 20, "VALUE", 7, 100), d(999, 101, "BUILD_ORDER_TEMPLATE", None),
                 d(999, 500, "EVENT", 9, 101), d(187293, 501, "EVENT", None, 101), d(999, 102, "GRAPH_TEMPLATE", 10),
                 d(999, 21, "VALUE", 7, 102)]}},
             {"$type": "Battlenet::Result::InstanceListContainer", "value": {"m_instanceList": [
                 {"m_handle": {"m_nameSpace": 999, "m_id": 20}, "m_values": [[{"m_value": 9}], []]},
                 {"m_handle": {"m_nameSpace": 999, "m_id": 500}, "m_values": [[{"m_value": 12, "m_time": 900}]]},
                 {"m_handle": {"m_nameSpace": 187293, "m_id": 501}, "m_values": [[{"m_value": 14, "m_time": 300}]]},
                 {"m_handle": {"m_nameSpace": 999, "m_id": 21}, "m_values": [[{"m_value": 0, "m_time": 0}, {"m_value": 3, "m_time": 30}]]}]}}]
    a = analyze(roots, st)
    assert a["map"] == "Test Map" and [p["slot"] for p in a["players"]] == [0], a["players"]
    link = {"m_extraEntries": [{"m_handle": {"m_id": 1, "m_version": 1}, "m_type": {"$enum": "DEPENDENCY"}},
                               {"m_handle": {"m_id": 10877, "m_version": 4}, "m_type": {"$enum": "PRIMARY"}}]}
    assert primary_map({"m_mapLink": link}) == (10877, 4) and primary_map({}) is None
    table = {"CN": {"10877": {"5": {"titles": {"enUS": "Blackrock LE"}}}}}
    b = {"map": None, "mapHandle": (10877, 4)}
    apply_map_title(b, table, "CN", ("enUS",))
    assert b["map"] == "Blackrock LE" and b["mapSource"] == "table v5" and map_label(b).endswith("title from v5]"), b
    c = {"map": "Arcade", "mapHandle": (9, 1)}
    apply_map_title(c, table, "CN", ("enUS",))
    assert c["mapSource"] == "summary" and map_label(c) == "Arcade [map 9 v1]"
    assert view_top(a, 5) == [{"handle": [999, 20], "name": "Minerals & Gas", "final": {0: 9}},
                              {"handle": [999, 21], "name": "Minerals & Gas", "final": {0: 3}}]
    sc = view_score(a)
    assert len(sc) == 1 and sc[0]["name"] == "SCORE SUMMARY" and sc[0]["rows"][0]["final"] == {0: 9}, sc
    bo = view_build(a)[0]
    assert [(e["time"], e["name"], e["custom"]) for e in bo] == [(300, None, True), (900, "Marine", False)], bo
    assert bo[1]["supply"] == 12 and bo[1]["seconds"] == round(900 / 4096, 1) and bo[1]["clock"] == 0
    a["values"][(999, 500)] = {0: [{"m_value": 14, "m_maxValue": (1 << 16) | 15, "m_time": 53215}]}
    a["values"][(187293, 501)] = {0: [{"m_value": 13, "m_maxValue": 15, "m_time": 3474}]}
    bo2 = view_build(a)[0]
    assert [(e["clock"], e["supply"], e["cap"], e["order"]) for e in bo2] == [(0, 13, 15, 0), (12, 14, 15, 1)], bo2
    assert view_graphs(a) == {"Minerals & Gas": {0: [(0, 0), (30, 3)]}}
    labels = {"CLVL": ("CommanderLevel", "Commander Level"), "smJP": ("JarbanPointCaptureKills", "Infested Killed"),
              "acER": ("ACEnemyRace", None)}
    assert fourcc_tag(0x736D4A50, labels) == "smJP" and fourcc_tag(5, labels) is None and tag_label(labels, "acER") == "ACEnemyRace"
    co = {"defs": {(999, 1): {"name": "ALLIED COMMANDERS", "form": "SCORE_TEMPLATE", "custom": False, "tag": None},
                   (999, 24): {"name": "ALLIED COMMANDERS", "form": "VALUE", "custom": False, "tag": "CLVL"},
                   (999, 2): {"name": None, "form": "SCORE_TEMPLATE", "custom": False, "tag": None},
                   (999, 45): {"name": None, "form": "VALUE", "custom": False, "tag": None},
                   (999, 40): {"name": None, "form": "VALUE", "custom": False, "tag": "acER"}},
          "children": {(999, 1): [(999, 24)], (999, 2): [(999, 45), (999, 40)]},
          "values": {(999, 24): {0: [{"m_value": 15}]}, (999, 45): {0: [{"m_value": 0x736D4A50}]}, (999, 40): {0: [{"m_value": 3}]}},
          "players": [{"slot": 0}]}
    apply_score_labels(co, labels)
    assert co["defs"][(999, 24)]["name"] == "Commander Level" and co["defs"][(999, 40)]["name"] == "ACEnemyRace"
    tabs = {t["template"][1]: t for t in view_score(co)}
    assert tabs[2]["rows"][0]["display"] == {0: "smJP Infested Killed"} and "display" not in tabs[1]["rows"][0], tabs
    rec = {"games": {"0": {"ended": 100, "gameFilterId": 15, "decisionName": "WIN", "summary": {"hash": "aa" * 32},
                           "mapLink": {"entries": {"0": {"handle": {"id": 1, "version": 1}, "entryType": 2},
                                                   "1": {"handle": {"id": 10877, "version": 5}, "entryType": 0}}},
                           "matchInfo": {"players": [{"toon": {"region": 5, "programId": "S2", "realm": 1, "id": 7},
                                                      "teamIndex": 0, "actualRace": "Zerg"}, {"toon": None}]}},
                     "1": {"ended": 200, "gameFilterId": 0, "decisionName": "LOSS", "deltaSeasonPoints": -12, "scaled": 4321,
                           "summary": {}, "mapLink": {"entries": {}}, "matchInfo": {"players": []}}}}
    hg = history_games(rec)
    assert [g["key"] for g in hg] == ["1", "0"] and hg[1]["map"] == (10877, 5) and hg[1]["type"] == "COOP"
    assert hg[1]["players"] == [{"toon": "5-S2-1-7", "team": 0, "race": "Zerg"}], hg[1]
    line = history_line(hg[1], None, table, "CN", ("enUS",))
    assert "COOP" in line and "Blackrock LE" in line and "5-S2-1-7 Zerg t0" in line and line.endswith("(summary not local)"), line
    assert " pts-12 mmr 4321" in history_line(hg[0], None, {}, "CN", ("enUS",))
    an = {"map": "Void Thrashing", "players": [{"kind": "Player", "toon": "5-S2-1-7", "race": "Zerg", "commander": "Abat",
                                               "result": "WIN"}, {"kind": "Computer"}]}
    assert history_line(hg[1], an, table, "CN", ("enUS",)).endswith("Void Thrashing  5-S2-1-7 Zerg/Abat WIN")
    # 2026-11-14 review fixes: unnamed rows stay out of the summary view, alias rows, melee title fallback, int deltas
    a["defs"][(999, 30)] = {"name": None, "tag": None, "form": "VALUE", "custom": False}
    a["values"][(999, 30)] = {0: [{"m_value": 1936542288}]}
    assert all(r["name"] for r in view_top(a, 10))
    al = analyze([roots[0], {"$type": "Battlenet::Result::DefinitionListContainer", "value": {"m_definitionList": [
        d(999, 15, "VALUE", 9), d(999, 51, "VALUE", None)]}}], st)
    assert al["defs"][(999, 51)]["name"] == "Marine (= 999/15)" and al["undefinedValueKeys"] == []
    zs = Strings(None)
    zs.tables, zs.zero_slots = [("enUS", [None, load_s2ml(s2ml), None])], {2}
    melee = analyze([{"$type": "Battlenet::S2Game::Summary::Data", "value": {
        "m_mapLink": link, "m_workingSet": {"m_name": {"m_fileIndex": 2, "m_id": 1}}}}], zs)
    assert melee["map"] is None and melee["titleFallback"] == "Test Map" and melee["titleFallbackSlot"] == 1
    apply_map_title(melee, table, "CN", ("enUS",))       # table has only v5: the summary's own slot wins over v5
    assert melee["map"] == "Test Map" and map_label(melee).endswith("title from summary slot 1]"), map_label(melee)
    melee2 = dict(melee, map=None)
    apply_map_title(melee2, {"CN": {"10877": {"4": {"titles": {"enUS": "Exact"}}}}}, "CN", ("enUS",))
    assert melee2["map"] == "Exact" and melee2["mapSource"] == "table"
    xp = analyze([roots[0], {"$type": "Battlenet::Result::DefinitionListContainer", "value": {"m_definitionList": [
        d(999, 43, "VALUE", None)]}}], st)
    assert xp["defs"][(999, 43)]["name"] == "Main Objective XP"
    assert _int(-12.0) == -12 and _int(None) is None and _int(2.5) == 2.5
    # a handle stored twice (32 samples, then 1; the 2012 chunk cut, s2gs.md section 1): the last instance replaces the first
    inst = lambda n: {"m_handle": {"m_nameSpace": 999, "m_id": 500}, "m_values": [[{"m_value": n, "m_time": i} for i in range(n)]]}  # noqa: E731
    twice = analyze([roots[0], roots[1], {"$type": "Battlenet::Result::InstanceListContainer",
                                          "value": {"m_instanceList": [inst(32), inst(1)]}}], st, as_client=True)
    assert len(twice["values"][(999, 500)][0]) == 1 and len(view_build(twice)[0]) == 1
    assert twice["repeatedHandles"] == [{"handle": [999, 500], "name": "Marine", "samples": [{0: 32}, {0: 1}]}]
    assert a["repeatedHandles"] == []
    # continuations (s2gs.md section 1): samples of a repeated EVENT handle are appended per slot in file order, but only
    # if the order number (m_maxValue >> 16) rises strictly over every joined list
    smp = lambda o: {"m_value": o, "m_maxValue": (o << 16) | 15, "m_time": o * 4096}  # noqa: E731
    part = lambda i, *slots: {"$type": "Battlenet::Result::InstanceListContainer", "value": {"m_instanceList": [  # noqa: E731
        {"m_handle": {"m_nameSpace": 999, "m_id": i}, "m_values": [[smp(o) for o in s] for s in slots]}]}}
    rep = lambda *parts, **kw: analyze([roots[0], roots[1], *parts], st, **kw)  # noqa: E731
    orders = lambda an, i: {s: [x["m_value"] for x in v] for s, v in an["values"][(999, i)].items()}  # noqa: E731
    split = (part(500, (1, 2), ()), part(500, (3,), (1,)))
    j = rep(*split)
    assert orders(j, 500) == {0: [1, 2, 3], 1: [1]} and [e["order"] for e in view_build(j)[0]] == [1, 2, 3], j["values"]
    assert j["repeatedHandles"] == [{"handle": [999, 500], "name": "Marine", "samples": [{0: 2}, {0: 1, 1: 1}],
                                     "joined": True}], j["repeatedHandles"]
    assert repeat_warnings("f", j) == []
    d = rep(*split, as_client=True)                      # the client: last wins, no join fields
    assert orders(d, 500) == {0: [3], 1: [1]} and "joined" not in d["repeatedHandles"][0] and repeat_warnings("f", d) == []
    # refused because of order (equal, falling, in one slot only): the whole handle keeps its last instance
    for first, second, slot in ((((1, 2),), ((2,),), 0), (((3, 4),), ((1,),), 0), (((1,), (5,)), ((2,), (4,)), 1)):
        r = rep(part(500, *first), part(500, *second))
        assert orders(r, 500) == {s: list(v) for s, v in enumerate(second)}, r["values"]
        why = "order number does not rise strictly in slot %d" % slot
        assert r["repeatedHandles"][0]["joined"] is False and r["repeatedHandles"][0]["reason"] == why
        assert repeat_warnings("f", r) == ["f: repeated handle 999/500 not joined: %s; last instance kept" % why]
    bare = {"$type": "Battlenet::Result::InstanceListContainer", "value": {"m_instanceList": [
        {"m_handle": {"m_nameSpace": 999, "m_id": 500}, "m_values": [[{"m_value": 7}]]}]}}
    r = rep(part(500, (1,)), bare)
    assert r["repeatedHandles"][0]["reason"] == "slot 0 has a sample without an order number", r["repeatedHandles"]
    for i, form in ((21, "VALUE"), (777, "unknown")):    # refused because of form, even though the order rises
        r = rep(part(i, (1,)), part(i, (2,)))
        assert orders(r, i) == {0: [2]} and r["repeatedHandles"][0]["reason"] == "form is %s, not EVENT" % form
    import contextlib, io  # noqa: E401
    for flag in (False, True):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            text_report("twice", twice, {"build"}, 10, flag_repeats=flag)
        assert ("repeated handle 999/500 (Marine)" in buf.getvalue()) is flag, buf.getvalue()
    for an, tail in ((twice, "; only the last is kept"), (j, "; joined in file order"),
                     (r, "; not joined (form is unknown, not EVENT), only the last is kept")):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            text_report("twice", an, {"build"}, 10, flag_repeats=True)
        assert buf.getvalue().rstrip("\n").endswith(tail), buf.getvalue()
    # an empty list ends the result: what follows is a second copy, used only by the client
    end = {"$type": "Battlenet::Result::InstanceListContainer", "value": {"m_instanceList": []}}
    copy = (part(500, (1, 2)), part(21, (5,)), end, part(500, (1, 2)), part(21, (6,)), end)
    r, c = rep(*copy), rep(*copy, as_client=True)
    assert orders(r, 500) == {0: [1, 2]} == orders(c, 500) and orders(r, 21) == {0: [5]} and orders(c, 21) == {0: [6]}
    assert [x.get("secondCopy") for x in r["repeatedHandles"]] == [1, 1] and repeat_warnings("f", r) == []
    r = rep(part(500, (1, 2)), part(500, (3,)), end, part(500, (1, 2)), part(500, (3,)))    # a continuation, stored twice
    assert orders(r, 500) == {0: [1, 2, 3]} and r["repeatedHandles"][0]["secondCopy"] == 2 and r["repeatedHandles"][0]["joined"]
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        text_report("copy", r, {"build"}, 10, flag_repeats=True)
    assert buf.getvalue().rstrip("\n").endswith("; joined in file order (the last 2: second copy of the result)"), buf.getvalue()
    # an entry without a definition is listed, and joined like any other; the client keeps the last instance. 0x05000000 is no entry
    unit, upgrade = 0x01000777, 0x02000777
    hidden = (part(500, (1,)), part(unit, (2,)), part(upgrade, (4,)), part(0x05000000, (9,)), part(unit, (3,)))
    r, c = rep(*hidden), rep(*hidden, as_client=True)
    assert [(e["order"], e["defined"]) for e in view_build(r)[0]] == [(1, True), (2, False), (3, False), (4, False)], view_build(r)
    assert [e["order"] for e in view_build(c)[0]] == [1, 3, 4]
    # the form decides, not the template: an EVENT that the template does not list counts, a listed VALUE does not
    define = lambda i, form, *up: {"m_handle": {"m_nameSpace": 999, "m_id": i}, "m_form": {"$enum": form},  # noqa: E731
                                   "m_containers": [{"m_handle": {"m_nameSpace": 999, "m_id": u}} for u in up]}
    o = analyze([roots[0], {"$type": "Battlenet::Result::DefinitionListContainer", "value": {"m_definitionList": [
        define(900, "BUILD_ORDER_TEMPLATE"), define(901, "EVENT", 900), define(902, "EVENT"), define(903, "VALUE", 900)]}},
        part(901, (1,)), part(902, (2,)), part(903, (3,))], st)
    assert [e["handle"][1] for e in view_build(o)[0]] == [901, 902], view_build(o)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        text_report("hidden", r, {"build"}, 10)
    assert "unit 999/%d  (no definition)" % unit in buf.getvalue() and "upgrade 999/%d  (no definition)" % upgrade in buf.getvalue()
    print("selftest: OK")
    return 0


def load_summary(path, store, table, region, locales, as_client=False):
    roots = decode_summary(path)
    strings = Strings((roots[0]["value"].get("m_workingSet") or {}).get("m_locales"), store, locales)
    an = analyze(roots, strings, as_client)
    apply_map_title(an, table, region, locales)
    return an


def run_history(a, store, table, views):  # noqa: C901
    """--history: one block per record file, its games newest first, joined with their summaries."""
    try:
        import profile_record   # optional: not part of this repository
    except ImportError:
        print("--history needs a `profile_record` module (GameHistory record parser) on the import path; "
              "it is not part of this repository", file=sys.stderr)
        return 2
    locales = tuple(a.locale.split(","))
    total = joined = bad = 0
    seen = {}            # games signature -> first record file: the same record captured in several requests
    memo = {}            # summary path -> analyzed summary (a game shared by several records is decoded once)
    for rec in a.history:
        try:
            tree = profile_record.annotate(profile_record.build_tree(profile_record.parse_entries(open(rec, "rb").read()),
                                                                     profile_record.RECORDS["history"]))
        except (OSError, ValueError, KeyError, IndexError, TypeError) as e:
            print("%s: not a readable GameHistory record (%s)" % (rec, str(e)[:80]), file=sys.stderr)
            bad += 1
            continue
        games = history_games(tree)
        if not games:          # filterIds-only pages and empty histories
            continue
        sig = tuple((g["key"], g["ended"], (g["summary"] or {}).get("hash")) for g in games)
        if sig in seen and not a.all_records:
            print("%s: same %d game(s) as %s, skipped (--all-records to list it)" % (
                os.path.basename(rec), len(games), os.path.basename(seen[sig])), file=sys.stderr)
            continue
        seen.setdefault(sig, rec)
        if not a.json:
            print("== %s: %d game(s)" % (os.path.basename(rec), len(games)))
        for g in games:
            total += 1
            sm = g["summary"]
            region = sm.get("region") or a.region
            path = store.get(sm["hash"], "s2gs", region) if sm.get("hash") else None
            an = None
            if path:
                if path not in memo:
                    try:
                        memo[path] = load_summary(path, store, table, region, locales, a.as_client)
                        apply_score_labels(memo[path], a.labels)
                    except ValueError as e:
                        print("%s: %s" % (path, e), file=sys.stderr)
                        memo[path] = None
                an = memo[path]
            joined += an is not None
            if a.json:
                print(json.dumps({"record": os.path.basename(rec), **{k: v for k, v in g.items() if k != "summary"},
                                  "summarySha": sm.get("hash"), "mapTitle": an["map"] if an else None,
                                  "summaryPlayers": an["players"] if an else None}, ensure_ascii=False, default=str))
                continue
            print("  " + history_line(g, an, table, region, locales))
            if an and views - {"summary"}:
                text_report("    " + sm["hash"][:16], an, views - {"summary"}, a.stats)
    print("%d game(s), %d with a local summary, %d unique summaries%s" % (
        total, joined, sum(1 for v in memo.values() if v), "" if a.fetch or joined == total else " (add --fetch)"),
        file=sys.stderr)
    if store.fetched:
        print("fetched %d file(s) into %s" % (len(store.fetched), a.store), file=sys.stderr)
    return 1 if bad else 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", nargs="*", help=".s2gs path, 80-hex Cache::Handle, or SHA[.s2gs]")
    ap.add_argument("--view", default="summary", help="comma list of summary, score, build; or all (default summary)")
    ap.add_argument("--stats", type=int, default=10, metavar="N", help="rows of the summary view (default 10)")
    ap.add_argument("--cache", action="append", default=[], help="extra search root for s2gs / s2ml (repeatable)")
    ap.add_argument("--no-default-caches", action="store_true", help="do not search the $SC2_CACHE_DIRS directories")
    ap.add_argument("--fetch", action="store_true", help="download missing s2gs / s2ml from the depot (SHA-256 verified)")
    ap.add_argument("--store", default=bnet_cache.STORE, help="download store (default $SC2_BNET_STORE or ./bnet_store)")
    ap.add_argument("--region", default="CN", help="depot region for a bare SHA (default CN)")
    ap.add_argument("--locale", default="enUS,zhCN", help="string fallback order (default enUS,zhCN)")
    ap.add_argument("--gamedata", help="SC2GameData checkout for score-value labels (default: $SC2_GAME_DATA)")
    ap.add_argument("--maps", default=map_titles.TABLE, help="map title table from map_titles.py (default $SC2_MAP_TITLES or ./map_titles.json)")
    ap.add_argument("--timeline", metavar="CSV", help="write the graph series: file,stat,slot,time,value")
    ap.add_argument("--plot", metavar="PNG", help="plot the graph series (matplotlib; one PNG per file, suffixed)")
    ap.add_argument("--json", action="store_true", help="one JSON object per file (all views)")
    ap.add_argument("--history", nargs="+", metavar="REC", help="GameHistory record files (1049): list their games")
    ap.add_argument("--all-records", action="store_true", help="--history: also list records whose games repeat an earlier record")
    ap.add_argument("--no-decode-cache", action="store_true", help="do not read / write the decode cache (default ~/.cache/sc2-s2gs-decoded, or $SC2_S2GS_DECODE_CACHE)")
    ap.add_argument("--flag-repeats", action="store_true", help="list statistic handles stored more than once")
    ap.add_argument("--as-client", action="store_true",
                    help="read as the client does: every list, the last instance of a handle wins")
    ap.add_argument("--join-repeats", action="store_true", help=argparse.SUPPRESS)   # the default since 2027-01; still accepted
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    global USE_DECODE_CACHE
    USE_DECODE_CACHE = not a.no_decode_cache
    if not a.src and not a.history:
        ap.error("SRC or --history required")
    views = set(VIEWS) if a.view == "all" else set(a.view.split(","))
    if views - set(VIEWS):
        ap.error("--view: unknown %s (use %s or all)" % (",".join(sorted(views - set(VIEWS))), ",".join(VIEWS)))
    if a.history and (a.timeline or a.plot or a.flag_repeats or a.join_repeats):
        ap.error("--timeline / --plot / --flag-repeats work on SRC files, not with --history")
    if a.as_client and a.join_repeats:
        ap.error("--as-client does not join repeated handles")
    if a.gamedata and not gamedata_root(a.gamedata) == a.gamedata:
        print("--gamedata %s: no mods/liberty.sc2mod there; using %s" % (a.gamedata, gamedata_root(a.gamedata) or "none"),
              file=sys.stderr)
    roots_ = a.cache + ([] if a.no_default_caches else [d for d in DEFAULT_CACHES if os.path.isdir(d)])
    roots_ += [bnet_cache.DEFAULT_ROOT] if os.path.isdir(bnet_cache.DEFAULT_ROOT) else []
    store = bnet_cache.Store(roots_, store=a.store, fetch=a.fetch)
    try:
        table = map_titles.load_table(a.maps)
    except ValueError as e:
        print("--maps: %s; continuing without map titles" % e, file=sys.stderr)
        table = {}
    if a.maps != map_titles.TABLE and not os.path.isfile(a.maps):
        print("--maps %s: no such file; continuing without map titles" % a.maps, file=sys.stderr)
    a.labels = load_score_labels(gamedata_root(a.gamedata))
    try:
        tl = csv.writer(open(a.timeline, "w", newline="", encoding="utf-8")) if a.timeline else None
    except OSError as e:
        ap.error("--timeline: %s" % e)
    if tl:
        tl.writerow(["file", "stat", "slot", "time", "value"])
    rc = 0
    if a.history:
        return run_history(a, store, table, views)
    for i, src in enumerate(a.src):
        try:
            path = resolve_src(src, store, a.region)
            if not path:
                print("%s: not found%s" % (src, "" if a.fetch else " (add --fetch to download)"), file=sys.stderr)
                rc = 1
                continue
            roots = decode_summary(path)
        except ValueError as e:
            print("%s: %s" % (src, e), file=sys.stderr)
            rc = 1
            continue
        strings = Strings((roots[0]["value"].get("m_workingSet") or {}).get("m_locales"), store, tuple(a.locale.split(",")))
        an = analyze(roots, strings, as_client=a.as_client)
        for line in repeat_warnings(src, an):
            print(line, file=sys.stderr)
        apply_score_labels(an, a.labels)
        try:
            region = bnet_cache.parse_handle(os.path.basename(src))[1] or a.region
        except ValueError:
            region = a.region
        apply_map_title(an, table, region, tuple(a.locale.split(",")))
        name = os.path.basename(path)[:16]
        graphs = view_graphs(an)
        if tl:
            for stat, per in graphs.items():
                for slot, pts in per.items():
                    for t, v in pts:
                        tl.writerow([name, stat, slot, t, v])
        if a.plot:
            out = a.plot if len(a.src) == 1 else "%s_%d%s" % (os.path.splitext(a.plot)[0], i, os.path.splitext(a.plot)[1])
            plot(graphs, an["players"], out, "%s  %s  %s" % (name, map_label(an), an["endTimeUtc"]))
        if a.json:
            print(json.dumps({"file": name, **{k: an[k] for k in ("map", "mapHandle", "mapSource", "endTime", "endTimeUtc", "instance", "speed",
                                                                   "simulationTime", "players", "undefinedValueKeys")},
                              "top": view_top(an, a.stats), "score": view_score(an),
                              "build": view_build(an), "graphs": {k: {s: v for s, v in p.items()} for k, p in graphs.items()},
                              "unresolvedStringFiles": len(strings.missing),
                              **({"repeatedHandles": an["repeatedHandles"]} if a.flag_repeats else {})},
                             ensure_ascii=False, default=str))
        else:
            text_report(name, an, views, a.stats, a.flag_repeats)
            if strings.missing:
                print("  %d string file(s) not available%s" % (len(strings.missing), "" if a.fetch else " (add --fetch)"))
    if store.fetched:
        print("fetched %d file(s) into %s" % (len(store.fetched), a.store), file=sys.stderr)
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
