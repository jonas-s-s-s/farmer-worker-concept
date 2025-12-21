message(STATUS "Executing ./src/common CMakeLists.txt...")

add_library(common INTERFACE)
target_include_directories(common INTERFACE ./include)
