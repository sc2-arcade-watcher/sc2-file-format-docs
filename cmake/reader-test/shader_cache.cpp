// SPDX-License-Identifier: MIT
// shader-cache-bin.md: the regions are found by offsets, so the expected errors are worked out here and not by check_file().
#include "test.hpp"

#include <sc2/format/shader_cache.hpp>

using namespace sc2::format;

namespace {

// CRC-32 bit by bit; the reader has a table.
std::uint32_t crc(std::span<const std::byte> s) {
    std::uint32_t c = 0xFFFFFFFFu;
    for (const std::byte b : s) {
        c ^= std::to_integer<std::uint32_t>(b);
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ ((c & 1u) != 0 ? 0xEDB88320u : 0u);
    }
    return ~c;
}

struct Entry {
    std::string key, blob;
    std::uint32_t list_sel, stage_mask;
};

struct Cache {
    Data data;
    std::size_t sec1 = 0, blobs = 0, index = 0;
    std::vector<std::size_t> records, blob_at;  // positions in the file
};

// index_first: the index before the blobs. The client writes it behind them, but the header gives the place of both.
Cache make(std::string_view section1, const std::vector<Entry>& entries, bool index_first = false) {
    Cache c;
    Data index, blobs;
    std::vector<std::size_t> records, blob_at;
    for (const Entry& e : entries) {
        Data tail, blob;
        put(tail, e.key.size(), 4);
        put(tail, e.key);
        put(tail, e.list_sel, 4);
        put(tail, e.stage_mask, 4);
        put(blob, e.blob);
        records.push_back(index.size());
        blob_at.push_back(blobs.size());
        put(index, (e.key.size() + 12) + e.blob.size() * 256, 4);
        put(index, crc(tail), 4);
        put(index, crc(blob), 4);
        index.insert(index.end(), tail.begin(), tail.end());
        blobs.insert(blobs.end(), blob.begin(), blob.end());
    }
    c.sec1 = section1.empty() ? 0 : 160;
    const std::size_t rest = 160 + section1.size();
    c.blobs = index_first ? rest + index.size() : rest;
    c.index = index_first ? rest : rest + blobs.size();
    for (const std::size_t r : records) c.records.push_back(c.index + r);
    for (const std::size_t b : blob_at) c.blob_at.push_back(c.blobs + b);
    Data& d = c.data;
    for (std::size_t i = 0; i < 16; ++i) put(d, 0, 1);
    put(d, "MSER");
    put(d, 8, 4);
    put(d, c.sec1, 4);
    put(d, section1.size(), 4);
    put(d, c.blobs, 4);
    put(d, blobs.size(), 4);
    put(d, c.index, 4);
    put(d, index.size(), 4);
    put(d, 25, 4);
    put(d, 41359, 4);
    put(d, 0x548836CB, 4);
    for (std::uint32_t i = 0; i < 25; ++i) put(d, 0x01000000u + i, 4);
    put(d, section1);
    d.insert(d.end(), (index_first ? index : blobs).begin(), (index_first ? index : blobs).end());
    d.insert(d.end(), (index_first ? blobs : index).begin(), (index_first ? blobs : index).end());
    return c;
}

void check_values(const Cache& c, std::string_view section1, const std::vector<Entry>& entries, const ShaderCache& r) {
    const ShaderCacheHeader& h = r.header;
    CHECK(h.magic == 0x5245534Du && h.format_version == 8u && h.sec1_offset == c.sec1 && h.sec1_size == section1.size());
    CHECK(h.blob_offset == c.blobs && h.index_offset == c.index && h.profile_count == 25u && h.cache_version == 41359u && h.stamp == 0x548836CBu);
    for (std::uint32_t i = 0; i < 25; ++i) CHECK(h.profile_sig[i] == 0x01000000u + i);
    CHECK(same_text(r.section1, section1) && r.entries.size() == entries.size());
    std::size_t blob_bytes = 0;
    for (std::size_t i = 0; i < r.entries.size() && i < entries.size(); ++i) {
        const ShaderCacheEntry& e = r.entries[i];
        CHECK(e.header.tail_len_and_blob_size == entries[i].key.size() + 12 + entries[i].blob.size() * 256 && e.header.key_len == entries[i].key.size());
        CHECK(same_text(e.key, entries[i].key) && same_text(e.blob, entries[i].blob));
        CHECK(e.list_sel == entries[i].list_sel && e.stage_mask == entries[i].stage_mask);
        blob_bytes += entries[i].blob.size();
    }
    CHECK(h.blob_total_size == blob_bytes && h.index_size == c.data.size() - 160 - section1.size() - blob_bytes);
}

}  // namespace

