# SPDX-License-Identifier: MIT
# A project of its own that uses the installed package. From this source tree it takes only the version number to ask for.
#
#     cmake -S cmake/consumer-test -B build-consumer -DCMAKE_PREFIX_PATH=<install prefix>
#     cmake --build build-consumer --config Release
#     ctest --test-dir build-consumer -C Release --output-on-failure
cmake_minimum_required(VERSION 3.16...4.1)
project(sc2_sdk_consumer_test LANGUAGES CXX)

# MAJOR.MINOR of the source tree, so that a package of another version is refused.
# https://cmake.org/cmake/help/latest/command/file.html#strings
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../../include/sc2/version.hpp" wanted REGEX "^#define SC2_SDK_VERSION_(MAJOR|MINOR)[ \t]")
# https://cmake.org/cmake/help/latest/command/string.html#regex-replace
string(REGEX REPLACE "#define SC2_SDK_VERSION_[A-Z]+[ \t]+([0-9]+)[^;]*" "\\1" wanted "${wanted}")
# https://cmake.org/cmake/help/latest/command/list.html#join
list(JOIN wanted "." wanted)

# https://cmake.org/cmake/help/latest/command/find_package.html
find_package(sc2_sdk ${wanted} CONFIG REQUIRED)

add_executable(read_height_map read_height_map.cpp)
target_link_libraries(read_height_map PRIVATE sc2::sdk)
set_target_properties(read_height_map PROPERTIES CXX_EXTENSIONS OFF)

# https://cmake.org/cmake/help/latest/command/add_test.html
enable_testing()
add_test(NAME read_height_map COMMAND read_height_map)
