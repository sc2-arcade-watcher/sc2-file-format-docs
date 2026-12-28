// SPDX-License-Identifier: BSD-3-Clause
// Copyright (c) 2026 Fernando Sahmkow
//
// This file was written with an AI tool against the headers of WhiteoutLib (https://github.com/FernandoS27/WhiteoutLib). Its LICENSE-AI.md
// counts such code as a derivative work, so this folder is under WhiteoutLib's licence (LICENSE next to CMakeLists.txt), not under the MIT
// licence of the rest of the SDK.
//
// Reading component files out of an MPQ archive (.SC2Map, .SC2Mod) through WhiteoutLib. Needs the CMake target sc2::sdk_whiteout.
//
//     auto archive = sc2::mpq_source::open("MyMap.SC2Map");
//     if (!archive) return report(archive.err());
//     auto map = sc2::read_from<sc2::format::MapInfo>(*archive, "MapInfo");
#pragma once
#include <sc2/source.hpp>
#include <whiteout/storages/mpq/storage.h>
#include <whiteout/utils/mpq_file_system.h>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace sc2 {

// Paths take / or \, in any letter case. Movable, not copyable. The archive file must not change while it is open: WhiteoutLib maps it into memory.
class mpq_source {
    // The file system keeps a reference to the storage, so the storage must stay where it is when this object moves.
    std::unique_ptr<whiteout::storages::mpq::Storage> storage_;
    whiteout::utils::MpqFileSystem files_;
    std::uint64_t limit_;

    mpq_source(std::unique_ptr<whiteout::storages::mpq::Storage> s, std::uint64_t limit)
        : storage_(std::move(s)), files_(*storage_), limit_(limit) {}

public:
    // archive_path: UTF-8. Fails with read_failed, whether the file is missing or is not an archive; why, if given, receives WhiteoutLib's text.
    static format::result<mpq_source> open(const std::string& archive_path, std::uint64_t file_limit = default_file_limit, std::string* why = nullptr) {
        auto s = whiteout::storages::mpq::Storage::open(archive_path, why);
        if (!s) return format::error{format::errc::read_failed, 0, "archive"};
        return mpq_source(std::make_unique<whiteout::storages::mpq::Storage>(std::move(*s)), file_limit);
    }

    // not_found; read_failed: the archive has the file but it cannot be unpacked; limit_exceeded: its unpacked size, as the archive states it,
    // is over file_limit.
    format::result<file_bytes> read(const std::string& path) const {
        if (!files_.fileExists(path)) return format::error{format::errc::not_found, 0, "file"};
        const auto info = storage_->fileInfo(path);
        if (info && info->uncompressedSize > limit_) return format::error{format::errc::limit_exceeded, 0, "file"};
        file_bytes data = files_.readFile(path);
        if (data.empty() && !(info && info->uncompressedSize == 0)) return format::error{format::errc::read_failed, 0, "file"};
        return data;
    }

    bool fileExists(const std::string& path) const { return files_.fileExists(path); }
    file_bytes readFile(const std::string& path) const {
        auto r = read(path);
        return r ? *std::move(r) : file_bytes{};
    }
};
static_assert(explaining_source<mpq_source>);

}  // namespace sc2
