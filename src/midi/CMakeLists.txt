# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    *.cpp
    *.hpp
)

add_library(midi ${SOURCES})

target_include_directories(midi PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(midi PRIVATE utils)
target_precompile_headers(midi PRIVATE pch.h)
