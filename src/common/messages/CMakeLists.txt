message(STATUS "Executing ./src/common/messages CMakeLists.txt...")

add_library(messages FarmerData.cpp)
target_include_directories(messages PUBLIC ./include)
