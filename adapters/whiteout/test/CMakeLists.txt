# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 Fernando Sahmkow
#
# Test of sc2::sdk_whiteout: a project of its own that adds the SDK with the adapter on. It needs an installed WhiteoutLib with MPQ support.
#
#     cmake -S adapters/whiteout/test -B build-whiteout -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<WhiteoutLib prefix>
#     cmake --build build-whiteout
#     ctest --test-dir build-whiteout --output-on-failure
cmake_minimum_required(VERSION 3.16...4.1)
project(sc2_sdk_whiteout_test LANGUAGES CXX)

# The SDK reads the option from this variable: https://cmake.org/cmake/help/latest/policy/CMP0077.html
set(SC2_SDK_WITH_WHITEOUT ON)
# https://cmake.org/cmake/help/latest/command/add_subdirectory.html
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../.." sdk)

add_executable(mpq_source_test mpq_source_test.cpp)
target_link_libraries(mpq_source_test PRIVATE sc2::sdk_whiteout)
set_target_properties(mpq_source_test PROPERTIES CXX_EXTENSIONS OFF)
# https://cmake.org/cmake/help/latest/command/target_compile_options.html
if(MSVC)
    target_compile_options(mpq_source_test PRIVATE /W4 /WX)
else()
    target_compile_options(mpq_source_test PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror)
endif()

# https://cmake.org/cmake/help/latest/command/add_test.html
enable_testing()
add_test(NAME mpq_source COMMAND mpq_source_test)
