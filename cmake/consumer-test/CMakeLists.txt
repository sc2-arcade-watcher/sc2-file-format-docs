# SPDX-License-Identifier: MIT
# A project of its own that uses the installed package. It refers to nothing else in this source tree.
#
#     cmake -S cmake/consumer-test -B build-consumer -DCMAKE_PREFIX_PATH=<install prefix>
#     cmake --build build-consumer --config Release
#     ctest --test-dir build-consumer -C Release --output-on-failure
cmake_minimum_required(VERSION 3.16...4.1)
project(sc2_sdk_consumer_test LANGUAGES CXX)

# https://cmake.org/cmake/help/latest/command/find_package.html
find_package(sc2_sdk 0.1 CONFIG REQUIRED)

add_executable(read_height_map read_height_map.cpp)
target_link_libraries(read_height_map PRIVATE sc2::sdk)
set_target_properties(read_height_map PROPERTIES CXX_EXTENSIONS OFF)

# https://cmake.org/cmake/help/latest/command/add_test.html
enable_testing()
add_test(NAME read_height_map COMMAND read_height_map)
