// SPDX-License-Identifier: MIT
// sc2-inspect: prints a StarCraft II component file field by field.
//
//     sc2-inspect [--all] [--format NAME] [--grid WxH] [--cache-version N] <file, component folder or archive>...
//
// Names, offsets, sizes, types, version ranges and notes come from sc2::format::fields<T>; this file has no field list of its own.
// Exit code: 0 all files read to the last byte, 1 a file was rejected, 2 usage or file system error.
// Where a field is comes from the parser: its cursor reports every read to a tracer.
//
// Archives (.SC2Map, .SC2Mod) can be opened when the program is built with SC2_SDK_WITH_WHITEOUT=ON.
#include <sc2/format/document_header.hpp>
#include <sc2/format/map_info.hpp>
#include <sc2/format/painted_layer.hpp>
#include <sc2/format/shader_cache.hpp>
#include <sc2/format/t3_cell_flags.hpp>
#include <sc2/format/t3_fluff_doodad.hpp>
#include <sc2/format/t3_hard_tile.hpp>
#include <sc2/format/t3_height_map.hpp>
#include <sc2/format/t3_sync_cliff_level.hpp>
#include <sc2/format/t3_sync_height_map.hpp>
#include <sc2/format/t3_sync_texture_info.hpp>
#include <sc2/format/t3_texture_masks.hpp>
#include <sc2/format/t3_vert_col.hpp>
#include <sc2/format/t3_water.hpp>
#include <sc2/format/version_file.hpp>

#include <sc2/source.hpp>
#ifdef SC2_INSPECT_ARCHIVES
#include <sc2/whiteout/mpq_source.hpp>
#endif

