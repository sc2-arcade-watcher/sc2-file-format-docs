// SPDX-License-Identifier: MIT
// Unpacks the "ZpmC" container of .s2gs files: inflate (RFC 1951) with the zlib wrapper (RFC 1950), no dependencies. Optional: the
// readers take unpacked bytes, so zlib can do the same. Skip the 16-byte header (ZpmCHeader) then.
//
//     auto raw = sc2::bsn::unpack(file);
//     if (raw) auto game = sc2::bsn::read_s2gs(*raw);
#pragma once
#include "decode.hpp"

namespace sc2::bsn {
namespace detail {

class inflater {
    std::span<const std::byte> in_;
    std::size_t p_ = 0;
    std::uint64_t hold_ = 0;
    unsigned bits_ = 0;
    std::vector<std::byte>& out_;
    std::size_t limit_;

    struct code {  // canonical Huffman code: how many codes per length, then the symbols in code order
        std::array<std::uint16_t, 16> count{};
        std::array<std::uint16_t, 288> symbol{};
    };

    bool need(unsigned n) noexcept {
        while (bits_ < n) {
            if (p_ == in_.size()) return false;
            hold_ |= std::uint64_t{std::to_integer<std::uint8_t>(in_[p_++])} << bits_;
            bits_ += 8;
        }
        return true;
    }
    bool take(unsigned n, unsigned& v) noexcept {
        if (!need(n)) return false;
        v = static_cast<unsigned>(hold_ & ((std::uint64_t{1} << n) - 1));
        hold_ >>= n;
        bits_ -= n;
        return true;
    }
    // Over-subscribed codes are rejected; incomplete ones only when a missing code is used, except the single-code distance tree.
    static bool build(code& c, std::span<const std::uint8_t> length) noexcept {
        c.count.fill(0);
        for (auto l : length) ++c.count[l];
        int left = 1;
        for (std::size_t l = 1; l < 16; ++l) {
            left = left * 2 - c.count[l];
            if (left < 0) return false;
        }
        std::array<std::uint16_t, 16> at{};
        for (std::size_t l = 1; l < 15; ++l) at[l + 1] = static_cast<std::uint16_t>(at[l] + c.count[l]);
        for (std::size_t s = 0; s < length.size(); ++s) {
            if (length[s] != 0) c.symbol[at[length[s]]++] = static_cast<std::uint16_t>(s);
        }
        c.count[0] = 0;
        return true;
    }
    bool decode(const code& c, unsigned& symbol) noexcept {
        int value = 0, first = 0, index = 0;
        for (std::size_t l = 1; l < 16; ++l) {
            unsigned bit = 0;
            if (!take(1, bit)) return false;
            value |= static_cast<int>(bit);
            const int n = c.count[l];
            if (value - n < first) {
                symbol = c.symbol[static_cast<std::size_t>(index + (value - first))];
                return true;
            }
            index += n;
            first = (first + n) << 1;
            value <<= 1;
        }
        return false;
    }
    bool stored() {
        hold_ >>= bits_ % 8;
        bits_ -= bits_ % 8;
        unsigned n = 0, check = 0;
        if (!take(16, n) || !take(16, check) || n != (check ^ 0xFFFFu) || n > limit_ - out_.size()) return false;
        for (; n != 0 && bits_ != 0; --n) {
            unsigned b = 0;
            if (!take(8, b)) return false;
            out_.push_back(static_cast<std::byte>(b));
        }
        if (n > in_.size() - p_) return false;
        const auto s = in_.subspan(p_, n);
        out_.insert(out_.end(), s.begin(), s.end());
        p_ += n;
        return true;
    }
    bool compressed(const code& lit, const code& dist) {
        static constexpr std::array<std::uint16_t, 29> len_base{3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
        static constexpr std::array<std::uint8_t, 29> len_bits{0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
        static constexpr std::array<std::uint16_t, 30> dist_base{1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
        static constexpr std::array<std::uint8_t, 30> dist_bits{0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
        for (;;) {
            unsigned s = 0;
            if (!decode(lit, s)) return false;
            if (s < 256) {
                if (out_.size() == limit_) return false;
                out_.push_back(static_cast<std::byte>(s));
                continue;
            }
            if (s == 256) return true;
            s -= 257;
            unsigned extra = 0, d = 0;
            if (s >= len_base.size() || !take(len_bits[s], extra)) return false;
            const std::size_t n = len_base[s] + extra;
            if (!decode(dist, d) || d >= dist_base.size() || !take(dist_bits[d], extra)) return false;
            const std::size_t back = dist_base[d] + extra;
            if (back > out_.size() || n > limit_ - out_.size()) return false;
            for (std::size_t i = 0; i < n; ++i) out_.push_back(std::byte{out_[out_.size() - back]});
        }
    }
    bool dynamic(code& lit, code& dist) noexcept {
        static constexpr std::array<std::uint8_t, 19> order{16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
        unsigned nlit = 0, ndist = 0, ncode = 0;
        if (!take(5, nlit) || !take(5, ndist) || !take(4, ncode)) return false;
        nlit += 257, ndist += 1, ncode += 4;
        if (nlit > 286 || ndist > 30) return false;
        std::array<std::uint8_t, 320> length{};
        for (unsigned i = 0; i < ncode; ++i) {
            unsigned v = 0;
            if (!take(3, v)) return false;
            length[order[i]] = static_cast<std::uint8_t>(v);
        }
        code lengths;
        if (!build(lengths, std::span(length).first(19))) return false;
        length.fill(0);
        for (unsigned i = 0; i < nlit + ndist;) {
            unsigned s = 0, extra = 0;
            if (!decode(lengths, s)) return false;
            if (s < 16) {
                length[i++] = static_cast<std::uint8_t>(s);
                continue;
            }
            if (s == 16 && i == 0) return false;
            const std::uint8_t v = s == 16 ? length[i - 1] : std::uint8_t{0};
            if (!take(s == 16 ? 2 : s == 17 ? 3 : 7, extra)) return false;
            extra += s == 18 ? 11 : 3;
            if (extra > nlit + ndist - i) return false;
            for (; extra != 0; --extra) length[i++] = v;
        }
        return length[256] != 0 && build(lit, std::span(length).first(nlit)) && build(dist, std::span(length).subspan(nlit, ndist));
    }
    static void fixed(code& lit, code& dist) noexcept {
        std::array<std::uint8_t, 288> length{};
        for (std::size_t i = 0; i < 288; ++i) length[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
        build(lit, length);
        length.fill(5);
        build(dist, std::span(length).first(30));
    }

public:
    inflater(std::span<const std::byte> in, std::vector<std::byte>& out, std::size_t limit) : in_(in), out_(out), limit_(limit) {}
    [[nodiscard]] std::size_t used() const noexcept { return p_; }
    bool run() {
        for (;;) {
            unsigned last = 0, type = 0;
            if (!take(1, last) || !take(2, type)) return false;
            code lit, dist;
            if (type == 0) {
                if (!stored()) return false;
            } else {
                if (type == 1) fixed(lit, dist);
                else if (type != 2 || !dynamic(lit, dist)) return false;
                if (!compressed(lit, dist)) return false;
            }
            if (last != 0) break;
        }
        p_ -= bits_ / 8;  // whole bytes that were read ahead
        hold_ = 0, bits_ = 0;
        return true;
    }
};

}  // namespace detail

// Decompresses a zlib stream that must fill exactly `size` bytes and end the data. The memory grows with the output, not with `size`.
inline result<std::vector<std::byte>> inflate_zlib(std::span<const std::byte> data, std::size_t size, std::string_view field = "zlib") {
    const auto u8 = [&](std::size_t i) { return std::to_integer<std::uint32_t>(data[i]); };
    if (data.size() < 6) return error{errc::truncated, 0, field};
    if ((u8(0) & 15) != 8 || (u8(0) * 256 + u8(1)) % 31 != 0 || (u8(1) & 0x20) != 0) return error{errc::bad_magic, 0, field};
    std::vector<std::byte> out;
    const auto body = data.subspan(2, data.size() - 6);
    out.reserve((std::min)(size, body.size() * 4));
    detail::inflater z(body, out, size);
    if (!z.run() || out.size() != size) return error{errc::bad_value, 2 + z.used(), field};
    if (z.used() != body.size()) return error{errc::trailing_bytes, 2 + z.used(), field};
    std::uint32_t a = 1, b = 0;
    for (std::size_t i = 0; i < out.size();) {
        for (const std::size_t end = (std::min)(out.size(), i + 5552); i < end; ++i) b += a += std::to_integer<std::uint32_t>(out[i]);
        a %= 65521, b %= 65521;
    }
    const std::size_t t = data.size() - 4;
    if ((b << 16 | a) != (u8(t) << 24 | u8(t + 1) << 16 | u8(t + 2) << 8 | u8(t + 3))) return error{errc::bad_value, t, "adler32"};
    return out;
}

struct ZpmCHeader {  // 16 bytes
    std::array<char, 4> magic;                    // "ZpmC"
    format::le<std::uint32_t> version;            // must be 0
    format::le<std::uint64_t> uncompressed_size;  // must not be 0
};
static_assert(sizeof(ZpmCHeader) == 16 && alignof(ZpmCHeader) == 1);

// max_size: the file states its own size, so the caller sets a limit.
inline result<std::vector<std::byte>> unpack(std::span<const std::byte> data, std::size_t max_size = std::size_t{16} << 20) {
    cursor c(data);
    ZpmCHeader h{};
    if (!c.read(h, "ZpmC")) return c.err();
    if (!is_compressed(data)) return error{errc::bad_magic, 0, "magic"};
    if (h.version != 0u) return error{errc::bad_version, 4, "version"};
    if (h.uncompressed_size == 0u) return error{errc::bad_value, 8, "uncompressed_size"};
    if (h.uncompressed_size > max_size) return error{errc::limit_exceeded, 8, "uncompressed_size"};
    auto out = inflate_zlib(data.subspan(sizeof h), static_cast<std::size_t>(h.uncompressed_size.get()));
    if (!out) return error{out.err().code, out.err().offset + sizeof h, out.err().field};
    return out;
}

}  // namespace sc2::bsn
