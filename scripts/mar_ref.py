#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""P5 reference reader for SC2 MNDX roots, written from mndx-root.md and mar-database.md only.

It implements, per MAR database:
  - enumeration: every key with its item id, from a LOUDS scan (node ids in BFS order) and the link / tail / next-trie rules;
  - the client's exact lookup (find_child with the cache, match_ on reversed next tries, Tail::match) as documented in
    mar-database.md, "Lookup and next-trie matching", run on every enumerated key: it must return that key's own item id.
Then the container: records -> (package name, file path, CKey, size, tier) via MAR0 / MAR1 items, and MAR2 full names.
select0 / select1 are computed from the bits (first-child and parent arrays from the LOUDS scan), which the doc allows.

Usage: mar_ref.py ROOT [--compare OTHER_ROOT] [--listing stormex.jsonl] [--out result.json]
  --compare : record sets and name sets of two roots must be equal (rebuilt-root check)
  --listing : MAR2 names + record CKeys / sizes must equal a stormex listing (lowercased-name join)
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys

sys.setrecursionlimit(10000)


class S:
    def __init__(self, d, p, e):
        self.d, self.p, self.e = d, p, e

    def take(self, n):
        if self.p + n > self.e:
            raise ValueError("read past MAR end")
        b = self.d[self.p:self.p + n]
        self.p += n
        return b

    def u32(self):
        return struct.unpack("<I", self.take(4))[0]

    def u64(self):
        return struct.unpack("<Q", self.take(8))[0]

    def block(self):
        n = self.u64()
        b = self.take(n)
        self.take((-n) & 7)
        return b


class Bits:
    """A MAR sparse array: bits + total; rank1 from a prefix table built here (stored indexes ignored)."""

    def __init__(self, s):
        w = s.block()
        self.total, self.valid = s.u32(), s.u32()
        s.block(); s.block(); s.block()            # base values, select0, select1 (verified by mar_index_check.py)
        self.n = int.from_bytes(w, "little")
        self.words = struct.unpack(f"<{len(w) // 4}I", w)

    def __getitem__(self, i):
        return (self.words[i >> 5] >> (i & 31)) & 1

    def ones_prefix(self):
        """r[i] = ones in [0, i) for i in 0..total."""
        r, c = [0] * (self.total + 1), 0
        for i in range(self.total):
            r[i] = c
            c += (self.words[i >> 5] >> (i & 31)) & 1
        r[self.total] = c
        return r


