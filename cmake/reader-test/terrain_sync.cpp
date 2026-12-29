// SPDX-License-Identifier: MIT
// t3synccliff.md, t3syncheightmap.md, t3synctextureinfo.md.
#include "test.hpp"

#include <sc2/format/t3_sync_cliff_level.hpp>
#include <sc2/format/t3_sync_height_map.hpp>
#include <sc2/format/t3_sync_texture_info.hpp>

using namespace sc2::format;

// t3synccliff.md: 32 bytes that are not used, then one number per cell. The grid size comes from the caller.
void test_t3_sync_cliff_level() {
    context = "T3SyncCliffLevel";
    File f("T3SyncCliffLevel");
    f.skip(32);
    f.numbers("cells", 5 * 3, 2, [&](std::size_t i) { f.u16("cells", static_cast<std::uint16_t>(0xFF01 - i * 0x111)); });
    check_table<T3SyncCliffLevel>(f, "T3SyncCliffLevel", 0);
    const auto r = check_file<T3SyncCliffLevel>(f, {5, 3});
    if (r) {
        CHECK(r->cells.size() == 15);
        for (std::size_t i = 0; i < r->cells.size(); ++i) CHECK(r->cells[i] == 0xFF01 - i * 0x111);
    }
    CHECK_ERROR(read<T3SyncCliffLevel>(f.data, {4, 3}), trailing_bytes, 32 + 4 * 3 * 2, "end");
    CHECK_ERROR(read<T3SyncCliffLevel>(f.data, {5, 4}), truncated, 32, "cells");
    CHECK_ERROR(read<T3SyncCliffLevel>(f.data, {0x10000, 0x10000}), truncated, 32, "cells");
    CHECK_ERROR(read<T3SyncCliffLevel>(f.data, {max_u32, max_u32}), truncated, 32, "cells");
}

// t3syncheightmap.md: from version 101 on a second number follows each height. The grid size comes from the caller.
void test_t3_sync_height_map() {
    for (const std::uint32_t v : {0u, 100u, 101u, 102u, max_u32}) {
        set_context("T3SyncHeightMap", v);
        const std::size_t sample = v >= 101 ? 4 : 2;
        File f("T3SyncHeightMap");
        f.u32("unknown_00", 0xA0A1A2A3u);
        f.u32("version", v);
        f.u32("unknown_08", 0xB0B1B2B3u);
        f.u32("unknown_0c", 0xC0C1C2C3u);
        f.numbers("metadata_1", 3, 4, [&](std::size_t i) { f.i32("metadata_1", 10 + static_cast<std::int32_t>(i)); });
        f.numbers("metadata_2", 3, 4, [&](std::size_t i) { f.i32("metadata_2", -20 - static_cast<std::int32_t>(i)); });
        f.i32("height_offset", -300);
        f.i32("height_scale", 0x04030201);
        f.numbers("metadata_3", 4, 4, [&](std::size_t i) { f.i32("metadata_3", 50 + static_cast<std::int32_t>(i)); });
        f.list("samples", 5 * 3, 2, [&](std::size_t i) {
            f.part("", "T3SyncHeightMapSample", [&] {
                f.u16("height", static_cast<std::uint16_t>(0xFE00 + i));
                if (v >= 101) f.i16("second", static_cast<std::int16_t>(-300 - static_cast<int>(i)));
            });
        });
        CHECK(f.data.size() == 64 + 15 * sample);
        check_table<T3SyncHeightMap>(f, "T3SyncHeightMap", v);
        check_table<T3SyncHeightMapSample>(f, "T3SyncHeightMapSample", v);
        const auto r = check_file<T3SyncHeightMap>(f, {5, 3});
        if (!r) continue;
        CHECK(r->unknown_00 == 0xA0A1A2A3u && r->version == v && r->unknown_08 == 0xB0B1B2B3u && r->unknown_0c == 0xC0C1C2C3u);
        CHECK(r->metadata_1 == std::vector<std::int32_t>{10, 11, 12} && r->metadata_2 == std::vector<std::int32_t>{-20, -21, -22});
        CHECK(r->height_offset == -300 && r->height_scale == 0x04030201 && r->metadata_3 == std::vector<std::int32_t>{50, 51, 52, 53});
        CHECK(r->samples.size() == 15);
        for (std::size_t i = 0; i < r->samples.size(); ++i) {
            CHECK(r->samples[i].height == 0xFE00 + i && r->samples[i].second == (v >= 101 ? -300 - static_cast<int>(i) : 0));
        }
        CHECK_ERROR(read<T3SyncHeightMap>(f.data, {4, 3}), trailing_bytes, 64 + 4 * 3 * sample, "end");
        CHECK_ERROR(read<T3SyncHeightMap>(f.data, {0x10000, 0x10000}), truncated, 64, "samples");
        CHECK_ERROR(read<T3SyncHeightMap>(f.data, {max_u32, max_u32}), truncated, 64, "samples");
    }
}

