# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    *.cpp
    *.hpp
)

add_library(app ${SOURCES})

target_include_directories(app PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(app
    PRIVATE midi
    PRIVATE midi_io
    PRIVATE utils
)

target_precompile_headers(app PRIVATE pch.h)
