// SPDX-License-Identifier: MIT
// Decoder of the self-describing ("versioned") BSN encoding, used by the Battle.net files .s2gs, .s2mh, .s2mi and .s2qh.
// Written by hand; types.hpp holds the generated structs and, for each of them, a description (`schema<T>`) that this decoder follows.
//
// What it does with input that does not match the schema:
//   unknown field or choice variant   skipped and listed in `unknown`
//   field that the file does not hold  its `field<T>` is absent
//   value outside the client's limits  an error, as in the client; options::client_limits = false keeps it if the C++ type can hold it
//   deviation whose treatment by the client is not known (a flag byte above 1, a fixed-size block of another size)
//                                      listed in `irregular`, not rejected
//   more decoded data than options::max_memory   an error
// Errors are those of sc2/format/core.hpp: code, offset, field name.
#pragma once
#include "../format/core.hpp"

#include <algorithm>
#include <variant>

namespace sc2::bsn {

using format::cursor;
using format::errc;
using format::error;
using format::result;

// ---- values
struct null {  // a choice variant that carries no value
    friend bool operator==(null, null) = default;
};
struct fourcc {
    std::array<char, 4> text{};
    [[nodiscard]] std::string str() const { return {text.data(), text.size()}; }  // short codes have NULs in front
    friend bool operator==(const fourcc&, const fourcc&) = default;
};
struct bit_array {
    std::uint32_t size = 0;  // in bits
    std::vector<std::byte> bytes;
    [[nodiscard]] bool test(std::size_t i) const noexcept {  // least significant bit first
        return i < size && i / 8 < bytes.size() && (std::to_integer<unsigned>(bytes[i / 8]) >> (i % 8) & 1u) != 0;
    }
};

// Values for which "empty" would look like real data: numbers, enums, four-character codes, handles.
template <class T> inline constexpr bool plain_value = std::is_arithmetic_v<T> || std::is_enum_v<T> || std::is_same_v<T, fourcc>;
template <std::size_t N> inline constexpr bool plain_value<std::array<std::byte, N>> = true;

enum class presence : std::uint8_t {
    absent,    // the file does not hold the field. The client then uses a default that the schema does not state
    none,      // the file holds the field and says that it has no value
    unusable,  // the file holds something that does not fit the type; see `irregular`
    set,
};

// One member of a record. `if (f)` asks for a value.
//   records, choices, lists, text   *f and f->x; without a value they give an empty object, so a chain of -> is always valid
//   plain values                    f.value_or(x), f.get() (a pointer, null without a value), f == x. There is no *f: an absent
//                                   number cannot be taken for 0 by accident
template <class T>
class field {
    T v_{};
    presence s_ = presence::absent;
    friend class decoder;

public:
    using value_type = T;
    [[nodiscard]] presence state() const noexcept { return s_; }
    [[nodiscard]] bool absent() const noexcept { return s_ == presence::absent; }
    explicit operator bool() const noexcept { return s_ == presence::set; }
    [[nodiscard]] const T* get() const noexcept { return s_ == presence::set ? &v_ : nullptr; }
    const T& operator*() const noexcept
        requires(!plain_value<T>)
    {
        return v_;
    }
    const T* operator->() const noexcept
        requires(!plain_value<T>)
    {
        return &v_;
    }
    [[nodiscard]] T value_or(T other) const noexcept
        requires(plain_value<T>)
    {
        return s_ == presence::set ? v_ : other;
    }
    friend bool operator==(const field& a, const T& b) noexcept
        requires(plain_value<T>)
    {
        return a.s_ == presence::set && a.v_ == b;
    }
};

// Where the data was not as described. Only the first few are kept, all are counted.
struct remark {
    std::string_view in;  // unknown: the type that holds it; irregular: the field
    std::int64_t tag = 0;  // unknown: the tag of the field or variant
    std::size_t offset = 0, size = 0;
};
struct remarks {
    static constexpr std::size_t kept = 64;
    std::size_t count = 0;
    std::vector<remark> first;
    void add(const remark& r) {
        ++count;
        if (first.size() < kept) first.push_back(r);
    }
};

struct options {
    bool client_limits = true;                     // the limits of the client build that the schema was taken from
    std::size_t max_memory = std::size_t{64} << 20;  // bytes of decoded values
};

// ---- descriptions: what a schema says about a value besides its C++ type
template <class T, auto Lo, auto Hi> struct integer { using type = T; };  // also enums
struct boolean { using type = bool; };
struct four { using type = fourcc; };
struct real32 { using type = float; };
struct real64 { using type = double; };
struct nothing { using type = null; };
template <std::uint64_t Lo, std::uint64_t Hi> struct text { using type = std::string; };  // limits count code points
template <std::size_t N> struct block { using type = std::array<std::byte, N>; };
template <std::uint64_t Lo, std::uint64_t Hi> struct bits { using type = bit_array; };
template <class S> struct optional { using type = std::optional<typename S::type>; };  // as a member: field<typename S::type>
template <std::uint64_t Lo, std::uint64_t Hi, class S> struct array { using type = std::vector<typename S::type>; };
template <class T> struct record { using type = T; };
template <class T, std::int64_t Lo, std::int64_t Hi> struct choice { using type = T; };

template <std::int64_t Tag, auto Member, class Shape> struct member {
    static constexpr std::int64_t tag = Tag;
    static constexpr auto pointer = Member;
    using shape = Shape;
};
template <std::int64_t Tag, class Shape> struct variant {
    static constexpr std::int64_t tag = Tag;
    using shape = Shape;
};
template <class... F> struct list {
    static constexpr std::size_t size = sizeof...(F);
};
template <class T> struct schema;  // generated. Structs, choices: name, members (a list), names. Enums: name, values

// Name of an enum value in the schema; empty when it has none.
template <class E>
    requires std::is_enum_v<E>
[[nodiscard]] constexpr std::string_view enum_name(E e) noexcept {
    for (const auto& [value, name] : schema<E>::values) {
        if (value == static_cast<std::int64_t>(e)) return name;
    }
    return {};
}

// Fewest bytes of a value. 0 only for null.
template <class S> inline constexpr std::size_t least = 2;
template <> inline constexpr std::size_t least<nothing> = 0;
template <> inline constexpr std::size_t least<four> = 5;
template <> inline constexpr std::size_t least<real32> = 5;
template <> inline constexpr std::size_t least<real64> = 9;

[[nodiscard]] inline bool is_compressed(std::span<const std::byte> d) noexcept {  // starts with "ZpmC"; see inflate.hpp
    return d.size() >= 4 && d[0] == std::byte{'Z'} && d[1] == std::byte{'p'} && d[2] == std::byte{'m'} && d[3] == std::byte{'C'};
}

class decoder {
    cursor& c_;
    remarks& unknown_;
    remarks& irregular_;
    std::size_t memory_;
    bool limits_;
    static constexpr int max_depth = 64;  // of unknown values; known ones end because no type of the schema contains itself

