cmake_minimum_required(VERSION 3.24)
project(AriaNote LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    src/*.hpp
)

add_executable(AriaNote ${SOURCES})

target_include_directories(AriaNote PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )

target_precompile_headers(AriaNote PRIVATE src/pch.h)