#include <algorithm>
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace {

namespace fmt = sc2::format;
using Bytes = std::span<const std::byte>;
using Fields = std::span<const fmt::field_info>;

// ---- the types that fields<T> refers to by name ----
struct Type {
    std::string_view name;
    Fields fields;
};
#define SC2_TYPE(T) Type{#T, fmt::fields<fmt::T>}
const Type types[] = {
    SC2_TYPE(MapInfoTag),         SC2_TYPE(MapInfoCore),           SC2_TYPE(MapInfoPlayer),          SC2_TYPE(PairBits),
    SC2_TYPE(MapInfoTeam),        SC2_TYPE(MapInfoTeams),          SC2_TYPE(MapInfoLighting),        SC2_TYPE(DocumentText),
    SC2_TYPE(T3HeightMapHeader),  SC2_TYPE(T3HeightMapCell),       SC2_TYPE(T3CellFlagsHeader),      SC2_TYPE(T3FluffDoodadHeader),
    SC2_TYPE(T3HardTileHeader),   SC2_TYPE(T3HardTileFileTile),    SC2_TYPE(T3HardTileFileGroup),    SC2_TYPE(T3FluffDoodadFileEntry),
    SC2_TYPE(T3WaterHeader),      SC2_TYPE(T3WaterFileState),      SC2_TYPE(T3WaterFileBody),        SC2_TYPE(T3WaterFileEntry),
    SC2_TYPE(T3VertColHeader),    SC2_TYPE(T3VertColFileEntry),    SC2_TYPE(T3SyncHeightMapSample),  SC2_TYPE(T3SyncTextureInfoFileCell),
    SC2_TYPE(PaintedLayerHeader), SC2_TYPE(ShaderCacheHeader),     SC2_TYPE(ShaderCacheIndexHeader),
};
#undef SC2_TYPE

std::string_view base_of(std::string_view t) { return t.substr(0, t.find('[')); }
bool is_array(std::string_view t) { return t.find('[') != t.npos; }
const Type* find_type(std::string_view t) {
    for (const Type& k : types)
        if (k.name == base_of(t)) return &k;
    return nullptr;
}
std::size_t scalar_size(std::string_view b) {
    if (b == "u8" || b == "i8" || b == "char" || b == "bytes") return 1;
    if (b == "u16" || b == "i16") return 2;
    if (b == "u32" || b == "i32" || b == "f32") return 4;
    if (b == "u64" || b == "i64") return 8;
    return 0;
}
bool applies(const fmt::field_info& f, std::uint32_t v) { return f.since <= v && v <= f.until; }
std::string_view read_name(const fmt::field_info& f) { return f.name.empty() ? std::string_view("(skipped)") : f.name; }

// Bytes that one element takes in this version; 0 if it depends on the data.
std::size_t fixed_size(const Type& t, std::uint32_t version) {
    std::size_t n = 0;
    for (const auto& f : t.fields) {
        if (!applies(f, version)) continue;
        if (f.size == 0) return 0;
        n += f.size;
    }
    return n;
}

// ---- output ----
// Text from a file never reaches the terminal unescaped.
std::string escaped(Bytes b, std::size_t most) {
    std::string out = "\"";
    for (std::size_t i = 0; i < b.size() && i < most; ++i) {
        const auto ch = std::to_integer<unsigned>(b[i]);
        if (ch == '"' || ch == '\\') out += '\\';
        if (ch >= 0x20 && ch != 0x7F) {
            out += static_cast<char>(ch);
        } else {
            char buf[8];
            std::snprintf(buf, sizeof buf, "\\x%02x", ch);
            out += buf;
        }
    }
    out += '"';
    if (b.size() > most) out += "...";
    return out;
}

std::string hex(Bytes b, std::size_t most) {
    std::string out;
    for (std::size_t i = 0; i < b.size() && i < most; ++i) {
        char buf[4];
        std::snprintf(buf, sizeof buf, "%02x ", std::to_integer<unsigned>(b[i]));
        out += buf;
    }
    if (!out.empty()) out.pop_back();
    if (b.size() > most) out += " ..";
    return out;
}

std::uint64_t little(Bytes b) {
    std::uint64_t v = 0;
    for (std::size_t i = b.size(); i-- > 0;) v = v << 8 | std::to_integer<std::uint64_t>(b[i]);
    return v;
}

std::string number(std::string_view base, Bytes b) {
    const std::uint64_t u = little(b);
    char buf[64];
    if (base == "f32") {
        std::snprintf(buf, sizeof buf, "%g", static_cast<double>(std::bit_cast<float>(static_cast<std::uint32_t>(u))));
    } else if (base.starts_with('i')) {
        const unsigned shift = 64 - 8 * static_cast<unsigned>(b.size());
        std::snprintf(buf, sizeof buf, "%" PRId64, static_cast<std::int64_t>(u << shift) >> shift);
    } else {
        std::snprintf(buf, sizeof buf, "%" PRIu64, u);
        std::string out = buf;
        const bool text = b.size() == 4 && std::all_of(b.begin(), b.end(), [](std::byte x) {
            const auto c = std::to_integer<unsigned>(x);
            return c > 0x20 && c < 0x7F;
        });
        if (text) out += " " + escaped(b, 4);
        return out;
    }
    return buf;
}

class Printer {
    Bytes data_;
    bool all_;
    int muted_ = 0;

public:
    static constexpr std::size_t shown = 3;  // elements of an array that are printed without --all
    std::uint32_t version = 0;

    Printer(Bytes d, bool all) : data_(d), all_(all) {}
    [[nodiscard]] bool all() const { return all_; }

    void line(std::size_t off, const std::string& raw, const std::string& name, const std::string& value, std::string_view note) {
        if (muted_ != 0) return;
        std::printf("%08zx  %-26s  %-40s  %-28s  %.*s\n", off, raw.c_str(), name.c_str(), value.c_str(), static_cast<int>(note.size()),
                    note.data());
    }
    void element_begin(std::size_t i) {
        if (!all_ && i >= shown) ++muted_;
    }
    void element_end(std::size_t i) {
        if (!all_ && i >= shown) --muted_;
    }
    void array_end(std::size_t off, const std::string& name, std::size_t count) {
        if (!all_ && count > shown) line(off, "..", name, "(" + std::to_string(count - shown) + " more, --all)", "");
    }

    // One field whose bytes are [off, off + n). The caller has checked that they are inside the data.
    void leaf(const fmt::field_info& f, const std::string& name, std::size_t off, std::size_t n) {
        const Bytes b = data_.subspan(off, n);
        const std::string_view base = base_of(f.type);
        const std::size_t most = all_ ? b.size() : 64;
        std::string value;
        if (base == "strz") {
            value = escaped(b.empty() ? b : b.first(b.size() - 1), most);
        } else if (base == "str16") {
            const bool extended = b.size() > 2 && little(b.first(2)) != 0 && b[2] == std::byte{0};
            value = escaped(b.subspan(std::min<std::size_t>(extended ? 5 : 2, b.size())), most);
        } else if (base == "char") {
            const auto end = std::find(b.begin(), b.end(), std::byte{0});
            value = escaped(b.first(static_cast<std::size_t>(end - b.begin())), most);
        } else if (base == "bytes") {
            value = std::to_string(b.size()) + " bytes";
        } else if (const std::size_t w = scalar_size(base); w != 0 && b.size() % w == 0 && (is_array(f.type) || b.size() == w)) {
            const std::size_t count = b.size() / w, limit = all_ ? count : std::min<std::size_t>(count, 4);
            for (std::size_t i = 0; i < limit; ++i) value += (i ? ", " : "") + number(base, b.subspan(i * w, w));
            if (count > limit) value += ", .. (" + std::to_string(count) + " values)";
        } else {
            value = std::to_string(b.size()) + " bytes";
        }
        if ((f.name == "version" || f.name == "format_version") && b.size() == 4) version = static_cast<std::uint32_t>(little(b));
        line(off, hex(b, all_ && base != "bytes" ? b.size() : 8), name, value, f.note);
    }

    // A wire record, or a parsed structure with only fixed positions, starting at off.
    void record(const Type& t, const std::string& prefix, std::size_t off) {
        for (const auto& f : t.fields) {
            if (!applies(f, version) || f.size == 0) continue;
            leaf(f, prefix + std::string(read_name(f)), off, f.size);
            off += f.size;
        }
    }
    void records(const Type& t, const std::string& name, std::size_t off, std::size_t n) {
        const std::size_t each = fixed_size(t, version);
        const std::size_t count = each == 0 ? 0 : n / each;
        const std::size_t printed = all_ ? count : std::min(count, shown);
        for (std::size_t i = 0; i < printed; ++i) record(t, name + "[" + std::to_string(i) + "].", off + i * each);
        array_end(off + printed * each, name, count);
    }
};

// ---- the reads of the parser, matched against the field tables ----
struct Read {
    bool element;  // the start of one element of a repeated array
    std::string_view name;
    std::size_t offset, size;
};

struct Recorder final : fmt::tracer {
    std::vector<Read> reads;
    void field(std::string_view name, std::size_t offset, std::size_t size) noexcept override { reads.push_back({false, name, offset, size}); }
    void element(std::string_view name) noexcept override { reads.push_back({true, name, 0, 0}); }
};

class TraceWalk {
    const std::vector<Read>& r_;
    Printer& out_;
    std::size_t i_ = 0, at_ = 0;

    bool next(std::string_view name, bool element) const { return i_ < r_.size() && r_[i_].element == element && r_[i_].name == name; }
    const Read& take() {
        const Read& r = r_[i_++];
        if (!r.element) at_ = r.offset + r.size;
        return r;
    }

public:
    TraceWalk(const std::vector<Read>& r, Printer& o) : r_(r), out_(o) {}

    void walk(Fields fields, const std::string& prefix) {
        for (const auto& f : fields) {
            if (!applies(f, out_.version)) continue;
            const std::string_view key = read_name(f);
            const std::string name = prefix + std::string(key);
            if (const Type* t = find_type(f.type)) {
                if (next(key, false)) {  // records, read in one piece
                    const Read& r = take();
                    if (is_array(f.type)) out_.records(*t, name, r.offset, r.size);
                    else out_.record(*t, name + ".", r.offset);
                } else if (!is_array(f.type)) {
                    walk(t->fields, name + ".");
                } else {
                    std::size_t n = 0;
                    for (; next(key, true); ++n) {
                        take();
                        out_.element_begin(n);
                        walk(t->fields, name + "[" + std::to_string(n) + "].");
                        out_.element_end(n);
                    }
                    out_.array_end(at_, name, n);
                }
            } else if (next(key, true)) {  // repeated strings
                std::size_t n = 0;
                for (; next(key, true); ++n) {
                    take();
                    out_.element_begin(n);
                    if (next(key, false)) {
                        const Read& r = take();
                        out_.leaf(f, name + "[" + std::to_string(n) + "]", r.offset, r.size);
                    }
                    out_.element_end(n);
                }
                out_.array_end(at_, name, n);
            } else if (next(key, false)) {
                const Read first = take();
                std::size_t size = first.size;
                // an array of numbers is read number by number
                if (is_array(f.type))
                    while (next(key, false) && (f.size == 0 || size < f.size)) size += take().size;
                out_.leaf(f, name, first.offset, size);
            }
        }
    }
    // Reads that no field table accounts for: a fault in this tool or in the tables.
    bool leftover() {
        bool any = false;
        for (; i_ < r_.size(); ++i_) {
            if (r_[i_].element) continue;
            out_.line(r_[i_].offset, "", std::string(r_[i_].name), std::to_string(r_[i_].size) + " bytes", "NOT IN THE FIELD TABLES");
            any = true;
        }
        return any;
    }
};

// ---- one format ----
struct Options {
    bool all = false;
    std::string format;
    std::uint32_t grid_x = 0, grid_y = 0, cache_version = 0;
};

const char* code_name(fmt::errc c) {
    switch (c) {
        case fmt::errc::truncated: return "truncated";
        case fmt::errc::bad_magic: return "bad_magic";
        case fmt::errc::bad_version: return "bad_version";
        case fmt::errc::bad_value: return "bad_value";
        case fmt::errc::limit_exceeded: return "limit_exceeded";
        case fmt::errc::trailing_bytes: return "trailing_bytes";
        case fmt::errc::not_found: return "not_found";
        case fmt::errc::read_failed: return "read_failed";
    }
    return "?";
}

int finish(Bytes data, const std::optional<fmt::error>& e) {
    if (!e) {
        std::printf("ok: %zu of %zu bytes\n", data.size(), data.size());
        return 0;
    }
    std::printf("error: code=%s offset=%zu field=%.*s\n", code_name(e->code), e->offset, static_cast<int>(e->field.size()), e->field.data());
    return 1;
}

template <class T>
void print_fields(Bytes data, const typename T::params& p, Printer& out) {
    Recorder rec;
    fmt::cursor c(data);
    c.trace(&rec);
    T value{};
    parse(c, value, p);
    TraceWalk walk(rec.reads, out);
    walk.walk(fmt::fields<T>, "");
    walk.leftover();
}

template <class T>
int inspect(Bytes data, const Options& o, const typename T::params& p) {
    std::size_t used = 0;
    const auto prefix = fmt::read_prefix<T>(data, used, p);
    std::optional<fmt::error> err;
    if (!prefix) {
        err = prefix.err();
    } else if (used != data.size()) {
        err = fmt::error{fmt::errc::trailing_bytes, used, "end"};
    }
    Printer out(data, o.all);
    print_fields<T>(data, p, out);
    return finish(data, err);
}

// The shader cache is addressed by offsets, not read in sequence, so its positions come from the parsed values.
int inspect_shader_cache(Bytes data, const Options& o) {
    fmt::ShaderCache::params p;
    if (o.cache_version != 0) p.cache_version = o.cache_version;
    const auto r = fmt::read<fmt::ShaderCache>(data, p);
    Printer out(data, o.all);
    if (data.size() >= sizeof(fmt::ShaderCacheHeader)) out.record(*find_type("ShaderCacheHeader"), "header.", 0);
    if (!r) return finish(data, r.err());
    const auto& h = r->header;
    if (h.sec1_size != 0) out.line(h.sec1_offset, hex(data.subspan(h.sec1_offset, h.sec1_size), 8), "section1", std::to_string(h.sec1_size) + " bytes", "");
    std::size_t at = h.index_offset, blob = h.blob_offset;
    for (std::size_t i = 0; i < r->entries.size(); ++i) {
        const auto& e = r->entries[i];
        const std::string name = "entries[" + std::to_string(i) + "].";
        const std::size_t size = 12 + (e.header.tail_len_and_blob_size & 0xFFu), head = sizeof e.header + e.key.size();
        out.element_begin(i);
        out.record(*find_type("ShaderCacheIndexHeader"), name + "header.", at);
        out.line(at + sizeof e.header, hex(data.subspan(at + sizeof e.header, e.key.size()), 8), name + "key", std::to_string(e.key.size()) + " bytes", "");
        if (size > head) out.line(at + head, hex(data.subspan(at + head, size - head), 8), name + "(rest of record)", std::to_string(size - head) + " bytes", "no field table");
        out.line(blob, hex(data.subspan(blob, e.blob.size()), 8), name + "blob", std::to_string(e.blob.size()) + " bytes", "");
        out.element_end(i);
        at += size;
        blob += e.blob.size();
    }
    out.array_end(at, "entries", r->entries.size());
    return finish(data, std::nullopt);
}

template <class T>
int plain(Bytes d, const Options& o) {
    return inspect<T>(d, o, {});
}

struct Format {
    std::string_view name, file;  // file: the name in lower case; a leading '*' matches any stem
    int (*run)(Bytes, const Options&);
    bool grid = false;
};
const Format formats[] = {
    {"MapInfo", "mapinfo", plain<fmt::MapInfo>},
    {"DocumentHeader", "documentheader", plain<fmt::DocumentHeader>},
    {"VersionFile", "*.version", plain<fmt::VersionFile>},
    {"T3HeightMap", "t3heightmap", plain<fmt::T3HeightMap>},
    {"T3CellFlags", "t3cellflags", plain<fmt::T3CellFlags>},
    {"T3FluffDoodad", "t3fluffdoodad", plain<fmt::T3FluffDoodad>},
    {"T3HardTile", "t3hardtile", plain<fmt::T3HardTile>},
    {"T3Water", "t3water", plain<fmt::T3Water>},
    {"T3VertCol", "t3vertcol", plain<fmt::T3VertCol>},
    {"T3TextureMasks", "t3texturemasks", plain<fmt::T3TextureMasks>},
    {"T3SyncCliffLevel", "t3syncclifflevel", [](Bytes d, const Options& o) {
         return inspect<fmt::T3SyncCliffLevel>(d, o, {o.grid_x, o.grid_y});
     }, true},
    {"T3SyncHeightMap", "t3syncheightmap", [](Bytes d, const Options& o) {
         return inspect<fmt::T3SyncHeightMap>(d, o, {o.grid_x + 1, o.grid_y + 1});
     }, true},
    {"T3SyncTextureInfo", "t3synctextureinfo", plain<fmt::T3SyncTextureInfo>},
    {"PaintedLayer", "paintedpathinglayer", plain<fmt::PaintedLayer>},
    {"PaintedLayer", "paintedcreeplayer", plain<fmt::PaintedLayer>},
    {"ShaderCache", "usercache.bin", inspect_shader_cache},
    {"ShaderCache", "baselinecache.bin", inspect_shader_cache},
    {"ShaderCache", "deltacache.bin", inspect_shader_cache},
};

std::string lower(std::string s) {
    for (char& c : s)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return s;
}

const Format* by_file(const std::filesystem::path& path) {
    const std::string n = lower(path.filename().string());
    for (const Format& f : formats) {
        const std::string file = lower(std::string(f.file));
        if (file.starts_with('*') ? n.ends_with(file.substr(1)) : n == file) return &f;
    }
    return nullptr;
}

bool load(const std::filesystem::path& path, std::vector<std::byte>& out) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(path, ec)) return false;
    const auto size = std::filesystem::file_size(path, ec);
    if (ec || size > (std::uint64_t{1} << 30)) return false;
    out.resize(static_cast<std::size_t>(size));
    std::ifstream in(path, std::ios::binary);
    return static_cast<bool>(in.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(out.size())));
}

