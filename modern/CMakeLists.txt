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

  add_executable(lsm_legacy_reference
    tests/test_legacy_reference.cpp
    tests/reference/legacy_level_set.cpp
  )
  target_link_libraries(lsm_legacy_reference PRIVATE lsm)
  target_include_directories(lsm_legacy_reference PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests/reference)
  lsm_apply_warnings(lsm_legacy_reference)
  # The copied 2011 bodies keep unused locals (the overload's int, Delta's A).
  if(MSVC)
    set_source_files_properties(tests/reference/legacy_level_set.cpp PROPERTIES
      COMPILE_OPTIONS "/wd4100;/wd4189;/wd4101")
  else()
    set_source_files_properties(tests/reference/legacy_level_set.cpp PROPERTIES
      COMPILE_OPTIONS "-Wno-unused-parameter;-Wno-unused-variable;-Wno-unused-but-set-variable")
  endif()
  add_test(NAME lsm_legacy_reference COMMAND lsm_legacy_reference)
endif()