// t3synctextureinfo.md: from version 101 on the file has the number of texture sets, and a set number per cell.
void test_t3_sync_texture_info() {
    const auto make = [](std::uint32_t version, std::uint32_t sets, bool names, Change change = {}) {
        File f("T3SyncTextureInfo", std::move(change));
        f.u32("magic", magic("RTXT"));
        f.u32("version", version);
        f.u32("width", 5);
        f.u32("height", 3);
        if (version >= 101) f.u32("set_count", sets);
        f.list("texture_names", sets * 8, 1, [&](std::size_t i) { f.strz("texture_names", names ? "Texture" + std::to_string(i) : std::string()); });
        f.list("cells", 5 * 3, 4, [&](std::size_t i) {
            f.part("", "T3SyncTextureInfoFileCell", [&] {
                f.u32("texture_index", static_cast<std::uint32_t>(0x01020300 + i % 8));
                if (version >= 101) f.u32("texture_set", static_cast<std::uint32_t>(0x0A000000 + i / 8));
            });
        });
        return f;
    };
    for (const std::uint32_t v : {0u, 100u, 101u, 102u, max_u32}) {
        for (const std::uint32_t sets : {1u, 2u, 8u}) {  // the page: at most 8
            if (v < 101 && sets != 1) continue;
            set_context("T3SyncTextureInfo", v);
            const File f = make(v, sets, true);
            check_table<T3SyncTextureInfo>(f, "T3SyncTextureInfo", v);
            check_table<T3SyncTextureInfoFileCell>(f, "T3SyncTextureInfoFileCell", v);
            const auto r = check_file<T3SyncTextureInfo>(f);
            if (!r) continue;
            CHECK(r->magic == 0x54585452u && r->version == v && r->width == 5 && r->height == 3 && r->set_count == sets);
            CHECK(r->texture_names.size() == sets * 8 && r->cells.size() == 15);
            for (std::size_t i = 0; i < r->texture_names.size(); ++i) CHECK(r->texture_names[i] == "Texture" + std::to_string(i));
            for (std::size_t i = 0; i < r->cells.size(); ++i) {
                CHECK(r->cells[i].texture_index == 0x01020300 + i % 8 && r->cells[i].texture_set == (v >= 101 ? 0x0A000000 + i / 8 : 0));
            }
            check_magic_and_version<T3SyncTextureInfo>(f, {});  // every version is read
            const std::size_t cells = f.at("T3SyncTextureInfo", "cells");
            check_huge_count<T3SyncTextureInfo>(f, 8, cells, "cells");
            check_huge_count<T3SyncTextureInfo>(f, 12, cells, "cells");
            CHECK_ERROR(read<T3SyncTextureInfo>(patched(patched(f.data, 8, 0x10000), 12, 0x10000)), truncated, cells, "cells");
        }
    }
    CHECK(check_file<T3SyncTextureInfo>(make(101, 1, false)));
    CHECK(!read<T3SyncTextureInfo>(patched(make(101, 1, true).data, 16, max_u32)));  // 2^35 names
    // at most 39 bytes
    CHECK(read<T3SyncTextureInfo>(make(100, 1, true, {"T3SyncTextureInfo", "texture_names", 0, std::string(39, 'n')}).data));
    CHECK_ERROR(read<T3SyncTextureInfo>(make(100, 1, true, {"T3SyncTextureInfo", "texture_names", 0, std::string(40, 'n')}).data), limit_exceeded, 16, "texture_names");
}
