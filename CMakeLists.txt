cmake_minimum_required(VERSION 3.24)
project(AriaNote LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Compile tests" OFF)

# Include libremidi as a lib
set(LIBREMIDI_NO_WINMIDI ON CACHE BOOL "" FORCE)
add_subdirectory(external/libremidi)

add_subdirectory(src)

if (BUILD_TESTS)
    add_subdirectory(external/googletest)
    add_subdirectory(tests)
endif()
