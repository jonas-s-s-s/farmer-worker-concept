message(STATUS "Executing ./src/common CMakeLists.txt...")

add_library(common INTERFACE)

add_subdirectory(messages)
add_subdirectory(exit_signal_handling)

target_link_libraries(common INTERFACE messages)
target_link_libraries(common INTERFACE exit_signal_handling)