// SPDX-License-Identifier: MIT
// Builds a synthetic t3HeightMap (3 x 2 cells) in memory and reads it with the installed headers.
#include <sc2/format/t3_height_map.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include <vector>

namespace {

// Appends the low n bytes of v, least significant first, as the file stores them.
void put(std::vector<std::byte>& out, std::uint32_t v, int n) {
    for (int i = 0; i < n; ++i) out.push_back(static_cast<std::byte>((v >> (8 * i)) & 0xFFu));
}

int failures = 0;
void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

}  // namespace

int main() {
    using sc2::format::errc;
    using sc2::format::read;
    using sc2::format::T3HeightMap;

    constexpr std::uint32_t width = 3, height = 2;
    std::vector<std::byte> file;
    put(file, 0x50414D48u, 4);  // 'HMAP'
    put(file, 101, 4);
    put(file, width, 4);
    put(file, height, 4);
    file.resize(32);  // 16 unused bytes
    for (std::uint32_t i = 0; i < width * height; ++i) {
        put(file, 1000 + i, 2);
        put(file, 2000 + i, 2);
        put(file, 1, 2);
    }

    const auto map = read<T3HeightMap>(file);
    check(static_cast<bool>(map), "the synthetic file is read");
    if (map) {
        check(map->header.size_x == width && map->header.size_y == height, "grid size");
        check(map->cells.size() == width * height, "cell count");
        if (map->cells.size() == width * height) {
            const auto& last = map->cells.back();
            check(last.height_base == 1005 && last.height_adjustments == 2005 && last.mask == 1, "last cell");
        }
    }

    const auto cut = read<T3HeightMap>(std::span<const std::byte>(file).first(file.size() - 1));
    check(!cut && cut.err().code == errc::truncated && cut.err().offset == 32, "a file that is one byte short is rejected");

    file.push_back(std::byte{0});
    const auto extra = read<T3HeightMap>(file);
    check(!extra && extra.err().code == errc::trailing_bytes, "a file with one byte more is rejected");

    if (failures == 0) std::puts("t3HeightMap: 3 x 2 cells read");
    return failures == 0 ? 0 : 1;
}
