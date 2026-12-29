// SPDX-License-Identifier: MIT
// Shared by the reader tests. A File is built field by field from the format page and remembers where each field is and how many bytes the
// reader needs there. check_file() then derives the expected result of every truncation from it.
#pragma once
#include <sc2/format/core.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

void test_core();
void test_helpers();
void test_document_header();
void test_map_info();
void test_painted_layer();
void test_shader_cache();
void test_t3_cell_flags();
void test_t3_fluff_doodad();
void test_t3_hard_tile();
void test_t3_height_map();
void test_t3_sync_cliff_level();
void test_t3_sync_height_map();
void test_t3_sync_texture_info();
void test_t3_texture_masks();
void test_t3_vert_col();
void test_t3_water();
void test_version_file();

extern int failures;
extern std::size_t largest_allocation;  // since it was last set to 0
extern std::string context;             // printed with a failure, for example the version of the file

bool check(bool ok, const char* what, int line);
#define CHECK(...) check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __LINE__)

void print_error(bool ok, const sc2::format::error& got, const sc2::format::error& expected, int line);
template <class R>
void check_error(const R& r, sc2::format::errc code, std::size_t offset, std::string_view field, int line) {
    if (!r && r.err().code == code && r.err().offset == offset && r.err().field == field) return;
    print_error(static_cast<bool>(r), r.err(), {code, offset, field}, line);
}
#define CHECK_ERROR(call, code, offset, field) check_error(call, sc2::format::errc::code, offset, field, __LINE__)

using Data = std::vector<std::byte>;

// The low n bytes of v, least significant first.
void put(Data& d, std::uint64_t v, std::size_t n);
void put(Data& d, std::string_view s);
Data patched(Data d, std::size_t at, std::uint64_t v, std::size_t n = 4);

inline constexpr std::string_view skipped = "(skipped)";  // the readers' field name for data that they ignore

// One field of a File gets another value than usual: in every record of this type.
struct Change {
    std::string_view type, field;
    std::int64_t value = 0;
    std::string text{};
};

class File {
public:
    enum class Kind { bytes, count, element, part, inner };
    // at, need: position and the number of bytes that must follow there. listed: element of a list of the same record.
    struct Step {
        Kind kind;
        std::string_view name;
        std::size_t at, need, record;
        bool listed;
    };
    struct Record {
        std::string_view type;
        std::size_t at;
    };

    Data data;
    std::vector<Step> steps;
    std::vector<Record> records;

    explicit File(std::string_view type, Change change = {}) : change_(std::move(change)) { records.push_back({type, 0}); }

    // Numbers; each returns the value that was written.
    std::uint8_t u8(std::string_view f, std::uint8_t v) { return static_cast<std::uint8_t>(number(f, v, 1)); }
    std::uint16_t u16(std::string_view f, std::uint16_t v) { return static_cast<std::uint16_t>(number(f, v, 2)); }
    std::uint32_t u32(std::string_view f, std::uint32_t v) { return static_cast<std::uint32_t>(number(f, v, 4)); }
    std::uint64_t u64(std::string_view f, std::uint64_t v) { return number(f, v, 8); }
    void i16(std::string_view f, std::int16_t v) { number(f, static_cast<std::uint64_t>(v), 2); }
    void i32(std::string_view f, std::int32_t v) { number(f, static_cast<std::uint64_t>(v), 4); }
    void f32(std::string_view f, float v) { number(f, std::bit_cast<std::uint32_t>(v), 4); }

    // Text that ends with a NUL.
    void strz(std::string_view f, std::string_view s);
    // Text with a 16-bit length in front.
    void str16(std::string_view f, std::string_view s);
    // char[n]: what follows the first NUL is not text.
    void fixed(std::string_view f, std::string_view s, std::size_t n);
    // n bytes that are read at once; the k-th is fill(k).
    template <class F>
    void block(std::string_view f, std::size_t n, F fill) {
        step(Kind::bytes, f, n);
        for (std::size_t k = 0; k < n; ++k) put(data, fill(k), 1);
    }
    void skip(std::size_t n) {
        block(skipped, n, [](std::size_t) { return 0xEEu; });
    }

