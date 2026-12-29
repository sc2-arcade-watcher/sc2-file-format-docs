// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Fernando Sahmkow
//
// This file was written with an AI tool against the headers of WhiteoutLib (https://github.com/FernandoS27/WhiteoutLib). Its LICENSE-AI.md
// counts such code as a derivative work, so this folder is under WhiteoutLib's licence (LICENSE in adapters/whiteout), not under the MIT
// licence of the rest of the SDK.
//
// Writes small archives with WhiteoutLib's MPQ writer into the current folder and reads them back through sc2::mpq_source and the SDK readers.
// All content is synthetic.
#include <sc2/format/t3_height_map.hpp>
#include <sc2/format/version_file.hpp>
#include <sc2/whiteout/mpq_source.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <span>
#include <string>
#include <vector>

namespace {

namespace mpq = whiteout::storages::mpq;
using sc2::file_bytes;
using sc2::mpq_source;
using sc2::format::errc;
using sc2::format::T3HeightMap;
using sc2::format::VersionFile;

int failures = 0;
void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

// Appends the low n bytes of v, least significant first, as the files store them.
void put(file_bytes& out, std::uint32_t v, int n) {
    for (int i = 0; i < n; ++i) out.push_back(static_cast<std::uint8_t>((v >> (8 * i)) & 0xFFu));
}

constexpr std::uint32_t width = 3, height = 2;

file_bytes height_map() {
    file_bytes f;
    put(f, 0x50414D48u, 4);  // 'HMAP'
    put(f, 101, 4);
    put(f, width, 4);
    put(f, height, 4);
    f.resize(32);  // 16 unused bytes
    for (std::uint32_t i = 0; i < width * height; ++i) {
        put(f, 1000 + i, 2);
        put(f, 2000 + i, 2);
        put(f, 1, 2);
    }
    return f;
}

file_bytes version_file() {
    file_bytes f;
    put(f, 0x73656463u, 4);  // 'cdes'
    put(f, 0x74657272u, 4);  // type tag of t3Terrain
    put(f, 2, 4);            // format version
    put(f, 96921, 4);        // build
    put(f, 5, 4);            // major
    put(f, 1, 4);            // minor
    put(f, 15, 4);           // patch
    put(f, 96922, 4);        // second build number
    put(f, 6, 4);            // entry count
    put(f, 1700000000, 4);   // timestamp
    put(f, 1, 4);            // terminal
    return f;
}

// Several sectors of compressible bytes.
file_bytes large_file() {
    file_bytes f(20000);
    for (std::size_t i = 0; i < f.size(); ++i) f[i] = static_cast<std::uint8_t>(i / 7 % 251);
    return f;
}

struct entry {
    const char* name;
    file_bytes data;
};

bool write_archive(const char* path, const std::vector<entry>& files) {
    auto storage = mpq::Storage::create();
    for (const auto& f : files)
        if (!storage.writeFile(f.name, std::span<const std::uint8_t>(f.data))) return false;
    return storage.save(path);
}

file_bytes load(const char* path) {
    std::ifstream in(path, std::ios::binary);
    return file_bytes(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

bool store(const char* path, std::span<const std::uint8_t> bytes) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    return static_cast<bool>(out);
}

bool fails_with(const sc2::format::result<file_bytes>& r, errc code) { return !r && r.err().code == code; }

const std::vector<entry>& contents() {
    static const std::vector<entry> files{
        {"t3HeightMap", height_map()},
        {"t3Terrain.version", version_file()},
        {"Base.SC2Data\\GameData\\Large.bin", large_file()},
        {"Empty", {}},
    };
    return files;
}

void read_back() {
    const auto archive = mpq_source::open("test.SC2Map");
    check(static_cast<bool>(archive), "the archive opens");
    if (!archive) return;

    for (const char* name : {"t3HeightMap", "T3HEIGHTMAP", "t3heightmap"}) {
        const auto map = sc2::read_from<T3HeightMap>(*archive, name);
        check(static_cast<bool>(map), std::string("height map read as ") + name);
        if (!map) continue;
        check(map->header.size_x == width && map->header.size_y == height, "grid size");
        check(map->cells.size() == width * height, "cell count");
        if (map->cells.size() == width * height) {
            const auto& last = map->cells.back();
            check(last.height_base == 1005 && last.height_adjustments == 2005 && last.mask == 1, "last cell");
        }
    }

    for (const char* name : {"t3Terrain.version", "T3TERRAIN.VERSION"}) {
        const auto v = sc2::read_from<VersionFile>(*archive, name);
        check(static_cast<bool>(v), std::string("version file read as ") + name);
        if (!v) continue;
        check(v->type_tag == 0x74657272u && v->format_version == 2, "type tag and format version");
        check(v->build_number == 96921 && v->major_version == 5 && v->minor_version == 1, "version numbers");
        check(v->patch_version == 15 && v->build_number_2 == 96922, "patch and second build number");
        check(v->entry_count == 6 && v->timestamp == 1700000000 && v->terminal == 1, "count, timestamp, terminal");
    }

    // Folders: either separator, any letter case.
    const file_bytes large = large_file();
    for (const char* name : {"Base.SC2Data\\GameData\\Large.bin", "base.sc2data/gamedata/large.bin", "BASE.SC2DATA/GameData\\LARGE.BIN"}) {
        check(archive->fileExists(name), std::string("exists: ") + name);
        const auto r = archive->read(name);
        check(r && *r == large, std::string("content: ") + name);
        check(archive->readFile(name) == large, std::string("readFile: ") + name);
    }

    const auto empty = archive->read("empty");
    check(empty && empty->empty(), "an empty file is read as no bytes, without an error");

    check(!archive->fileExists("MapInfo"), "a missing file does not exist");
    check(fails_with(archive->read("MapInfo"), errc::not_found), "a missing file is not_found");
    check(archive->readFile("MapInfo").empty(), "readFile of a missing file gives no bytes");
    const auto missing = sc2::read_from<T3HeightMap>(*archive, "Base.SC2Data/t3HeightMap");
    check(!missing && missing.err().code == errc::not_found, "read_from of a missing file is not_found");
}

void limit() {
    const std::uint64_t size = large_file().size();
    const char* name = "base.sc2data/gamedata/large.bin";  // the size is asked for with the path as given
    const auto exact = mpq_source::open("test.SC2Map", size);
    const auto below = mpq_source::open("test.SC2Map", size - 1);
    check(static_cast<bool>(exact) && static_cast<bool>(below), "the archive opens with a limit");
    if (!exact || !below) return;
    check(static_cast<bool>(exact->read(name)), "a file as large as the limit is read");
    check(fails_with(below->read(name), errc::limit_exceeded), "a file over the limit is limit_exceeded");
    check(below->readFile(name).empty(), "readFile gives no bytes for a file over the limit");
}

void expect_no_archive(const char* path, const std::string& what) {
    std::string why;
    const auto archive = mpq_source::open(path, sc2::default_file_limit, &why);
    check(!archive && archive.err().code == errc::read_failed, what + " is read_failed");
    check(archive || !why.empty(), what + ": a reason is given");
}

void not_an_archive() {
    expect_no_archive("no-such-file.SC2Map", "a missing archive");

    check(store("text.SC2Map", file_bytes(4096, std::uint8_t{'x'})), "text file written");
    expect_no_archive("text.SC2Map", "a file that is no archive");

    check(store("empty.SC2Map", {}), "empty file written");
    expect_no_archive("empty.SC2Map", "an empty file");
}

// A cut archive may be refused when it is opened, or a file in it when it is read. What is read must be the whole file.
void truncated() {
    const file_bytes whole = load("test.SC2Map");
    check(whole.size() > 64, "the archive is read as bytes");
    if (whole.size() <= 64) return;

    std::vector<std::size_t> lengths{1, 31, 32, 33, whole.size() / 2, whole.size() - 16, whole.size() - 1};
    for (std::size_t i = 1; i < 32; ++i) lengths.push_back(whole.size() * i / 32);
    for (const std::size_t n : lengths) {
        const std::string at = "cut to " + std::to_string(n) + " bytes: ";
        check(store("cut.SC2Map", std::span(whole).first(n)), at + "written");
        const auto archive = mpq_source::open("cut.SC2Map");
        if (!archive) {
            check(archive.err().code == errc::read_failed, at + "open is read_failed");
            continue;
        }
        for (const auto& f : contents()) {
            const auto r = archive->read(f.name);
            if (r)
                check(*r == f.data, at + f.name + " is not the whole file");
            else
                check(r.err().code == errc::not_found || r.err().code == errc::read_failed, at + f.name + " error code");
        }
    }
    // The tables are at the end of the archive, so half of it cannot be all right.
    check(store("cut.SC2Map", std::span(whole).first(whole.size() / 2)), "half written");
    const auto half = mpq_source::open("cut.SC2Map");
    check(!half || !half->read("t3HeightMap"), "half an archive does not give the first file and the rest");
}

// The archive opens and lists the file, but its packed bytes are damaged.
void damaged_file() {
    check(write_archive("damaged.SC2Map", {{"Large.bin", large_file()}}), "one-file archive written");
    file_bytes bytes = load("damaged.SC2Map");
    check(bytes.size() > 96, "one-file archive read");
    if (bytes.size() <= 96) return;
    // The data of the first file follows the 32-byte header and starts with the table of its sector offsets.
    for (std::size_t i = 32; i < 64; ++i) bytes[i] = 0xFF;
    check(store("damaged.SC2Map", bytes), "damaged archive written");
    const auto archive = mpq_source::open("damaged.SC2Map");
    check(static_cast<bool>(archive), "the damaged archive opens");
    if (!archive) return;
    check(archive->fileExists("Large.bin"), "the damaged file exists");
    check(fails_with(archive->read("Large.bin"), errc::read_failed), "a damaged file is read_failed");
    check(archive->readFile("Large.bin").empty(), "readFile of a damaged file gives no bytes");
}

}  // namespace

int main() {
    if (!write_archive("test.SC2Map", contents())) {
        std::fprintf(stderr, "FAIL: the test archive is not written\n");
        return 1;
    }
    read_back();
    limit();
    not_an_archive();
    truncated();
    damaged_file();
    if (failures == 0) std::puts("mpq_source: all checks passed");
    return failures == 0 ? 0 : 1;
}
