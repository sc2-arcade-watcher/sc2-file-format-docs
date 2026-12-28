# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 Fernando Sahmkow
#
# sc2::sdk_whiteout: MPQ archives (.SC2Map, .SC2Mod) as a sc2::source, through WhiteoutLib. Added by the top-level CMakeLists.txt when
# SC2_SDK_WITH_WHITEOUT is on. Licence: LICENSE in this folder.

# A project that builds WhiteoutLib itself (add_subdirectory, FetchContent) already has its target; otherwise use an installed one.
# https://cmake.org/cmake/help/latest/command/find_package.html
if(TARGET whiteout_mpq)
    set(_sc2_whiteout_mpq whiteout_mpq)
else()
    find_package(WhiteoutLib CONFIG REQUIRED COMPONENTS mpq)
    set(_sc2_whiteout_mpq WhiteoutLib::whiteout_mpq)
endif()

# https://cmake.org/cmake/help/latest/command/add_library.html#interface-libraries
add_library(sc2_sdk_whiteout INTERFACE)
add_library(sc2::sdk_whiteout ALIAS sc2_sdk_whiteout)
target_include_directories(sc2_sdk_whiteout INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
target_link_libraries(sc2_sdk_whiteout INTERFACE sc2::sdk ${_sc2_whiteout_mpq})
