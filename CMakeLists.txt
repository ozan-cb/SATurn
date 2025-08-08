cmake_minimum_required(VERSION 3.14)
project(satplan)

set(CMAKE_CXX_STANDARD 17)

# Include cadical headers
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/cadical/src)

# Create the main executable
add_executable(satplan main.cpp src/proposition.cpp src/action.cpp src/utils.cpp src/satplan_problem.cpp src/plan.cpp)

# Link cadical library to our executable
target_link_libraries(satplan ${CMAKE_CURRENT_SOURCE_DIR}/cadical/build/libcadical.a)
