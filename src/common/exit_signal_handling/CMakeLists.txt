message(STATUS "Executing ./src/common/exit_signal_handling CMakeLists.txt...")

add_library(exit_signal_handling ctrl-c.cpp exitHandler.cpp)
target_include_directories(exit_signal_handling PUBLIC ./include)
