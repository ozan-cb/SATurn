cmake_minimum_required(VERSION 3.14)
project(satplan)

set(CMAKE_CXX_STANDARD 17)

# Find Flex and Bison
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# Generate lexer and parser
BISON_TARGET(PDDLParser src/pddl/pddl_parser.y ${CMAKE_CURRENT_BINARY_DIR}/pddl_parser.tab.cc)
FLEX_TARGET(PDDLLexer src/pddl/pddl_lexer.l ${CMAKE_CURRENT_BINARY_DIR}/pddl_lexer.yy.cc)
ADD_FLEX_BISON_DEPENDENCY(PDDLLexer PDDLParser)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/cadical/src)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src/pddl)
include_directories(${CMAKE_CURRENT_BINARY_DIR})  # For generated files

# Create the main executable
add_executable(satplan main.cpp 
    src/proposition.cpp 
    src/action.cpp 
    src/utils.cpp 
    src/satplan_problem.cpp 
    src/plan.cpp
    src/pddl/pddl_domain.cpp
    src/pddl/pddl_problem.cpp
    src/pddl/pddl_parser.cpp
    src/pddl/pddl_parser_impl.cpp
        src/pddl/pddl_to_satplan.cpp
     ${BISON_PDDLParser_OUTPUTS}
     ${FLEX_PDDLLexer_OUTPUTS})

# Create the test executable
add_executable(test_pddl test_pddl.cpp
    src/proposition.cpp 
    src/action.cpp 
    src/utils.cpp 
    src/satplan_problem.cpp 
    src/plan.cpp
    src/pddl/pddl_domain.cpp
    src/pddl/pddl_problem.cpp
    src/pddl/pddl_parser.cpp
    src/pddl/pddl_parser_impl.cpp
    src/pddl/pddl_to_satplan.cpp
    ${BISON_PDDLParser_OUTPUTS}
    ${FLEX_PDDLLexer_OUTPUTS})

# Create the solver test executable
add_executable(solver_test solver_test.cpp
    src/proposition.cpp 
    src/action.cpp 
    src/utils.cpp 
    src/satplan_problem.cpp 
    src/plan.cpp
    src/pddl/pddl_domain.cpp
    src/pddl/pddl_problem.cpp
    src/pddl/pddl_parser.cpp
    src/pddl/pddl_parser_impl.cpp
    src/pddl/pddl_to_satplan.cpp
    ${BISON_PDDLParser_OUTPUTS}
    ${FLEX_PDDLLexer_OUTPUTS})

# Link cadical library to our executables
target_link_libraries(satplan ${CMAKE_CURRENT_SOURCE_DIR}/cadical/build/libcadical.a)
target_link_libraries(test_pddl ${CMAKE_CURRENT_SOURCE_DIR}/cadical/build/libcadical.a)
target_link_libraries(solver_test ${CMAKE_CURRENT_SOURCE_DIR}/cadical/build/libcadical.a)