    struct vint {
        std::uint64_t magnitude = 0;
        bool negative = false;
    };
    bool read(vint& v, std::string_view f) {
        std::span<const std::byte> s;
        const std::size_t start = c_.offset();
        if (!c_.bytes(1, s, f)) return false;
        auto b = std::to_integer<std::uint8_t>(s[0]);
        v.negative = (b & 1) != 0;
        v.magnitude = b >> 1 & 0x3F;
        for (unsigned shift = 6; (b & 0x80) != 0; shift += 7) {
            if (!c_.bytes(1, s, f)) return false;
            b = std::to_integer<std::uint8_t>(s[0]);
            const std::uint64_t part = b & 0x7F;
            if (shift > 62 || (shift == 62 && part > 3)) return c_.fail(errc::bad_value, f, c_.offset() - start);
            v.magnitude |= part << shift;
        }
        return true;
    }
    bool tag(std::int64_t& out, std::string_view f) {
        vint v;
        const std::size_t start = c_.offset();
        if (!read(v, f)) return false;
        if (v.magnitude > (std::uint64_t{1} << 63) - (v.negative ? 0 : 1)) return c_.fail(errc::bad_value, f, c_.offset() - start);
        out = static_cast<std::int64_t>(v.negative ? 0 - v.magnitude : v.magnitude);
        return true;
    }
    bool count(std::uint64_t& n, std::string_view f) {  // counts and lengths have no sign bit
        vint v;
        const std::size_t start = c_.offset();
        if (!read(v, f)) return false;
        if (v.negative) return c_.fail(errc::bad_value, f, c_.offset() - start);
        n = v.magnitude;
        return true;
    }
    bool kind(std::uint8_t want, std::string_view f) {
        std::uint8_t t = 0;
        if (!c_.scalar(t, f)) return false;
        return t == want || c_.fail(errc::bad_value, f, 1);
    }
    // 0 or 1. The client's treatment of other bytes is not known: they count as 1 and are reported.
    bool flag(bool& out, std::string_view f) {
        std::uint8_t b = 0;
        if (!c_.scalar(b, f)) return false;
        out = b != 0;
        if (b > 1) irregular_.add({f, 0, c_.offset() - 1, 1});
        return true;
    }
    bool within(std::uint64_t n, std::uint64_t lo, std::uint64_t hi, std::string_view f) { return !limits_ || c_.within(n, lo, hi, f); }
    // Taken before the memory is, so a file that asks for too much is refused at once.
    bool charge(std::uint64_t n, std::size_t each) {
        if (n > memory_ / each) return c_.fail(errc::limit_exceeded, "options.max_memory");
        memory_ -= static_cast<std::size_t>(n) * each;
        return true;
    }

