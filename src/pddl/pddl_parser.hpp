#ifndef PDDL_PARSER_HPP
#define PDDL_PARSER_HPP

#include <string>
#include <memory>
#include <FlexLexer.h>
#include "pddl_domain.hpp"
#include "pddl_problem.hpp"

namespace pddl {

class PDDLParserWrapper {
public:
    // Parse a PDDL domain file
    static std::shared_ptr<Domain> parse_domain(const std::string& file_path);
    
    // Parse a PDDL problem file
    static std::shared_ptr<Problem> parse_problem(const std::string& file_path);
};

// Global variables for parsed objects
extern std::shared_ptr<Domain> current_domain;
extern std::shared_ptr<Action> current_action;
extern std::shared_ptr<Problem> current_problem;

} // namespace pddl

#endif // PDDL_PARSER_HPP
