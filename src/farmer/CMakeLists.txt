message(STATUS "Executing ./src/farmer CMakeLists.txt...")

add_library(farmer Farmer.cpp)
target_include_directories(farmer PUBLIC ./include)

target_link_libraries(farmer PRIVATE pagmo)
target_link_libraries(farmer PUBLIC network)
target_link_libraries(farmer PRIVATE common)
