# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    *.cpp
    *.hpp
)

add_library(utils ${SOURCES})
target_include_directories(utils PUBLIC ${PROJECT_SOURCE_DIR}/src)
