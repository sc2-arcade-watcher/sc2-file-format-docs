#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""P4 check: rebuild every rank / select index of every MAR bit vector from its bits alone and require equality with the
stored arrays (the construction rule a MAR builder must follow for the 96921 client).

Spec: mar-database.md (rank and select; building a MAR). Rules under test (the client's rank / select-one; layout as marisa-trie
BitVector::build_index):
  bits      : u32 words, rounded up to whole 64-bit units
  base values: one 12-byte entry per 512 bits plus one: abs = ones before the block; rel1..7 = ones before 64-bit sub-block
               k within the block (7, 8, 8, 9, 9, 9, 9 bits: p0 = rel1 | rel2 << 7 | rel3 << 15 | rel4 << 23,
               p1 = rel5 | rel6 << 9 | rel7 << 18); the extra entry's abs = total ones
  select1   : bit index of every 512th one (ones 0, 512, ...), then the bit count; select0 the same for zeros
Output: per vector which arrays are present and whether each rebuilt array equals the stored one.

Usage: mar_index_check.py <decoded MNDX root> [--out result.json]
"""
from __future__ import annotations

import argparse
import json
import struct
import sys


class S:
    def __init__(self, d, p, e):
        self.d, self.p, self.e = d, p, e

    def take(self, n):
        assert self.p + n <= self.e, "read past MAR end"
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


def u32s(b):
    return list(struct.unpack(f"<{len(b) // 4}I", b))


def sparse(s):
    bits = u32s(s.block())
    total, valid = s.u32(), s.u32()
    bv = s.block()
    sel0, sel1 = u32s(s.block()), u32s(s.block())
    return {"bits": bits, "total": total, "valid": valid, "bv": [struct.unpack_from("<3I", bv, i) for i in range(0, len(bv), 12)],
            "sel0": sel0, "sel1": sel1}


def rebuild(v):
    total, words = v["total"], v["bits"]
    bit = lambda i: (words[i >> 5] >> (i & 31)) & 1
    exp_words = ((total + 63) // 64) * 2
    bv, sel0, sel1 = [], [], []
    ones = zeros = 0
    rel = [0] * 8
    blk_abs = 0
    for i in range(total):
        if i % 512 == 0:
            if i:
                bv.append(pack(blk_abs, rel))
            blk_abs, rel = ones, [0] * 8
        if i % 64 == 0 and i % 512:
            rel[(i % 512) // 64] = ones - blk_abs
        if bit(i):
            if ones % 512 == 0:
                sel1.append(i)
            ones += 1
        else:
            if zeros % 512 == 0:
                sel0.append(i)
            zeros += 1
    if total:
        # sub-blocks past the end of the last block carry the running count
        for k in range(1, 8):
            if (total - 1) % 512 < k * 64:
                rel[k] = ones - blk_abs
        bv.append(pack(blk_abs, rel))
        bv.append(pack(ones, [0] * 8))
        sel0.append(total)
        sel1.append(total)
    return {"words": len(words) == exp_words, "valid": ones == v["valid"], "bv": bv == v["bv"],
            "sel0": None if not v["sel0"] else sel0 == v["sel0"], "sel1": None if not v["sel1"] else sel1 == v["sel1"],
            "n_bv": len(v["bv"]), "n_sel0": len(v["sel0"]), "n_sel1": len(v["sel1"])}


def pack(a, r):
    return (a, r[1] | r[2] << 7 | r[3] << 15 | r[4] << 23, r[5] | r[6] << 9 | r[7] << 18)


def database(s, depth, out, tag):
    names = ["louds", "terminal", "link"]
    vs = [sparse(s) for _ in names]
    s.block()                                  # lobits
    s.block(); s.u32(); s.u32(); s.u64()       # hibits
    frag = s.block()
    marks = sparse(s)
    for n, v in zip(names + ["tail_end"], vs + [marks]):
        if v["total"]:
            out.append({"mar": tag, "level": depth, "vector": n, **rebuild(v)})
    if vs[2]["valid"] and not frag:
        database(s, depth + 1, out, tag)
    s.block(); s.u32(); s.u32()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--out")
    a = ap.parse_args()
    r = open(a.root, "rb").read()
    assert r[:4] == b"MNDX"
    off = 20 if struct.unpack_from("<I", r, 4)[0] == 2 else 12
    mo, mc, ms = struct.unpack_from("<3I", r, off)
    res = []
    for i in range(mc):
        kind, size, moff = struct.unpack_from("<IQQ", r, mo + i * ms)
        s = S(r, moff + 4, moff + size)
        database(s, 0, res, kind)
    ok = all(x["words"] and x["valid"] and x["bv"] and x["sel0"] is not False and x["sel1"] is not False for x in res)
    for x in res:
        print(x)
    print("ALL_EQUAL" if ok else "MISMATCH")
    if a.out:
        json.dump({"source": {"generated_by": "mar_index_check.py", "input": "MNDX root"},
                   "vectors": res, "all_equal": ok}, open(a.out, "w"), indent=1)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
