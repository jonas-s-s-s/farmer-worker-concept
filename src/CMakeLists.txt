message(STATUS "Executing ./src CMakeLists.txt...")

add_executable(farmer-worker-concept "./main.cpp")

#add_subdirectory( )

target_link_libraries(farmer-worker-concept pagmo)
target_link_libraries(farmer-worker-concept cppzmq-static)