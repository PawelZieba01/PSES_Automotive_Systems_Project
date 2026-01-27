cmake_minimum_required(VERSION 3.16)
project(phm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" ON)

add_library(phm
  src/supervised_checkpoint.cpp
  src/supervised_entity.cpp
  src/global_supervision.cpp
  src/logical_supervision.cpp
  src/alive_supervision.cpp
  src/deadline_supervision.cpp
  src/health_state_manager.cpp
)

target_include_directories(phm PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(phm PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

if(BUILD_TESTING)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  enable_testing()

  add_executable(phm_tests
    tests/test_logical_supervision.cpp
    tests/test_alive_supervision.cpp
    tests/test_deadline_supervision.cpp
    tests/test_supervised_entity.cpp
    tests/test_health_state_manager.cpp
    tests/test_supervised_checkpoint.cpp
  )

  target_link_libraries(phm_tests PRIVATE
    phm
    GTest::gtest
    GTest::gtest_main
  )

  include(GoogleTest)
  gtest_discover_tests(phm_tests)
endif()

option(ENABLE_LLVM_COVERAGE "Enable LLVM coverage instrumentation" OFF)

if(ENABLE_LLVM_COVERAGE)
  # Rozróżniamy clang-cl vs clang++
  # - clang-cl zwykle idzie przez MSVC toolchain (generator VS, toolset ClangCL)
  # - clang++ ma CMAKE_CXX_COMPILER_ID = Clang
  if(MSVC)
    # clang-cl: flagi przekazujemy przez /clang:
    set(COV_COMPILE_FLAGS /clang:-fprofile-instr-generate /clang:-fcoverage-mapping)
    set(COV_LINK_FLAGS    /clang:-fprofile-instr-generate)
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # clang++: normalne flagi
    set(COV_COMPILE_FLAGS -fprofile-instr-generate -fcoverage-mapping)
    set(COV_LINK_FLAGS    -fprofile-instr-generate)
  else()
    message(FATAL_ERROR "ENABLE_LLVM_COVERAGE requires clang-cl (MSVC toolchain) or clang++")
  endif()

  target_compile_options(phm PRIVATE ${COV_COMPILE_FLAGS})
  target_link_options(phm PRIVATE ${COV_LINK_FLAGS})

  if(TARGET phm_tests)
    target_compile_options(phm_tests PRIVATE ${COV_COMPILE_FLAGS})
    target_link_options(phm_tests PRIVATE ${COV_LINK_FLAGS})
  endif()
endif()
