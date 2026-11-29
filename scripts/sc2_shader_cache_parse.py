# SPDX-License-Identifier: MIT
"""Parse a SC2 shader cache (userCache.bin / baselineCache.bin / deltaCache.bin).

Layout observed on S2C build 96921. Verification harness for shader-cache-bin.md.

Usage: python sc2_shader_cache_parse.py PATH_TO_CACHE_FILE
(the caches live in the game's per-user data folder, under Versions/Shaders<N>/)

ASCII output only (Windows cp1252 safe).
"""
import struct
import sys
import zlib

HDR = "<16sIIIIIIIIIII"  # 0x00..0x3C = 60 bytes, exactly what the loader reads


def parse(path):
    data = open(path, "rb").read()
    n = len(data)
    print("file  : %s" % path)
    print("size  : %d bytes" % n)

    (pad16, magic, version, sec1_off, sec1_size, blob_off,
     unk24, index_off, index_size, sig_count, cache_ver, stamp) = struct.unpack_from(HDR, data, 0)

    print("\n--- header (first 60 bytes, as read by the loader) ---")
    print("  +0x00 pad16        : %s" % pad16.hex())
    print("  +0x10 magic        : 0x%08X %r  (loader requires 0x5245534D)" % (magic, struct.pack("<I", magic)))
    print("  +0x14 version      : %d              (loader requires 8)" % version)
    print("  +0x18 sec1_off     : %d" % sec1_off)
    print("  +0x1C sec1_size    : %d" % sec1_size)
    print("  +0x20 blob_off     : %d" % blob_off)
    print("  +0x24 blob_total   : %d   (not read by the loader)" % unk24)
    print("  +0x28 index_off    : %d" % index_off)
    print("  +0x2C index_size   : %d" % index_size)
    print("  +0x30 sig_count    : %d" % sig_count)
    print("  +0x34 cache_ver    : %d" % cache_ver)
    print("  +0x38 stamp        : 0x%08X" % stamp)

    ok = True

    def check(label, cond, detail=""):
        nonlocal ok
        print("  [%s] %s%s" % ("PASS" if cond else "FAIL", label, (" -- " + detail) if detail else ""))
        if not cond:
            ok = False

    print("\n--- header invariants ---")
    check("magic == 'MSER' (0x5245534D)", magic == 0x5245534D)
    check("version == 8", version == 8)
    # the loader tests both dwords at +0x30 in ONE 64-bit compare against 0xA18F00000019
    combined = struct.unpack_from("<Q", data, 0x30)[0]
    check("qword@0x30 == 0xA18F00000019", combined == 0xA18F00000019,
          "got 0x%X (sig_count=%d, cache_ver=%d)" % (combined, sig_count, cache_ver))
    check("blob_off == sec1_off + sec1_size", blob_off == sec1_off + sec1_size,
          "%d vs %d + %d" % (blob_off, sec1_off, sec1_size))
    check("index_off + index_size == filesize", index_off + index_size == n,
          "%d + %d = %d, file %d" % (index_off, index_size, index_off + index_size, n))
    check("index_off <= filesize", index_off <= n)

    print("\n--- profile signature block (100 bytes at 0x3C = 25 x uint32) ---")
    sigs = struct.unpack_from("<25I", data, 0x3C)
    check("sig_count == 25", sig_count == 25)
    print("  first 8: %s" % " ".join("0x%08X" % s for s in sigs[:8]))

    print("\n--- index records at %d (len %d) ---" % (index_off, index_size))
    idx = data[index_off:index_off + index_size]
    off = 0
    count = 0
    blob_cursor = blob_off
    max_blob = 0
    crc_tail_bad = 0
    crc_blob_bad = 0
    profiles = {}
    stage_masks = {}
    while off < len(idx):
        if off + 12 > len(idx):
            check("record header fits at index offset %d" % off, False)
            break
        w0 = struct.unpack_from("<I", idx, off)[0]
        tail_len = w0 & 0xFF
        blob_size = w0 >> 8
        rec_len = tail_len + 12
        if off + rec_len > len(idx):
            check("record %d body fits (need %d, have %d)" % (count, rec_len, len(idx) - off), False)
            break
        crc_tail = struct.unpack_from("<I", idx, off + 4)[0]
        crc_blob = struct.unpack_from("<I", idx, off + 8)[0]

        # the loader CRCs the record tail (bytes after the 12-byte record header)
        calc = zlib.crc32(idx[off + 12:off + 12 + tail_len]) & 0xFFFFFFFF
        if calc != crc_tail:
            crc_tail_bad += 1

        key_len = struct.unpack_from("<I", idx, off + 12)[0]
        if off + 12 + 4 + key_len + 8 <= len(idx):
            flag = struct.unpack_from("<I", idx, off + 16 + key_len)[0]
            mask = struct.unpack_from("<I", idx, off + 20 + key_len)[0]
            stage_masks[mask] = stage_masks.get(mask, 0) + 1
            profiles[flag] = profiles.get(flag, 0) + 1

        # blob CRC, over blob_size bytes at the running cursor
        if blob_cursor + blob_size <= n:
            bcalc = zlib.crc32(data[blob_cursor:blob_cursor + blob_size]) & 0xFFFFFFFF
            if bcalc != crc_blob:
                crc_blob_bad += 1
        blob_cursor += blob_size
        max_blob = max(max_blob, blob_size)

        if count < 3:
            print("  rec[%d] off=%-6d tail_len=%-4d blob_size=%-7d key_len=%-4d crc_tail=0x%08X calc=0x%08X"
                  % (count, off, tail_len, blob_size, key_len, crc_tail, calc))
        off += rec_len
        count += 1

    print("\n--- index results ---")
    print("  records parsed        : %d" % count)
    check("index consumed exactly", off == len(idx), "stopped at %d of %d" % (off, len(idx)))
    print("  max blob size         : %d" % max_blob)
    print("  final blob cursor     : %d" % blob_cursor)
    check("blob region ends at or before index_off", blob_cursor <= index_off,
          "cursor %d vs index_off %d" % (blob_cursor, index_off))
    check("blob_total(0x24) == sum of blob sizes", unk24 == blob_cursor - blob_off,
          "%d vs %d" % (unk24, blob_cursor - blob_off))
    check("index_off == blob_off + blob_total", index_off == blob_off + unk24)
    print("  tail-CRC mismatches   : %d / %d" % (crc_tail_bad, count))
    print("  blob-CRC mismatches   : %d / %d" % (crc_blob_bad, count))
    print("  distinct flag values  : %s" % sorted(profiles.items())[:10])
    print("  distinct stage masks  : %s" % sorted(stage_masks.items())[:10])

    print("\nRESULT: %s" % ("all structural checks PASSED" if ok else "some checks FAILED"))
    return 0 if ok else 1


def main(argv=None):
    import argparse
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("path", help="shader cache file (userCache.bin / baselineCache.bin / deltaCache.bin)")
    args = ap.parse_args(argv)
    return parse(args.path)


if __name__ == "__main__":
    sys.exit(main())
