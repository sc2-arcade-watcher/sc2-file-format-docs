// SPDX-License-Identifier: MIT
// Bounds-checked reading of StarCraft II files: C++20, header-only, no dependencies, no exceptions, any host byte order.
//
//     auto map = sc2::format::read<sc2::format::T3HeightMap>(bytes);
//     if (!map) report(map.err().code, map.err().offset, map.err().field);
//
// Guarantees for any input: no read outside the span; no allocation for a count that the remaining bytes cannot hold; no wrap-around in a
// computed count; every failure is returned as an error with its code, file offset and field name.
#pragma once
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace sc2::format {

// bool is excluded: a file can hold byte values that a C++ bool cannot.
template <class T>
concept wire_scalar = (std::integral<T> && !std::same_as<std::remove_cv_t<T>, bool>) || std::same_as<T, float> || std::same_as<T, double> ||
                      std::is_enum_v<T>;

// A scalar as stored in a file: alignment 1, trivially copyable, independent of the host.
template <wire_scalar T, std::endian E>
struct wire {
    std::array<std::byte, sizeof(T)> raw;
    [[nodiscard]] constexpr T get() const noexcept {
        auto b = raw;
        if constexpr (E != std::endian::native) {
            for (std::size_t i = 0; i < sizeof(T) / 2; ++i) std::swap(b[i], b[sizeof(T) - 1 - i]);
        }
        return std::bit_cast<T>(b);
    }
    constexpr operator T() const noexcept { return get(); }
};
template <wire_scalar T> using le = wire<T, std::endian::little>;
template <wire_scalar T> using be = wire<T, std::endian::big>;

enum class errc : std::uint8_t {
    truncated,       // the data ends before the field does, or a count needs more bytes than are left
    bad_magic,
    bad_version,
    bad_value,       // a value or count outside the range that the format allows, or a count that cannot be computed
    limit_exceeded,  // a string longer than its buffer, or more data than a limit allows
    trailing_bytes,  // read() only: data after the end of the format
    not_found,       // sc2/source.hpp only: there is no file with this path
    read_failed,     // sc2/source.hpp only: the file is there but cannot be read
};

// offset: position of the field in the data (for a count: where its elements would start). field refers to a string literal.
struct error {
    errc code{};
    std::size_t offset = 0;
    std::string_view field{};
};

// A value or an error. Test it before using * or ->, as with std::optional.
template <class T>
class [[nodiscard]] result {
    std::optional<T> v_;
    error e_{};

public:
    result(T v) : v_(std::move(v)) {}
    result(error e) : e_(e) {}
    explicit operator bool() const noexcept { return v_.has_value(); }
    const T& operator*() const& noexcept { return *v_; }
    T&& operator*() && noexcept { return std::move(*v_); }
    const T* operator->() const noexcept { return &*v_; }
    const error& err() const noexcept { return e_; }
};

inline constexpr std::uint32_t no_offset = 0xFFFFFFFFu;     // field_info::offset: the position depends on the data
inline constexpr std::uint32_t last_version = 0xFFFFFFFFu;  // field_info::until: no upper bound

// One field of a record or one read of a parsed structure, in file order. It applies to version v when since <= v && v <= until.
// size: bytes in the file, 0 when it depends on the data. A field that is read and ignored has an empty name.
struct field_info {
    std::string_view name;
    std::uint32_t offset, size;
    std::string_view type;
    std::uint32_t since, until;
    std::string_view note;
};
template <class T> inline constexpr std::array<field_info, 0> fields{};

// a / b, rounded up; 0 when b is 0.
constexpr std::uint64_t ceil_div(std::uint64_t a, std::uint64_t b) noexcept { return b == 0 ? 0 : a / b + (a % b != 0 ? 1 : 0); }

// A count computed from file values. Results that do not fit 64 bits stay "too large" and negative values stay "invalid"; nothing wraps around.
class safe_count {
    enum class state : std::uint8_t { exact, too_large, invalid };
    std::uint64_t v_ = 0;
    state s_ = state::exact;

    static constexpr safe_count make(state s) noexcept {
        safe_count c(0u);
        c.s_ = s;
        return c;
    }
    static constexpr state worst(const safe_count& a, const safe_count& b) noexcept { return a.s_ > b.s_ ? a.s_ : b.s_; }
    constexpr bool exactly_zero() const noexcept { return s_ == state::exact && v_ == 0; }
    static constexpr std::uint64_t top = (std::numeric_limits<std::uint64_t>::max)();  // (max): a macro in <windows.h>

public:
    template <std::integral T>
    constexpr safe_count(T v) noexcept : v_(static_cast<std::uint64_t>(v)) {
        if constexpr (std::is_signed_v<T>) {
            if (v < 0) *this = make(state::invalid);
        }
    }
    template <std::integral T, std::endian E>
    constexpr safe_count(wire<T, E> v) noexcept : safe_count(v.get()) {}

    [[nodiscard]] constexpr bool valid() const noexcept { return s_ != state::invalid; }
    [[nodiscard]] constexpr bool above(std::uint64_t limit) const noexcept { return s_ == state::too_large || v_ > limit; }
    [[nodiscard]] constexpr bool below(std::uint64_t limit) const noexcept { return s_ == state::exact && v_ < limit; }
    [[nodiscard]] constexpr std::uint64_t value() const noexcept { return v_; }  // meaningful after a check with above()

    friend constexpr safe_count operator+(safe_count a, safe_count b) noexcept {
        if (worst(a, b) != state::exact) return make(worst(a, b));
        return a.v_ > top - b.v_ ? make(state::too_large) : safe_count(a.v_ + b.v_);
    }
    friend constexpr safe_count operator-(safe_count a, safe_count b) noexcept {
        if (worst(a, b) != state::exact) return make(b.s_ == state::exact ? a.s_ : state::invalid);
        return a.v_ < b.v_ ? make(state::invalid) : safe_count(a.v_ - b.v_);
    }
    friend constexpr safe_count operator*(safe_count a, safe_count b) noexcept {
        if ((a.exactly_zero() && b.valid()) || (b.exactly_zero() && a.valid())) return safe_count(0u);
        if (worst(a, b) != state::exact) return make(worst(a, b));
        return b.v_ != 0 && a.v_ > top / b.v_ ? make(state::too_large) : safe_count(a.v_ * b.v_);
    }
    friend constexpr safe_count ceil_div(safe_count a, safe_count b) noexcept {
        if (!a.valid() || b.s_ != state::exact || b.v_ == 0) return make(state::invalid);
        return a.s_ == state::too_large ? a : safe_count(format::ceil_div(a.v_, b.v_));
    }
};

// Optional observer of a cursor's reads, for tools that show a file field by field. Without one a cursor behaves as before.
struct tracer {
    virtual void field(std::string_view name, std::size_t offset, std::size_t size) noexcept = 0;
    virtual void element(std::string_view name) noexcept = 0;  // before each element that repeat() reads

protected:
    ~tracer() = default;
};

// Reads forward through the data. The first error is kept: after it, every call does nothing and returns false.
class cursor {
    std::span<const std::byte> d_;
    std::size_t p_ = 0;
    bool failed_ = false;
    error e_{};
    tracer* t_ = nullptr;

    void report(std::string_view f, std::size_t n) const noexcept {
        if (t_ != nullptr) t_->field(f, p_ - n, n);
    }

public:
    using tracer_type = tracer;
    void trace(tracer* t) noexcept { t_ = t; }

    explicit cursor(std::span<const std::byte> d) noexcept : d_(d) {}
    [[nodiscard]] std::size_t offset() const noexcept { return p_; }
    [[nodiscard]] std::size_t remaining() const noexcept { return d_.size() - p_; }
    [[nodiscard]] bool ok() const noexcept { return !failed_; }
    [[nodiscard]] const error& err() const noexcept { return e_; }

    // back: how far before the current position the bad field starts
    bool fail(errc c, std::string_view f, std::size_t back = 0) noexcept {
        if (!failed_) e_ = error{c, p_ - back, f};
        failed_ = true;
        return false;
    }
    bool bytes(std::size_t n, std::span<const std::byte>& out, std::string_view f) noexcept {
        if (failed_) return false;
        if (n > remaining()) return fail(errc::truncated, f);
        out = d_.subspan(p_, n);
        p_ += n;
        report(f, n);
        return true;
    }
    bool skip(std::size_t n, std::string_view f) noexcept {
        std::span<const std::byte> s;
        return bytes(n, s, f);
    }
    // Records and byte arrays: alignment 1 means that their bytes are the file's bytes.
    template <class T>
        requires(std::is_trivially_copyable_v<T> && alignof(T) == 1)
    bool read(T& out, std::string_view f) noexcept {
        std::span<const std::byte> s;
        if (!bytes(sizeof(T), s, f)) return false;
        std::memcpy(&out, s.data(), sizeof(T));
        return true;
    }
    template <wire_scalar T>
    bool scalar(T& out, std::string_view f) noexcept {
        le<T> v{};
        if (!read(v, f)) return false;
        out = v.get();
        return true;
    }

    // Is a count within the limits of the format?
    bool within(safe_count n, std::uint64_t least, std::uint64_t most, std::string_view f) noexcept {
        if (failed_) return false;
        if (!n.valid() || n.below(least)) return fail(errc::bad_value, f);
        return n.above(most) ? fail(errc::limit_exceeded, f) : true;
    }
    // Can n elements of at least `each` bytes still follow? Asked before anything is allocated or repeated.
    bool fits(safe_count n, std::size_t each, std::string_view f) noexcept {
        if (failed_) return false;
        if (!n.valid() || each == 0) return fail(errc::bad_value, f);
        return n.above(remaining() / each) ? fail(errc::truncated, f) : true;
    }
    template <class T>
        requires(std::is_trivially_copyable_v<T> && alignof(T) == 1)
    bool array(std::vector<T>& out, safe_count n, std::string_view f) {
        std::span<const std::byte> s;
        if (!fits(n, sizeof(T), f) || !bytes(static_cast<std::size_t>(n.value()) * sizeof(T), s, f)) return false;
        out.resize(s.size() / sizeof(T));
        if (!s.empty()) std::memcpy(out.data(), s.data(), s.size());
        return true;
    }
    template <wire_scalar T>
    bool scalars(std::vector<T>& out, safe_count n, std::string_view f) {
        if (!fits(n, sizeof(T), f)) return false;
        out.resize(static_cast<std::size_t>(n.value()));
        for (T& v : out) {
            if (!scalar(v, f)) return false;
        }
        return true;
    }
    bool skip_array(safe_count n, std::size_t each, std::string_view f) noexcept {
        return fits(n, each, f) && skip(static_cast<std::size_t>(n.value()) * each, f);
    }
    // Calls one() n times. The elements grow with the data that was really read, not with the count.
    template <class F>
    bool repeat(safe_count n, std::size_t least, std::string_view f, F one) {
        if (!fits(n, least, f)) return false;
        for (std::uint64_t i = 0; i < n.value(); ++i) {
            if (t_ != nullptr) t_->element(f);
            if (!one()) return false;
        }
        return true;
    }

    // char[n]: the text ends at the first NUL or after n characters.
    bool fixed(std::string& out, std::size_t n, std::string_view f) {
        std::span<const std::byte> s;
        if (!bytes(n, s, f)) return false;
        out.assign(reinterpret_cast<const char*>(s.data()), text_length(s));
        return true;
    }
    // Text up to a NUL. cap: size of the client's buffer including the NUL, 0 for none; the client rejects longer text.
    bool cstring(std::string& out, std::string_view f, std::size_t cap = 0) {
        if (failed_) return false;
        const bool capped = cap != 0 && cap <= remaining();
        const auto s = d_.subspan(p_, capped ? cap : remaining());
        const std::size_t n = text_length(s);
        if (n == s.size()) return fail(capped ? errc::limit_exceeded : errc::truncated, f);
        out.assign(reinterpret_cast<const char*>(s.data()), n);
        p_ += n + 1;
        report(f, n + 1);
        return true;
    }
    // Text with its length in front: u16 n. If n is not 0 and the next byte is 0, that byte is skipped and a second u16 follows:
    // the length is then n * 65536 + second. As in the client, a NUL inside the text is an error.
    bool pstring(std::string& out, std::string_view f, std::size_t cap = 0) {
        tracer* const t = std::exchange(t_, nullptr);
        const std::size_t start = p_;
        const bool done = pstring_parts(out, f, cap);
        t_ = t;
        if (done) report(f, p_ - start);
        return done;
    }

private:
    bool pstring_parts(std::string& out, std::string_view f, std::size_t cap) {
        const std::size_t start = p_;
        std::uint16_t first = 0, second = 0;
        if (!scalar(first, f)) return false;
        std::uint32_t n = first;
        if (n != 0 && remaining() != 0 && d_[p_] == std::byte{0}) {
            if (remaining() < 3) return fail(errc::truncated, f, p_ - start);
            if (!skip(1, f) || !scalar(second, f)) return false;
            n = n << 16 | second;
        }
        if (cap != 0 && n >= cap) return fail(errc::limit_exceeded, f, p_ - start);
        if (n > remaining()) return fail(errc::truncated, f, p_ - start);
        const auto s = d_.subspan(p_, n);
        if (text_length(s) != s.size()) return fail(errc::bad_value, f, p_ - start);
        p_ += n;
        out.assign(reinterpret_cast<const char*>(s.data()), s.size());
        return true;
    }

    static std::size_t text_length(std::span<const std::byte> s) noexcept {
        std::size_t n = 0;
        while (n < s.size() && s[n] != std::byte{0}) ++n;
        return n;
    }
};

// Every generated format T declares `struct params` (empty when the format needs nothing from outside) and has a parse() in this namespace.
// read: the data must end where the format ends. An error is reported for extra bytes.
template <class T>
result<T> read(std::span<const std::byte> data, const typename T::params& p = {}) {
    cursor c(data);
    T out{};
    if (!parse(c, out, p)) return c.err();
    if (c.remaining() != 0) {
        c.fail(errc::trailing_bytes, "end");
        return c.err();
    }
    return out;
}

// read_prefix: extra bytes are allowed, as in the client. consumed: bytes used by the format, 0 on failure.
template <class T>
result<T> read_prefix(std::span<const std::byte> data, std::size_t& consumed, const typename T::params& p = {}) {
    cursor c(data);
    T out{};
    consumed = 0;
    if (!parse(c, out, p)) return c.err();
    consumed = c.offset();
    return out;
}

}  // namespace sc2::format
