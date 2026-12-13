add_subdirectory(utils)
add_subdirectory(midi)

add_executable(AriaNote main.cpp)
target_link_libraries(AriaNote PRIVATE utils midi)
