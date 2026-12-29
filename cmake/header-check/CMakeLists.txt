# SPDX-License-Identifier: MIT
# Compiles every header of include/sc2 on its own: the type headers (*.h) as C++17, the others (*.hpp) as C++20.
# Then links two files that both include everything, which finds definitions that are not inline.
# A 32-bit build checks include/sc2/format and include/sc2/bsn only: the type headers describe the x86-64 client.
#
#     cmake -S cmake/header-check -B build-headers && cmake --build build-headers
#
# SC2_HEADER_ROOT          folder that holds sc2/ (default: the source tree; may be an installed include folder)
# SC2_CHECK_WINDOWS_H=ON   Windows only: include <windows.h> first, without NOMINMAX
cmake_minimum_required(VERSION 3.20...4.1)
project(sc2_sdk_header_check LANGUAGES CXX)

set(SC2_HEADER_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../include" CACHE PATH "Folder that holds sc2/")
option(SC2_CHECK_WINDOWS_H "Include <windows.h> before each header" OFF)
if(SC2_CHECK_WINDOWS_H AND NOT WIN32)
  message(FATAL_ERROR "SC2_CHECK_WINDOWS_H needs a Windows target")
endif()

# https://cmake.org/cmake/help/latest/prop_tgt/CXX_STANDARD.html
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# https://cmake.org/cmake/help/latest/variable/MSVC.html
if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Werror -fno-exceptions)
endif()

# https://cmake.org/cmake/help/latest/command/file.html#glob-recurse
file(GLOB_RECURSE headers CONFIGURE_DEPENDS RELATIVE "${SC2_HEADER_ROOT}"
  "${SC2_HEADER_ROOT}/sc2/*.h" "${SC2_HEADER_ROOT}/sc2/*.hpp")
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
  list(FILTER headers INCLUDE REGEX "^sc2/(format|bsn)/")
endif()
if(NOT headers)
  message(FATAL_ERROR "No headers found under ${SC2_HEADER_ROOT}/sc2")
endif()
list(SORT headers)

set(prelude "")
if(SC2_CHECK_WINDOWS_H)
  set(prelude "#include <windows.h>\n")
endif()

set(units_17 "")
set(units_20 "")
set(all_includes "${prelude}")
foreach(header IN LISTS headers)
  string(MAKE_C_IDENTIFIER "${header}" id)
  set(unit "${CMAKE_CURRENT_BINARY_DIR}/units/${id}.cpp")
  # Included twice: a header must also survive that. file(CONFIGURE) rewrites only on a change.
  file(CONFIGURE OUTPUT "${unit}" CONTENT "${prelude}#include <${header}>\n#include <${header}>\n" @ONLY)
  if(header MATCHES "\\.h$")
    list(APPEND units_17 "${unit}")
  else()
    list(APPEND units_20 "${unit}")
  endif()
  string(APPEND all_includes "#include <${header}>\n")
endforeach()

foreach(std IN ITEMS 17 20)
  if(units_${std})
    add_library(headers_cxx${std} OBJECT ${units_${std}})
    set_target_properties(headers_cxx${std} PROPERTIES CXX_STANDARD ${std})
    target_include_directories(headers_cxx${std} PRIVATE "${SC2_HEADER_ROOT}")
  endif()
endforeach()

file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/units/link_a.cpp" CONTENT "${all_includes}" @ONLY)
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/units/link_b.cpp" CONTENT "${all_includes}int main() {}\n" @ONLY)
add_executable(headers_link
  "${CMAKE_CURRENT_BINARY_DIR}/units/link_a.cpp" "${CMAKE_CURRENT_BINARY_DIR}/units/link_b.cpp")
set_target_properties(headers_link PROPERTIES CXX_STANDARD 20)
target_include_directories(headers_link PRIVATE "${SC2_HEADER_ROOT}")

list(LENGTH units_17 n17)
list(LENGTH units_20 n20)
message(STATUS "Headers checked: ${n17} as C++17, ${n20} as C++20")
