# SPDX-License-Identifier: MIT
# Tests for every reader in include/sc2/format, with the installed package. All files are built in memory from the format pages;
# there is no game data here. From this source tree it takes only the version number to ask for.
#
#     cmake -S cmake/reader-test -B build-readers -DCMAKE_PREFIX_PATH=<install prefix>
#     cmake --build build-readers --config Release
#     ctest --test-dir build-readers -C Release --output-on-failure
cmake_minimum_required(VERSION 3.16...4.1)
project(sc2_sdk_reader_test LANGUAGES CXX)

# MAJOR.MINOR of the source tree, so that a package of another version is refused.
# https://cmake.org/cmake/help/latest/command/file.html#strings
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../../include/sc2/version.hpp" wanted REGEX "^#define SC2_SDK_VERSION_(MAJOR|MINOR)[ \t]")
# https://cmake.org/cmake/help/latest/command/string.html#regex-replace
string(REGEX REPLACE "#define SC2_SDK_VERSION_[A-Z]+[ \t]+([0-9]+)[^;]*" "\\1" wanted "${wanted}")
# https://cmake.org/cmake/help/latest/command/list.html#join
list(JOIN wanted "." wanted)

# https://cmake.org/cmake/help/latest/command/find_package.html
find_package(sc2_sdk ${wanted} CONFIG REQUIRED)

add_executable(reader_test main.cpp support.cpp core.cpp documents.cpp map_info.cpp shader_cache.cpp terrain.cpp terrain_sync.cpp water.cpp)
target_link_libraries(reader_test PRIVATE sc2::sdk)
set_target_properties(reader_test PROPERTIES CXX_EXTENSIONS OFF)
# https://cmake.org/cmake/help/latest/variable/MSVC.html
if(MSVC)
  target_compile_options(reader_test PRIVATE /W4 /permissive-)
else()
  target_compile_options(reader_test PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror -fno-exceptions)
endif()

# One test per header. The names are those of the table in main.cpp.
# https://cmake.org/cmake/help/latest/command/add_test.html
enable_testing()
foreach(name IN ITEMS core helpers document_header map_info painted_layer shader_cache t3_cell_flags t3_fluff_doodad t3_hard_tile
        t3_height_map t3_sync_cliff_level t3_sync_height_map t3_sync_texture_info t3_texture_masks t3_vert_col t3_water version_file)
  add_test(NAME reader_${name} COMMAND reader_test ${name})
  # https://cmake.org/cmake/help/latest/prop_test/TIMEOUT.html
  set_tests_properties(reader_${name} PROPERTIES TIMEOUT 60)
endforeach()