    // A value of a type that is not known. A null in it has no bytes and cannot be seen, so skipping such a value can fail.
    bool skip(int depth) {
        static constexpr std::string_view f = "(unknown value)";
        std::uint8_t t = 0;
        std::uint64_t n = 0;
        vint v;
        if (depth > max_depth) return c_.fail(errc::limit_exceeded, f);
        if (!c_.scalar(t, f)) return false;
        switch (t) {
        case 0: return count(n, f) && c_.repeat(n, 1, f, [&] { return skip(depth + 1); });
        case 1: return count(n, f) && c_.skip_array(format::ceil_div(n, 8), 1, f);
        case 2: return count(n, f) && c_.skip_array(n, 1, f);
        case 3: return read(v, f) && skip(depth + 1);
        case 4: return c_.scalar(t, f) && (t == 0 || skip(depth + 1));
        case 5: return count(n, f) && c_.repeat(n, 2, f, [&] { return read(v, f) && skip(depth + 1); });
        case 6: return c_.skip(1, f);
        case 7: return c_.skip(4, f);
        case 8: return c_.skip(8, f);
        case 9: return read(v, f);
        default: return c_.fail(errc::bad_value, f, 1);
        }
    }
    bool skip_unknown(std::string_view in, std::int64_t t) {
        const std::size_t start = c_.offset();
        if (!skip(0)) return false;
        unknown_.add({in, t, start, c_.offset() - start});
        return true;
    }

    template <class T, class S>
    bool put(S, field<T>& out, std::string_view f) {
        out.s_ = presence::set;
        return get(S{}, out.v_, f);
    }
    template <class T, class S>
    bool put(optional<S>, field<T>& out, std::string_view f) {
        bool present = false;
        if (!kind(4, f) || !flag(present, f)) return false;
        if (present) return put(S{}, out, f);
        out.s_ = presence::none;
        return true;
    }
    template <std::size_t N>
    bool put(block<N>, field<std::array<std::byte, N>>& out, std::string_view f) {
        bool fits = false;
        if (!bytes(out.v_, fits, f)) return false;
        out.s_ = fits ? presence::set : presence::unusable;
        return true;
    }
    template <std::size_t N>
    bool bytes(std::array<std::byte, N>& out, bool& fits, std::string_view f) {
        std::uint64_t n = 0;
        if (!kind(2, f) || !count(n, f)) return false;
        fits = n == N;
        if (fits) return c_.read(out, f);
        const std::size_t start = c_.offset();
        if (!c_.skip_array(n, 1, f)) return false;
        irregular_.add({f, 0, start, c_.offset() - start});
        return true;
    }

    template <class T, class... F, std::size_t... I>
    bool find(T& o, std::int64_t t, list<F...>, std::index_sequence<I...>) {
        bool found = false, good = true;
        (void)((F::tag == t ? (found = true, good = put(typename F::shape{}, o.*F::pointer, schema<T>::names[I]), true) : false) || ...);
        return found ? good : skip_unknown(schema<T>::name, t);
    }
    template <class T, class... V, std::size_t... I>
    bool pick(T& o, list<V...>, std::index_sequence<I...>) {
        bool found = false, good = true;
        (void)((V::tag == o.tag ? (found = true, good = get(typename V::shape{}, o.value.template emplace<I + 1>(), schema<T>::names[I]), true) : false) || ...);
        return found ? good : skip_unknown(schema<T>::name, o.tag);
    }