int run_data(const std::string& shown, Bytes data, const Format& f, const Options& o) {
    if (f.grid && (o.grid_x == 0 || o.grid_y == 0)) {
        std::fprintf(stderr, "sc2-inspect: %s needs the terrain grid size in cells: --grid WxH\n", shown.c_str());
        return 2;
    }
    std::printf("== %s: %.*s, %zu bytes\n%-8s  %-26s  %-40s  %-28s  %s\n",
                escaped(std::as_bytes(std::span(shown.data(), shown.size())), shown.size()).c_str(), static_cast<int>(f.name.size()),
                f.name.data(), data.size(), "offset", "bytes", "field", "value", "note");
    return f.run(data, o);
}

int run_file(const std::filesystem::path& path, const Format& f, const Options& o) {
    std::vector<std::byte> data;
    if (!load(path, data)) {
        std::fprintf(stderr, "sc2-inspect: cannot read %s\n", path.string().c_str());
        return 2;
    }
    return run_data(path.string(), data, f, o);
}

void grid_from(const fmt::MapInfo& m, Options& o) {
    o.grid_x = m.core.map_width;
    o.grid_y = m.core.map_height;
    std::printf("grid %ux%u from MapInfo\n", o.grid_x, o.grid_y);
}

#ifdef SC2_INSPECT_ARCHIVES
// An archive has no list of its files here, so the names of the formats are asked for. For *.version: the names that occur in maps.
template <sc2::explaining_source S>
int run_source(const std::string& shown, const S& files, Options o) {
    if (o.grid_x == 0)
        if (const auto m = sc2::read_from<fmt::MapInfo>(files, "MapInfo")) grid_from(*m, o);
    int worst = 0, seen = 0;
    const auto one = [&](const std::string& name, const Format& f) {
        const auto data = files.read(name);
        if (!data && data.err().code == fmt::errc::not_found) return;
        ++seen;
        if (data) {
            worst = std::max(worst, run_data(shown + "/" + name, std::as_bytes(std::span(*data)), f, o));
        } else {
            std::fprintf(stderr, "sc2-inspect: cannot read %s/%s: %s\n", shown.c_str(), name.c_str(), code_name(data.err().code));
            worst = 2;
        }
    };
    for (const Format& f : formats) {
        if (!f.file.starts_with('*')) {
            one(std::string(f.file), f);
        } else {
            for (const char* stem : {"mapinfo", "documentheader", "documentinfo", "gamedata", "gametext", "triggers", "t3terrain", "regions", "objects",
                                     "customai", "fontstyles", "descindex"})
                one(stem + std::string(f.file.substr(1)), f);
        }
    }
    if (seen == 0) std::fprintf(stderr, "sc2-inspect: no supported file in %s\n", shown.c_str());
    return seen == 0 ? 2 : worst;
}

