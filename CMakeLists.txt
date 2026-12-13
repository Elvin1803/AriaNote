cmake_minimum_required(VERSION 3.24)
project(AriaNote LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Compile tests" OFF)

add_subdirectory(src)


if (BUILD_TESTS)
    add_subdirectory(tests)
endif()
