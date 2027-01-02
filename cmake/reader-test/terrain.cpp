// SPDX-License-Identifier: MIT
// The terrain files t3*.md and painted-*.md; see also terrain_sync.cpp and water.cpp.
#include "test.hpp"

#include <sc2/format/painted_layer.hpp>
#include <sc2/format/t3_cell_flags.hpp>
#include <sc2/format/t3_fluff_doodad.hpp>
#include <sc2/format/t3_hard_tile.hpp>
#include <sc2/format/t3_height_map.hpp>
#include <sc2/format/t3_texture_masks.hpp>
#include <sc2/format/t3_vert_col.hpp>

using namespace sc2::format;

namespace {

// The header of 24 bytes that three formats share: magic, version, 16 bytes that are not used.
void header_24(File& f, std::string_view type, std::string_view text, std::uint32_t version, std::string_view rest) {
    f.whole("header", type, 24, [&] {
        f.u32("magic", magic(text));
        f.u32("version", version);
        f.block(rest, 16, [](std::size_t k) { return k + 1; });
    });
}

}  // namespace

// painted-pathing-layer.md, painted-creep-layer.md: 16 bytes of bounds, then uint8[512 * 512 * 2]. No magic, no version.
void test_painted_layer() {
    context = "PaintedLayer";
    const auto paint = [](std::size_t k) { return (k * 31 + k / 1024) & 0xFF; };
    File f("PaintedLayer");
    f.whole("header", "PaintedLayerHeader", 16, [&] {
        f.i32("bounds_min_x", -7);
        f.i32("bounds_min_y", 11);
        f.i32("bounds_max_x", 513);
        f.i32("bounds_max_y", 0x01020304);
    });
    f.block("paint_values", 512 * 512 * 2, paint);
    check_table<PaintedLayer>(f, "PaintedLayer", 0);
    check_table<PaintedLayerHeader>(f, "PaintedLayerHeader", 0);
    const auto r = check_file<PaintedLayer>(f);
    if (!r) return;
    CHECK(r->header.bounds_min_x == -7 && r->header.bounds_min_y == 11 && r->header.bounds_max_x == 513 && r->header.bounds_max_y == 0x01020304);
    CHECK(r->paint_values.size() == 524288);
    // paint_values[2 * (half_x + half_y * 512) + half]
    const std::size_t half_x = 2 * 200 + 1, half_y = 2 * 17, at = 2 * (half_x + half_y * 512) + 1;
    CHECK(r->paint_values[at] == static_cast<std::byte>(paint(at)));
    CHECK(r->paint_values.front() == static_cast<std::byte>(paint(0)) && r->paint_values.back() == static_cast<std::byte>(paint(524287)));
}

// t3heightmap.md
void test_t3_height_map() {
    set_context("T3HeightMap", 101);
    File f("T3HeightMap");
    f.whole("header", "T3HeightMapHeader", 32, [&] {
        f.u32("magic", magic("HMAP"));
        f.u32("version", 101);
        f.u32("size_x", 5);
        f.u32("size_y", 3);
        f.block("padding", 16, [](std::size_t k) { return k + 1; });
    });
    f.block("cells", 5 * 3 * 6, [](std::size_t k) { return k * 7 + 3; });
    check_table<T3HeightMap>(f, "T3HeightMap", 101);
    check_table<T3HeightMapHeader>(f, "T3HeightMapHeader", 101);
    const auto r = check_file<T3HeightMap>(f);
    if (!r) return;
    CHECK(r->header.magic == 0x50414D48u && r->header.version == 101u && r->header.size_x == 5u && r->header.size_y == 3u);
    CHECK(r->header.padding[0] == 1 && r->header.padding[15] == 16);
    CHECK(r->cells.size() == 15);
    for (std::size_t i = 0; i < r->cells.size(); ++i) {
        const auto word = [&](std::size_t k) { return static_cast<std::uint16_t>(((i * 6 + k) * 7 + 3) % 256 + ((i * 6 + k + 1) * 7 + 3) % 256 * 256); };
        const T3HeightMapCell& cell = r->cells[i];
        CHECK(cell.height_base == word(0) && cell.height_adjustments == word(2) && cell.mask == word(4));
    }
    check_members<T3HeightMapCell>({{"height_base", 2}, {"height_adjustments", 2}, {"mask", 2}});

    check_magic_and_version<T3HeightMap>(f, {0, 100, 102, max_u32});
    check_huge_count<T3HeightMap>(f, 8, 32, "cells");
    check_huge_count<T3HeightMap>(f, 12, 32, "cells");
    CHECK_ERROR(read<T3HeightMap>(patched(patched(f.data, 8, 0x10000), 12, 0x10000)), truncated, 32, "cells");  // 2^32 cells
    CHECK_ERROR(read<T3HeightMap>(patched(patched(f.data, 8, 0x80000000u), 12, 0x80000000u)), truncated, 32, "cells");
    CHECK_ERROR(read<T3HeightMap>(patched(f.data, 8, 4)), trailing_bytes, 32 + 4 * 3 * 6, "end");
}

