// SPDX-License-Identifier: MIT
// document-header.md, version-file.md, and the helpers for MapInfo and DocumentHeader.
#include "test.hpp"

#include <sc2/format/document_header.hpp>
#include <sc2/format/helpers.hpp>
#include <sc2/format/version_file.hpp>

using namespace sc2::format;

namespace {

// texts: false for a file with only empty texts, the smallest one.
File make_header(std::uint32_t version, bool texts = true, Change change = {}) {
    File f("DocumentHeader", std::move(change));
    f.u32("fourcc", 0x53433248);  // the bytes H2CS
    f.u32("format_version", version);
    f.u32("flags", 0x53320102);
    if (version == 0) {
        f.skip(8);
    } else {
        f.u8("build_major", 0x81);
        f.u8("build_minor", 0x92);
        f.u8("build_revision", 0xA3);
        f.u8("build_flag", 0xB4);
        f.u32("build_lo", 0x00012C0B);
        if (version >= 5) f.u32("build_hi", 0x01020304);
    }
    f.i32("field_18", -18);
    if (version >= 2) f.u32("field_1c", 0x1C1C1C1D);
    if (version >= 3) f.u32("field_20", 0x20202021);
    if (version <= 7) f.strz(skipped, texts ? "an old name" : "");
    f.u32("field_24", 0x24242425);
    f.u32("field_28", 0x28282829);
    if (version >= 7) {
        const std::uint32_t n = f.u32("dep_count", 2);
        f.list("dependencies", n, 1, [&](std::size_t i) { f.strz("dependencies", !texts ? "" : i == 0 ? "bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod" : "file:Mods/A.SC2Mod"); });
    }
    if (version >= 4) {
        const std::uint32_t n = f.u32("locale_count", 3);
        f.list("texts", n, 2 + 4 + 2, [&](std::size_t i) {
            f.part("", "DocumentText", [&] {
                f.str16("key", texts ? "DocInfo/Name" : "");
                f.u32("locale_id", 0x656E5553u + static_cast<std::uint32_t>(i));  // the bytes SUne: enUS
                f.str16("value", !texts || i == 1 ? std::string() : std::string(i == 0 ? 3 : 300, 'v'));
            });
        });
    }
    if (version == 4 || version == 5) {
        f.skip(4);
        f.skip(14);
    }
    return f;
}

}  // namespace

