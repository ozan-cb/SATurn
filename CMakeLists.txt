cmake_minimum_required(VERSION 3.14)
project(satplan)

set(CMAKE_CXX_STANDARD 17)

# Include cadical headers
include_directories(cadical/src)

# Create the main executable
add_executable(satplan main.cpp)

# Link cadical library to our executable
target_link_libraries(satplan ${CMAKE_CURRENT_SOURCE_DIR}/cadical/build/libcadical.a)