int run_archive(const std::string& path, const Options& o) {
    std::string why;
    const auto archive = sc2::mpq_source::open(path, sc2::default_file_limit, &why);
    if (!archive) {
        std::fprintf(stderr, "sc2-inspect: cannot open %s: %s\n", path.c_str(), why.c_str());
        return 2;
    }
    return run_source(path, *archive, o);
}
#endif

bool is_archive(const std::filesystem::path& path) {
    const std::string n = lower(path.extension().string());
    return n == ".sc2map" || n == ".sc2mod" || n == ".mpq";
}

int run_folder(const std::filesystem::path& dir, Options o) {
    std::vector<std::filesystem::path> files;
    std::error_code ec;
    for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec))
        if (by_file(it->path()) != nullptr) files.push_back(it->path());
    if (ec || files.empty()) {
        std::fprintf(stderr, "sc2-inspect: no supported file in %s\n", dir.string().c_str());
        return 2;
    }
    std::sort(files.begin(), files.end());
    // Without --grid, the size of the terrain is taken from the folder's MapInfo.
    if (o.grid_x == 0) {
        for (const auto& p : files) {
            std::vector<std::byte> data;
            if (lower(p.filename().string()) != "mapinfo" || !load(p, data)) continue;
            if (const auto m = fmt::read<fmt::MapInfo>(data)) grid_from(*m, o);
        }
    }
    int worst = 0;
    for (const auto& p : files) worst = std::max(worst, run_file(p, *by_file(p), o));
    return worst;
}