    // A record that is read at once, with the fields that write() adds.
    template <class F>
    void whole(std::string_view f, std::string_view type, std::size_t n, F write) {
        const std::size_t start = data.size();
        step(Kind::bytes, f, n);
        const auto saved = enter(type);
        inner_ = true;
        write();
        inner_ = false;
        leave(saved);
        if (data.size() != start + n) check(false, "the record does not have its size", __LINE__);
    }
    // A record that is read field by field. f: its name in the record around it, empty for an element of a list.
    template <class F>
    void part(std::string_view f, std::string_view type, F write) {
        if (!f.empty()) step(Kind::part, f, 0);
        const auto saved = enter(type);
        write();
        leave(saved);
    }
    // n elements of at least `least` bytes each. The reader checks that they fit before it reads the first one.
    template <class F>
    void list(std::string_view f, std::size_t n, std::size_t least, F write) {
        step(Kind::count, f, n * least);
        listed_ = true;
        for (std::size_t i = 0; i < n; ++i) {
            step(Kind::element, f, 0);
            write(i);
        }
        listed_ = false;
    }
    // n numbers of `each` bytes; write(i) writes one of them under the same name.
    template <class F>
    void numbers(std::string_view f, std::size_t n, std::size_t each, F write) {
        step(Kind::count, f, n * each);
        listed_ = true;
        for (std::size_t i = 0; i < n; ++i) write(i);
        listed_ = false;
    }

    // Position of the first field with this name in a record of this type.
    std::size_t at(std::string_view type, std::string_view f) const;

private:
    Change change_;
    std::size_t record_ = 0;
    bool listed_ = false, inner_ = false;

    struct Saved {
        std::size_t record;
        bool listed;
    };
    Saved enter(std::string_view type);
    void leave(const Saved& s) {
        record_ = s.record;
        listed_ = s.listed;
    }
    void step(Kind k, std::string_view f, std::size_t need);
    bool changed(std::string_view f) const { return change_.field == f && change_.type == records[record_].type; }
    std::string_view pick(std::string_view f, std::string_view s) const { return changed(f) && !change_.text.empty() ? std::string_view(change_.text) : s; }
    std::uint64_t number(std::string_view f, std::uint64_t v, std::size_t n);
};

// Records what a reader reads.
struct Trace final : sc2::format::tracer {
    struct Read {
        std::string_view name;
        std::size_t at, size;
        bool element;
    };
    std::vector<Read> reads;
    sc2::format::cursor* c = nullptr;
    void field(std::string_view name, std::size_t offset, std::size_t size) noexcept override { reads.push_back({name, offset, size, false}); }
    void element(std::string_view name) noexcept override { reads.push_back({name, c->offset(), 0, true}); }
};

// A valid file: it is read, field by field in the order of the page; one byte more is an error for read() but not for read_prefix(); and each
// shorter file is an error at the first field that is not complete. Returns the result for the checks of the values.
template <class T>
sc2::format::result<T> check_file(const File& f, const typename T::params& p = {}) {
    using namespace sc2::format;
    auto good = read<T>(f.data, p);
    if (!good) {
        check_error(good, errc{}, 0, "no error: the file is valid", __LINE__);
        return good;
    }

    Trace t;
    cursor c(f.data);
    t.c = &c;
    c.trace(&t);
    T traced{};
    CHECK(parse(c, traced, p));
    std::size_t k = 0;
    for (const File::Step& s : f.steps) {
        if (s.kind != File::Kind::bytes && s.kind != File::Kind::element) continue;
        const bool element = s.kind == File::Kind::element;
        const bool same = k < t.reads.size() && t.reads[k].name == s.name && t.reads[k].at == s.at && t.reads[k].size == s.need && t.reads[k].element == element;
        if (!same) {
            if (++failures <= 40) {
                std::printf("  [%s]: the reader does not read %zu bytes at %zu for '%.*s'\n", context.c_str(), s.need, s.at, static_cast<int>(s.name.size()), s.name.data());
            }
            break;
        }
        ++k;
    }
    CHECK(k == t.reads.size());

    Data more = f.data;
    more.push_back(std::byte{0});
    CHECK_ERROR(read<T>(more, p), trailing_bytes, f.data.size(), "end");
    std::size_t used = 0;
    CHECK(read_prefix<T>(more, used, p) && used == f.data.size());

    for (std::size_t n = 0; n < f.data.size(); ++n) {
        const File::Step* bad = nullptr;
        for (const File::Step& s : f.steps) {
            if ((s.kind == File::Kind::bytes || s.kind == File::Kind::count) && s.at + s.need > n) {
                bad = &s;
                break;
            }
        }
        if (bad == nullptr) {
            check(false, "a byte of the file belongs to no field", __LINE__);
            break;
        }
        const auto cut = std::span<const std::byte>(f.data).first(n);
        if (f.data.size() <= 40000) {
            const Data own(cut.begin(), cut.end());  // its own block, so that a sanitizer sees a read behind the end
            CHECK_ERROR(read<T>(own, p), truncated, bad->at, bad->name);
        } else {
            CHECK_ERROR(read<T>(cut, p), truncated, bad->at, bad->name);
        }
    }
    used = 1;
    CHECK(!read_prefix<T>(std::span<const std::byte>(f.data).first(f.data.size() - 1), used, p) && used == 0);
    return good;
}

