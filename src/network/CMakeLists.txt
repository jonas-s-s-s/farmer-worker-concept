message(STATUS "Executing ./src/network CMakeLists.txt...")

add_library(network WorkerServer.cpp FarmerServer.cpp)
target_include_directories(network PUBLIC ./include)

target_link_libraries(network PUBLIC cppzmq libzmq)
target_link_libraries(network PRIVATE common)
