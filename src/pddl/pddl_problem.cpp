#include "pddl_problem.hpp"

namespace pddl {

Problem::Problem(const std::string& name) : name(name) {}

void Problem::set_domain_name(const std::string& domain_name) {
    this->domain_name = domain_name;
}

void Problem::add_object(const std::string& object) {
    objects.push_back(object);
}

void Problem::add_initial_state_atom(const std::string& atom) {
    initial_state_atoms.push_back(atom);
}

void Problem::add_goal_state_atom(const std::string& atom) {
    goal_state_atoms.push_back(atom);
}

} // namespace pddl
