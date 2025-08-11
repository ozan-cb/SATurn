#include <iostream>
#include <memory>
#include "build/pddl_parser.tab.hh"
#include "src/pddl/pddl_domain.hpp"
#include "src/pddl/pddl_problem.hpp"

int main() {
    // Create domain and problem objects
    std::shared_ptr<pddl::Domain> domain = std::make_shared<pddl::Domain>("test_domain");
    std::shared_ptr<pddl::Problem> problem = std::make_shared<pddl::Problem>("test_problem");
    
    // Create parser
    pddl::PDDLParser parser(domain, problem);
    
    // Try to parse (this will fail because we don't have a lexer, but we can at least create the parser)
    std::cout << "Parser created successfully!" << std::endl;
    std::cout << "Domain name: " << domain->name << std::endl;
    std::cout << "Problem name: " << problem->name << std::endl;
    
    return 0;
}
