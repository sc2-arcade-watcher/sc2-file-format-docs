#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Generate a synthetic MNDX root (no Blizzard data) from a small JSON description, with stock marisa-trie for the MARs.

Spec: mndx-root.md (layout, groups, MAR kinds) and mar-database.md (a MAR is marisa's serialization with the 16-byte header
"We love Marisa.\\0" replaced by "MAR\\0"). Layout written, as in real roots: 48-byte header (version 2), the MAR table
(3 x 20 B, kinds 0, 1, 2), the record table (24 B each), then MAR0, MAR1, MAR2 back to back.
  MAR0 = package paths (lowercase); MAR1 = file paths relative to a package (lowercase, '/'); MAR2 = full names
  "<package>/<path in original case>", one per record. Item ids are marisa's (not input order): record package indexes
  and the group order (group i = MAR1 item i) are taken from the built tries; the manifest lists them.
  num_tries per MAR (default 1, 1, 5) is stored in the MAR's config word (low 7 bits), as in real roots.
Input JSON (default: the built-in fixture below, `--spec FILE` to replace it):
  {"build_id": 1, "build_id2": 1, "packages": [path, ...],
   "files": [{"path": "GameData/A.xml", "records": [{"package": path, "tier": 0..63, "size": n, "ckey": 32 hex}]}]}
Writes <outdir>/<name>.mndx and <outdir>/<name>.json (manifest: md5 = the root's CKey, sha256, item ids, records).
Needs the `marisa-trie` package (own venv). Usage: mndx_fixture_gen.py OUTDIR [--name N] [--spec FILE] [--num-tries 1,1,5]
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import sys


def key_for(k: int) -> str:
    """Deterministic 16-byte test key: byte i = (k * 17 + i) & 0xFF."""
    return bytes((k * 17 + i) & 0xFF for i in range(16)).hex()


DEFAULT = {
    "build_id": 1, "build_id2": 1,
    "packages": ["mods/core.sc2mod", "mods/core.sc2mod/base.sc2data"],
    "files": [
        {"path": "GameData/A.xml",
         "records": [{"package": "mods/core.sc2mod/base.sc2data", "tier": 3, "size": 100, "ckey": key_for(1)}]},
        {"path": "ReadMe.TXT",
         "records": [{"package": "mods/core.sc2mod", "tier": 0, "size": 7, "ckey": key_for(2)}]},
    ],
}


def build_mar(keys: list[bytes], num_tries: int):
    import marisa_trie  # lazy optional dependency (https://github.com/pytries/marisa-trie)
    t = marisa_trie.BinaryTrie(keys, num_tries=num_tries)
    blob = t.tobytes()
    assert blob[:16] == b"We love Marisa.\0"
    return b"MAR\0" + blob[16:], {k: t.key_id(k) for k in keys}


def build(spec: dict, num_tries=(1, 1, 5)):
    pkgs = [p.lower().encode() for p in spec["packages"]]
    assert len(set(pkgs)) == len(pkgs), "duplicate package"
    files = {}
    for f in spec["files"]:
        rel = f["path"].replace("\\", "/")
        k = rel.lower().encode()
        assert k not in files, "duplicate file path: %s" % rel
        assert f["records"], "file without records: %s" % rel
        files[k] = (rel, f["records"])
    full = sorted({(r["package"].lower() + "/" + rel).encode() for rel, recs in files.values() for r in recs})
    mar0, pid = build_mar(pkgs, num_tries[0])
    mar1, fid = build_mar(sorted(files), num_tries[1])
    mar2, nid = build_mar(full, num_tries[2])
    recs, out_files = [], []
    for k in sorted(files, key=lambda k: fid[k]):                       # group i = MAR1 item i
        rel, rs = files[k]
        rows = []
        for j, r in enumerate(rs):
            pk = r["package"].lower().encode()
            assert pk in pid, "record names an unknown package: %s" % r["package"]
            assert 0 <= r["tier"] <= 63 and r["size"] > 0
            flags = pid[pk] | (r["tier"] << 24) | (0x80000000 if j == len(rs) - 1 else 0)
            recs.append(struct.pack("<I16sI", flags, bytes.fromhex(r["ckey"]), r["size"]))
            rows.append({"record": len(recs) - 1, "package_index": pid[pk], "tier": r["tier"], "size": r["size"],
                         "ckey": r["ckey"]})
        out_files.append({"path": rel, "file_index": fid[k], "records": rows})
    hdr_len, tab_len = 48, 3 * 20
    rec_off = hdr_len + tab_len
    mar_off = rec_off + len(recs) * 24
    table, o = b"", mar_off
    for kind, m in enumerate((mar0, mar1, mar2)):
        table += struct.pack("<IQQ", kind, len(m), o)
        o += len(m)
    hdr = struct.pack("<4s11I", b"MNDX", 2, 2, spec["build_id"], spec["build_id2"], hdr_len, 3, 20, rec_off,
                      len(recs), len(files), 24)
    root = hdr + table + b"".join(recs) + mar0 + mar1 + mar2
    man = {"bytes": len(root), "md5": hashlib.md5(root).hexdigest(), "sha256": hashlib.sha256(root).hexdigest(),
           "num_tries": list(num_tries), "packages": [{"path": p.decode(), "package_index": pid[p]} for p in pkgs],
           "files": out_files, "full_names": [{"name": n.decode(), "item": nid[n]} for n in full]}
    return root, man


def main() -> int:
    ap = argparse.ArgumentParser(description="Synthetic MNDX root built with stock marisa-trie")
    ap.add_argument("outdir")
    ap.add_argument("--name", default="synthetic_mndx")
    ap.add_argument("--spec")
    ap.add_argument("--num-tries", default="1,1,5")
    a = ap.parse_args()
    spec = json.load(open(a.spec, encoding="utf-8")) if a.spec else DEFAULT
    root, man = build(spec, tuple(int(x) for x in a.num_tries.split(",")))
    from importlib.metadata import version  # https://docs.python.org/3/library/importlib.metadata.html
    man["marisa_trie"] = version("marisa-trie")
    os.makedirs(a.outdir, exist_ok=True)
    open(os.path.join(a.outdir, a.name + ".mndx"), "wb").write(root)
    json.dump(man, open(os.path.join(a.outdir, a.name + ".json"), "w", encoding="utf-8"), indent=1)
    print(json.dumps(man, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
