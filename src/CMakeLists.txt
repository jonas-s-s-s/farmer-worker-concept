message(STATUS "Executing ./src CMakeLists.txt...")

add_executable(farmer-worker-concept "./main.cpp")

add_subdirectory(network)
add_subdirectory(farmer)
add_subdirectory(worker)
add_subdirectory(common)

target_link_libraries(farmer-worker-concept PUBLIC farmer)
target_link_libraries(farmer-worker-concept PUBLIC worker)
target_link_libraries(farmer-worker-concept PUBLIC common)