void test_shader_cache() {
    // Key lengths 0 and 243 are the ends of the range; a blob of more than 65535 bytes uses all three bytes of its size.
    const std::string_view section1 = "section one";
    const std::vector<Entry> entries{{"alpha-key", "first blob", 1, 0x04000101}, {std::string(243, 'k'), std::string(70000, 'x'), 0, 0x00010000}, {"", "", 1, 0}};
    context = "ShaderCache";
    for (const bool index_first : {false, true}) {
        const Cache c = make(section1, entries, index_first);
        const auto r = read<ShaderCache>(c.data);
        CHECK(r);
        if (r) check_values(c, section1, entries, *r);
    }
    {
        // parse() into an object that was used before: nothing of the first file stays.
        ShaderCache used;
        const Cache full = make(section1, entries), empty = make("", {});
        sc2::format::cursor a(full.data), b(empty.data);
        CHECK(parse(a, used, {}) && used.entries.size() == entries.size());
        CHECK(parse(b, used, {}) && used.entries.empty() && used.section1.empty());
    }
    for (const std::string_view section : {"", "s"}) {
        for (const auto& list : {std::vector<Entry>{}, entries}) {
            const Cache c = make(section, list);
            const auto r = read<ShaderCache>(c.data);
            CHECK(r);
            if (r) check_values(c, section, list, *r);
        }
    }

    check_members<ShaderCacheHeader>({{"reserved", 16}, {"magic", 4}, {"format_version", 4}, {"sec1_offset", 4}, {"sec1_size", 4}, {"blob_offset", 4}, {"blob_total_size", 4},
                                      {"index_offset", 4}, {"index_size", 4}, {"profile_count", 4}, {"cache_version", 4}, {"stamp", 4}, {"profile_sig", 100}});
    check_members<ShaderCacheIndexHeader>({{"tail_len_and_blob_size", 4}, {"crc_tail", 4}, {"crc_blob", 4}, {"key_len", 4}});
    CHECK(fields<ShaderCache>[0].name == "header" && fields<ShaderCache>[0].offset == 0 && fields<ShaderCache>[0].size == 160);
    CHECK(fields<ShaderCache>[1].name == "section1" && fields<ShaderCache>[2].name == "entries");

    const std::vector<Entry> two{{"key", "blob", 1, 2}, {"k2", "b2", 0, 1}};
    for (const bool index_first : {false, true}) {
        context = index_first ? "ShaderCache, index first" : "ShaderCache, blobs first";
        const Cache c = make("s1", two, index_first);
        const std::size_t size = c.data.size();
        CHECK(read<ShaderCache>(c.data));
        // The regions are looked at in this order: header, section 1, index, and the blob of each record.
        const std::size_t index_end = index_first ? c.blobs : size;
        for (std::size_t n = 0; n < size; ++n) {
            const Data cut(c.data.begin(), c.data.begin() + static_cast<std::ptrdiff_t>(n));
            const auto r = read<ShaderCache>(cut);
            if (n < 160) {
                CHECK_ERROR(r, truncated, 0, "header");
            } else if (n < 162) {
                CHECK_ERROR(r, truncated, 160, "section1");
            } else if (n < index_end) {
                CHECK_ERROR(r, truncated, n < c.index ? n : c.index, "index");  // an error is never reported behind the end
            } else {
                const std::size_t i = n < c.blob_at[1] ? 0 : 1;
                CHECK_ERROR(r, truncated, c.blob_at[i], "blob");
            }
        }
        const Data more = [&] {
            Data d = c.data;
            d.push_back(std::byte{0});
            return d;
        }();
        CHECK_ERROR(read<ShaderCache>(more), trailing_bytes, size, "end");
        std::size_t used = 0;
        CHECK(read_prefix<ShaderCache>(more, used) && used == size);
    }

    const Cache c = make("s1", two);
    const std::size_t size = c.data.size(), first = c.records[0], second = c.records[1];
    const auto with = [&c](std::size_t at, std::uint64_t v, std::size_t n = 4) { return read<ShaderCache>(patched(c.data, at, v, n)); };
    context = "ShaderCache, header";
    for (std::size_t i = 16; i < 20; ++i) CHECK_ERROR(with(i, 0, 1), bad_magic, 16, "magic");
    for (const std::uint32_t v : {0u, 7u, 9u, 0xFFFFFFFFu}) CHECK_ERROR(with(20, v), bad_version, 20, "format_version");
    for (const std::uint32_t v : {0u, 24u, 26u}) CHECK_ERROR(with(48, v), bad_version, 48, "profile_count");
    for (const std::uint32_t v : {0u, 41358u, 41360u}) CHECK_ERROR(with(52, v), bad_version, 52, "cache_version");
    CHECK(read<ShaderCache>(patched(c.data, 52, 41360), {41360}));
    CHECK_ERROR(read<ShaderCache>(c.data, {41360}), bad_version, 52, "cache_version");
    // The loader does not use the total size of the blobs or the stamp.
    CHECK(with(36, 0xFFFFFFFFu) && with(56, 0) && with(0, 0xFFFFFFFFu));

    context = "ShaderCache, sizes above the file";
    largest_allocation = 0;
    for (const std::uint32_t v : {static_cast<std::uint32_t>(size) + 1, 0x80000000u, 0xFFFFFFFFu}) {
        CHECK_ERROR(with(24, v), truncated, size, "section1");
        CHECK_ERROR(with(28, v), truncated, 160, "section1");
        CHECK_ERROR(with(32, v), truncated, size, "blob");
        CHECK_ERROR(with(40, v), truncated, size, "index");
        CHECK_ERROR(with(44, v), truncated, c.index, "index");
    }
    CHECK_ERROR(with(first, 0xFFFFFF00u | 15u), truncated, c.blob_at[0], "blob");
    CHECK_ERROR(with(second, 0xFFFFFF00u | 14u), truncated, c.blob_at[1], "blob");
    CHECK(largest_allocation <= 1024 + 64 * size);

    context = "ShaderCache, index records";
    CHECK_ERROR(with(first, 255, 1), truncated, first, "index record");   // longer than the index
    CHECK_ERROR(with(second, 15, 1), truncated, second, "index record");  // by one byte
    CHECK_ERROR(with(first, 11, 1), bad_value, first, "tail_len");
    CHECK_ERROR(with(second, 0, 1), bad_value, second, "tail_len");
    CHECK_ERROR(with(44, size - c.index - 14 - 12 + 15), truncated, second, "index record");  // 15 bytes of the last record are left
    for (std::size_t at = first + 12; at < second; ++at) {
        CHECK_ERROR(with(at, std::to_integer<std::uint32_t>(c.data[at]) ^ 1u, 1), bad_value, first + 4, "crc_tail");
    }
    CHECK_ERROR(with(second + 4, 0), bad_value, second + 4, "crc_tail");
    CHECK_ERROR(with(first + 8, 0), bad_value, first + 8, "crc_blob");
    CHECK_ERROR(with(c.blob_at[1] + 1, 0, 1), bad_value, second + 8, "crc_blob");
    // A key that does not fit into its record, with a correct CRC.
    for (const std::uint32_t key_len : {4u, 0xFFFFFFFFu}) {
        Data bad = patched(c.data, first + 12, key_len);
        bad = patched(bad, first + 4, crc(std::span<const std::byte>(bad).subspan(first + 12, 15)));
        CHECK_ERROR(read<ShaderCache>(bad), bad_value, first + 12, "key_len");
    }
}