// t3cellflags.md: up to version 100 a list of cells, in 101 and 102 one byte per cell.
void test_t3_cell_flags() {
    const auto make = [](std::uint32_t version) {
        File f("T3CellFlags");
        header_24(f, "T3CellFlagsHeader", "LFCT", version, "_pad_08");
        if (version <= 100) {
            f.u32("old_width", 64);
            const std::uint32_t n = f.u32("index_count", 3);
            f.numbers("cell_indices", n, 4, [&](std::size_t i) { f.i32("cell_indices", i == 1 ? -2 : 0x01020304 + static_cast<std::int32_t>(i)); });
        } else {
            f.u32("width", 5);
            f.u32("height", 3);
            f.block("flags", 15, [](std::size_t k) { return 0xF0 + k; });
        }
        return f;
    };
    for (const std::uint32_t v : {0u, 1u, 100u, 101u, 102u}) {
        set_context("T3CellFlags", v);
        const File f = make(v);
        check_table<T3CellFlags>(f, "T3CellFlags", v);
        check_table<T3CellFlagsHeader>(f, "T3CellFlagsHeader", v);
        const auto r = check_file<T3CellFlags>(f);
        if (!r) continue;
        CHECK(r->header.magic == 0x5443464Cu && r->header.version == v && r->header._pad_08[0] == 1 && r->header._pad_08[15] == 16);
        if (v <= 100) {
            CHECK(r->old_width == 64 && r->index_count == 3);
            CHECK(r->cell_indices == std::vector<std::int32_t>{0x01020304, -2, 0x01020306});
            CHECK(r->width == 0 && r->height == 0 && r->flags.empty());
            check_huge_count<T3CellFlags>(f, 28, 32, "cell_indices");
        } else {
            CHECK(r->old_width == 0 && r->index_count == 0 && r->cell_indices.empty());
            CHECK(r->width == 5 && r->height == 3 && r->flags.size() == 15);
            if (r->flags.size() == 15) CHECK(r->flags[0] == std::byte{0xF0} && r->flags[14] == std::byte{0xFE});
            check_huge_count<T3CellFlags>(f, 24, 32, "flags");
            check_huge_count<T3CellFlags>(f, 28, 32, "flags");
            CHECK_ERROR(read<T3CellFlags>(patched(patched(f.data, 24, 0x10000), 28, 0x10000)), truncated, 32, "flags");  // 2^32 cells
        }
        check_magic_and_version<T3CellFlags>(f, {103, 104, 0x80000000u, max_u32});
    }
}

