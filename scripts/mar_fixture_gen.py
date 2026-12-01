#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Generate synthetic MAR fixtures with stock marisa-trie (no Blizzard data): deterministic key lists, multi-level tries.

Spec: mar-database.md (building a MAR). Keys are synthetic path-like strings built from a fixed word list
with a fixed seed, long enough that marisa's tails become next tries. Each fixture is marisa's serialization with the
16-byte header "We love Marisa.\\0" replaced by "MAR\\0" (mar-database.md). Needs the `marisa-trie` package (own venv).
Writes per fixture: <name>.mar, <name>.keys (one key per line, item id order: line i = key with key_id i), and a
manifest.json with num_tries, key count, sizes, levels and sha256.
Usage: mar_fixture_gen.py OUTDIR
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import random
import sys

WORDS = ("alpha bravo charlie delta echo foxtrot golf hotel india juliet kilo lima mike november oscar papa quebec "
         "romeo sierra tango uniform victor whiskey xray yankee zulu").split()
EXTS = ("txt", "xml", "dds", "m3", "ogg", "galaxy")


def keys(seed: int, n: int) -> list[bytes]:
    rnd = random.Random(seed)
    out = set()
    while len(out) < n:
        depth = rnd.randint(2, 5)
        parts = ["pkg%02d.testmod" % rnd.randint(0, 9)]
        for _ in range(depth):
            parts.append("_".join(rnd.choice(WORDS) for _ in range(rnd.randint(1, 3))))
        parts[-1] += "_%04d.%s" % (rnd.randint(0, 9999), rnd.choice(EXTS))
        out.add("/".join(parts).encode())
    return sorted(out)


def main() -> int:
    ap = argparse.ArgumentParser(description="Synthetic MAR fixtures built with stock marisa-trie")
    ap.add_argument("outdir")
    outdir = ap.parse_args().outdir
    import marisa_trie  # lazy optional dependency
    os.makedirs(outdir, exist_ok=True)
    man = []
    for name, nt, n in (("synthetic_t1", 1, 1500), ("synthetic_t3", 3, 1500), ("synthetic_t5", 5, 1500)):
        ks = keys(1000 + nt, n)
        t = marisa_trie.BinaryTrie(ks, num_tries=nt)
        blob = t.tobytes()
        assert blob[:16] == b"We love Marisa.\0"
        mar = b"MAR\0" + blob[16:]
        ordered = [t.restore_key(i) for i in range(len(t))]
        open(os.path.join(outdir, name + ".mar"), "wb").write(mar)
        open(os.path.join(outdir, name + ".keys"), "wb").write(b"\n".join(ordered) + b"\n")
        man.append({"name": name, "num_tries": nt, "keys": len(ks), "mar_bytes": len(mar),
                    "sha256": hashlib.sha256(mar).hexdigest(), "marisa_trie": getattr(marisa_trie, "__version__", "1.4.2")})
    json.dump(man, open(os.path.join(outdir, "manifest.json"), "w"), indent=1)
    print(json.dumps(man, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
