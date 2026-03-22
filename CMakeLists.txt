cmake_minimum_required(VERSION 3.20)
project(ds_cpp_v1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(DS_BUILD_TESTS "Build unit tests" ON)
option(DS_BUILD_BENCH "Build benchmark scaffolding" ON)

add_library(ds INTERFACE)
target_include_directories(ds INTERFACE ${PROJECT_SOURCE_DIR}/include)

if(MSVC)
  target_compile_options(ds INTERFACE /W4 /permissive-)
else()
  target_compile_options(ds INTERFACE -Wall -Wextra -Wpedantic)
endif()

if(DS_BUILD_TESTS)
  include(CTest)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  add_subdirectory(tests)
endif()

if(DS_BUILD_BENCH)
  add_subdirectory(bench)
endif()
