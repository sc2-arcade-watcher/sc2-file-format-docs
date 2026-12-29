# SPDX-License-Identifier: MIT
# StarCraft II SDK: header-only. Target sc2::sdk, package name sc2_sdk.
#
#     find_package(sc2_sdk CONFIG REQUIRED)        # after `cmake --install`
#     target_link_libraries(app PRIVATE sc2::sdk)  # add_subdirectory() and FetchContent give the same target
#
# https://cmake.org/cmake/help/latest/command/cmake_minimum_required.html
cmake_minimum_required(VERSION 3.16...4.1)

# The version is written in one place, include/sc2/version.hpp, and read from there.
set(sc2_sdk_version_header "${CMAKE_CURRENT_SOURCE_DIR}/include/sc2/version.hpp")
if(NOT EXISTS "${sc2_sdk_version_header}")
  message(FATAL_ERROR "sc2_sdk: ${sc2_sdk_version_header} not found; the version is read from it")
endif()
foreach(part IN ITEMS MAJOR MINOR PATCH)
  set(sc2_sdk_define "^#define SC2_SDK_VERSION_${part}[ \t]+([0-9]+)([ \t]|$)")
  # https://cmake.org/cmake/help/latest/command/file.html#strings
  file(STRINGS "${sc2_sdk_version_header}" sc2_sdk_line REGEX "${sc2_sdk_define}")
  # https://cmake.org/cmake/help/latest/command/if.html#matches
  if(NOT sc2_sdk_line MATCHES "${sc2_sdk_define}")
    message(FATAL_ERROR "sc2_sdk: no line '#define SC2_SDK_VERSION_${part} <number>' in ${sc2_sdk_version_header}")
  endif()
  set(sc2_sdk_version_${part} "${CMAKE_MATCH_1}")
endforeach()
# Configure again when the header changes.
# https://cmake.org/cmake/help/latest/prop_dir/CMAKE_CONFIGURE_DEPENDS.html
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${sc2_sdk_version_header}")

# https://cmake.org/cmake/help/latest/command/project.html
project(sc2_sdk VERSION ${sc2_sdk_version_MAJOR}.${sc2_sdk_version_MINOR}.${sc2_sdk_version_PATCH} LANGUAGES CXX)

# https://cmake.org/cmake/help/latest/command/option.html
option(SC2_SDK_BUILD_EXAMPLES "Build the programs in examples/" OFF)
# On only when this is the project being built, so that `cmake --install` of a project that includes the SDK does not install its files.
# https://cmake.org/cmake/help/latest/variable/CMAKE_SOURCE_DIR.html
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(sc2_sdk_top_level ON)
else()
  set(sc2_sdk_top_level OFF)
endif()
option(SC2_SDK_INSTALL "Install the headers and the CMake package" ${sc2_sdk_top_level})
option(SC2_SDK_WITH_WHITEOUT "Build the WhiteoutLib adapter in adapters/whiteout/ (target sc2::sdk_whiteout)" OFF)

# https://cmake.org/cmake/help/latest/module/GNUInstallDirs.html
include(GNUInstallDirs)

# https://cmake.org/cmake/help/latest/command/add_library.html#interface-libraries
add_library(sc2_sdk INTERFACE)
add_library(sc2::sdk ALIAS sc2_sdk)
set_target_properties(sc2_sdk PROPERTIES EXPORT_NAME sdk)
# https://cmake.org/cmake/help/latest/manual/cmake-compile-features.7.html#requiring-language-standards
target_compile_features(sc2_sdk INTERFACE cxx_std_20)
# https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html#genex:BUILD_INTERFACE
target_include_directories(sc2_sdk INTERFACE
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

if(SC2_SDK_INSTALL)
  # Install: the headers of include/sc2 and the package files. Nothing else from the source tree.
  # https://cmake.org/cmake/help/latest/command/install.html
  # https://cmake.org/cmake/help/latest/module/CMakePackageConfigHelpers.html
  include(CMakePackageConfigHelpers)
  # share/: a header-only package does not depend on the architecture.
  # https://cmake.org/cmake/help/latest/command/find_package.html#config-mode-search-procedure
  set(sc2_sdk_cmake_dir "${CMAKE_INSTALL_DATADIR}/cmake/sc2_sdk")

  install(DIRECTORY include/sc2
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
    PATTERN ".*" EXCLUDE)
  install(TARGETS sc2_sdk EXPORT sc2_sdkTargets)
  install(EXPORT sc2_sdkTargets NAMESPACE sc2:: DESTINATION "${sc2_sdk_cmake_dir}")

  configure_package_config_file(cmake/sc2_sdkConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/sc2_sdkConfig.cmake"
    INSTALL_DESTINATION "${sc2_sdk_cmake_dir}")
  write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/sc2_sdkConfigVersion.cmake"
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT)
  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/sc2_sdkConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/sc2_sdkConfigVersion.cmake"
    DESTINATION "${sc2_sdk_cmake_dir}")

  # This file is used in two repositories. sc2-sdk has the MIT text in LICENSE; in sc2-file-format-docs LICENSE is CC BY 4.0 (the pages)
  # and the MIT text is in LICENSE-MIT. So LICENSE-MIT wins where it exists.
  set(sc2_sdk_license LICENSE)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE-MIT")
    set(sc2_sdk_license LICENSE-MIT)
  endif()
  install(FILES "${sc2_sdk_license}" DESTINATION "${CMAKE_INSTALL_DOCDIR}")
endif()

# Optional parts. An option that is on for a folder that is not there is an error, not a silent skip.
# https://cmake.org/cmake/help/latest/command/add_subdirectory.html
function(sc2_sdk_check_part option folder)
  if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${folder}/CMakeLists.txt")
    message(FATAL_ERROR "${option} is ON, but ${folder}/CMakeLists.txt does not exist in this source tree. "
                        "Configure with -D${option}=OFF, or use a source tree that has ${folder}/.")
  endif()
endfunction()

if(SC2_SDK_WITH_WHITEOUT)
  sc2_sdk_check_part(SC2_SDK_WITH_WHITEOUT adapters/whiteout)
  add_subdirectory(adapters/whiteout)
endif()
if(SC2_SDK_BUILD_EXAMPLES)
  sc2_sdk_check_part(SC2_SDK_BUILD_EXAMPLES examples/sc2-inspect)
  add_subdirectory(examples/sc2-inspect)
endif()
