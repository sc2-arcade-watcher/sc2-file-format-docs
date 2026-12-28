// SPDX-License-Identifier: MIT
// Finding StarCraft II component files by path: the source concept, a source for plain folders, and read_from.
// C++20, header-only, no dependencies, no exceptions.
//
//     auto dir = sc2::directory_source::open("MyMap.SC2Map");      // a map saved as a component folder
//     if (!dir) return report(dir.err());
//     auto map = sc2::read_from<sc2::format::MapInfo>(*dir, "MapInfo");
//     if (!map && map.err().code == sc2::format::errc::not_found) ...   // no such file, as opposed to a file with bad content
#pragma once
#include <sc2/format/core.hpp>
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

// Of the standard libraries for Windows only Microsoft's tells junctions (and, unlike libstdc++, symbolic links) from folders. For the others the
// attribute is read with this function, declared as in the Windows headers, which are not included here because of their macros.
// https://learn.microsoft.com/windows/win32/api/fileapi/nf-fileapi-getfileattributesw
#if defined(_WIN32) && !defined(_MSVC_STL_VERSION)
#define SC2_DETAIL_CHECK_REPARSE_POINT 1
extern "C" __attribute__((dllimport, stdcall)) unsigned long GetFileAttributesW(const wchar_t*);  // these compilers: GCC and Clang
#endif

namespace sc2 {

using file_bytes = std::vector<std::uint8_t>;

// Anything that returns a file for a path. readFile returns no bytes both for an empty file and for a failure.
template <class S>
concept source = requires(const S& s, const std::string& path) {
    { s.fileExists(path) } -> std::same_as<bool>;
    { s.readFile(path) } -> std::same_as<file_bytes>;
};

// A source that also says why it returns nothing: errc::not_found, read_failed or limit_exceeded.
template <class S>
concept explaining_source = source<S> && requires(const S& s, const std::string& path) {
    { s.read(path) } -> std::same_as<format::result<file_bytes>>;
};

// Finds a file and parses all of it as T. The error code is not_found when the source has no such file. With a source that is not an
// explaining_source, a file that exists but cannot be read looks like an empty one.
template <class T, source S>
format::result<T> read_from(const S& from, const std::string& path, const typename T::params& p = {}) {
    file_bytes data;
    if constexpr (explaining_source<S>) {
        auto r = from.read(path);
        if (!r) return r.err();
        data = *std::move(r);
    } else {
        if (!from.fileExists(path)) return format::error{format::errc::not_found, 0, "file"};
        data = from.readFile(path);
    }
    return format::read<T>(std::as_bytes(std::span(data)), p);
}

// Largest file that the sources of this SDK load unless told otherwise.
inline constexpr std::uint64_t default_file_limit = std::uint64_t{256} << 20;

namespace detail {

constexpr char lower(char c) noexcept { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; }
constexpr bool same_name(std::string_view a, std::string_view b) noexcept {
    return std::equal(a.begin(), a.end(), b.begin(), b.end(), [](char x, char y) { return lower(x) == lower(y); });
}

// The names in a relative path, separated by / or \. Empty for a path that no source has: one with an empty name (so also one that starts or
// ends with a separator), "." or "..", or a ':' (drive letters, alternate streams).
inline std::vector<std::string_view> path_names(std::string_view path) {
    std::vector<std::string_view> names;
    for (;;) {
        const std::size_t end = path.find_first_of("/\\");
        const std::string_view name = path.substr(0, end);
        if (name.empty() || name == "." || name == ".." || name.find(':') != std::string_view::npos) return {};
        names.push_back(name);
        if (end == std::string_view::npos) return names;
        path.remove_prefix(end + 1);
    }
}

// A name from the file system as UTF-8: unchanged where names are bytes, converted from UTF-16 on Windows. Empty for broken UTF-16.
// path::string() and path::u8string() may throw for such names.
template <class Char>
std::string utf8(const std::basic_string<Char>& s) {
    std::string out;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if constexpr (sizeof(Char) == 1) {
            out.push_back(static_cast<char>(s[i]));
        } else {
            std::uint32_t c = static_cast<std::uint16_t>(s[i]);
            if (c >= 0xD800 && c < 0xE000) {
                const std::uint32_t low = i + 1 < s.size() ? static_cast<std::uint16_t>(s[i + 1]) : 0u;
                if (c >= 0xDC00 || low < 0xDC00 || low >= 0xE000) return {};
                c = 0x10000 + ((c - 0xD800) << 10) + (low - 0xDC00);
                ++i;
            }
            const auto tail = [&](int shift) { out.push_back(static_cast<char>(0x80 | (c >> shift & 0x3F))); };
            if (c < 0x80) {
                out.push_back(static_cast<char>(c));
            } else if (c < 0x800) {
                out.push_back(static_cast<char>(0xC0 | c >> 6));
                tail(0);
            } else if (c < 0x10000) {
                out.push_back(static_cast<char>(0xE0 | c >> 12));
                tail(6), tail(0);
            } else {
                out.push_back(static_cast<char>(0xF0 | c >> 18));
                tail(12), tail(6), tail(0);
            }
        }
    }
    return out;
}

// What a directory entry is, without following links. none: it cannot be determined.
inline std::filesystem::file_type entry_type(const std::filesystem::directory_entry& e) {
#ifdef SC2_DETAIL_CHECK_REPARSE_POINT
    const unsigned long attributes = ::GetFileAttributesW(e.path().c_str());
    if (attributes == 0xFFFFFFFFul) return std::filesystem::file_type::none;
    if ((attributes & 0x400ul) != 0) return std::filesystem::file_type::symlink;  // FILE_ATTRIBUTE_REPARSE_POINT
#endif
    std::error_code ec;
    return e.symlink_status(ec).type();
}

}  // namespace detail