// t3fluffdoodad.md
void test_t3_fluff_doodad() {
    const auto make = [](std::uint32_t version, bool names = true, Change change = {}) {
        File f("T3FluffDoodad", std::move(change));
        header_24(f, "T3FluffDoodadHeader", "DLFT", version, "padding");
        const std::uint32_t n = f.u32("entry_count", 3);
        f.list("entries", n, 8, [&](std::size_t i) {
            f.part("", "T3FluffDoodadFileEntry", [&] {
                f.i32("pos_x", 1000 + static_cast<std::int32_t>(i));
                f.i32("pos_y", -5 - static_cast<std::int32_t>(i));
                if (version == 101) {
                    f.skip(4);
                    f.list(skipped, 4, 1, [&](std::size_t k) { f.strz(skipped, names && k != 2 ? "a name" : ""); });
                    f.skip(16);
                }
                if (version == 103) f.u8("flag", static_cast<std::uint8_t>(0x81 + i));
            });
        });
        return f;
    };
    for (const std::uint32_t v : {101u, 102u, 103u}) {
        set_context("T3FluffDoodad", v);
        const File f = make(v);
        check_table<T3FluffDoodad>(f, "T3FluffDoodad", v);
        check_table<T3FluffDoodadHeader>(f, "T3FluffDoodadHeader", v);
        check_table<T3FluffDoodadFileEntry>(f, "T3FluffDoodadFileEntry", v);
        const auto r = check_file<T3FluffDoodad>(f);
        if (!r) continue;
        CHECK(r->header.magic == 0x54464C44u && r->header.version == v && r->header.padding[0] == 1 && r->header.padding[15] == 16);
        CHECK(r->entry_count == 3 && r->entries.size() == 3);
        for (std::size_t i = 0; i < r->entries.size(); ++i) {
            const T3FluffDoodadFileEntry& e = r->entries[i];
            const auto n = static_cast<std::int32_t>(i);
            CHECK(e.pos_x == 1000 + n && e.pos_y == -5 - n && e.flag == (v == 103 ? 0x81 + n : 0));
        }
        check_magic_and_version<T3FluffDoodad>(f, {0, 100, 104, max_u32});
        check_huge_count<T3FluffDoodad>(f, 24, 28, "entries");
    }
    // Entry sizes of the page: 8 and 9 bytes.
    CHECK(make(102).data.size() == 28 + 3 * 8 && make(103).data.size() == 28 + 3 * 9);
    // The names of version 101 have at most 79 characters.
    const std::string_view entry = "T3FluffDoodadFileEntry";
    CHECK(read<T3FluffDoodad>(make(101, true, {entry, skipped, 0, std::string(79, 'n')}).data));
    CHECK_ERROR(read<T3FluffDoodad>(make(101, true, {entry, skipped, 0, std::string(80, 'n')}).data), limit_exceeded, 28 + 12, skipped);
    CHECK(check_file<T3FluffDoodad>(make(101, false)));
    // parse() into an object that was used before: nothing of the first file stays, neither list elements nor a field of another version.
    T3FluffDoodad used;
    const File first = make(103), second = make(102);
    sc2::format::cursor a(first.data), b(second.data);
    CHECK(parse(a, used, {}) && used.entries.size() == 3 && used.entries[0].flag == 0x81);
    CHECK(parse(b, used, {}) && used.entries.size() == 3 && used.entries[0].flag == 0);
}

// t3hardtile.md
void test_t3_hard_tile() {
    set_context("T3HardTile", 102);
    // A unit vector. Stored as float: a 32-bit build may compare the literals with more digits.
    static constexpr float normal[] = {0.36f, 0.48f, 0.8f};
    const auto make = [](std::uint32_t groups, std::uint32_t tiles, std::string_view name, Change change = {}) {
        File f("T3HardTile", std::move(change));
        header_24(f, "T3HardTileHeader", "HRDT", 102, "padding");
        f.u32("group_count", groups);
        f.list("groups", groups, 4 + 3 + 1 + 4, [&](std::size_t g) {
            f.part("", "T3HardTileFileGroup", [&] {
                f.u32("tile_count", tiles);
                f.list("tiles", tiles, 58, [&](std::size_t t) {
                    f.part("", "T3HardTileFileTile", [&] {
                        const auto n = static_cast<float>(g * 10 + t);
                        f.f32("pos_x", n + 0.25f);
                        f.f32("pos_y", -n - 0.5f);
                        f.f32("pos_z", n + 0.75f);
                        f.f32("normal_x", normal[0]);
                        f.f32("normal_y", normal[1]);
                        f.f32("normal_z", normal[2]);
                        f.f32("field_18", 18.5f);
                        f.f32("field_1c", 19.5f);
                        f.f32("field_20", 20.5f);
                        f.i32("field_24", -24);
                        f.i32("field_28", 0x28282829);
                        f.i32("field_2c", -44);
                        f.f32("scale", t == 0 ? 0.0f : 1.5f);
                        f.i32("field_34", -52);
                        f.u8("flag_a", 0xA1);
                        f.u8("flag_b", 0xB1);
                    });
                });
                f.u8("flag_a", 0xA2);
                f.u8("flag_b", 0xB2);
                f.u8("flag_c", 0xC2);
                f.strz("name", name);
                f.i32("model_index", -1 - static_cast<std::int32_t>(g));
            });
        });
        return f;
    };
    const File f = make(2, 3, "CliffMade0");
    check_table<T3HardTile>(f, "T3HardTile", 102);
    check_table<T3HardTileHeader>(f, "T3HardTileHeader", 102);
    check_table<T3HardTileFileGroup>(f, "T3HardTileFileGroup", 102);
    check_table<T3HardTileFileTile>(f, "T3HardTileFileTile", 102);
    const auto r = check_file<T3HardTile>(f);
    if (r) {
        CHECK(r->header.magic == 0x54445248u && r->header.version == 102u && r->header.padding[0] == 1 && r->header.padding[15] == 16);
        CHECK(r->group_count == 2 && r->groups.size() == 2);
        for (std::size_t g = 0; g < r->groups.size(); ++g) {
            const T3HardTileFileGroup& group = r->groups[g];
            CHECK(group.tile_count == 3 && group.tiles.size() == 3 && group.flag_a == 0xA2 && group.flag_b == 0xB2 && group.flag_c == 0xC2);
            CHECK(group.name == "CliffMade0" && group.model_index == -1 - static_cast<std::int32_t>(g));
            for (std::size_t t = 0; t < group.tiles.size(); ++t) {
                const T3HardTileFileTile& e = group.tiles[t];
                const auto n = static_cast<float>(g * 10 + t);
                CHECK(e.pos_x == n + 0.25f && e.pos_y == -n - 0.5f && e.pos_z == n + 0.75f);
                CHECK(e.normal_x == normal[0] && e.normal_y == normal[1] && e.normal_z == normal[2]);
                CHECK(e.field_18 == 18.5f && e.field_1c == 19.5f && e.field_20 == 20.5f && e.field_24 == -24 && e.field_28 == 0x28282829 && e.field_2c == -44);
                CHECK(e.scale == (t == 0 ? 0.0f : 1.5f) && e.field_34 == -52 && e.flag_a == 0xA1 && e.flag_b == 0xB1);
            }
        }
    }
    CHECK(check_file<T3HardTile>(make(3, 0, "")));  // the smallest group: 12 bytes

    check_magic_and_version<T3HardTile>(f, {0, 101, 103, max_u32});
    check_huge_count<T3HardTile>(f, 24, 28, "groups");
    check_huge_count<T3HardTile>(f, 28, 32, "tiles");
    // scale must be at least 0.0
    const std::size_t scale = f.at("T3HardTileFileTile", "scale");
    CHECK(scale == 28 + 4 + 48);
    CHECK_ERROR(read<T3HardTile>(patched(f.data, scale, std::bit_cast<std::uint32_t>(-0.0625f))), bad_value, scale, "scale");
    // at most 79 characters
    CHECK(read<T3HardTile>(make(1, 0, std::string(79, 'n')).data));
    CHECK_ERROR(read<T3HardTile>(make(1, 0, std::string(80, 'n')).data), limit_exceeded, 28 + 4 + 3, "name");
}

