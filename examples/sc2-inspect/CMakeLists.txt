# Built from the top-level file when SC2_SDK_BUILD_EXAMPLES is on.
# https://cmake.org/cmake/help/latest/command/add_executable.html
add_executable(sc2-inspect main.cpp)
# https://cmake.org/cmake/help/latest/command/target_link_libraries.html
target_link_libraries(sc2-inspect PRIVATE sc2::sdk)
if(TARGET sc2::sdk_whiteout)  # SC2_SDK_WITH_WHITEOUT: archives too
  target_link_libraries(sc2-inspect PRIVATE sc2::sdk_whiteout)
  target_compile_definitions(sc2-inspect PRIVATE SC2_INSPECT_ARCHIVES)
endif()
