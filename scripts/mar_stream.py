#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""P3 check: parse the MAR (trie database) streams of an MNDX root using only the stream rules read from the 96921 client,
and require byte-exact consumption of every MAR.

Rules (read from the StarCraft II client 5.0.15.96921; spec: mar-database.md):
  MAR file          = "MAR\\0" + database
  database          =
                      sparse[collision_table] sparse[file_name_indexes] sparse[collision_hibits_indexes]
                      lobits:   u64 n, n bytes, pad to 8
                      hibits:   dwords, u32 bits_per_entry (<= 32, else error 10), u32 mask, u64 entry_count
                      fragment table (tail): u64 n, n bytes, pad, sparse[path_marks]
                      child database, recursively, iff collision_hibits_indexes.valid_count != 0 and fragment bytes n == 0
                      hash table: u64 bytes (multiple of 12), 12-byte entries, pad
                      u32 field_214, u32 config word
  sparse            =
                      dwords[item_bits] u32 total_count u32 valid_count (<= total, else error 10)
                      base values: u64 bytes (multiple of 12), entries, pad; dwords[select0] dwords[select1]
  dwords            = u64 bytes (multiple of 4), bytes, pad to 8
Output: per MAR the consumed byte count vs its size and per-database counts (derived numbers only).

Usage: mar_stream.py <decoded MNDX root> [--out stats.json]
"""
from __future__ import annotations

import argparse
import json
import struct
import sys


class Stream:
    def __init__(self, data: bytes, pos: int, end: int):
        self.d, self.p, self.end = data, pos, end

    def take(self, n: int) -> bytes:
        if self.p + n > self.end:
            raise ValueError(f"read past MAR end at {self.p:#x} (+{n})")
        b = self.d[self.p:self.p + n]
        self.p += n
        return b

    def u32(self) -> int:
        return struct.unpack("<I", self.take(4))[0]

    def u64(self) -> int:
        return struct.unpack("<Q", self.take(8))[0]

    def pad(self, n: int):
        self.take((-n) & 7)


def dwords(s: Stream) -> int:
    n = s.u64()
    if n % 4:
        raise ValueError(f"dword array byte count {n} not a multiple of 4")
    s.take(n)
    s.pad(n)
    return n // 4


def sparse(s: Stream) -> dict:
    bits = dwords(s)
    total, valid = s.u32(), s.u32()
    if valid > total:
        raise ValueError("valid > total (error 10)")
    nb = s.u64()
    if nb % 12:
        raise ValueError("base values not a multiple of 12 (error 10)")
    s.take(nb)
    s.pad(nb)
    sel0, sel1 = dwords(s), dwords(s)
    return {"bit_dwords": bits, "total": total, "valid": valid, "base_values": nb // 12, "select0": sel0, "select1": sel1}


def database(s: Stream, depth: int = 0) -> dict:
    db: dict = {"depth": depth}
    db["collision_table"] = sparse(s)
    db["file_name_indexes"] = sparse(s)
    db["collision_hibits_indexes"] = sparse(s)
    n = s.u64(); s.take(n); s.pad(n)
    db["lobits_bytes"] = n
    hi_dwords = dwords(s)
    bpe, mask, count = s.u32(), s.u32(), s.u64()
    if bpe > 32:
        raise ValueError("bits_per_entry > 32 (error 10)")
    db["hibits"] = {"dwords": hi_dwords, "bits_per_entry": bpe, "mask": mask, "entries": count}
    n = s.u64(); s.take(n); s.pad(n)
    db["fragment_bytes"] = n
    db["path_marks"] = sparse(s)
    if db["collision_hibits_indexes"]["valid"] and n == 0:
        db["child"] = database(s, depth + 1)
    nb = s.u64()
    if nb % 12:
        raise ValueError("hash table not a multiple of 12 (error 10)")
    s.take(nb); s.pad(nb)
    db["hash_entries"] = nb // 12
    db["field_214"] = s.u32()
    db["config_word"] = s.u32()
    return db


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("root")
    ap.add_argument("--out")
    a = ap.parse_args()
    r = open(a.root, "rb").read()
    assert r[:4] == b"MNDX"
    hver = struct.unpack_from("<I", r, 4)[0]
    off = 20 if hver == 2 else 12
    mar_off, mar_count, mar_size = struct.unpack_from("<3I", r, off)
    out = {"source": {"generated_by": "mar_stream.py", "input": "MNDX root"}, "mars": []}
    ok = True
    for i in range(mar_count):
        kind, size, moff = struct.unpack_from("<IQQ", r, mar_off + i * mar_size)
        s = Stream(r, moff, moff + size)
        if s.take(4) != b"MAR\0":
            raise ValueError("bad MAR signature")
        db = database(s)
        consumed = s.p - moff
        ok &= consumed == size
        out["mars"].append({"kind": kind, "size": size, "consumed": consumed, "exact": consumed == size, "db": db})
        print(f"MAR kind {kind}: size {size}, consumed {consumed}, exact={consumed == size}, child={'child' in db}")
    if a.out:
        json.dump(out, open(a.out, "w"), indent=1)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
