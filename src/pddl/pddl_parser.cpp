#include "pddl_parser.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <string>
#include <vector>
#include <cstdio>

namespace pddl {

// Global variables for parsed objects (defined in the bison parser)
extern std::shared_ptr<Domain> current_domain;
extern std::shared_ptr<Problem> current_problem;
extern std::shared_ptr<Action> current_action;

std::shared_ptr<Domain> PDDLParserWrapper::parse_domain(const std::string& file_path) {
    // Reset global variables
    current_domain = nullptr;
    current_action = nullptr;
    
    // Open the file
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open domain file: " + file_path);
    }
    
    // Parse the file (implementation provided by generated parser)
    // This is a placeholder - actual implementation will be linked during build
    file.close();
    
    return current_domain;
}

std::shared_ptr<Problem> PDDLParserWrapper::parse_problem(const std::string& file_path) {
    // Reset global variables
    current_problem = nullptr;
    
    // Open the file
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open problem file: " + file_path);
    }
    
    // Parse the file (implementation provided by generated parser)
    // This is a placeholder - actual implementation will be linked during build
    file.close();
    
    return current_problem;
}

} // namespace pddl