class Db:
    def __init__(self, s):
        self.louds, self.terminal, self.link = Bits(s), Bits(s), Bits(s)
        self.lobits = s.block()
        hw = s.block()
        self.hi_words = struct.unpack(f"<{len(hw) // 4}I", hw) + (0,)
        self.hi_bpe, self.hi_mask, self.hi_count = s.u32(), s.u32(), s.u64()
        self.tail = s.block()
        self.tail_end = Bits(s)
        self.next = Db(s) if self.link.valid and not self.tail else None
        c = s.block()
        self.cache = [struct.unpack_from("<3I", c, i) for i in range(0, len(c), 12)]
        self.cache_mask = len(self.cache) - 1
        self.num_l1, self.config = s.u32(), s.u32()
        self._scan()

    def _scan(self):
        """LOUDS: bits start '10' for the super root; then per node in BFS order its children as 1s ended by a 0."""
        nn = len(self.lobits)
        self.first_child = [0] * nn   # first child's node id, 0 = leaf
        self.parent = [0] * nn
        node, nxt, pos, total = 0, 1, 2, self.louds.total
        lw = self.louds.words
        while pos < total and node < nn:
            first = nxt
            while pos < total and (lw[pos >> 5] >> (pos & 31)) & 1:
                self.parent[nxt] = node
                nxt += 1
                pos += 1
            self.first_child[node] = first if nxt > first else 0
            self.last_child = None
            node += 1
            pos += 1                   # the terminating 0
        self.child_end = [0] * nn      # one past the last child
        for v in range(1, nn):
            self.child_end[self.parent[v]] = v + 1
        self.link_rank = self.link.ones_prefix()
        self.term_rank = self.terminal.ones_prefix() if self.terminal.total else None

    def link_of(self, node):
        r = self.link_rank[node]
        p = r * self.hi_bpe
        w, o = p >> 5, p & 31
        v = self.hi_words[w] >> o
        if o + self.hi_bpe > 32:
            v |= self.hi_words[w + 1] << (32 - o)
        return self.lobits[node] | ((v & self.hi_mask) << 8)

    # ---- restore (enumeration) ----
    def restore_link(self, link) -> bytes:
        if self.next is not None:
            return self.next.restore_up(link)
        if self.tail_end.total:
            out, o = bytearray(), link
            while True:
                out.append(self.tail[o])
                if self.tail_end[o]:
                    return bytes(out)
                o += 1
        e = self.tail.index(0, link)
        return self.tail[link:e]

    def restore_up(self, node) -> bytes:
        """Reversed next trie: from node up to a child of the root, each node's label or link, in that order."""
        out = bytearray()
        while True:
            out += self.restore_link(self.link_of(node)) if self.link[node] else bytes((self.lobits[node],))
            if node <= self.num_l1:
                return bytes(out)
            node = self.parent[node]

    def edge(self, node) -> bytes:
        return self.restore_link(self.link_of(node)) if self.link[node] else bytes((self.lobits[node],))

    def enumerate(self):
        """item id -> key, by walking each terminal node up to the root."""
        items = {}
        cache = {}
        for node in range(len(self.lobits)):
            if self.terminal[node]:
                parts, v = [], node
                while v:
                    parts.append(self.edge(v))
                    v = self.parent[v]
                items[self.term_rank[node]] = b"".join(reversed(parts))
        return items

    # ---- the client's exact lookup (mar-database.md P4) ----
    def lookup(self, q: bytes):
        st = [0, 0]                    # node, pos
        while st[1] < len(q):
            if not self.find_child(st, q):
                return None
        if not self.terminal[st[0]]:
            return None
        return self.term_rank[st[0]]

    def find_child(self, st, q):
        node = st[0]
        e = self.cache[(node ^ (node << 5) ^ q[st[1]]) & self.cache_mask]
        if e[0] == node:
            if (e[2] & 0xFFFFFF00) == 0xFFFFFF00:
                st[1] += 1
            elif not self.match(e[2], q, st):
                return False
            st[0] = e[1]
            return True
        c, end = self.first_child[node], self.child_end[node]
        if not c:
            return False
        for v in range(c, end):
            if self.link[v]:
                start = st[1]
                if self.match(self.link_of(v), q, st):
                    st[0] = v
                    return True
                if st[1] != start:
                    return False
            elif self.lobits[v] == q[st[1]]:
                st[1] += 1
                st[0] = v
                return True
        return False

    def match(self, link, q, st):
        return self.next.match_next(link, q, st) if self.next is not None else self.tail_match(link, q, st)

    def match_next(self, i, q, st):
        while True:
            e = self.cache[i & self.cache_mask]
            if e[1] == i:
                if (e[2] & 0xFFFFFF00) == 0xFFFFFF00:
                    if (e[2] & 0xFF) != q[st[1]]:
                        return False
                    st[1] += 1
                elif not self.match(e[2], q, st):
                    return False
                i = e[0]
                if i == 0:
                    return True
            else:
                if self.link[i]:
                    if not self.match(self.link_of(i), q, st):
                        return False
                else:
                    if self.lobits[i] != q[st[1]]:
                        return False
                    st[1] += 1
                if i <= self.num_l1:
                    return True
                i = self.parent[i]
            if st[1] >= len(q):
                return False

    def tail_match(self, o, q, st):
        t = self.tail
        if t[o] != q[st[1]]:
            return False
        if not self.tail_end.total:
            while True:
                st[1] += 1
                o += 1
                if t[o] == 0:
                    return True
                if st[1] >= len(q) or t[o] != q[st[1]]:
                    return False
        while True:
            st[1] += 1
            if self.tail_end[o]:
                return True
            o += 1
            if st[1] >= len(q) or t[o] != q[st[1]]:
                return False


