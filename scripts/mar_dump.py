#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Bounded MAR trie dump + streaming audit (see mar-database.md). Stdlib; reuses mar_ref.

  mar_dump.py ROOT_OR_MAR --mar N [--prefix P | --prefix-hex H] [--depth D] [--max-nodes N] [--max-bytes B] [--json F] [--dot F]
      Subtree at the prefix (default: the root), D levels deep. Budgets are checked BEFORE anything is written: over
      budget = refusal (exit 2) with the actual size, never truncation.
  mar_dump.py ROOT_OR_MAR --audit [--compare-enumerate] [--out F]
      Every key of every MAR, one at a time in item-id order, hashed (u32 length + bytes); counts and hashes only.
      --compare-enumerate also runs mar_ref's dictionary-building enumerate() and requires equal results (acceptance).
  mar_dump.py --selftest --fixtures DIR    synthetic_t1/t3/t5.mar
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import sys
from collections import deque

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mar_ref  # noqa: E402


def load_dbs(path):
    data = open(path, "rb").read()
    if data[:4] == b"MNDX":
        return mar_ref.load(path)[1]
    if data[:4] == b"MAR\0":
        s = mar_ref.S(data, 0, len(data))
        s.take(4)
        db = mar_ref.Db(s)
        if s.p != len(data):
            raise ValueError("MAR not consumed exactly")
        return {0: db}
    raise ValueError("not an MNDX root or MAR stream: %s" % path)


def children(db, v):
    fc = db.first_child[v]
    return range(fc, db.child_end[v]) if fc else range(0)


def edge(db, v):
    return b"" if v == 0 else db.edge(v)


def find_prefix(db, prefix):
    v, rest = 0, prefix
    while rest:
        for c in children(db, v):
            e = db.edge(c)
            if rest.startswith(e):
                v, rest = c, rest[len(e):]
                break
            if e.startswith(rest):
                return c  # the prefix ends inside this edge
        else:
            return None
    return v


def subtree_size(db, root, depth):
    n, q = 0, deque([(root, 0)])
    while q:
        v, d = q.popleft()
        n += 1
        if d < depth:
            q.extend((c, d + 1) for c in children(db, v))
    return n


def label(e):
    return e.decode("utf-8", "backslashreplace")


def graph(db, root, depth):
    nodes, q = [], deque([(root, 0)])
    while q:
        v, d = q.popleft()
        kids = list(children(db, v))
        linked = v != 0 and bool(db.link[v])
        nodes.append({"id": v, "edge": label(edge(db, v)), "edge_hex": edge(db, v).hex(),
                      "terminal": db.term_rank[v] if db.terminal.total and db.terminal[v] else None,
                      "link": linked, "via": ("next" if db.next is not None else "tail") if linked else None,
                      "children": kids if d < depth else [], "children_beyond_depth": 0 if d < depth else len(kids)})
        if d < depth:
            q.extend((c, d + 1) for c in kids)
    return nodes


def dot_text(nodes):
    def esc(s):
        return s.replace("\\", "\\\\").replace('"', '\\"')
    out = ["digraph mar {", "  node [shape=box];"]
    for n in nodes:
        extra = ", peripheries=2" if n["terminal"] is not None else ""
        term = "\\n#%d" % n["terminal"] if n["terminal"] is not None else ""
        out.append('  n%d [label="%s%s"%s];' % (n["id"], esc(n["edge"]), term, extra))
    out += ["  n%d -> n%d;" % (n["id"], c) for n in nodes for c in n["children"]]
    out.append("}")
    return "\n".join(out) + "\n"