// t3texturemasks.md: 4 * width * height bytes below version 102, else 8 layers of tiles of 2048 bytes.
void test_t3_texture_masks() {
    const auto make = [](std::uint32_t version, std::uint32_t width, std::uint32_t height) {
        File f("T3TextureMasks");
        f.u32("magic", magic("MASK"));
        f.u32("version", version);
        f.u32("reserved", 0);
        f.u32("width", width);
        f.u32("height", height);
        f.skip(44);
        const std::size_t size = version >= 102 ? std::size_t{8} * ((width + 63) / 64) * ((height + 63) / 64) * 2048 : std::size_t{4} * width * height;
        f.block(version >= 102 ? "tiles" : "planes", size, [](std::size_t k) { return k * 3 + k / 2048; });
        return f;
    };
    const auto value = [](std::size_t k) { return static_cast<std::byte>((k * 3 + k / 2048) & 0xFF); };
    for (const std::uint32_t v : {0u, 101u, 102u}) {
        set_context("T3TextureMasks", v);
        const File f = make(v, 64, 128);
        check_table<T3TextureMasks>(f, "T3TextureMasks", v);
        const auto r = check_file<T3TextureMasks>(f);
        if (!r) continue;
        CHECK(r->magic == 0x4B53414Du && r->version == v && r->reserved == 0 && r->width == 64 && r->height == 128);
        if (v < 102) {
            CHECK(r->planes.size() == 4 * 64 * 128 && r->tiles.empty());
            for (const std::size_t k : {0u, 1u, 2049u, 32767u}) CHECK(k < r->planes.size() && r->planes[k] == value(k));
        } else {
            CHECK(r->tiles.size() == 8 * 1 * 2 && r->planes.empty());
            for (std::size_t i = 0; i < r->tiles.size(); ++i) CHECK(r->tiles[i][0] == value(i * 2048) && r->tiles[i][2047] == value(i * 2048 + 2047));
        }
        check_magic_and_version<T3TextureMasks>(f, {103, 104, max_u32});
        for (const std::uint32_t reserved : {1u, 0x01000000u, max_u32}) CHECK_ERROR(read<T3TextureMasks>(patched(f.data, 8, reserved)), bad_value, 8, "reserved");
        // The largest size, 2048 x 2048, needs far more than this file holds.
        const Data largest = patched(patched(f.data, 12, 2048), 16, 2048);
        largest_allocation = 0;
        const auto full = read<T3TextureMasks>(largest);
        CHECK(largest_allocation < 1024);
        CHECK_ERROR(full, truncated, 64, v >= 102 ? "tiles" : "planes");
        // Multiples of 64 up to 2048. With 0 for the other size there is no data.
        const File empty = make(v, 0, 0);
        for (std::uint32_t n = 0; n <= 2200; ++n) {
            for (const std::size_t at : {12u, 16u}) {
                const auto s = read<T3TextureMasks>(patched(empty.data, at, n));
                if (n <= 2048 && n % 64 == 0) {
                    CHECK(s);
                } else {
                    CHECK_ERROR(s, bad_value, at, at == 12 ? "width" : "height");
                }
            }
        }
        CHECK_ERROR(read<T3TextureMasks>(patched(empty.data, 12, 0xFFFFFFC0u)), bad_value, 12, "width");
    }
}