def load(path):
    r = open(path, "rb").read()
    assert r[:4] == b"MNDX"
    hv = struct.unpack_from("<I", r, 4)[0]
    off = 20 if hv == 2 else 12
    mo, mc, ms, ro, rc, gc, rs = struct.unpack_from("<7I", r, off)
    mars = {}
    for i in range(mc):
        kind, size, moff = struct.unpack_from("<IQQ", r, mo + i * ms)
        s = S(r, moff, moff + size)
        assert s.take(4) == b"MAR\0"
        mars[kind] = Db(s)
        assert s.p == moff + size, "MAR not consumed exactly"
    recs = [struct.unpack_from("<I16sI", r, ro + i * rs) for i in range(rc)]
    return r, mars, recs, gc


def analyse(path):
    r, mars, recs, gc = load(path)
    res = {"md5": hashlib.md5(r).hexdigest(), "dbs": {}}
    names = {}
    for kind, db in sorted(mars.items()):
        items = db.enumerate()
        names[kind] = items
        bad = sum(1 for i, k in items.items() if db.lookup(k) != i)
        levels, d = 0, db
        while d:
            levels, d = levels + 1, d.next
        res["dbs"][kind] = {"items": len(items), "levels": levels, "lookup_mismatch": bad,
                            "item_ids_dense": sorted(items) == list(range(len(items)))}
    # records -> groups: group i = MAR1 item i, ends at bit 31
    rows, g, cnt = set(), 0, 0
    for flags, ck, size in recs:
        pkg = names[0][flags & 0xFFFFFF].decode("utf-8", "surrogateescape")
        path = names[1][g].decode("utf-8", "surrogateescape")
        rows.add((pkg, path, ck.hex(), size, (flags >> 24) & 0x3F))
        if flags >> 31:
            g += 1
    res["records"], res["groups_seen"], res["group_count"] = len(recs), g, gc
    res["record_set_size"] = len(rows)
    return res, rows, names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--compare")
    ap.add_argument("--listing")
    ap.add_argument("--out")
    a = ap.parse_args()
    res, rows, names = analyse(a.root)
    ok = all(d["lookup_mismatch"] == 0 and d["item_ids_dense"] for d in res["dbs"].values()) and res["groups_seen"] == res["group_count"]
    out = {"source": {"generated_by": "mar_ref.py", "input": "MNDX root"}, "root": res}
    if a.compare:
        r2, rows2, names2 = analyse(a.compare)
        cmp = {"other": r2, "record_sets_equal": rows == rows2,
               "mar2_name_sets_equal": set(names[2].values()) == set(names2[2].values()),
               "mar0_name_sets_equal": set(names[0].values()) == set(names2[0].values()),
               "mar1_name_sets_equal": set(names[1].values()) == set(names2[1].values())}
        ok &= all(v for k, v in cmp.items() if k.endswith("equal")) and all(
            d["lookup_mismatch"] == 0 for d in r2["dbs"].values())
        out["compare"] = cmp
    if a.listing:
        lst = {}
        with open(a.listing, encoding="utf-8") as f:
            for line in f:
                j = json.loads(line)
                lst[j["Fullname"].replace("\\", "/")] = (j["CKey"].lower(), j["ContentSize"])
        full = {}
        for pkg, path, ck, size, tier in rows:
            full[(pkg + "/" + path)] = (ck, size)
        mar2 = {n.decode("utf-8", "surrogateescape") for n in names[2].values()}
        lower_lst = {k.lower(): v for k, v in lst.items()}
        lcmp = {"listing_lines": len(lst), "mar2_names_equal_listing_names": mar2 == set(lst),
                "record_fullnames_equal_listing_lower": set(full) == set(lower_lst),
                "ckey_size_mismatch": sum(1 for k, v in full.items() if lower_lst.get(k) != v)}
        ok &= lcmp["mar2_names_equal_listing_names"] and lcmp["record_fullnames_equal_listing_lower"] and lcmp["ckey_size_mismatch"] == 0
        out["listing"] = lcmp
    out["ok"] = ok
    print(json.dumps({k: v for k, v in out.items() if k != "source"}, indent=1))
    if a.out:
        json.dump(out, open(a.out, "w"), indent=1)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
