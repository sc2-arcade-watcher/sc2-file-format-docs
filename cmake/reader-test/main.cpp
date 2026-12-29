// SPDX-License-Identifier: MIT
// reader_test [name]: runs one test, or all of them. Also counts allocations; the replaced operators live here, away from the containers.
#include "test.hpp"

#include <cstdlib>
#include <cstring>
#include <new>

int failures = 0;
std::size_t largest_allocation = 0;
std::string context;

// https://en.cppreference.com/w/cpp/memory/new/operator_new#Global_replacements
void* operator new(std::size_t n) {
    if (n > largest_allocation) largest_allocation = n;
    if (void* p = std::malloc(n != 0 ? n : 1)) return p;
    std::abort();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

int main(int argc, char** argv) {
    static constexpr struct {
        const char* name;
        void (*run)();
    } tests[] = {
        {"core", test_core},
        {"helpers", test_helpers},
        {"document_header", test_document_header},
        {"map_info", test_map_info},
        {"painted_layer", test_painted_layer},
        {"shader_cache", test_shader_cache},
        {"t3_cell_flags", test_t3_cell_flags},
        {"t3_fluff_doodad", test_t3_fluff_doodad},
        {"t3_hard_tile", test_t3_hard_tile},
        {"t3_height_map", test_t3_height_map},
        {"t3_sync_cliff_level", test_t3_sync_cliff_level},
        {"t3_sync_height_map", test_t3_sync_height_map},
        {"t3_sync_texture_info", test_t3_sync_texture_info},
        {"t3_texture_masks", test_t3_texture_masks},
        {"t3_vert_col", test_t3_vert_col},
        {"t3_water", test_t3_water},
        {"version_file", test_version_file},
    };
    int ran = 0;
    for (const auto& t : tests) {
        if (argc > 1 && std::strcmp(argv[1], t.name) != 0) continue;
        const int before = failures;
        t.run();
        std::printf("%s: %s\n", t.name, failures == before ? "ok" : "FAILED");
        ++ran;
    }
    if (ran == 0) std::fprintf(stderr, "no test with this name\n");
    return failures == 0 && ran != 0 ? 0 : 1;
}
