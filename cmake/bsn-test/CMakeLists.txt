# SPDX-License-Identifier: MIT
# Tests of the readers in include/sc2/bsn against the installed package. All files are made in memory; no game data is used.
#
#     cmake -S cmake/bsn-test -B build-bsn -DCMAKE_PREFIX_PATH=<install prefix>
#     cmake --build build-bsn --config Release
#     ctest --test-dir build-bsn -C Release --output-on-failure
cmake_minimum_required(VERSION 3.16...4.1)
project(sc2_sdk_bsn_test LANGUAGES CXX)

# MAJOR.MINOR of the source tree, so that a package of another version is refused.
# https://cmake.org/cmake/help/latest/command/file.html#strings
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../../include/sc2/version.hpp" wanted REGEX "^#define SC2_SDK_VERSION_(MAJOR|MINOR)[ \t]")
# https://cmake.org/cmake/help/latest/command/string.html#regex-replace
string(REGEX REPLACE "#define SC2_SDK_VERSION_[A-Z]+[ \t]+([0-9]+)[^;]*" "\\1" wanted "${wanted}")
# https://cmake.org/cmake/help/latest/command/list.html#join
list(JOIN wanted "." wanted)

# https://cmake.org/cmake/help/latest/command/find_package.html
find_package(sc2_sdk ${wanted} CONFIG REQUIRED)

# https://cmake.org/cmake/help/latest/command/add_test.html
enable_testing()
foreach(name IN ITEMS bindings read_files)
  add_executable(${name} ${name}.cpp)
  target_link_libraries(${name} PRIVATE sc2::sdk)
  set_target_properties(${name} PROPERTIES CXX_EXTENSIONS OFF)
  # https://cmake.org/cmake/help/latest/variable/MSVC.html
  if(MSVC)
    target_compile_options(${name} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fno-exceptions)
  endif()
  add_test(NAME bsn_${name} COMMAND ${name})
endforeach()