    template <class T, auto Lo, auto Hi>
    bool get(integer<T, Lo, Hi>, T& out, std::string_view f) {
        const std::size_t start = c_.offset();
        vint v;
        if (!kind(9, f) || !read(v, f)) return false;
        using U = std::remove_const_t<decltype(Lo)>;
        // The largest magnitude that the type can hold on this side of 0.
        std::uint64_t most = static_cast<std::uint64_t>((std::numeric_limits<U>::max)());
        if (v.negative) most = std::is_signed_v<U> ? most + 1 : 0;
        if (v.magnitude > most) return c_.fail(errc::bad_value, f, c_.offset() - start);
        const U n = static_cast<U>(v.negative ? 0 - v.magnitude : v.magnitude);
        if (limits_ && (n < Lo || n > Hi)) return c_.fail(errc::bad_value, f, c_.offset() - start);
        out = static_cast<T>(n);
        return true;
    }
    bool get(boolean, bool& out, std::string_view f) { return kind(6, f) && flag(out, f); }
    bool get(four, fourcc& out, std::string_view f) { return kind(7, f) && c_.read(out.text, f); }
    bool get(real32, float& out, std::string_view f) {
        format::be<float> v{};
        if (!kind(7, f) || !c_.read(v, f)) return false;
        out = v.get();
        return true;
    }
    bool get(real64, double& out, std::string_view f) {
        format::be<double> v{};
        if (!kind(8, f) || !c_.read(v, f)) return false;
        out = v.get();
        return true;
    }
    bool get(nothing, null&, std::string_view) { return c_.ok(); }
    template <std::uint64_t Lo, std::uint64_t Hi>
    bool get(text<Lo, Hi>, std::string& out, std::string_view f) {
        std::uint64_t n = 0;
        std::span<const std::byte> s;
        if (!kind(2, f) || !count(n, f) || !c_.fits(n, 1, f) || !charge(n, 1) || !c_.bytes(static_cast<std::size_t>(n), s, f)) return false;
        std::uint64_t points = 0;
        for (auto b : s) points += (std::to_integer<unsigned>(b) & 0xC0) != 0x80 ? 1u : 0u;
        if (!within(points, Lo, Hi, f)) return false;
        out.assign(reinterpret_cast<const char*>(s.data()), s.size());
        return true;
    }
    template <std::size_t N>
    bool get(block<N>, std::array<std::byte, N>& out, std::string_view f) {  // an element of a list: zeros when it does not fit
        bool fits = false;
        return bytes(out, fits, f);
    }
    template <std::uint64_t Lo, std::uint64_t Hi>
    bool get(bits<Lo, Hi>, bit_array& out, std::string_view f) {
        std::uint64_t n = 0;
        if (!kind(1, f) || !count(n, f) || !within(n, Lo, Hi, f)) return false;
        if (n > 0xFFFFFFFFu) return c_.fail(errc::limit_exceeded, f);
        out.size = static_cast<std::uint32_t>(n);
        const std::uint64_t size = format::ceil_div(n, 8);
        return c_.fits(size, 1, f) && charge(size, 1) && c_.array(out.bytes, size, f);
    }
    template <class S>
    bool get(optional<S>, std::optional<typename S::type>& out, std::string_view f) {
        bool present = false;
        if (!kind(4, f) || !flag(present, f)) return false;
        return !present || get(S{}, out.emplace(), f);
    }
    template <std::uint64_t Lo, std::uint64_t Hi, class S>
    bool get(array<Lo, Hi, S>, std::vector<typename S::type>& out, std::string_view f) {
        static_assert(least<S> > 0, "a list of values without bytes could repeat without end");
        std::uint64_t n = 0;
        if (!kind(0, f) || !count(n, f) || !within(n, Lo, Hi, f) || !c_.fits(n, least<S>, f) || !charge(n, sizeof(typename S::type))) return false;
        out.reserve(static_cast<std::size_t>(n));
        return c_.repeat(n, least<S>, f, [&] { return get(S{}, out.emplace_back(), f); });
    }
    template <class T>
    bool get(record<T>, T& out, std::string_view f) {
        using members = typename schema<T>::members;
        std::uint64_t n = 0;
        if (!kind(5, f) || !count(n, f) || !c_.fits(n, 1, f)) return false;
        std::int64_t last = 0;
        for (std::uint64_t i = 0; i < n; ++i) {
            std::int64_t t = 0;
            const std::size_t start = c_.offset();
            if (!tag(t, f)) return false;
            if (i != 0 && t <= last) return c_.fail(errc::bad_value, f, c_.offset() - start);  // tags must rise, as in the client
            last = t;
            if (!find(out, t, members{}, std::make_index_sequence<members::size>{})) return false;
        }
        return true;
    }
    template <class T, std::int64_t Lo, std::int64_t Hi>
    bool get(choice<T, Lo, Hi>, T& out, std::string_view f) {
        using members = typename schema<T>::members;
        const std::size_t start = c_.offset();
        if (!kind(3, f) || !tag(out.tag, f)) return false;
        if (limits_ && (out.tag < Lo || out.tag > Hi)) return c_.fail(errc::bad_value, f, c_.offset() - start);
        return pick(out, members{}, std::make_index_sequence<members::size>{});
    }

public:
    decoder(cursor& c, const options& o, remarks& unknown, remarks& irregular) noexcept
        : c_(c), unknown_(unknown), irregular_(irregular), memory_(o.max_memory), limits_(o.client_limits) {}

    template <class T> bool root(T& out, std::string_view f) { return get(record<T>{}, out, f); }
    // One more root of a type that repeats until the data ends. The list grows by doubling, so an element counts twice.
    template <class T> bool next_root(std::vector<T>& out, std::string_view f) {
        return charge(2, sizeof(T)) && root(out.emplace_back(), f);
    }
};

}  // namespace sc2::bsn
