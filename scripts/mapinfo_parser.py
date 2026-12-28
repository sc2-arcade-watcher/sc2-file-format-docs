# SPDX-License-Identifier: MIT
"""MapInfo binary parser — validates on-disk layout against mapinfo.md.

Parses raw MapInfo files extracted from SC2Map archives and verifies:
- Magic (0x4D617049 "MapI"), version (0–39), field ordering
- Integrity hash formula: tile_set_len + 7*h + 2*(dx²+dy²) + 3*w - popcount(flags) - 17
- Player entries, team block (start locations, teams, alliances), lighting/camera
- Version-gated field presence (the client rejects versions 1 to 3: they store no map size)
- String serialization mode dispatch (null-terminated vs length-prefixed)

Field names follow the read order in the specification.
An earlier revision parsed 188 real files (v23-v39), 187/187 hashes matching. This revision was
checked against the C++ reader on synthetic files of versions 4 to 39 and on 17 real files (v39).

Usage: python mapinfo_parser.py FILE_OR_DIR
  FILE_OR_DIR: a raw MapInfo file, or a directory of them (one level).
"""
import struct
import sys
from pathlib import Path


class StreamReader:
    """Sequential binary stream reader (little-endian)."""

    def __init__(self, data):
        self.data = data
        self.pos = 0

    def read(self, n):
        if self.pos + n > len(self.data):
            raise EOFError(f"read({n}) at pos {self.pos}, data len {len(self.data)}")
        result = self.data[self.pos:self.pos + n]
        self.pos += n
        return result

    def u8(self):
        return struct.unpack_from('<B', self.read(1))[0]

    def u32(self):
        return struct.unpack_from('<I', self.read(4))[0]

    def i32(self):
        return struct.unpack_from('<i', self.read(4))[0]

    def u64(self):
        return struct.unpack_from('<Q', self.read(8))[0]

    def cstring(self):
        """Null-terminated string. Used by SSOString fields with cap_flags & 3 == 0."""
        end = self.data.index(b'\x00', self.pos)
        s = self.data[self.pos:end].decode('ascii', errors='replace')
        self.pos = end + 1
        return s

    def lpstring(self):
        """Length-prefixed string (uint16 length + data). Used for cap=8 SSOStrings
        where cap_flags & 3 != 0, selecting the stream reader's length-prefixed string mode.
        Empty string = 00 00 (2 bytes). Extended: [uint16 hi][0x00][uint16 lo]."""
        length = struct.unpack_from('<H', self.read(2))[0]
        if length == 0:
            return ''
        flag = self.data[self.pos:self.pos + 1]
        if flag == b'\x00':
            self.pos += 1
            lo = struct.unpack_from('<H', self.read(2))[0]
            length = (length << 16) + lo
        return self.read(length).decode('ascii', errors='replace')

    def pair_bits(self):
        """Bit set with one bit per unordered pair of `size` elements, an element paired
        with itself included. A bit count of 0 does not mean that no bytes follow: the
        length then comes from `size`."""
        size = self.u32()
        bit_count = self.u32()
        length = (bit_count + 7) // 8 if bit_count else (size * (size + 1) + 15) // 16
        return {'size': size, 'bit_count': bit_count, 'bits': self.read(length)}

    def remaining(self):
        return len(self.data) - self.pos


def popcount32(v):
    """Hamming weight (population count) for 32-bit integer.
    Must mask to 32 bits before final shift — Python ints are arbitrary precision."""
    v = v & 0xFFFFFFFF
    v = v - ((v >> 1) & 0x55555555)
    v = (v & 0x33333333) + ((v >> 2) & 0x33333333)
    return (((v + (v >> 4)) & 0x0F0F0F0F) * 0x01010101 & 0xFFFFFFFF) >> 24