void test_document_header() {
    for (std::uint32_t v = 0; v <= 8; ++v) {
        set_context("DocumentHeader", v);
        const File f = make_header(v);
        check_table<DocumentHeader>(f, "DocumentHeader", v);
        if (v >= 4) check_table<DocumentText>(f, "DocumentText", v);
        const auto r = check_file<DocumentHeader>(f);
        if (!r) continue;
        CHECK(r->fourcc == 0x53433248 && r->format_version == v && r->flags == 0x53320102);
        CHECK(r->build_major == (v >= 1 ? 0x81 : 0) && r->build_minor == (v >= 1 ? 0x92 : 0) && r->build_revision == (v >= 1 ? 0xA3 : 0));
        CHECK(r->build_flag == (v >= 1 ? 0xB4 : 0) && r->build_lo == (v >= 1 ? 0x12C0Bu : 0u));
        CHECK(r->build_hi == (v >= 5 ? 0x01020304u : v >= 1 ? 0x12C0Bu : 0u));  // versions 1 to 4: one number for both
        CHECK(r->field_18 == -18 && r->field_1c == (v >= 2 ? 0x1C1C1C1Du : 0u) && r->field_20 == (v >= 3 ? 0x20202021u : 0u));
        CHECK(r->field_24 == 0x24242425 && r->field_28 == 0x28282829);
        CHECK(r->dep_count == (v >= 7 ? 2u : 0u) && r->dependencies.size() == r->dep_count);
        if (r->dependencies.size() == 2) {
            CHECK(r->dependencies[0] == "bnet:Liberty (Mod)/0.0/999,file:Mods/Liberty.SC2Mod" && r->dependencies[1] == "file:Mods/A.SC2Mod");
        }
        CHECK(r->locale_count == (v >= 4 ? 3u : 0u) && r->texts.size() == r->locale_count);
        for (std::size_t i = 0; i < r->texts.size(); ++i) {
            CHECK(r->texts[i].key == "DocInfo/Name" && r->texts[i].locale_id == 0x656E5553u + i);
            CHECK(r->texts[i].value == std::string(i == 0 ? 3 : i == 1 ? 0 : 300, 'v'));
        }
        CHECK(check_file<DocumentHeader>(make_header(v, false)));

        for (std::size_t i = 0; i < 4; ++i) CHECK_ERROR(read<DocumentHeader>(patched(f.data, i, 0, 1)), bad_magic, 0, "magic");
        for (const std::uint32_t bad : {9u, 10u, 0x80000000u, 0xFFFFFFFFu}) CHECK_ERROR(read<DocumentHeader>(patched(f.data, 4, bad)), bad_version, 4, "version");
        if (v >= 7) {
            const std::size_t at = f.at("DocumentHeader", "dep_count");
            check_huge_count<DocumentHeader>(f, at, at + 4, "dependencies");
        }
        if (v >= 4) {
            const std::size_t at = f.at("DocumentHeader", "locale_count");
            check_huge_count<DocumentHeader>(f, at, at + 4, "texts");
        }
        // The caps of the page count the NUL.
        const auto text = [&](std::string_view field, std::size_t n) { return make_header(v, true, {"DocumentHeader", field, 0, std::string(n, 'n')}); };
        if (v <= 7) {
            CHECK(read<DocumentHeader>(text(skipped, 255).data));
            CHECK_ERROR(read<DocumentHeader>(text(skipped, 256).data), limit_exceeded, f.at("DocumentHeader", "field_24") - 12, skipped);
        }
        if (v >= 7) {
            CHECK(read<DocumentHeader>(text("dependencies", 1023).data));
            CHECK_ERROR(read<DocumentHeader>(text("dependencies", 1024).data), limit_exceeded, f.at("DocumentHeader", "dep_count") + 4, "dependencies");
        }
    }
}

// version-file.md: 36, 40 or 44 bytes.
void test_version_file() {
    for (const std::uint32_t v : {0u, 1u, 2u, 3u, 0xFFFFFFFFu}) {
        set_context("VersionFile", v);
        const auto make = [v](std::uint32_t terminal) {
            File f("VersionFile");
            f.u32("magic", 0x73656463);     // the bytes cdes
            f.u32("type_tag", 0x67616461);  // the bytes adag: GameData
            f.u32("format_version", v);
            f.u32("build_number", 96921);
            f.u32("major_version", 0x05000001);
            f.u32("minor_version", 0x06000002);
            if (v >= 1) f.u32("patch_version", 0x07000003);
            if (v >= 2) f.u32("build_number_2", 96922);
            f.u32("entry_count", 0x08000004);
            f.u32("timestamp", 0xF0000005);
            f.u32("terminal", terminal);
            return f;
        };
        const File f = make(1);
        CHECK(f.data.size() == (v == 0 ? 36u : v == 1 ? 40u : 44u));
        check_table<VersionFile>(f, "VersionFile", v);
        const auto r = check_file<VersionFile>(f);
        if (!r) continue;
        CHECK(r->magic == 0x73656463 && r->type_tag == 0x67616461 && r->format_version == v && r->build_number == 96921);
        CHECK(r->major_version == 0x05000001 && r->minor_version == 0x06000002 && r->patch_version == (v >= 1 ? 0x07000003u : 0u));
        CHECK(r->build_number_2 == (v >= 2 ? 96922u : 0u) && r->entry_count == 0x08000004 && r->timestamp == 0xF0000005 && r->terminal == 1);
        for (std::size_t i = 0; i < 4; ++i) CHECK_ERROR(read<VersionFile>(patched(f.data, i, 0, 1)), bad_magic, 0, "magic");
        // The last value must be in the range 0 to 1000000.
        CHECK(read<VersionFile>(make(0).data) && read<VersionFile>(make(1000000).data));
        const std::size_t last = f.data.size() - 4;
        for (const std::uint32_t bad : {1000001u, 0x80000000u, 0xFFFFFFFFu}) CHECK_ERROR(read<VersionFile>(make(bad).data), bad_value, last, "terminal");
    }
}

