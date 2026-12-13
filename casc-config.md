# CASC config files (build config, CDN config, patch config)

Plain-text files named by their MD5, stored at `config/xx/yy/<hash>` on the CDN and in the local store. The `.build.info`
row names a build config and a CDN config ([ngdp-casc.md](ngdp-casc.md) holds the `.build.info` columns). The build config
names the root ([mndx-root.md](mndx-root.md)), the [ENCODING table](encoding-table.md) and the other manifests. The CDN config lists the data
archives and their indexes. Observed on the StarCraft II client 5.0.15.96921. C = seen in the client's code, I = inferred,
D = seen in data.

Two readers in the client parse these files with the same tokenizer:
- **TACT library.** It reads every key it knows.
- **Game NGDP code.** It reads only 5 build-config fields (the root, install and build hashes) into an 80-byte record.

## Grammar (C)

One shared lookup routine implements it.
- **Lines.** Split on `\n`. Whitespace is space and bytes 9-13, so `\r` is trimmed, at both ends of each line. Empty lines
  and lines whose first non-space byte is `#` are skipped.
- **Line form.** `key` + optional whitespace + `=` + optional whitespace + value.
  - The key is a run of `[A-Za-z0-9._-]`.
  - Any other byte after the key, or an empty key, is a syntax error. The whitespace skips are bounded by the buffer, not
    the line.
  - The value runs to the trimmed line end.
- **Lookup.** Keys are matched by exact length and case-sensitive bytes, and the first occurrence wins. A lookup returns -1
  (syntax error), 0 (absent) or 1 (found). Unknown keys are ignored.
- **Validation.** Validation is a lookup with no key, so it syntax-checks every line.
- **Values.**
  - A value is split on whitespace into tokens. Extra tokens are ignored; too few is an error.
  - **Hash token:** a non-empty, even run of hex digits (either case), at most 46 digits. It is stored as `{u8 len; u8 data[23]}`.
    Non-hex bytes after the digits are ignored.
  - **Size token:** unsigned decimal digits with no overflow check. Bytes after the digits are ignored.

## Build config keys (C)

The parsed result is a 488-byte object. `[0]` / `[1]` are the first and second token; for the two-hash keys they are the
content key and the encoded key. Keys are checked in table order.

| Key | Field | Rule |
|---|---|---|
| `root` | `root` (+0x018) | required: `missing 'root' key in build configuration '%s'` |
| `patch` | `patch[2]` (+0x030) | optional; needs `patch-size` with the same count |
| `patch-size` | `patch_size[2]` (+0x190) | `missing 'patch-size' ...` / `invalid combination with 'patch' and 'patch-size' ...` |
| `patch-config` | `patch_config` (+0x060) | read only when `patch` is present |
| `download`, `download-size` | +0x078, +0x1A0 | optional; equal counts |
| `size`, `size-size` | +0x0A8, +0x1B0 | optional; equal counts (the error text says 'download', a copy-paste slip) |
| `partial-priority` | +0x0D8 | optional; absent logs `No partial-priority manifest key found in build config.` |
| `install`, `install-size` | +0x0F0, +0x1C0 | optional; equal counts |
| `encoding` | `encoding[2]` (+0x120) | absent: *plain-data mode* (`+0x1E0` = 1, the encoding and vfs checks are skipped); present: exactly 2 hashes |
| `encoding-size` | `encoding_size[2]` (+0x180) | required with `encoding`, same count, exactly 2 values |
| `vfs-root`, `vfs-root-size` | +0x150, +0x1D0 | optional; a single hash is invalid; 2 hashes need the size pair |

The config's own key is copied to `self_key` (+0x000) only on success. A syntax error logs
`invalid build configuration '%s'`. After parsing, if there is no patch, the handler clears the CDN config's patch-archive
arrays.

## CDN config keys (C)

The parsed result is a 200-byte object. Loading validates the file first (`invalid CDN configuration '%s'`, error 16), then
reports each archive and patch archive to a listener. The NGDP-side CDN config object is a different object: a cache of the
active `.build.info` row, written when the client reads `.build.info`. Its layout and column identities are in
[ngdp-casc.md](ngdp-casc.md). Neither text-config parser writes that cache.

| Key | Field | Rule |
|---|---|---|
| `archives`, `archives-index-size` | array + sizes + count (+0x18 / +0x20 / +0x28) | `archives` required (`no archives in CDN configuration '%s'`); sizes optional, same count |
| `patch-archives`, `patch-archives-index-size` | +0x30 / +0x38 / +0x40 | optional; same count |
| `archive-group`, `archive-group-index-size` | +0x48, +0x78 | one hash; first size token |
| `patch-archive-group`, `...-index-size` | +0x60, +0x80 | read only with patch archives |
| `file-index`, `file-index-size` | +0x88, +0xA0 | the size is required with the key |
| `patch-file-index`, `...-size` | +0xA8, +0xC0 | absent ends the parse successfully |

The arrays hold 24-byte hashes and 8-byte sizes.

## Real files (D)

A local CDN cache of 244 files, surveyed 2026-12-07. Every file's MD5 equals its name. There are 107 build configs, 86 CDN
configs, 50 patch configs, and one key-name table with no header comment (its values are not recorded).
- **Written form.** The first line is `# Build Configuration` / `# CDN Configuration` / `# Patch Configuration`. Every line
  uses exactly ` = `. There are no CR bytes, no trailing spaces, and no duplicate keys except `patch-entry`.
- **Pairs.** Every `X` / `X-size` pair, and `archives` / `archives-index-size`, has equal counts in every file.
- **Build configs.**
  - Keys in all 107: `root`, `install` / `install-size`, `download` / `download-size`, `encoding` / `encoding-size`, and the
    `build-*` keys.
  - Keys in some: `size` / `size-size` (106), `patch` / `patch-size` (104), `patch-config` (87), `patch-index` /
    `patch-index-size` (64), `feature-placeholder` (45).
  - Keys the TACT parser never reads: `patch-index`, `build-t1-manifest-version`, `build-uid`, `build-product`,
    `feature-placeholder`, and the `build-*` hashes (which the NGDP side reads).
  - No SC2 build config has `partial-priority` or `vfs-root`.
- **CDN configs.** 142-275 archives, 1-108 patch archives, and always one `archive-group`, `file-index` and
  `patch-file-index`.
- **Patch configs.** `patch`, `patch-size`, and 10-22-token `patch-entry` lines, one per manifest
  (encoding / download / install / size / patch-index).
