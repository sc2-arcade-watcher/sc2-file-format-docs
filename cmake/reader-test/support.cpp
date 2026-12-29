// SPDX-License-Identifier: MIT
// The parts of test.hpp that are not templates.
#include "test.hpp"

bool check(bool ok, const char* what, int line) {
    if (ok) return true;
    if (++failures <= 40) std::printf("  line %d [%s]: %s\n", line, context.c_str(), what);
    return false;
}

void put(Data& d, std::uint64_t v, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) d.push_back(static_cast<std::byte>((v >> (8 * i)) & 0xFFu));
}

void put(Data& d, std::string_view s) {
    for (const char ch : s) d.push_back(static_cast<std::byte>(ch));
}

Data patched(Data d, std::size_t at, std::uint64_t v, std::size_t n) {
    for (std::size_t i = 0; i < n && at + i < d.size(); ++i) d[at + i] = static_cast<std::byte>((v >> (8 * i)) & 0xFFu);
    return d;
}

void File::strz(std::string_view f, std::string_view s) {
    const std::string_view text = pick(f, s);
    step(Kind::bytes, f, text.size() + 1);
    put(data, text);
    put(data, 0, 1);
}

void File::str16(std::string_view f, std::string_view s) {
    step(Kind::bytes, f, s.size() + 2);
    put(data, s.size(), 2);
    put(data, s);
}

void File::fixed(std::string_view f, std::string_view s, std::size_t n) {
    step(Kind::bytes, f, n);
    const std::size_t end = data.size() + n;
    put(data, s);
    if (data.size() < end) put(data, 0, 1);
    while (data.size() < end) put(data, 'z', 1);
}

std::size_t File::at(std::string_view type, std::string_view f) const {
    for (const Step& s : steps) {
        if (s.name == f && records[s.record].type == type) return s.at;
    }
    check(false, "the test asks for a field that the file does not have", __LINE__);
    return 0;
}

File::Saved File::enter(std::string_view type) {
    const Saved s{record_, listed_};
    records.push_back({type, data.size()});
    record_ = records.size() - 1;
    listed_ = false;
    return s;
}

void File::step(Kind k, std::string_view f, std::size_t need) {
    steps.push_back({inner_ ? Kind::inner : k, f, data.size(), need, record_, listed_});
}

std::uint64_t File::number(std::string_view f, std::uint64_t v, std::size_t n) {
    if (changed(f)) v = static_cast<std::uint64_t>(change_.value);
    step(Kind::bytes, f, n);
    put(data, v, n);
    return v;
}

bool same_text(std::span<const std::byte> s, std::string_view text) {
    if (s.size() != text.size()) return false;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] != static_cast<std::byte>(text[i])) return false;
    }
    return true;
}

void print_error(bool ok, const sc2::format::error& got, const sc2::format::error& expected, int line) {
    if (++failures > 40) return;
    const auto print = [](const sc2::format::error& e) {
        std::printf("code %d at %zu in '%.*s'", static_cast<int>(e.code), e.offset, static_cast<int>(e.field.size()), e.field.data());
    };
    std::printf("  line %d [%s]: ", line, context.c_str());
    if (ok) {
        std::printf("no error");
    } else {
        print(got);
    }
    std::printf("; expected ");
    print(expected);
    std::printf("\n");
}
