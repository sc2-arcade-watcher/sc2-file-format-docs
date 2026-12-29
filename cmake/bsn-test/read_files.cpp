// SPDX-License-Identifier: MIT
// Reads synthetic .s2gs, .s2mh, .s2mi and .s2qh files. They are written here byte by byte from the description of the encoding in bsn-versioned.md
// and the tags of the schema; no game file is used.
#include <sc2/bsn/inflate.hpp>
#include <sc2/bsn/s2gs.hpp>
#include <sc2/bsn/s2mh.hpp>
#include <sc2/bsn/s2mi.hpp>
#include <sc2/bsn/s2qh.hpp>

#include <cstdio>
#include <initializer_list>

using namespace sc2::bsn;

namespace {

int failures = 0;
void check(bool ok, const char* what, int line) {
    if (ok) return;
    std::fprintf(stderr, "FAIL (line %d): %s\n", line, what);
    ++failures;
}
#define CHECK(...) check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __LINE__)

// ---- a writer of the encoding: one function per kind of value
using bytes = std::vector<std::byte>;
bytes raw(std::initializer_list<unsigned> v) {
    bytes out;
    for (const unsigned b : v) out.push_back(static_cast<std::byte>(b));
    return out;
}
bytes operator+(bytes a, const bytes& b) {
    a.insert(a.end(), b.begin(), b.end());
    return a;
}
bytes vint(std::uint64_t magnitude, bool negative = false) {
    bytes out;
    unsigned b = static_cast<unsigned>(magnitude & 0x3F) << 1 | (negative ? 1u : 0u);
    magnitude >>= 6;
    while (magnitude != 0) {
        out.push_back(static_cast<std::byte>(b | 0x80));
        b = static_cast<unsigned>(magnitude & 0x7F);
        magnitude >>= 7;
    }
    out.push_back(static_cast<std::byte>(b));
    return out;
}
bytes chars(std::string_view s) {
    const auto b = std::as_bytes(std::span(s));
    return {b.begin(), b.end()};
}
bytes list_of(const std::vector<bytes>& v) {
    bytes out = raw({0}) + vint(v.size());
    for (const auto& x : v) out = out + x;
    return out;
}
bytes bit_string(std::uint64_t n, const bytes& b) { return raw({1}) + vint(n) + b; }
bytes blob(const bytes& b) { return raw({2}) + vint(b.size()) + b; }
bytes str(std::string_view s) { return blob(chars(s)); }
bytes chosen(std::uint64_t tag, const bytes& v) { return raw({3}) + vint(tag) + v; }
bytes none() { return raw({4, 0}); }
bytes some(const bytes& v) { return raw({4, 1}) + v; }
struct entry {
    std::uint64_t tag;
    bytes value;
};
bytes object(const std::vector<entry>& v) {
    bytes out = raw({5}) + vint(v.size());
    for (const auto& e : v) out = out + vint(e.tag) + e.value;
    return out;
}
bytes flag(unsigned v) { return raw({6, v}); }
bytes code(std::string_view s) { return raw({7}) + chars(s); }
bytes num(std::uint64_t v) { return raw({9}) + vint(v); }
bytes negative(std::uint64_t v) { return raw({9}) + vint(v, true); }
bytes handle(unsigned fill, std::size_t n = 40) { return blob(bytes(n, static_cast<std::byte>(fill))); }

bytes little(std::uint64_t v, int n) {
    bytes out;
    for (int i = 0; i < n; ++i) out.push_back(static_cast<std::byte>(v >> (8 * i) & 0xFF));
    return out;
}
bytes container(std::uint64_t size, const bytes& stream, unsigned version = 0) { return chars("ZpmC") + little(version, 4) + little(size, 8) + stream; }
bytes stored(const bytes& d) {  // zlib without compression: one block of at most 65535 bytes
    std::uint32_t a = 1, b = 0;
    for (const auto x : d) a = (a + std::to_integer<std::uint32_t>(x)) % 65521, b = (b + a) % 65521;
    return raw({0x78, 0x01, 0x01}) + little(d.size(), 2) + little(d.size() ^ 0xFFFF, 2) + d + raw({b >> 8, b & 255, a >> 8, a & 255});
}

template <class R> bool failed(const R& r, errc code, std::string_view field) {
    if (!r && r.err().code == code && r.err().field == field) return true;
    if (!r) std::fprintf(stderr, "  got error %d at %u, field %s\n", static_cast<int>(r.err().code), static_cast<unsigned>(r.err().offset), std::string(r.err().field).c_str());
    return false;
}
template <class R> bool failed(const R& r, errc code, std::string_view field, std::size_t offset) { return failed(r, code, field) && r.err().offset == offset; }

// Is there a value? Says why not.
template <class R> bool ok(const R& r) {
    if (!r) std::fprintf(stderr, "  error %d at %u, field %s\n", static_cast<int>(r.err().code), static_cast<unsigned>(r.err().offset), std::string(r.err().field).c_str());
    return static_cast<bool>(r);
}

// Every shorter version of the data: an error inside the data, or accepted where `whole` says so.
template <class F> void cut_everywhere(const bytes& d, F read, const std::vector<std::size_t>& whole = {}) {
    for (std::size_t n = 0; n < d.size(); ++n) {
        const bytes part(d.begin(), d.begin() + static_cast<std::ptrdiff_t>(n));
        const auto r = read(part);
        const bool expected = std::find(whole.begin(), whole.end(), n) != whole.end();
        if (static_cast<bool>(r) != expected || (!r && (r.err().offset > n || r.err().field.empty()))) {
            std::fprintf(stderr, "FAIL: data cut at %u\n", static_cast<unsigned>(n));
            ++failures;
        }
    }
}

// ---- the files
bytes map_info(const std::vector<entry>& more = {}) {
    std::vector<entry> base{{0, object({{0, num(77)}, {1, num(3)}})}, {1, handle(0xAB)}, {2, num(1350000000)}, {3, flag(1)}, {7, str("Test \xC3\xA9")}, {13, some(code("enUS"))}, {20, none()}};
    base.insert(base.end(), more.begin(), more.end());
    return object({{0, object(base)}, {1, some(object({{0, str("Given")}, {1, str("Surname")}}))}});
}

void s2mi() {
    const bytes file = map_info();
    const auto map = read_s2mi(file);
    CHECK(ok(map));
    if (!map) return;
    const auto& base = *map->info.info_base;
    CHECK(base.handle->id == 77u && base.handle->version == 3u && base.upload_time == 1350000000 && base.is_linked == true);
    CHECK(*base.name == "Test \xC3\xA9");
    CHECK(base.header_cache_handle.get() != nullptr && (*base.header_cache_handle.get())[39] == std::byte{0xAB});
    CHECK(base.main_locale && base.main_locale.get()->str() == "enUS");

    // not in the file, against in the file without a value
    CHECK(base.is_melee.absent() && base.is_melee.get() == nullptr && !(base.is_melee == false) && base.is_melee.value_or(true));
    CHECK(base.map_size.absent() && !(base.map_size == 0u) && base.map_size.value_or(9) == 9);
    CHECK(base.labels.absent() && base.labels->empty() && base.author_toon_name.absent() && base.author_toon_name->name->empty());
    CHECK(!base.cluster_parent.absent() && base.cluster_parent.state() == presence::none && !base.cluster_parent);

    // the real name of the author: skipped, listed without its content
    CHECK(map->unknown.count == 1 && map->unknown.first.size() == 1);
    if (map->unknown.first.size() == 1) {
        const auto& u = map->unknown.first[0];
        CHECK(u.in == "Battlenet::S2Map::Info" && u.tag == 1 && u.offset + u.size == file.size() && u.size == 22);
    }
    CHECK(map->irregular.count == 0 && map->trailing_bytes == 0);

    cut_everywhere(file, [](const bytes& d) { return read_s2mi(d); });
    const auto old = read_s2mi(file + raw({0x69}));  // files of 2012
    CHECK(old && old->trailing_bytes == 1);
    CHECK(failed(read_s2mi(file + raw({0, 0})), errc::trailing_bytes, "end", file.size()));
}

bytes player(unsigned slot, const bytes& type, const bytes& role, std::string_view race) {
    return object({{0, object({{0, num(slot)}, {1, type}})}, {1, role}, {2, race.empty() ? none() : some(code(race))}, {3, chosen(0, object({{0, none()}, {1, some(code("Nova"))}}))}});
}
bytes toon(std::uint64_t id) { return chosen(0, object({{0, object({{0, num(2)}, {1, code(std::string_view("\0\0S2", 4))}, {2, num(1)}, {3, num(id)}})}, {1, some(object({{0, num(1)}, {1, num(5)}}))}})); }
bytes instance_list(std::uint64_t id, std::uint64_t value) {
    const auto sample = object({{0, num(value)}, {1, none()}, {2, negative(5)}});
    return object({{0, list_of({object({{0, object({{0, num(999)}, {1, num(id)}})}, {1, list_of({list_of({sample, sample}), list_of({})})}})})}});
}
struct summary_file {
    bytes data;
    std::vector<std::size_t> ends;  // of the roots from the third on, without the last: a cut there leaves whole roots
};
summary_file summary() {
    const auto link = object({{0, num(1)}, {1, code("Fasr")}, {3, list_of({object({{0, object({{0, num(1234)}, {1, num(5)}})}, {1, num(2)}})})}});
    const auto players = list_of({player(0, toon(0xFFFFFFFFFFFFFFFFu), chosen(0, object({{0, num(1)}})), "Terr"),
                                  player(1, toon(8), chosen(1, {}), ""),                                    // an observer: the choice has no value bytes
                                  player(2, chosen(1, flag(1)), chosen(7, object({{0, num(1)}})), "Zerg")});  // a role that the schema does not name
    const auto rounds = list_of({object({{0, none()}, {1, list_of({some(code("Hero")), none()})}})});
    const auto root = object({{0, link}, {1, none()}, {3, players}, {4, handle(7, 4)}, {7, negative(3)}, {8, num(1791406017)}, {10, rounds}, {200, list_of({num(1), str("new")})}});
    summary_file f{root + object({{0, list_of({object({{0, str("")}, {4, num(4)}, {6, some(num(0xFFFFFFFFFFFFFFFFu))}})})}}) + object({{0, list_of({object({{0, num(3)}})})}}), {}};
    f.ends.push_back(f.data.size());
    f.data = f.data + instance_list(20, 42);
    f.ends.push_back(f.data.size());
    f.data = f.data + instance_list(21, 0);
    return f;
}

void s2gs() {
    const auto file = summary();
    const bytes packed = container(file.data.size(), stored(file.data));
    const auto unpacked = unpack(packed);
    CHECK(unpacked && *unpacked == file.data);
    const auto game = read_s2gs(file.data);
    CHECK(ok(game));
    if (!game) return;
    const auto& s = game->summary;
    CHECK(s.map_link->variant_index == 1u && s.map_link->speed.value_or({}).str() == "Fasr" && s.map_link->extra_entries->size() == 1);
    CHECK(s.map_link->extra_entries->at(0).handle->id == 1234u && s.map_link->extra_entries->at(0).type == S2Map::LinkEntryType::dependency);
    CHECK(s.replay_cache_handle.state() == presence::none && s.instance_handle.absent() && s.results_cache_handle.absent());
    CHECK(s.simulation_time == -3 && s.end_time == 1791406017 && s.seed.value_or({})[3] == std::byte{7});
    CHECK(s.round_list->size() == 1 && s.round_list->at(0).player_heroes->size() == 2 && !s.round_list->at(0).player_heroes->at(1));
    CHECK(s.player_list->size() == 3);
    if (s.player_list->size() == 3) {
        const auto& p = *s.player_list;
        const auto* who = p[0].player_object->player_object_type->as_player();
        CHECK(who && who->toon_handle->id == 0xFFFFFFFFFFFFFFFFu && who->toon_handle->region == 2 && who->toon_handle->program_id == fourcc{{'\0', '\0', 'S', '2'}});
        const auto* part = p[0].role->as_participant();
        CHECK(part && part->result_code == S2Game::PlayerResultCode::loss && enum_name(part->result_code.value_or({})) == "LOSS");
        CHECK(p[1].role->as_watcher() && !p[1].role->as_participant() && p[1].actual_race.state() == presence::none);
        CHECK(p[1].game->as_game_sc2() && p[1].game->as_game_sc2()->commander.value_or({}).str() == "Nova");  // what follows the observer's role
        CHECK(p[2].player_object->player_object_type->as_computer() && !p[2].player_object->player_object_type->as_player());
        CHECK(p[2].role && p[2].role->tag == 7 && !p[2].role->as_participant() && !p[2].role->as_watcher() && p[2].actual_race.value_or({}).str() == "Zerg");
    }
    CHECK(game->definitions.definition_list->at(0).form == Result::Form::event && game->definitions.definition_list->at(0).achievement == 0xFFFFFFFFFFFFFFFFu);
    CHECK(game->players.player_list->at(0).scope == Attribute::Scope::slot4 && game->players.player_list->at(0).player_object_type->tag == -1);
    CHECK(game->instances.size() == 2);
    if (game->instances.size() == 2) {
        const auto& i = game->instances[0].instance_list->at(0);
        CHECK(i.handle->name_space == 999u && i.handle->id == 20u && i.values->size() == 2 && i.values->at(0).size() == 2 && i.values->at(1).empty());
        CHECK(i.values->at(0).at(1).value == 42u && i.values->at(0).at(1).time == -5 && i.values->at(0).at(1).max_value.state() == presence::none);
    }
    CHECK(game->unknown.count == 2 && game->unknown.first.size() == 2 && game->unknown.first[0].in == "Battlenet::S2Game::Summary::Role" && game->unknown.first[0].tag == 7);
    CHECK(game->unknown.count == 2 && game->unknown.first[1].in == "Battlenet::S2Game::Summary::Data" && game->unknown.first[1].tag == 200);

    cut_everywhere(file.data, [](const bytes& d) { return read_s2gs(d); }, file.ends);
    cut_everywhere(packed, [](const bytes& d) { return unpack(d); });
    CHECK(failed(read_s2gs(packed), errc::bad_magic, "compressed: call unpack() first", 0));
}

void s2mh() {
    const auto name = object({{0, none()}, {1, num(0)}, {2, num(1)}});
    const auto locale = object({{0, code("enUS")}, {1, list_of({handle(1), handle(2)})}});
    const auto restriction = object({{0, object({{0, num(1)}, {1, num(2)}})}, {1, chosen(0, object({{0, bit_string(10, raw({0x05, 0x02}))}}))}});
    const auto working_set = object({{0, name}, {4, num(16)}, {8, list_of({locale})}, {10, list_of({restriction})}});
    // tags 6 and 11 are retired: files of older builds hold them
    const auto bnet = object({{0, object({{0, num(9)}, {1, num(65536)}})}, {1, str("Map")}, {4, working_set}, {6, list_of({})}, {9, some(object({{0, num(128)}, {1, num(96)}}))}, {11, none()},
                              {18, list_of({code("Labl")})}, {23, list_of({str("a"), str("")})}});
    const bytes file = object({{0, bnet}, {1, object({{0, flag(0)}})}});
    const auto map = read_s2mh(file);
    CHECK(ok(map));
    if (!map) return;
    const auto& b = *map->header.bnet;
    CHECK(*b.name == "Map" && b.handle->version == 65536u && b.size && b.size->horizontal == 128 && b.size->vertical == 96 && b.variants.absent());
    CHECK(b.labels->size() == 1 && b.labels->at(0).str() == "Labl" && b.resource_list->size() == 2 && b.resource_list->at(0) == "a");
    CHECK(map->header.game->dummy == false && !map->header.game->dummy.absent());
    CHECK(b.working_set->locales->at(0).string_file_table->at(1)[0] == std::byte{2} && b.working_set->max_players == 16);
    const auto* slots = b.working_set->index_restrictions->at(0).data->as_all_slots();
    CHECK(slots && slots->by_index->size == 10 && slots->by_index->test(0) && !slots->by_index->test(1) && slots->by_index->test(2) && slots->by_index->test(9) && !slots->by_index->test(10));
    CHECK(map->unknown.count == 2 && map->unknown.first[0].tag == 6 && map->unknown.first[1].tag == 11 && map->unknown.first[1].in == "Battlenet::S2Map::BnetHeader");
    cut_everywhere(file, [](const bytes& d) { return read_s2mh(d); });
    CHECK(failed(read_s2mh(file + raw({0})), errc::trailing_bytes, "end", file.size()));
}

void s2qh() {
    const auto base = object({{8, num(4)}, {9, num(2)}, {14, list_of({code("Ladd")})}, {16, flag(1)}, {19, object({{0, num(100)}, {1, raw({7, 0x3F, 0xC0, 0, 0})}})}, {23, list_of({num(4294967295u)})}});
    const bytes file = object({{0, base}, {2, object({})}, {3, list_of({})}});
    const auto queue = read_s2qh(file);
    CHECK(ok(queue));
    if (!queue) return;
    const auto& b = *queue->header.header_base;
    CHECK(b.team_size == 4 && b.team_count == 2 && b.active == true && b.tags->at(0).str() == "Ladd" && b.required_unlocks->at(0) == 4294967295u);
    CHECK(b.jitter_options->distance == 1.5f && b.jitter_options->cutoff.absent() && b.jitter_options->proportion == 100);
    CHECK(queue->header.handle && queue->header.maps && queue->header.maps->empty() && queue->unknown.count == 0);
    cut_everywhere(file, [](const bytes& d) { return read_s2qh(d); });
    CHECK(failed(read_s2qh(file + raw({0})), errc::trailing_bytes, "end", file.size()));
}

// ---- values that do not fit the schema
auto info(const std::vector<entry>& base, const options& o = {}) { return read_s2mi(object({{0, object(base)}}), o); }
auto working_set(const std::vector<entry>& set, const options& o = {}) { return read_s2mh(object({{0, object({{4, object(set)}})}}), o); }

void limits() {
    const options open{.client_limits = false};
    // text: at most 80 code points, not bytes
    std::string wide;
    for (int i = 0; i < 80; ++i) wide += "\xC3\xA9";
    CHECK(info({{7, str(wide)}}));
    CHECK(failed(info({{7, str(wide + "a")}}), errc::limit_exceeded, "m_name"));
    const auto kept = info({{7, str(wide + "a")}}, open);
    CHECK(kept && kept->info.info_base->name->size() == 161);
    // numbers: max_players is 1 to 16
    CHECK(working_set({{4, num(1)}}) && working_set({{4, num(16)}}));
    CHECK(failed(working_set({{4, num(0)}}), errc::bad_value, "m_maxPlayers", 9) && failed(working_set({{4, num(17)}}), errc::bad_value, "m_maxPlayers"));
    const auto many = working_set({{4, num(17)}}, open);
    CHECK(many && many->header.bnet->working_set->max_players == 17);
    // no option makes a number fit a type that cannot hold it
    CHECK(failed(working_set({{4, num(256)}}, open), errc::bad_value, "m_maxPlayers") && failed(working_set({{4, negative(1)}}, open), errc::bad_value, "m_maxPlayers"));
    CHECK(info({{2, negative(2147483648u)}}) && failed(info({{2, negative(2147483649u)}}), errc::bad_value, "m_uploadTime") && failed(info({{2, num(2147483648u)}}), errc::bad_value, "m_uploadTime"));
    // enums: a value inside the limits needs no name
    const auto scope = working_set({{5, num(30)}});
    CHECK(scope && enum_name(scope->header.bnet->working_set->special_scope.value_or({})).empty());
    CHECK(failed(working_set({{5, num(32)}}), errc::bad_value, "m_specialScope"));
    // lists: at most 16 labels
    CHECK(info({{17, list_of(std::vector<bytes>(16, code("abcd")))}}));
    CHECK(failed(info({{17, list_of(std::vector<bytes>(17, code("abcd")))}}), errc::limit_exceeded, "m_labels"));
    CHECK(info({{17, list_of(std::vector<bytes>(17, code("abcd")))}}, open));
    // bits: at most 1024
    const auto mask = [](std::uint64_t n) { return list_of({object({{1, chosen(0, object({{0, bit_string(n, bytes(static_cast<std::size_t>((n + 7) / 8)))}}))}})}); };
    CHECK(working_set({{10, mask(1024)}}) && failed(working_set({{10, mask(1025)}}), errc::limit_exceeded, "m_byIndex") && working_set({{10, mask(1025)}}, open));
    // choice tags: 0 to 1
    const auto choice = [](std::uint64_t t) { return list_of({object({{1, chosen(t, object({}))}})}); };
    CHECK(working_set({{10, choice(1)}}) && failed(working_set({{10, choice(2)}}), errc::bad_value, "m_data"));
    const auto other = working_set({{10, choice(2)}}, open);
    CHECK(other && other->unknown.count == 1 && other->header.bnet->working_set->index_restrictions->at(0).data->tag == 2);
}

void memory() {
    const options open{.client_limits = false};
    // a million empty records of two bytes each: small when compressed, far more than 100 MB when decoded
    constexpr std::size_t n = 1000000;
    bytes many = object({}) + raw({5}) + vint(1) + vint(0) + raw({0}) + vint(n);
    many.reserve(many.size() + 2 * n + 2);
    for (std::size_t i = 0; i < n; ++i) many.push_back(std::byte{5}), many.push_back(std::byte{0});
    many = many + object({});
    CHECK(failed(read_s2gs(many), errc::limit_exceeded, "m_definitionList"));
    CHECK(failed(read_s2gs(many, open), errc::limit_exceeded, "options.max_memory"));
    // the budget counts text and lists alike
    const bytes text = object({{0, object({{7, str("0123456789")}})}});
    CHECK(read_s2mi(text, {.max_memory = 10}) && failed(read_s2mi(text, {.max_memory = 9}), errc::limit_exceeded, "options.max_memory"));
    const bytes ids = object({{0, object({{21, list_of({num(1), num(2), num(3)})}})}});
    CHECK(read_s2mi(ids, {.max_memory = 12}) && failed(read_s2mi(ids, {.max_memory = 11}), errc::limit_exceeded, "options.max_memory"));
    bytes roots = object({}) + object({}) + object({});
    for (int i = 0; i < 100; ++i) roots = roots + object({});
    CHECK(read_s2gs(roots) && failed(read_s2gs(roots, {.max_memory = 1000}), errc::limit_exceeded, "options.max_memory"));
    // a list that claims more than the data can hold
    CHECK(failed(info({{21, raw({0}) + vint(2000) + num(1)}}), errc::truncated, "m_clusterChildren"));
    CHECK(failed(info({{21, raw({0}) + vint(std::uint64_t{1} << 62) + num(1)}}, open), errc::truncated, "m_clusterChildren"));
}

void malformed() {
    CHECK(failed(info({{3, num(1)}}), errc::bad_value, "m_isLinked"));                                    // another kind of value
    CHECK(failed(info({{4, flag(1)}, {3, flag(1)}}), errc::bad_value, "InfoBase"));                     // tags must rise
    CHECK(failed(info({{3, flag(1)}, {3, flag(1)}}), errc::bad_value, "InfoBase"));
    CHECK(failed(info({{21, raw({0}) + vint(1, true) + num(1)}}), errc::bad_value, "m_clusterChildren"));  // a count with a sign
    CHECK(failed(info({{21, raw({0}) + vint(0, true)}}), errc::bad_value, "m_clusterChildren"));
    CHECK(failed(info({{6, raw({9, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01})}}), errc::bad_value, "m_mapSize"));  // more than 64 bits
    const auto padded = info({{6, raw({9, 0x82, 0x80, 0x00})}});  // 1, written with more bytes than needed
    CHECK(padded && padded->info.info_base->map_size == 1u);
    CHECK(failed(info({{99, raw({10})}}), errc::bad_value, "(unknown value)"));
    bytes deep = num(1);
    for (int i = 0; i < 64; ++i) deep = some(deep);
    CHECK(info({{99, deep}}) && failed(info({{99, some(deep)}}), errc::limit_exceeded, "(unknown value)"));
    // every kind can be skipped
    const auto all = list_of({bit_string(9, raw({1, 1})), str("ab"), chosen(3, num(1)), none(), object({{1, num(2)}}), flag(1), code("abcd"), raw({8, 0, 0, 0, 0, 0, 0, 0, 0}), num(300)});
    const auto skipped = info({{98, all}, {99, flag(1)}});
    CHECK(skipped && skipped->unknown.count == 2 && skipped->unknown.first[0].size == all.size());

    // unknown fields are never an error, however many there are; the list stays short
    std::vector<entry> lots;
    for (std::uint64_t t = 100; t < 300; ++t) lots.push_back({t, flag(0)});
    const auto noisy = info(lots, {.max_memory = 0});
    CHECK(noisy && noisy->unknown.count == 200 && noisy->unknown.first.size() == remarks::kept);

    // whether the client accepts these is not known: kept and reported
    const auto odd = info({{1, handle(1, 39)}, {3, flag(2)}, {13, raw({4, 9}) + code("enUS")}});
    CHECK(odd && odd->irregular.count == 3 && odd->irregular.first[0].in == "m_headerCacheHandle" && odd->irregular.first[0].size == 39);
    if (odd) {
        const auto& b = *odd->info.info_base;
        CHECK(b.header_cache_handle.state() == presence::unusable && !b.header_cache_handle && b.is_linked == true && b.main_locale);
    }
}

// The text of compression(), compressed by zlib with fixed and with dynamic codes
constexpr std::array<unsigned char, 321> fixed_codes{
    0x78, 0x01, 0x53, 0x54, 0x54, 0x54, 0x52, 0xB6, 0x52, 0xD3, 0x50, 0x52, 0x71, 0x55, 0x52, 0x55, 0x54, 0x75, 0x52, 0x55, 0x52, 0x57, 0x31, 0xD4,
    0x50, 0x53, 0x51, 0x0E, 0x52, 0x04, 0x02, 0x55, 0x25, 0x65, 0x15, 0x35, 0x2D, 0x25, 0x15, 0x75, 0x25, 0x20, 0x5B, 0x51, 0xD5, 0x4B, 0x5D, 0x45,
    0x49, 0x43, 0x55, 0x45, 0x59, 0x49, 0xD1, 0x08, 0x28, 0xA9, 0x64, 0xA8, 0x02, 0xD4, 0xA7, 0xA4, 0x0E, 0xD4, 0xE7, 0x0A, 0x54, 0xA9, 0x1E, 0xA5,
    0x04, 0xD4, 0xA7, 0x08, 0x54, 0xA9, 0x18, 0x05, 0x34, 0x53, 0xC5, 0x55, 0x03, 0xA4, 0x0F, 0xA8, 0x4B, 0xD1, 0x10, 0x68, 0xA6, 0x92, 0x11, 0xD0,
    0x4C, 0x20, 0x0F, 0x08, 0xBC, 0x80, 0x66, 0x6A, 0x28, 0x82, 0xE4, 0xB4, 0x80, 0xB2, 0x4A, 0xAA, 0x40, 0x33, 0xD5, 0x82, 0x80, 0x66, 0x2A, 0x1A,
    0x82, 0xDC, 0xE2, 0x04, 0x77, 0x8B, 0x15, 0xC8, 0x2D, 0x8A, 0x20, 0xB7, 0x58, 0x81, 0xB4, 0xB9, 0x82, 0xDC, 0xE2, 0x04, 0x32, 0xD3, 0x10, 0xE4,
    0x96, 0x20, 0xB8, 0x5B, 0xB4, 0x40, 0x6E, 0x51, 0x04, 0xB9, 0xC5, 0x0B, 0x62, 0x1F, 0x50, 0x9F, 0x11, 0xC8, 0x2D, 0x86, 0x4A, 0x60, 0x19, 0x98,
    0x5B, 0xA2, 0x40, 0x72, 0x8A, 0x20, 0xB7, 0x44, 0x81, 0xDC, 0xE2, 0x0A, 0x32, 0x14, 0x64, 0xA6, 0x86, 0x21, 0xC8, 0x2D, 0x46, 0x70, 0xB7, 0x78,
    0x81, 0xDC, 0x02, 0x96, 0xD3, 0x02, 0xB9, 0x45, 0x15, 0x64, 0x66, 0x10, 0x3C, 0x5C, 0x9C, 0xE0, 0x6E, 0xB1, 0x82, 0x87, 0x8B, 0x15, 0xC8, 0x2D,
    0xAE, 0x20, 0xB7, 0x38, 0xC1, 0xC3, 0x25, 0x08, 0xEE, 0x16, 0x2D, 0x78, 0xB8, 0x78, 0x81, 0xEC, 0x53, 0x05, 0xB9, 0xC5, 0x08, 0x1E, 0x2E, 0x4A,
    0x70, 0xB7, 0x44, 0xC1, 0xC3, 0x05, 0xE4, 0x52, 0x25, 0x57, 0x90, 0x5B, 0x94, 0xE0, 0xE1, 0x62, 0x04, 0x77, 0x8B, 0x17, 0x3C, 0x5C, 0xB4, 0xE0,
    0x71, 0x14, 0x04, 0x0F, 0x17, 0x27, 0xB8, 0x5B, 0xAC, 0xE0, 0xE1, 0x62, 0x05, 0x8F, 0x23, 0x27, 0x78, 0xB8, 0x04, 0xC1, 0xDD, 0xA2, 0x05, 0x0F,
    0x17, 0x2F, 0x78, 0x1C, 0x19, 0xC1, 0xC3, 0x45, 0x09, 0xEE, 0x96, 0x28, 0x78, 0xB8, 0x44, 0xC1, 0xE3, 0x48, 0x09, 0x1E, 0x2E, 0x46, 0x70, 0xB7,
    0x78, 0x81, 0xDC, 0x02, 0x00, 0x22, 0x0A, 0x5C, 0x1E};
constexpr std::array<unsigned char, 236> dynamic_codes{
    0x78, 0xDA, 0x3D, 0xD1, 0xB1, 0x0E, 0xC4, 0x20, 0x0C, 0x03, 0xD0, 0x6F, 0x89, 0x4B, 0x0A, 0x62, 0x83, 0x91, 0x11, 0x89, 0x85, 0x91, 0x91, 0xFF,
    0xFF, 0x90, 0x8B, 0xEF, 0x74, 0xEE, 0xD4, 0x2A, 0x8D, 0x79, 0x32, 0x66, 0x86, 0x67, 0xBC, 0x05, 0x69, 0xC1, 0xCD, 0xA7, 0x23, 0xA7, 0x56, 0xDE,
    0xF4, 0x1C, 0x8B, 0xC7, 0xF1, 0xA4, 0xB7, 0x22, 0x65, 0xC4, 0xBB, 0xF9, 0xCE, 0x09, 0xC5, 0xD3, 0x03, 0xEB, 0x31, 0x44, 0x4B, 0xB1, 0x87, 0x1C,
    0x7B, 0x2B, 0xFE, 0xCC, 0x17, 0xB1, 0x67, 0xF1, 0xA7, 0xDD, 0xC8, 0x4C, 0xAB, 0x70, 0x2F, 0xB6, 0xAC, 0x45, 0x26, 0x7A, 0x64, 0xC6, 0x57, 0x3C,
    0x3B, 0x32, 0x8B, 0x71, 0x56, 0x63, 0x0A, 0x8F, 0xCC, 0xF7, 0x44, 0xA6, 0x35, 0x5A, 0xA6, 0x2C, 0x83, 0x16, 0xA3, 0x65, 0x70, 0x6D, 0xD1, 0x32,
    0x99, 0xD9, 0x68, 0x39, 0xB2, 0x54, 0x5A, 0x8C, 0x96, 0xFD, 0x3B, 0x2F, 0xF6, 0x3A, 0x2D, 0x0D, 0xDF, 0xC9, 0xDF, 0x72, 0x39, 0x33, 0x5A, 0x2E,
    0x2D, 0x8B, 0xA1, 0xCC, 0x2C, 0x8D, 0x96, 0x2E, 0xCB, 0xA6, 0xE5, 0x3B, 0xAB, 0xB4, 0x38, 0x33, 0x8F, 0x7A, 0x99, 0xB2, 0x0C, 0xF5, 0x32, 0x68,
    0x59, 0xB4, 0x4C, 0xF5, 0x72, 0x64, 0xA9, 0xEA, 0x65, 0xF3, 0x3C, 0xA7, 0xA5, 0xAB, 0x17, 0xC8, 0x72, 0xD5, 0x0B, 0xA5, 0x58, 0xB4, 0x40, 0xBD,
    0x74, 0x59, 0xB6, 0x7A, 0xA9, 0xBA, 0xA3, 0xA3, 0x5E, 0xA6, 0x2C, 0x43, 0xBD, 0x0C, 0xDD, 0xD1, 0x54, 0x2F, 0x47, 0x96, 0xAA, 0x5E, 0xB6, 0xEE,
    0xA8, 0xAB, 0x17, 0xC8, 0x72, 0xD5, 0xCB, 0xD5, 0x1D, 0x41, 0xBD, 0x74, 0x59, 0x36, 0x2D, 0x1F, 0x22, 0x0A, 0x5C, 0x1E};

// Writes one block with the fixed codes of RFC 1951, section 3.2.6, and keeps the text that it stands for.
class fixed_block {
    bytes stream_ = raw({0x78, 0x01}), text_;
    unsigned used_ = 8;  // bits of the last byte
    void bit(unsigned b) {
        if (used_ == 8) stream_.push_back(std::byte{0}), used_ = 0;
        stream_[stream_.size() - 1] |= static_cast<std::byte>(b << used_++);
    }
    void number(unsigned v, unsigned n) {
        for (unsigned i = 0; i < n; ++i) bit(v >> i & 1u);
    }
    void code(unsigned v, unsigned n) {  // codes start with their highest bit
        while (n != 0) bit(v >> --n & 1u);
    }

public:
    fixed_block() { number(1, 1), number(1, 2); }  // the last block, fixed codes
    const bytes& text() const { return text_; }
    void literal(unsigned v) {  // 0 to 143
        code(0x30 + v, 8), text_.push_back(static_cast<std::byte>(v));
    }
    // n: number of the length or distance code; its extra bits are all 0 or all 1
    void copy(unsigned length_n, bool length_top, unsigned distance_n, bool distance_top) {
        const unsigned lx = length_n < 8 || length_n == 28 ? 0 : length_n / 4 - 1, dx = distance_n < 4 ? 0 : distance_n / 2 - 1;
        const unsigned length = length_n == 28 ? 258 : (length_n < 8 ? 3 + length_n : 3 + ((4 + length_n % 4) << lx)) + (length_top ? (1u << lx) - 1 : 0);
        const std::size_t distance = (distance_n < 4 ? 1 + distance_n : 1 + ((2 + distance_n % 2) << dx)) + (distance_top ? (std::size_t{1} << dx) - 1 : 0);
        while (text_.size() < distance) {  // varied text, so that a wrong distance shows
            for (unsigned i = 0; i < 30; ++i) literal(static_cast<unsigned>(text_.size() * 7 % 131));
            copy(28, false, 9, false);
        }
        length_n < 23 ? code(1 + length_n, 7) : code(0xC0 + length_n - 23, 8);
        number(length_top ? 0xFFFFu : 0, lx), code(distance_n, 5), number(distance_top ? 0xFFFFu : 0, dx);
        for (unsigned i = 0; i < length; ++i) text_.push_back(std::byte{text_[text_.size() - distance]});
    }
    bytes finish() {
        code(0, 7);
        const bytes sum = stored(text_);  // the checksum is the same
        return stream_ + bytes(sum.end() - 4, sum.end());
    }
};

void compression() {
    fixed_block block;
    for (unsigned i = 0; i < 140; ++i) block.literal(i * i / 5 % 144);
    for (const bool top : {false, true}) {
        for (unsigned n = 0; n < 30; ++n) {
            for (unsigned i = 0; i < 40; ++i) block.literal((n * 31 + i * i) % 144);
            block.copy(n % 29, top, n, !top);
        }
    }
    const auto all_codes = unpack(container(block.text().size(), block.finish()));
    CHECK(ok(all_codes) && *all_codes == block.text());

    bytes text;
    for (unsigned i = 0; i < 600; ++i) text.push_back(static_cast<std::byte>('!' + (i % 5 != 0 ? i * i / 7 % 8 : i * i % 64)));
    const auto stream = [](const auto& a) {
        const auto b = std::as_bytes(std::span(a));
        return bytes(b.begin(), b.end());
    };
    for (const auto& z : {stream(fixed_codes), stream(dynamic_codes), stored(text)}) {
        const bytes file = container(text.size(), z);
        const auto d = unpack(file);
        CHECK(d && *d == text);
        cut_everywhere(file, [](const bytes& x) { return unpack(x); });
        CHECK(failed(unpack(file + raw({0})), errc::trailing_bytes, "zlib") || failed(unpack(file + raw({0})), errc::bad_value, "adler32"));
        CHECK(!unpack(container(text.size() - 1, z)) && !unpack(container(text.size() + 1, z)));
        CHECK(unpack(file, 600) && failed(unpack(file, 599), errc::limit_exceeded, "uncompressed_size", 8));
        bytes bad = file;
        bad[file.size() - 1] ^= std::byte{1};
        CHECK(failed(unpack(bad), errc::bad_value, "adler32", bad.size() - 4));
    }
    CHECK(failed(unpack(container(600, stored(text), 1)), errc::bad_version, "version", 4) && failed(unpack(container(0, stored({}))), errc::bad_value, "uncompressed_size", 8));
    CHECK(failed(unpack(chars("ZpmD") + bytes(20)), errc::bad_magic, "magic", 0) && failed(unpack(container(600, raw({0x79, 1, 1, 0, 0, 0, 0}))), errc::bad_magic, "zlib", 16));
}

// Names of people are no part of the types.
template <class T> concept has_real_name = requires(T t) { t.author_real_name; };
static_assert(!has_real_name<S2Map::Info>);
// A plain value cannot be read without saying what a missing one means.
template <class T> concept has_star = requires(T t) { *t; };
static_assert(!has_star<field<std::uint32_t>> && !has_star<field<fourcc>> && !has_star<field<bool>> && has_star<field<std::string>>);

}  // namespace

int main() {
    s2mi();
    s2gs();
    s2mh();
    s2qh();
    limits();
    memory();
    malformed();
    compression();
    if (failures == 0) std::puts("s2gs, s2mh, s2mi, s2qh: synthetic files read");
    return failures == 0 ? 0 : 1;
}
