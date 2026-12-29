// SPDX-License-Identifier: MIT
// Version of this SDK and the client build that it describes. C++17.
// CMakeLists.txt reads the version from the three macros below.
#pragma once

#define SC2_SDK_VERSION_MAJOR 0
#define SC2_SDK_VERSION_MINOR 1
#define SC2_SDK_VERSION_PATCH 0

namespace sc2 {

// StarCraft II client build that the layouts, readers and catalogs were taken from.
inline constexpr unsigned sdk_client_build = 96921;

}  // namespace sc2
