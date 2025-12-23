message(STATUS "Executing ./src/common/messages CMakeLists.txt...")

add_library(messages INTERFACE)
target_include_directories(messages INTERFACE ./include)
