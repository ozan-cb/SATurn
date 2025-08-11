#ifndef PDDL_PROBLEM_HPP
#define PDDL_PROBLEM_HPP

#include <string>
#include <vector>
#include <map>
#include <memory>

namespace pddl {

// Forward declarations
struct Domain;

struct Problem {
    std::string name;
    std::string domain_name;
    std::vector<std::string> objects;
    std::vector<std::string> initial_state_atoms;
    std::vector<std::string> goal_state_atoms;
    
    Problem(const std::string& name);
    
    void set_domain_name(const std::string& domain_name);
    void add_object(const std::string& object);
    void add_initial_state_atom(const std::string& atom);
    void add_goal_state_atom(const std::string& atom);
};

} // namespace pddl

#endif // PDDL_PROBLEM_HPP
