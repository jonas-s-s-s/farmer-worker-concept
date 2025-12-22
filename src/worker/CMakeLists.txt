message(STATUS "Executing ./src/worker CMakeLists.txt...")

add_library(worker Worker.cpp)
target_include_directories(worker PUBLIC ./include)

target_link_libraries(worker PUBLIC pagmo)
target_link_libraries(worker PRIVATE common)
target_link_libraries(worker PRIVATE network)
