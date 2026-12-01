#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Evidence: the MARs of an MNDX root are marisa-trie LoudsTrie serializations with the 16-byte header replaced by "MAR\\0".

Spec: mar-database.md (identification). Needs the `marisa-trie` Python package (stock upstream
library, https://github.com/pytries/marisa-trie wrapping https://github.com/s-yata/marisa-trie); run it in its own venv.
Per MAR it checks:
  load     : marisa BinaryTrie.frombytes("We love Marisa.\\0" + MAR[4:]) succeeds; key count equals mar_ref.py's;
  ids      : key_id(key) == item id and restore_key(id) == key for every key enumerated by mar_ref.py;
  roundtrip: tobytes() is byte-identical to the input;
  build    : (informational) BinaryTrie(keys, num_tries=<config & 0x7F>) with default settings (equal weights) gives the
             same bytes; differing bytes are attributed to a stream block, and bits past the last packed entry are flagged.
Exit 0 = loadable (load, ids, round-trip); the second word says whether the bytes equal stock marisa's default build.
Usage: mar_marisa_check.py ROOT [--out result.json]
"""
from __future__ import annotations

import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mar_ref  # noqa: E402

MARISA_HEADER = b"We love Marisa.\0"


def block_map(mar: bytes):
    """[start, end, tag, used_bits] of every stream block of a database (used_bits only for the packed hi-bits array)."""
    marks = []

    class T(mar_ref.S):
        tag = ""

        def block(self):
            p = self.p
            v = super().block()
            marks.append([p, self.p, self.tag, None])
            return v

    s = T(mar, 4, len(mar))

    def sparse(t):
        s.tag = f"{t}.bits"; s.block()
        s.u32()
        valid = s.u32()
        for part in ("bv", "sel0", "sel1"):
            s.tag = f"{t}.{part}"; s.block()
        return valid

    def db(d):
        sparse(f"L{d}.louds"); sparse(f"L{d}.terminal")
        link_valid = sparse(f"L{d}.link")
        s.tag = f"L{d}.lobits"; s.block()
        s.tag = f"L{d}.hibits"; s.block()
        bpe, _mask, cnt = s.u32(), s.u32(), s.u64()
        marks[-1][3] = bpe * cnt
        s.tag = f"L{d}.tail"; t = s.block()
        sparse(f"L{d}.tailend")
        if link_valid and not t:      # same rule as the loader
            db(d + 1)
        s.tag = f"L{d}.cache"; s.block(); s.u32(); s.u32()

    db(0)
    return marks


def only_unused_bits(m, j, a, b):
    """True if bytes a (stored) and b (built) at MAR offset j differ only in bits past the block's used bits."""
    if m is None or m[3] is None:
        return False
    bit0 = (j - m[0] - 8) * 8                      # first bit of this byte within the array data
    used = max(0, min(8, m[3] - bit0))
    return ((a ^ b) & ((1 << used) - 1)) == 0


def check(root: str):
    import marisa_trie  # lazy: optional dependency
    r = open(root, "rb").read()
    off = 20 if struct.unpack_from("<I", r, 4)[0] == 2 else 12
    mo, mc, ms = struct.unpack_from("<3I", r, off)
    _, mars, _, _ = mar_ref.load(root)
    out = []
    for i in range(mc):
        kind, size, moff = struct.unpack_from("<IQQ", r, mo + i * ms)
        mar = r[moff:moff + size]
        blob = MARISA_HEADER + mar[4:]
        t = marisa_trie.BinaryTrie()
        t.frombytes(blob)
        items = mars[kind].enumerate()
        res = {"kind": kind, "keys": len(items), "marisa_keys": len(t),
               "key_id_mismatch": sum(1 for iid, k in items.items() if t.key_id(k) != iid),
               "restore_mismatch": sum(1 for iid, k in items.items() if t.restore_key(iid) != k),
               "roundtrip_identical": t.tobytes() == blob}
        nt = mars[kind].config & 0x7F
        built = marisa_trie.BinaryTrie(list(items.values()), num_tries=nt).tobytes()
        res["build_num_tries"] = nt
        res["build_identical"] = built == blob
        if not res["build_identical"] and len(built) == len(blob):
            diffs = [j - len(MARISA_HEADER) + 4 for j in range(len(blob)) if blob[j] != built[j]]
            marks = block_map(mar)
            where = []
            for j in diffs:
                m = next((m for m in marks if m[0] <= j < m[1]), None)
                where.append({"offset": j, "block": m[2] if m else "scalar", "stored": mar[j],
                              "built": built[j - 4 + len(MARISA_HEADER)],
                              "only_unused_bits": only_unused_bits(m, j, mar[j], built[j - 4 + len(MARISA_HEADER)])})
            res["build_diff"] = where
        res["build_length_equal"] = len(built) == len(blob)
        out.append(res)
        print(json.dumps(res))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--out")
    a = ap.parse_args()
    import marisa_trie
    res = check(a.root)
    ok = all(x["keys"] == x["marisa_keys"] and not x["key_id_mismatch"] and not x["restore_mismatch"] and x["roundtrip_identical"]
             for x in res)
    # informational: a MAR written by another builder (e.g. a single-level fixture) is valid without being marisa's default build
    stock = all(x["build_identical"] or all(d["only_unused_bits"] for d in x.get("build_diff", [{"only_unused_bits": False}]))
                for x in res)
    print(("MARISA_LOADABLE" if ok else "MISMATCH") + (" STOCK_BUILD_EQUIVALENT" if stock else " NOT_STOCK_BUILD"))
    if a.out:
        json.dump({"source": {"generated_by": "mar_marisa_check.py", "input": "MNDX root",
                              "marisa_trie": getattr(marisa_trie, "__version__", "unknown")}, "mars": res, "loadable": ok, "stock_build_equivalent": stock},
                  open(a.out, "w"), indent=1)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
