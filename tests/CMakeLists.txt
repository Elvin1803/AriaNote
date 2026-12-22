set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
add_subdirectory(googletest)

add_executable(AriaNote_tests midi/midi_parser_tests.cpp
                              midi/midi_serializer_tests.cpp
                              midi/byte_reader_tests.cpp)

target_compile_definitions(AriaNote_tests PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/test_data"
)
target_link_libraries(AriaNote_tests PRIVATE midi gtest_main)