def run_graph(dbs, mar, prefix, depth, max_nodes, max_bytes, json_path, dot_path):
    if mar not in dbs:
        return 1, "no MAR %d (have %s)" % (mar, sorted(dbs))
    db = dbs[mar]
    root = find_prefix(db, prefix)
    if root is None:
        return 1, "prefix %r not found in MAR %d" % (prefix, mar)
    size = subtree_size(db, root, depth)
    if size > max_nodes:
        return 2, "refused: subtree has %d nodes > --max-nodes %d" % (size, max_nodes)
    nodes = graph(db, root, depth)
    texts = {}
    if json_path:
        texts[json_path] = json.dumps({"mar": mar, "prefix_hex": prefix.hex(), "root": root, "depth": depth,
                                       "node_count": len(nodes), "nodes": nodes}, indent=1) + "\n"
    if dot_path:
        texts[dot_path] = dot_text(nodes)
    total = sum(len(t.encode("utf-8")) for t in texts.values())
    if total > max_bytes:
        return 2, "refused: output would be %d bytes > --max-bytes %d" % (total, max_bytes)
    for p, t in texts.items():
        with open(p, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(t)
    return 0, "%d nodes, %d bytes written" % (len(nodes), total)


def iter_keys(db):
    """Keys in item-id order, one at a time: terminal ranks grow with node id, so a node-order scan is item-id order."""
    expect = 0
    for node in range(len(db.lobits)):
        if db.terminal[node]:
            if db.term_rank[node] != expect:
                raise AssertionError("terminal rank %d at node %d, expected %d" % (db.term_rank[node], node, expect))
            parts, v = [], node
            while v:
                parts.append(db.edge(v))
                v = db.parent[v]
            yield b"".join(reversed(parts))
            expect += 1


def key_hash(keys):
    h, n = hashlib.sha256(), 0
    for k in keys:
        h.update(struct.pack("<I", len(k)))
        h.update(k)
        n += 1
    return {"items": n, "sha256": h.hexdigest()}


def audit(dbs):
    return {str(kind): key_hash(iter_keys(db)) for kind, db in sorted(dbs.items())}


def enumerate_reference(dbs):
    out = {}
    for kind, db in sorted(dbs.items()):
        items = db.enumerate()
        if sorted(items) != list(range(len(items))):
            raise AssertionError("MAR %d item ids are not dense" % kind)
        out[str(kind)] = key_hash(items[i] for i in range(len(items)))
    return out


def selftest(fixtures):
    import inspect
    import tempfile
    for name in ("synthetic_t1", "synthetic_t3", "synthetic_t5"):
        dbs = load_dbs(os.path.join(fixtures, name + ".mar"))
        db = dbs[0]
        items = db.enumerate()
        n = len(db.lobits)
        with tempfile.TemporaryDirectory() as d:
            jp, dp = os.path.join(d, "g.json"), os.path.join(d, "g.dot")
            code, msg = run_graph(dbs, 0, b"", 10 ** 6, 10 ** 7, 10 ** 9, jp, dp)
            assert code == 0, msg
            g = json.load(open(jp, encoding="utf-8"))
            assert g["node_count"] == n, (g["node_count"], n)
            assert sum(1 for x in g["nodes"] if x["terminal"] is not None) == len(items)
            assert sum(1 for x in g["nodes"] if x["link"]) == sum(1 for v in range(1, n) if db.link[v])
            dot = open(dp, encoding="utf-8").read()
            declared = {int(line.split()[0][1:]) for line in dot.splitlines()[2:-1] if "->" not in line}
            assert dot.startswith("digraph mar {") and dot.rstrip().endswith("}") and len(declared) == n
            for line in dot.splitlines():
                if "->" in line:
                    a, b = line.strip(" ;").split(" -> ")
                    assert int(a[1:]) in declared and int(b[1:]) in declared
            key0 = items[0]
            sub = find_prefix(db, key0[:3])
            assert sub is not None and subtree_size(db, sub, 10 ** 6) > 1
            wide = len(children(db, 0))
            for args in ((key0[:3], 10 ** 6, 1, 10 ** 9),     # deep: large depth under a prefix
                         (b"", 1, wide - 1, 10 ** 9),         # wide: one level at the root
                         (b"", 10 ** 6, 10, 10 ** 9),         # empty prefix
                         (b"", 10 ** 6, 10 ** 7, 100)):       # byte budget
                os.remove(jp)
                os.remove(dp)
                code, msg = run_graph(dbs, 0, args[0], args[1], args[2], args[3], jp, dp)
                assert code == 2 and msg.startswith("refused") and not os.path.exists(jp) and not os.path.exists(dp), msg
                open(jp, "w").close()
                open(dp, "w").close()
        assert inspect.isgenerator(iter_keys(db))
        ref = enumerate_reference(dbs)
        saved = mar_ref.Db.enumerate

        def forbidden(self):
            raise AssertionError("audit must not call Db.enumerate")
        mar_ref.Db.enumerate = forbidden
        try:
            assert audit(dbs) == ref
        finally:
            mar_ref.Db.enumerate = saved
        assert ref["0"]["items"] == len(items)
    print("selftest ok")
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("path", nargs="?")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--fixtures")
    ap.add_argument("--mar", type=int)
    ap.add_argument("--prefix", default="")
    ap.add_argument("--prefix-hex")
    ap.add_argument("--depth", type=int, default=2)
    ap.add_argument("--max-nodes", type=int, default=2000)
    ap.add_argument("--max-bytes", type=int, default=2 * 1024 * 1024)
    ap.add_argument("--json")
    ap.add_argument("--dot")
    ap.add_argument("--audit", action="store_true")
    ap.add_argument("--compare-enumerate", action="store_true")
    ap.add_argument("--out")
    a = ap.parse_args(argv)
    if a.selftest:
        if not a.fixtures:
            ap.error("--selftest needs --fixtures DIR")
        return selftest(a.fixtures)
    if not a.path:
        ap.error("path required")
    dbs = load_dbs(a.path)
    if a.audit:
        res = {"source": {"generated_by": "mar_dump.py --audit", "input": "MNDX root"},
               "mars": audit(dbs)}
        if a.compare_enumerate:
            res["enumerate_equal"] = enumerate_reference(dbs) == res["mars"]
        text = json.dumps(res, indent=1, sort_keys=True) + "\n"
        if a.out:
            open(a.out, "w", encoding="utf-8", newline="\n").write(text)
        print(text, end="")
        return 0 if res.get("enumerate_equal", True) else 1
    if a.mar is None:
        ap.error("--mar N required in graph mode")
    prefix = bytes.fromhex(a.prefix_hex) if a.prefix_hex else a.prefix.encode("utf-8")
    code, msg = run_graph(dbs, a.mar, prefix, a.depth, a.max_nodes, a.max_bytes, a.json, a.dot)
    print(msg, file=sys.stderr if code else sys.stdout)
    return code


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
