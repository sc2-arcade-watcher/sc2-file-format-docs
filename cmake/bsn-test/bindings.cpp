// SPDX-License-Identifier: MIT
// Is every tag bound to the member that has the name the schema gives it? A decoder with two swapped members of one type still reads every
// file, so other tests can miss it. The name of a member comes from the compiler, the name of the field from the description.
#include <sc2/bsn/s2gs.hpp>
#include <sc2/bsn/s2mh.hpp>
#include <sc2/bsn/s2mi.hpp>
#include <sc2/bsn/s2qh.hpp>

#include <cstdio>

#if !defined(__GNUC__)  // GCC and Clang
int main() { std::puts("skipped: this compiler does not spell out pointers to members"); }
#else
namespace {

using namespace sc2::bsn;

int checked = 0, wrong = 0;

template <auto Pointer>
constexpr std::string_view signature() {
    return __PRETTY_FUNCTION__;  // https://gcc.gnu.org/onlinedocs/gcc/Function-Names.html
}
bool in_name(char c) { return c == '_' || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

// "... [auto Pointer = &sc2::bsn::S2Map::Handle::id]" -> "id"
std::string_view member_name(std::string_view s) {
    s.remove_prefix((std::min)(s.find("Pointer = "), s.size()));
    s = s.substr(0, s.find_first_of(";]"));
    while (!s.empty() && !in_name(s.back())) s.remove_suffix(1);
    std::size_t at = s.size();
    while (at != 0 && in_name(s[at - 1])) --at;
    return s.substr(at);
}
std::string plain(std::string_view s) {  // m_playerList and player_list -> playerlist
    if (s.starts_with("m_")) s.remove_prefix(2);
    std::string out;
    for (const char c : s) {
        if (c != '_') out += c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    }
    return out;
}
void compare(std::string_view type, std::string_view member, std::string_view field) {
    ++checked;
    if (!member.empty() && plain(member) == plain(field)) return;
    ++wrong;
    std::printf("FAIL: %.*s: field %.*s is bound to member %.*s\n", static_cast<int>(type.size()), type.data(), static_cast<int>(field.size()), field.data(),
                static_cast<int>(member.size()), member.data());
}

template <class T> bool visited = false;
template <class S> struct walk {
    static void go() {}
};
template <class S> struct walk<optional<S>> : walk<S> {};
template <std::uint64_t Lo, std::uint64_t Hi, class S> struct walk<array<Lo, Hi, S>> : walk<S> {};
template <class T> struct walk<record<T>> {
    template <class... F, std::size_t... I>
    static void all(list<F...>, std::index_sequence<I...>) {
        ((compare(schema<T>::name, member_name(signature<F::pointer>()), schema<T>::names[I]), walk<typename F::shape>::go()), ...);
    }
    static void go() {
        using members = typename schema<T>::members;
        if (!std::exchange(visited<T>, true)) all(members{}, std::make_index_sequence<members::size>{});
    }
};
template <class T, std::int64_t Lo, std::int64_t Hi> struct walk<choice<T, Lo, Hi>> {
    template <class... V>
    static void all(list<V...>) {
        (walk<typename V::shape>::go(), ...);
    }
    static void go() {
        if (!std::exchange(visited<T>, true)) all(typename schema<T>::members{});
    }
};

struct swapped {  // the check itself: this description is wrong on purpose
    field<bool> first, second;
};

}  // namespace

template <> struct sc2::bsn::schema<swapped> {
    static constexpr std::string_view name = "swapped";
    using members = list<member<0, &swapped::second, boolean>, member<1, &swapped::first, boolean>>;
    static constexpr std::array<std::string_view, 2> names{"m_first", "m_second"};
};

int main() {
    std::puts("two errors on purpose:");
    walk<record<swapped>>::go();
    if (checked != 2 || wrong != 2) return std::puts("FAIL: the check does not find swapped members"), 1;
    checked = wrong = 0;
    walk<record<S2Game::Summary::Data>>::go();
    walk<record<Result::DefinitionListContainer>>::go();
    walk<record<Result::PlayerListContainer>>::go();
    walk<record<Result::InstanceListContainer>>::go();
    walk<record<S2Map::Header>>::go();
    walk<record<S2Map::Info>>::go();
    walk<record<MatchMaker::Header>>::go();
    std::printf("%d fields checked, %d wrong\n", checked, wrong);
    return wrong == 0 && checked > 300 ? 0 : 1;
}
#endif
