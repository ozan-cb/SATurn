#include "pddl_parser.tab.hh"
#include <iostream>
#include <string>

// Error reporting method for the C++ parser
void pddl::PDDLParser::error(const pddl::PDDLParser::location_type& loc, const std::string& msg) {
    std::cerr << "Error: " << msg << " at line " << loc.begin.line << std::endl;
}
