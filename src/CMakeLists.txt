add_subdirectory(app)
add_subdirectory(midi)
add_subdirectory(midi_io)
add_subdirectory(utils)

add_executable(AriaNote main.cpp)
target_link_libraries(AriaNote
    PRIVATE app
    PRIVATE midi
    PRIVATE midi_io
    PRIVATE utils)
