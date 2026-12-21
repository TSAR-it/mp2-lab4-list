set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

add_executable(sample_list sample_list.cpp)
target_link_libraries(sample_list PRIVATE linked_list)