// fields<R> lists the fields of a record of this type in file order, for this version. optional: rows whose field depends on a value.
template <class R>
void check_table(const File& f, std::string_view type, std::uint32_t version, std::initializer_list<std::string_view> optional = {}) {
    using namespace sc2::format;
    bool found = false;
    for (std::size_t r = 0; r < f.records.size(); ++r) {
        if (f.records[r].type != type) continue;
        found = true;
        struct Entry {
            std::string_view name;
            std::size_t at, size;
        };
        std::vector<Entry> entries;
        for (const File::Step& s : f.steps) {
            if (s.record != r || s.kind == File::Kind::element) continue;
            if (s.listed) {
                entries.back().size += s.need;
            } else {
                entries.push_back({s.name == skipped ? std::string_view() : s.name, s.at - f.records[r].at, s.kind == File::Kind::count ? 0 : s.need});
            }
        }
        std::size_t k = 0;
        for (const field_info& row : fields<R>) {
            if (version < row.since || version > row.until) continue;
            const bool there = k < entries.size() && entries[k].name == row.name;
            if (!there) {
                bool may_miss = false;
                for (const std::string_view o : optional) may_miss = may_miss || o == row.name;
                if (may_miss) continue;
            }
            const bool ok = there && (row.offset == no_offset || row.offset == entries[k].at) && (row.size == 0 || row.size == entries[k].size);
            if (!ok) {
                if (++failures <= 40) {
                    std::printf("  [%s]: row '%.*s' of fields<%.*s> is wrong\n", context.c_str(), static_cast<int>(row.name.size()), row.name.data(),
                                static_cast<int>(type.size()), type.data());
                }
                return;
            }
            ++k;
        }
        CHECK(k == entries.size());
    }
    CHECK(found);
}

// fields<R> of a record that is read at once: these names and sizes, one behind the other, in every version.
struct Member {
    std::string_view name;
    std::size_t size;
};
template <class R>
void check_members(std::initializer_list<Member> members) {
    using namespace sc2::format;
    std::size_t k = 0, at = 0;
    for (const Member& m : members) {
        const bool ok = k < fields<R>.size() && fields<R>[k].name == m.name && fields<R>[k].offset == at && fields<R>[k].size == m.size &&
                        fields<R>[k].since == 0 && fields<R>[k].until == last_version;
        if (!ok) check(false, std::string(m.name).c_str(), __LINE__);
        at += m.size;
        ++k;
    }
    CHECK(k == fields<R>.size() && at == sizeof(R));
}

// A 32-bit count far above what the file holds: an error where the elements start, and nothing large is allocated for it.
template <class T>
void check_huge_count(const File& f, std::size_t count_at, std::size_t elements_at, std::string_view field, const typename T::params& p = {}) {
    for (const std::uint32_t n : {0xFFFFFFFFu, 0x80000001u, 0x40000001u, 0x10000001u, 0x01000001u}) {
        const Data bad = patched(f.data, count_at, n);
        largest_allocation = 0;
        const auto r = sc2::format::read<T>(bad, p);
        CHECK(largest_allocation <= 1024 + 64 * bad.size());
        CHECK_ERROR(r, truncated, elements_at, field);
    }
}

bool same_text(std::span<const std::byte> s, std::string_view text);

inline constexpr std::uint32_t max_u32 = 0xFFFFFFFFu;

inline void set_context(const char* format, std::uint32_t version) { context = std::string(format) + " version " + std::to_string(version); }

inline std::uint32_t magic(std::string_view text) {  // the four bytes as the page shows them
    std::uint32_t v = 0;
    for (std::size_t i = 0; i < 4; ++i) v |= static_cast<std::uint32_t>(static_cast<unsigned char>(text[i])) << (8 * i);
    return v;
}

// Any wrong byte of the magic at 0, and versions at 4 that the format does not have.
template <class T>
void check_magic_and_version(const File& f, std::initializer_list<std::uint32_t> versions, const typename T::params& p = {}) {
    for (std::size_t i = 0; i < 4; ++i) CHECK_ERROR(sc2::format::read<T>(patched(f.data, i, 0, 1), p), bad_magic, 0, "magic");
    for (const std::uint32_t v : versions) CHECK_ERROR(sc2::format::read<T>(patched(f.data, 4, v), p), bad_version, 4, "version");
}