// t3vertcol.md: version 104 has two numbers more per entry.
void test_t3_vert_col() {
    for (const std::uint32_t v : {103u, 104u}) {
        set_context("T3VertCol", v);
        File f("T3VertCol");
        f.whole("header", "T3VertColHeader", 32, [&] {
            f.u32("magic", magic("VTCL"));
            f.u32("version", v);
            f.u32("entry_count", 4);
            f.block("_pad_0c", 20, [](std::size_t k) { return k + 1; });
        });
        const std::size_t sizes[] = {25, 0, 3, 0};
        f.list("entries", 4, 28, [&](std::size_t i) {
            f.part("", "T3VertColFileEntry", [&] {
                f.i32("texture_index", 0x01020304 + static_cast<std::int32_t>(i));
                f.i32("layer_index", -8 - static_cast<std::int32_t>(i));
                f.numbers("color_data", 4, 4, [&](std::size_t k) { f.f32("color_data", static_cast<float>(i) + static_cast<float>(k) * 0.25f); });
                if (v >= 104) {
                    f.i32("enabled_raw", 0x100);
                    f.i32("blend_mode", -3);
                }
                f.u32("sub_data_size", static_cast<std::uint32_t>(sizes[i]));
                f.block("sub_data", sizes[i], [](std::size_t k) { return 0xFF - k; });
            });
        });
        CHECK(f.data.size() == 32 + 4 * (v == 104 ? 36u : 28u) + 28);
        check_table<T3VertCol>(f, "T3VertCol", v);
        check_table<T3VertColHeader>(f, "T3VertColHeader", v);
        check_table<T3VertColFileEntry>(f, "T3VertColFileEntry", v);
        const auto r = check_file<T3VertCol>(f);
        if (!r) continue;
        CHECK(r->header.magic == 0x4C435456u && r->header.version == v && r->header.entry_count == 4u && r->header._pad_0c[0] == 1 && r->header._pad_0c[19] == 20);
        CHECK(r->entries.size() == 4);
        for (std::size_t i = 0; i < r->entries.size() && i < 4; ++i) {
            const T3VertColFileEntry& e = r->entries[i];
            const auto n = static_cast<float>(i);
            CHECK(e.texture_index == 0x01020304 + static_cast<std::int32_t>(i) && e.layer_index == -8 - static_cast<std::int32_t>(i));
            CHECK(e.color_data == std::vector<float>{n, n + 0.25f, n + 0.5f, n + 0.75f});
            CHECK(e.enabled_raw == (v >= 104 ? 0x100 : 0) && e.blend_mode == (v >= 104 ? -3 : 0));
            CHECK(e.sub_data_size == sizes[i] && e.sub_data.size() == sizes[i]);
            for (std::size_t k = 0; k < e.sub_data.size(); ++k) CHECK(e.sub_data[k] == static_cast<std::byte>(0xFF - k));
        }
        check_magic_and_version<T3VertCol>(f, {0, 102, 105, max_u32});
        check_huge_count<T3VertCol>(f, 8, 32, "entries");
        const std::size_t size_at = f.at("T3VertColFileEntry", "sub_data_size");
        check_huge_count<T3VertCol>(f, size_at, size_at + 4, "sub_data");
    }
}