// Read-only access to the files below one folder.
//
// Paths: UTF-8, relative, with / or \. Letter case does not matter for A to Z; other characters must match exactly. When names differ only in
// case, the exact spelling wins, then the one that sorts first by byte value; a folder without the rest of the path is passed over.
//
// Nothing outside the folder is reachable: a path is only compared with names that the file system lists, never handed to it, and ".." and
// absolute paths are not found. Links below the folder are never followed, wherever they lead; the folder itself may be a link. Hard links look
// like any other file. Not covered: another process that replaces a folder by a link during a call.
//
// Every call lists the folders on the way to the file; nothing is cached.
class directory_source {
    std::filesystem::path root_;
    std::uint64_t limit_;

    directory_source(std::filesystem::path root, std::uint64_t limit) : root_(std::move(root)), limit_(limit) {}

    // Goes down one name at a time. at: the folders that match so far, best match first.
    format::result<std::filesystem::path> find(std::string_view path) const {
        namespace fs = std::filesystem;
        const auto names = detail::path_names(path);
        std::vector<fs::path> at{root_};
        bool unreadable = false;
        for (std::size_t i = 0; i < names.size(); ++i) {
            const fs::file_type wanted = i + 1 == names.size() ? fs::file_type::regular : fs::file_type::directory;
            std::vector<fs::path> next;
            for (const fs::path& folder : at) {
                std::vector<std::pair<std::string, fs::path>> found;
                std::error_code ec;
                for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
                    std::string name = detail::utf8(it->path().filename().native());
                    if (!detail::same_name(name, names[i])) continue;
                    const fs::file_type type = detail::entry_type(*it);
                    if (type == wanted) found.emplace_back(std::move(name), it->path());
                    if (type == fs::file_type::none) unreadable = true;
                }
                if (ec) unreadable = true;
                std::sort(found.begin(), found.end(), [&](const auto& a, const auto& b) {
                    const bool a_exact = a.first == names[i], b_exact = b.first == names[i];
                    return a_exact != b_exact ? a_exact : a.first < b.first;
                });
                for (auto& f : found) next.push_back(std::move(f.second));
            }
            at = std::move(next);
        }
        if (names.empty() || at.empty()) return format::error{unreadable ? format::errc::read_failed : format::errc::not_found, 0, "file"};
        return std::move(at.front());
    }

public:
    // Fails with not_found when root is not an existing folder, and with read_failed when that cannot be determined.
    static format::result<directory_source> open(const std::filesystem::path& root, std::uint64_t file_limit = default_file_limit) {
        if (root.empty()) return format::error{format::errc::not_found, 0, "folder"};  // libc++ would take the current folder
        std::error_code ec;
        std::filesystem::path real = std::filesystem::canonical(root, ec);
        const bool folder = !ec && std::filesystem::is_directory(real, ec);
        if (folder) return directory_source(std::move(real), file_limit);
        const bool missing = !ec || ec == std::errc::no_such_file_or_directory || ec == std::errc::not_a_directory;
        return format::error{missing ? format::errc::not_found : format::errc::read_failed, 0, "folder"};
    }

    // not_found; read_failed: the file or a folder on the way to it cannot be read; limit_exceeded: the file is larger than file_limit.
    format::result<file_bytes> read(const std::string& path) const {
        const auto file = find(path);
        if (!file) return file.err();
        std::error_code ec;
        const std::uintmax_t size = std::filesystem::file_size(*file, ec);
        if (ec) return format::error{format::errc::read_failed, 0, "file"};
        if (size > limit_ || size > static_cast<std::uintmax_t>((std::numeric_limits<std::ptrdiff_t>::max)()))
            return format::error{format::errc::limit_exceeded, 0, "file"};
        std::ifstream in(*file, std::ios::binary);
        if (!in.is_open()) return format::error{format::errc::read_failed, 0, "file"};
        file_bytes data(static_cast<std::size_t>(size));
        if (!data.empty() && !in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size())))
            return format::error{format::errc::read_failed, 0, "file"};
        return data;
    }

    bool fileExists(const std::string& path) const { return static_cast<bool>(find(path)); }
    file_bytes readFile(const std::string& path) const {
        auto r = read(path);
        return r ? *std::move(r) : file_bytes{};
    }
};
static_assert(explaining_source<directory_source>);

}  // namespace sc2
