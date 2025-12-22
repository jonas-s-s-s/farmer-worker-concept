message(STATUS "Executing ./src/common CMakeLists.txt...")

add_library(common INTERFACE)

add_subdirectory(messages)

target_link_libraries(common INTERFACE messages)