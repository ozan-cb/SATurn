#ifndef PDDL_TO_SATPLAN_HPP
#define PDDL_TO_SATPLAN_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include "pddl_domain.hpp"
#include "pddl_problem.hpp"

// Forward declarations to avoid circular dependencies
class SATPlanProblem;
class Proposition;
class Action;

namespace pddl {

class PDDLToSATPlanConverter {
public:
    // Convert PDDL domain and problem to SATPlanProblem
    static std::shared_ptr<SATPlanProblem> convert_to_satplan(
        std::shared_ptr<Domain> domain,
        std::shared_ptr<Problem> problem);
    
private:
    // Helper methods for conversion
    static std::string ground_atom(const std::string& atom, 
                                  const std::map<std::string, std::string>& parameter_mapping);
    static std::vector<std::string> parse_atom(const std::string& atom);
};

} // namespace pddl

#endif // PDDL_TO_SATPLAN_HPP
