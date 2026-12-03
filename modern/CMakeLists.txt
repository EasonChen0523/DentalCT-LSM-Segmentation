cmake_minimum_required(VERSION 3.16)
project(lsm_modern LANGUAGES CXX)

# C++17 port of the practical level-set step and ImprovedLevelSetMethod_Singled.
# The Visual Studio 2005 tree under src/ is not a build input.

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(lsm_apply_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

add_library(lsm
  src/level_set.cpp
  src/pgm.cpp
)
target_include_directories(lsm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
lsm_apply_warnings(lsm)

add_executable(lsm_segment apps/lsm_segment.cpp)
target_link_libraries(lsm_segment PRIVATE lsm)
set_target_properties(lsm_segment PROPERTIES OUTPUT_NAME lsm-segment)
lsm_apply_warnings(lsm_segment)

include(CTest)
if(BUILD_TESTING)
  add_executable(lsm_tests tests/test_level_set.cpp)
  target_link_libraries(lsm_tests PRIVATE lsm)
  lsm_apply_warnings(lsm_tests)
  add_test(NAME lsm_tests COMMAND lsm_tests $<TARGET_FILE:lsm_segment>)
endif()
