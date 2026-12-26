# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    *.cpp
    *.hpp
)

add_library(midi_io ${SOURCES})

target_include_directories(midi_io PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(midi_io
    PUBLIC midi
    PRIVATE libremidi
    PRIVATE utils
)

target_precompile_headers(midi_io PRIVATE pch.h)
