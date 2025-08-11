#include <iostream>
#include <fstream>
#include <memory>
#include "src/pddl/pddl_parser.hpp"
#include "src/pddl/pddl_domain.hpp"
#include "src/pddl/pddl_problem.hpp"
#include "build/pddl_parser.tab.hh"

extern FILE* yyin;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <pddl_file>" << std::endl;
        return 1;
    }

    try {
        std::string file_path = argv[1];
        FILE* in = fopen(file_path.c_str(), "r");
        if (!in) {
            std::cerr << "Error: Could not open file " << file_path << std::endl;
            return 1;
        }

        // Create domain and problem objects
        std::shared_ptr<pddl::Domain> domain = std::make_shared<pddl::Domain>("");
        std::shared_ptr<pddl::Problem> problem = std::make_shared<pddl::Problem>("");
        
        // Set flex input
        yyin = in;

        // Create parser
        pddl::PDDLParser parser(domain, problem);
        
        // Parse the file
        int result = parser.parse();
        
        if (result == 0) {
            std::cout << "Parsing successful!" << std::endl;
            if (domain) {
                std::cout << "Domain name: " << domain->name << std::endl;
            }
            if (problem) {
                std::cout << "Problem name: " << problem->name << std::endl;
            }
        } else {
            std::cerr << "Parsing failed!" << std::endl;
        }
        
        fclose(in);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