bool number_arg(std::string_view s, std::uint32_t& out) {
    const auto r = std::from_chars(s.data(), s.data() + s.size(), out);
    return r.ec == std::errc{} && r.ptr == s.data() + s.size();
}

int usage() {
    std::fputs("usage: sc2-inspect [--all] [--format NAME] [--grid WxH] [--cache-version N] <file, folder or archive>...\nformats:", stderr);
    std::string_view last;
    for (const Format& f : formats) {
        if (f.name != last) std::fprintf(stderr, " %.*s", static_cast<int>(f.name.size()), f.name.data());
        last = f.name;
    }
    std::fputs("\n", stderr);
    return 2;
}

}  // namespace

int main(int argc, char** argv) {
    Options o;
    std::vector<std::filesystem::path> paths;
    for (int i = 1; i < argc; ++i) {
        const std::string_view a = argv[i];
        if (a == "--all") {
            o.all = true;
        } else if (a == "--format" && i + 1 < argc) {
            o.format = lower(argv[++i]);
        } else if (a == "--grid" && i + 1 < argc) {
            const std::string_view g = argv[++i];
            const auto x = g.find('x');
            // 256: the largest map that MapInfo allows
            if (x == g.npos || !number_arg(g.substr(0, x), o.grid_x) || !number_arg(g.substr(x + 1), o.grid_y) || o.grid_x == 0 ||
                o.grid_y == 0 || o.grid_x > 256 || o.grid_y > 256)
                return usage();
        } else if (a == "--cache-version" && i + 1 < argc) {
            if (!number_arg(argv[++i], o.cache_version)) return usage();
        } else if (a.starts_with("--")) {
            return usage();
        } else {
            paths.emplace_back(argv[i]);
        }
    }
    if (paths.empty()) return usage();
    const Format* forced = nullptr;
    if (!o.format.empty()) {
        for (const Format& f : formats)
            if (lower(std::string(f.name)) == o.format) {
                forced = &f;
                break;
            }
        if (forced == nullptr) return usage();
    }
    int worst = 0;
    for (const auto& p : paths) {
        std::error_code ec;
        if (std::filesystem::is_directory(p, ec)) {
            worst = std::max(worst, forced ? usage() : run_folder(p, o));
        } else if (const Format* f = forced ? forced : by_file(p)) {
            worst = std::max(worst, run_file(p, *f, o));
        } else if (is_archive(p)) {
#ifdef SC2_INSPECT_ARCHIVES
            worst = std::max(worst, run_archive(p.string(), o));
#else
            std::fprintf(stderr, "sc2-inspect: %s is an archive; build with SC2_SDK_WITH_WHITEOUT=ON or unpack it\n", p.string().c_str());
            worst = 2;
#endif
        } else {
            std::fprintf(stderr, "sc2-inspect: unknown file name %s, use --format\n", p.string().c_str());
            worst = 2;
        }
    }
    return worst;
}