void test_helpers() {
    context = "integrity_of";
    // mapinfo.md: tile_set_char_count + 7*map_height + 2*(dx*dx + dy*dy) + 3*map_width - popcount(game_options_flags) - 17
    MapInfoCore c;
    c.tile_set = "Agria";
    c.map_width = 160;
    c.map_height = 144;
    c.bounds_left = 10;
    c.bounds_bottom = 7;
    c.bounds_right = 150;
    c.bounds_top = 140;
    c.game_options_flags = 0x12005;  // 4 bits
    CHECK(integrity_of(c) == 76050u);  // 5 + 1008 + 2 * (140 * 140 + 133 * 133) + 480 - 4 - 17, by hand
    c.game_options_flags = 0xFFFFFFFFu;
    CHECK(integrity_of(c) == 76050u - 28u);
    // 32-bit arithmetic: a small map gives a value below 0, which wraps.
    MapInfoCore small;
    small.map_width = 1;
    small.map_height = 1;
    small.game_options_flags = 0;
    CHECK(integrity_of(small) == 0xFFFFFFF9u);  // 7 + 3 - 17 = -7
    // Bounds from right to left count like the other way round.
    small.bounds_left = 3;
    CHECK(integrity_of(small) == 11u);  // 2 * 9 - 7

    context = "parse_dependency";
    // document-header.md: bnet:<name>/<major>.<minor>/<id>, file:<path>, or both with a comma between them.
    const auto both = parse_dependency("bnet:Liberty (Mod)/3.17/999,file:Mods/Liberty.SC2Mod");
    CHECK(both && both->name == "Liberty (Mod)" && both->major == 3 && both->minor == 17 && both->id == 999 && both->path == "Mods/Liberty.SC2Mod");
    const auto swapped = parse_dependency("file:Mods/A.SC2Mod,bnet:A/65535.65534/4294967295");
    CHECK(swapped && swapped->name == "A" && swapped->major == 65535 && swapped->minor == 65534 && swapped->id == 4294967295u && swapped->path == "Mods/A.SC2Mod");
    const auto file = parse_dependency("file:Campaigns/Void.SC2Campaign");
    CHECK(file && file->name.empty() && file->major == 0 && file->minor == 0 && file->id == 0 && file->path == "Campaigns/Void.SC2Campaign");
    const auto reference = parse_dependency("bnet:Void/1.2/3");
    CHECK(reference && reference->name == "Void" && reference->major == 1 && reference->minor == 2 && reference->id == 3 && reference->path.empty());
    // Fewer or more than two slashes: the first piece is skipped. What is missing at the end counts as version 0.0 and ID 999.
    const auto first_skipped = parse_dependency("bnet:Author/Void/1.2/3");
    CHECK(first_skipped && first_skipped->name == "Void" && first_skipped->major == 1 && first_skipped->minor == 2 && first_skipped->id == 3);
    const auto name_only = parse_dependency("bnet:Author/Void");
    CHECK(name_only && name_only->name == "Void" && name_only->major == 0 && name_only->minor == 0 && name_only->id == 999);
    const auto no_id = parse_dependency("bnet:Void/1.2/");
    CHECK(no_id && no_id->name == "Void" && no_id->major == 1 && no_id->minor == 2 && no_id->id == 999);
    const auto end_comma = parse_dependency("file:a,");
    CHECK(end_comma && end_comma->path == "a");
    // Neither form, a third part, or numbers that are not numbers of their size.
    for (const char* bad : {"", ",", "Mods/Void.SC2Mod", "FILE:a", "file", "bnet", "file:a,b", "b,file:a", "file:a,file:b,file:c", "bnet:a", "bnet:a/1/2", "bnet:a/x.1/2", "bnet:a/1.x/2",
                            "bnet:a/1.2/x", "bnet:a/1.2/3x", "bnet:a/65536.0/1", "bnet:a/0.65536/1", "bnet:a/0.0/4294967296", "bnet:a/-1.0/1"}) {
        context = std::string("parse_dependency: ") + bad;
        CHECK(!parse_dependency(bad));
    }
}
