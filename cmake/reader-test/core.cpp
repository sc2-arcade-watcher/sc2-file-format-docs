// SPDX-License-Identifier: MIT
// core.hpp: numbers, checked counts, the reads of a cursor and their errors.
#include "test.hpp"

#include <limits>

using namespace sc2::format;

namespace {

Data bytes_of(std::initializer_list<unsigned> list) {
    Data d;
    for (const unsigned v : list) d.push_back(static_cast<std::byte>(v));
    return d;
}

// A format of two bytes, for read() and read_prefix().
struct Pair {
    struct params {
        std::uint8_t add = 0;
    };
    std::uint8_t a = 0, b = 0;
};
bool parse(cursor& c, Pair& o, const Pair::params& p) {
    if (!c.scalar(o.a, "a") || !c.scalar(o.b, "b")) return false;
    o.b = static_cast<std::uint8_t>(o.b + p.add);
    return true;
}

struct Read {
    bool ok;
    std::string text;
    std::size_t offset;
    error e;
};
template <class F>
Read text(const Data& d, F f) {
    cursor c(d);
    Read r{};
    r.ok = f(c, r.text);
    r.offset = c.offset();
    r.e = c.err();
    CHECK(r.ok == c.ok());
    return r;
}
void check_text(const Read& r, std::string_view value, std::size_t offset, int line) { check(r.ok && r.text == value && r.offset == offset, "text", line); }
void check_failure(const Read& r, errc code, std::size_t offset, int line) { check(!r.ok && r.e.code == code && r.e.offset == offset && r.e.field == "f", "text error", line); }
#define CHECK_TEXT(r, value, offset) check_text(r, value, offset, __LINE__)
#define CHECK_FAILURE(r, code, offset) check_failure(r, errc::code, offset, __LINE__)

void numbers() {
    context = "numbers";
    static_assert(sizeof(le<std::uint64_t>) == 8 && alignof(le<std::uint64_t>) == 1 && sizeof(be<double>) == 8 && alignof(be<double>) == 1);
    static_assert(wire_scalar<float> && wire_scalar<errc> && !wire_scalar<bool> && !wire_scalar<const bool>);
    static_assert(le<std::uint16_t>{{std::byte{0x81}, std::byte{0x92}}} == 0x9281u && be<std::uint16_t>{{std::byte{0x81}, std::byte{0x92}}} == 0x8192u);
    static_assert(le<std::int16_t>{{std::byte{0xFE}, std::byte{0xFF}}} == -2 && be<std::int16_t>{{std::byte{0xFF}, std::byte{0xFE}}} == -2);
    static_assert(le<std::uint32_t>{{std::byte{1}, std::byte{2}, std::byte{3}, std::byte{4}}} == 0x04030201u);
    static_assert(be<std::uint32_t>{{std::byte{1}, std::byte{2}, std::byte{3}, std::byte{4}}} == 0x01020304u);
    static_assert(le<float>{{std::byte{0}, std::byte{0}, std::byte{0xC0}, std::byte{0xBF}}} == -1.5f);
    static_assert(be<float>{{std::byte{0xBF}, std::byte{0xC0}, std::byte{0}, std::byte{0}}} == -1.5f);
    const Data d = bytes_of({1, 2, 3, 4, 5, 6, 7, 0x88, 0x99});
    cursor c(d);
    be<std::uint64_t> big{};
    CHECK(c.read(big, "big") && big == 0x0102030405060788u && c.offset() == 8 && c.remaining() == 1);
    cursor again(d);
    std::uint64_t little = 0;
    CHECK(again.scalar(little, "little") && little == 0x8807060504030201u);
}

void counts() {
    context = "safe_count";
    constexpr std::uint64_t top = (std::numeric_limits<std::uint64_t>::max)();
    static_assert(ceil_div(std::uint64_t{0}, 8) == 0 && ceil_div(std::uint64_t{8}, 8) == 1 && ceil_div(std::uint64_t{9}, 8) == 2 && ceil_div(top, 1) == top);
    static_assert(ceil_div(std::uint64_t{1}, 0) == 0);
    // Too large stays too large, invalid stays invalid; nothing wraps around.
    static_assert((safe_count(top) + 1).above(top) && !(safe_count(top) + 0).above(top) && (safe_count(top) + 1).valid());
    static_assert((safe_count(std::uint64_t{1} << 32) * safe_count(std::uint64_t{1} << 32)).above(top));
    static_assert((safe_count(0xFFFFFFFFu) * safe_count(0xFFFFFFFFu)).value() == 0xFFFFFFFE00000001u);
    static_assert(!(safe_count(top) + 1).below(top) && !(safe_count(1) - 2).valid() && !(safe_count(1) - 2 + 5).valid() && (safe_count(5) - 5).value() == 0);
    static_assert(no_offset == 0xFFFFFFFFu && last_version == 0xFFFFFFFFu);
    static_assert((safe_count(5) + 3).value() == 8 && (safe_count(2) + 3).value() == 5 && !(safe_count(2) + 3).above(5) && (safe_count(5) - 3).value() == 2 && (safe_count(5) - 5).valid());
    static_assert((safe_count(6) * 7).value() == 42 && !(safe_count(top) * 1).above(top) && (safe_count(top) * 1).value() == top);
    static_assert(!safe_count(-1).valid() && !(safe_count(-1) * 0).valid() && !(0 * safe_count(-1)).valid());
    static_assert((safe_count(top) * 2 * 0).value() == 0 && !(safe_count(top) * 2 * 0).above(0));
    static_assert(!(5 - safe_count(top) * 2).valid() && !(safe_count(top) * 2 - 5).below(top) && (safe_count(top) * 2 - 5).valid());
    static_assert(!ceil_div(safe_count(8), 0).valid() && ceil_div(safe_count(9), 8).value() == 2 && ceil_div(safe_count(top) * 2, 2).above(top));
    static_assert(!ceil_div(safe_count(-1), 8).valid() && safe_count(7).below(8) && !safe_count(8).below(8) && !safe_count(8).above(8) && safe_count(9).above(8));
    static_assert(safe_count(le<std::uint16_t>{{std::byte{2}, std::byte{1}}}).value() == 0x0102);
}

void reads() {
    context = "cursor";
    const Data d = bytes_of({1, 2, 3, 4, 5, 6});
    // The first error stays, and nothing is read after it.
    {
        cursor c(d);
        std::uint32_t v = 7;
        std::uint8_t b = 9;
        CHECK(c.skip(3, "skip") && !c.scalar(v, "v") && v == 7);
        CHECK(!c.scalar(b, "b") && b == 9 && !c.ok() && c.offset() == 3);
        CHECK(!c.fail(errc::bad_value, "later") && c.err().code == errc::truncated && c.err().offset == 3 && c.err().field == "v");
        std::vector<std::uint8_t> list;
        std::string s = "same";
        CHECK(!c.array(list, 0, "x") && !c.scalars(list, 0, "x") && !c.within(1, 0, 2, "x") && !c.fits(0, 1, "x") && !c.cstring(s, "x") && !c.fixed(s, 0, "x") && !c.pstring(s, "x"));
        const Data hi = bytes_of({'h', 'i', 0, 'h', 'i', 0});
        cursor failed(hi);
        CHECK(!failed.fail(errc::bad_value, "f") && !failed.cstring(s, "x") && s == "same" && failed.offset() == 0);
        CHECK(!c.repeat(0, 1, "x", [] { return true; }) && !c.skip_array(0, 1, "x") && s == "same" && c.err().field == "v");
    }
    {
        cursor c(d);
        CHECK(c.skip(4, "skip") && !c.fail(errc::bad_value, "back", 4) && c.err().offset == 0 && c.err().code == errc::bad_value);
    }
    // Lists: 6 bytes hold 3 numbers of 2 bytes, not 4.
    {
        cursor c(d);
        std::vector<std::uint16_t> v;
        CHECK(c.scalars(v, 3, "v") && v == std::vector<std::uint16_t>{0x0201, 0x0403, 0x0605} && c.remaining() == 0);
        CHECK(c.scalars(v, 0, "v") && v.empty() && c.ok());
        cursor more(d);
        CHECK(!more.scalars(v, 4, "v") && more.err().code == errc::truncated && more.err().offset == 0);
        cursor records(d);
        std::vector<le<std::uint16_t>> r;
        CHECK(records.array(r, 3, "r") && r.size() == 3 && r[2] == 0x0605);
        cursor too_many(d);
        CHECK(!too_many.array(r, 4, "r") && too_many.err().code == errc::truncated && too_many.err().offset == 0);
    }
    const auto code = [&d](auto f) {
        cursor c(d);
        CHECK(!f(c));
        return c.err().code;
    };
    CHECK(code([](cursor& c) { return c.fits(-1, 1, "n"); }) == errc::bad_value);
    CHECK(code([](cursor& c) { return c.fits(1, 0, "n"); }) == errc::bad_value);
    CHECK(code([](cursor& c) { return c.fits(7, 1, "n"); }) == errc::truncated);
    CHECK(code([](cursor& c) { return c.fits(safe_count(0xFFFFFFFFFFFFFFFFu) * 2, 1, "n"); }) == errc::truncated);
    CHECK(code([](cursor& c) { return c.within(1, 2, 4, "n"); }) == errc::bad_value);
    CHECK(code([](cursor& c) { return c.within(-1, 0, 4, "n"); }) == errc::bad_value);
    CHECK(code([](cursor& c) { return c.within(5, 2, 4, "n"); }) == errc::limit_exceeded);
    CHECK(code([](cursor& c) { return c.skip_array(4, 2, "n"); }) == errc::truncated);
    {
        cursor c(d);
        CHECK(c.within(2, 2, 4, "n") && c.within(4, 2, 4, "n") && c.fits(6, 1, "n") && c.fits(0, 1, "n") && c.skip_array(3, 2, "n") && c.remaining() == 0);
    }
    // repeat() stops at the first element that fails.
    {
        cursor c(d);
        int calls = 0;
        std::uint8_t b = 0;
        CHECK(!c.repeat(6, 1, "n", [&] { return ++calls < 3 && c.scalar(b, "b"); }) && calls == 3 && b == 2);
        CHECK(c.repeat(4, 1, "n", [&] { return c.scalar(b, "b"); }) && b == 6);
    }
    // read() and read_prefix()
    const Data two = bytes_of({5, 6});
    const auto good = read<Pair>(two, {10});
    CHECK(good && good->a == 5 && good->b == 16 && (*good).a == 5 && !good.err().offset);
    CHECK_ERROR(read<Pair>(d), trailing_bytes, 2, "end");
    CHECK_ERROR(read<Pair>(bytes_of({5})), truncated, 1, "b");
    std::size_t used = 99;
    CHECK(read_prefix<Pair>(d, used) && used == 2);
    CHECK(!read_prefix<Pair>(bytes_of({5}), used) && used == 0);
}

void texts() {
    context = "text";
    // char[n]
    const auto fixed = [](std::size_t n) { return [n](cursor& c, std::string& s) { return c.fixed(s, n, "f"); }; };
    CHECK_TEXT(text(bytes_of({'a', 'b', 0, 'c'}), fixed(4)), "ab", 4);
    CHECK_TEXT(text(bytes_of({'a', 'b', 'c'}), fixed(3)), "abc", 3);
    CHECK_TEXT(text(bytes_of({'a'}), fixed(0)), "", 0);
    CHECK_FAILURE(text(bytes_of({'a', 'b', 0}), fixed(4)), truncated, 0);
    // Text up to a NUL. The cap counts the NUL.
    const auto strz = [](std::size_t cap) { return [cap](cursor& c, std::string& s) { return c.cstring(s, "f", cap); }; };
    CHECK_TEXT(text(bytes_of({'a', 'b', 0, 'c'}), strz(0)), "ab", 3);
    CHECK_TEXT(text(bytes_of({'a', 'b', 0, 'c'}), strz(3)), "ab", 3);
    CHECK_FAILURE(text(bytes_of({'a', 'b', 0, 'c'}), strz(2)), limit_exceeded, 0);
    CHECK_FAILURE(text(bytes_of({'a', 'b', 'c'}), strz(3)), limit_exceeded, 0);
    CHECK_FAILURE(text(bytes_of({'a', 'b', 'c'}), strz(4)), truncated, 0);
    CHECK_FAILURE(text(bytes_of({'a', 'b', 'c'}), strz(0)), truncated, 0);
    CHECK_FAILURE(text({}, strz(0)), truncated, 0);
    CHECK_TEXT(text(bytes_of({'a', 'b', 0}), [](cursor& c, std::string& s) { return c.cstring(s, "f"); }), "ab", 3);  // no cap
    // Text with a 16-bit length. A length that is not 0 and a 0 byte behind it: the high half of a longer length.
    const auto str16 = [](std::size_t cap) { return [cap](cursor& c, std::string& s) { return c.pstring(s, "f", cap); }; };
    CHECK_TEXT(text(bytes_of({3, 0, 'a', 'b', 'c', 'd'}), str16(0)), "abc", 5);
    CHECK_TEXT(text(bytes_of({0, 0, 'a'}), str16(0)), "", 2);
    CHECK_TEXT(text(bytes_of({0, 0, 0, 0}), str16(0)), "", 2);
    CHECK_TEXT(text(bytes_of({3, 0, 'a', 'b', 'c'}), str16(4)), "abc", 5);
    CHECK_FAILURE(text(bytes_of({3, 0, 'a', 'b', 'c'}), str16(3)), limit_exceeded, 0);
    CHECK_FAILURE(text(bytes_of({3, 0, 'a', 'b'}), str16(0)), truncated, 0);
    CHECK_FAILURE(text(bytes_of({3}), str16(0)), truncated, 0);
    CHECK_FAILURE(text(bytes_of({3, 0}), str16(0)), truncated, 0);
    CHECK_FAILURE(text(bytes_of({3, 0, 'a', 0, 'c'}), str16(0)), bad_value, 0);
    CHECK_FAILURE(text(bytes_of({1, 0, 0, 2}), str16(0)), truncated, 0);
    Data longer = bytes_of({1, 0, 0, 2, 1});  // 0x10102 bytes
    longer.resize(5 + 0x10102, std::byte{'x'});
    CHECK_TEXT(text(longer, str16(0)), std::string(0x10102, 'x'), 5 + 0x10102);
    longer.pop_back();
    CHECK_FAILURE(text(longer, str16(0)), truncated, 0);
    // An error behind other fields is reported at the start of the text.
    const auto behind = [](cursor& c, std::string& s) { return c.skip(1, "skip") && c.pstring(s, "f", 5); };
    CHECK_FAILURE(text(bytes_of({9, 5, 0, 'a', 'b', 'c', 'd', 'e'}), behind), limit_exceeded, 1);
    CHECK_FAILURE(text(bytes_of({9, 4, 0, 'a', 'b'}), behind), truncated, 1);
    CHECK_FAILURE(text(bytes_of({9, 4, 0, 'a', 0, 'c', 'd'}), behind), bad_value, 1);
    CHECK_FAILURE(text(bytes_of({9, 4, 0, 0, 1}), behind), truncated, 1);
    CHECK_FAILURE(text(bytes_of({9, 4}), behind), truncated, 1);
}

void trace() {
    context = "tracer";
    const Data d = bytes_of({1, 2, 0, 'a', 'b', 7, 8, 'c', 0, 'd', 0, 9});
    cursor c(d);
    Trace t;
    t.c = &c;
    c.trace(&t);
    std::uint8_t v = 0;
    std::string s;
    CHECK(c.scalar(v, "v") && c.pstring(s, "s") && c.repeat(2, 1, "list", [&] { return c.scalar(v, "item"); }) && c.cstring(s, "z") && c.fixed(s, 2, "f"));
    std::uint32_t wide = 0;
    CHECK(!c.scalar(wide, "none"));  // not reported
    const Trace::Read expected[] = {{"v", 0, 1, false}, {"s", 1, 4, false}, {"list", 5, 0, true}, {"item", 5, 1, false}, {"list", 6, 0, true},
                                    {"item", 6, 1, false}, {"z", 7, 2, false}, {"f", 9, 2, false}};
    CHECK(t.reads.size() == 8);
    for (std::size_t i = 0; i < t.reads.size() && i < 8; ++i) {
        const Trace::Read &got = t.reads[i], &want = expected[i];
        CHECK(got.name == want.name && got.at == want.at && got.size == want.size && got.element == want.element);
    }
}

}  // namespace

void test_core() {
    numbers();
    counts();
    reads();
    texts();
    trace();
}