def parse_mapinfo(data):
    """Parse a raw MapInfo binary file. Returns (result_dict, error_list)."""
    r = StreamReader(data)
    result = {}
    errors = []

    # --- Header ---
    magic = r.u32()
    if magic != 0x4D617049:
        errors.append(f"bad magic: 0x{magic:08X} (expected 0x4D617049)")
        return result, errors
    result['magic'] = magic

    version = r.u32()
    if version > 39:
        errors.append(f"unsupported version: {version} (max 39)")
        return result, errors
    result['version'] = version

    # --- Core Fields (skipped for v0) ---
    if version == 0:
        pass
    else:
        integrity_hash = None
        if version >= 0x18:
            integrity_hash = r.u64()
            result['integrity'] = integrity_hash

        if version >= 4:
            result['map_width'] = r.u32()
            result['map_height'] = r.u32()

        result['small_preview_type'] = r.u32()
        if result['small_preview_type'] == 2:
            result['small_preview_path'] = r.cstring()

        if version >= 0x16:
            result['preview_image_type'] = r.u32()
            if result['preview_image_type'] == 2:
                result['preview_image_path'] = r.cstring()

        if version >= 0x1C:
            result['minimap_image_path'] = r.cstring()

        if version >= 0x25:
            result['hover_image_path'] = r.cstring()

        if version >= 0x1D:
            result['minimap_res'] = r.u32()

        if version >= 0x0B:
            result['user_difficulty'] = r.u32()

        if version >= 3:
            result['fog_mask_style'] = r.cstring()
        else:
            r.u32()

        if version >= 2:
            result['tile_set'] = r.cstring()
        else:
            result['tile_set'] = r.read(4).decode('ascii', errors='replace')  # one FourCC

        if 2 <= version < 5:
            r.cstring()  # read and ignored by the client

        if version >= 8:
            # Versions 8 to 11: the client then adds the margins of the default tile set.
            result['bounds_left'] = r.i32()
            result['bounds_bottom'] = r.i32()
            result['bounds_right'] = r.i32()
            result['bounds_top'] = r.i32()

        if version >= 0x13:
            result['base_height'] = r.i32()

        if version >= 0x0E:
            result['loading_screen_type'] = r.u32()
            result['loading_image_path'] = r.cstring()

        if version >= 0x17:
            result['loading_bar_name'] = r.lpstring()  # cap=8 → LP mode

        if version >= 0x14:
            result['loading_image_scale'] = r.u32()
            result['loading_text_anchor'] = r.i32()
            result['loading_text_offset_x'] = r.i32()
            result['loading_text_offset_y'] = r.i32()
            result['loading_text_size_x'] = r.i32()
            result['loading_text_size_y'] = r.i32()

        if 0x0E <= version < 0x11:
            for _ in range(3):
                r.cstring()  # read and ignored by the client

        if version >= 0x23:
            result['custom_layout_path'] = r.cstring()
            result['custom_layout_locale_key'] = r.lpstring()  # cap=8 → LP mode

        if version >= 0x27:
            result['str_27'] = r.lpstring()  # cap=8 → LP mode

        if version >= 0x12:
            result['game_options_flags'] = r.u32()

        if version >= 0x15:
            result['field_80c'] = r.i32()

        if version >= 0x1E:
            result['publish_mode'] = r.u32()

        if version >= 0x20:
            result['light_scale'] = r.i32()

        if version >= 0x19:
            result['field_818'] = r.u32()
            result['field_81c'] = r.u32()

        if version >= 0x1F:
            result['default_observed_player'] = r.u8()

        if version >= 0x1A:
            tag_count = r.u32()
            result['tag_count'] = tag_count
            tags = []
            for _ in range(tag_count):
                tag = {'name': r.cstring(), 'field_58': r.u32()}
                if version >= 0x1B:
                    tag['flags'] = r.u32()
                if version >= 0x24:
                    tag['field_60'] = r.u32()
                tags.append(tag)
            result['tags'] = tags

        if version >= 0x26:
            result['loading_music_path'] = r.lpstring()  # cap=8 → LP mode

        w = result.get('map_width', 0)
        h = result.get('map_height', 0)
        if not (1 <= w <= 256 and 1 <= h <= 256):
            errors.append(f"map size {w} x {h} outside 1..256: the client rejects the file")

        # Integrity hash validation
        if version >= 0x18 and integrity_hash is not None:
            dx = result['bounds_right'] - result['bounds_left']
            dy = result['bounds_top'] - result['bounds_bottom']
            tile_set_len = len(result['tile_set'])
            flags = result.get('game_options_flags', 0)
            computed = tile_set_len + 7 * h + 2 * (dx * dx + dy * dy) + 3 * w - popcount32(flags) - 17
            computed = computed & 0xFFFFFFFFFFFFFFFF
            if computed != integrity_hash:
                errors.append(
                    f"INTEGRITY HASH MISMATCH: stored=0x{integrity_hash:016X} "
                    f"computed=0x{computed:016X} "
                    f"(w={w} h={h} dx={dx} dy={dy} tile_set_len={tile_set_len} flags=0x{flags:X})"
                )
            result['hash_valid'] = (computed == integrity_hash)

    # --- Player Entries ---
    player_count = r.u32()
    result['player_count'] = player_count
    if player_count > 16:
        errors.append(f"player_count {player_count} > 16")
        return result, errors

    players = []
    for _ in range(player_count):
        p = {}
        p['player_id'] = r.u8()
        p['control_type'] = r.i32()
        if version < 0x11:
            p['name'] = r.cstring()
        if version >= 0x0D:
            p['color_index'] = r.i32()
        else:
            # A slot without a stored color gets 0 for neutral and hostile, else -1 (any).
            p['color_index'] = 0 if p['control_type'] in (3, 4) else -1
            mask = r.u32()
            if version >= 0x0A:
                p['color_mask'] = mask  # one bit, whose number is the color index
                if popcount32(mask) == 1:
                    p['color_index'] = popcount32(mask - 1)

        if version >= 2:
            p['races'] = r.cstring()
        else:
            p['races'] = r.read(4).decode('ascii', errors='replace')  # one FourCC

        p['field_170'] = r.i32()
        if version >= 6:
            p['start_loc'] = r.i32()
        if version >= 0x0F:
            p['ai_difficulty'] = r.u32()
        if version >= 0x10:
            p['decal'] = r.cstring()
        players.append(p)
    result['players'] = players

    # --- Teams (v>=7) ---
    if version >= 7:
        sloc_count = r.u32()
        result['start_loc_count'] = sloc_count
        result['start_loc_ids'] = [r.u32() for _ in range(sloc_count)]

        result['alliance_flags'] = r.pair_bits()

        tslot_count = r.u32()
        result['team_slot_count'] = tslot_count
        result['team_slot_ids'] = [r.u32() for _ in range(tslot_count)]

        team_count = r.u32()
        result['team_count'] = team_count
        teams = []
        for _ in range(team_count):
            t = {}
            if version < 0x11:
                t['name'] = r.cstring()
            t['member_mask'] = r.u32()
            teams.append(t)
        result['teams'] = teams

        result['enemy_flags'] = r.pair_bits()

    # --- Lighting/Camera (v>=33) ---
    if version >= 0x21:
        lt = r.u32()
        result['lighting_type'] = lt
        if lt == 1:
            result['lighting_param1'] = r.u32()
            result['lighting_param2'] = r.u32()
        elif lt == 2:
            result['lighting_preset'] = r.u32()
        elif lt == 3:
            result['lighting_mode'] = r.u32()
            result['lighting_value'] = r.u32()

        if version >= 0x22:
            result['camera_type'] = r.u32()

        result['camera_left'] = r.i32()
        result['camera_bottom'] = r.i32()
        result['camera_right'] = r.i32()
        result['camera_top'] = r.i32()

    result['bytes_remaining'] = r.remaining()
    if r.remaining() != 0:
        errors.append(f"TRAILING DATA: {r.remaining()} bytes unparsed at pos {r.pos}")

    return result, errors


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target", type=Path, help="raw MapInfo file or directory of MapInfo files")
    target = ap.parse_args().target

    if target.is_file():
        files = [target]
    elif target.is_dir():
        files = sorted(target.iterdir())
    else:
        print(f"Not found: {target}")
        sys.exit(1)

    total = 0
    ok = 0
    hash_ok = 0
    hash_total = 0
    version_counts = {}
    all_errors = []

    for f in files:
        if not f.is_file():
            continue
        total += 1
        data = f.read_bytes()
        try:
            result, errors = parse_mapinfo(data)
        except (EOFError, ValueError, struct.error) as e:
            all_errors.append(f"{f.name}: PARSE EXCEPTION at byte {len(data)}: {e}")
            result = {'version': struct.unpack_from('<I', data, 4)[0] if len(data) >= 8 else '?'}
            errors = []

        v = result.get('version', '?')
        version_counts[v] = version_counts.get(v, 0) + 1

        if result.get('hash_valid') is not None:
            hash_total += 1
            if result['hash_valid']:
                hash_ok += 1

        if errors:
            for e in errors:
                all_errors.append(f"{f.name}: {e}")
        else:
            ok += 1

    print("=== MapInfo Parser Results ===")
    print(f"Files parsed: {total}")
    print(f"Fully parsed (0 trailing bytes, no errors): {ok}/{total}")
    print(f"Integrity hash validated: {hash_ok}/{hash_total}")
    print(f"Version distribution: {dict(sorted(version_counts.items(), key=lambda x: (isinstance(x[0], str), x[0])))}")
    if all_errors:
        print(f"\nErrors ({len(all_errors)}):")
        for e in all_errors[:30]:
            print(f"  {e}")
        if len(all_errors) > 30:
            print(f"  ... and {len(all_errors) - 30} more")
    else:
        print("\nNo errors!")


if __name__ == '__main__':
    main()
