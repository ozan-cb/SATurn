#include "pddl_domain.hpp"
#include <algorithm>

namespace pddl {

Domain::Domain(const std::string& name) : name(name) {}

void Domain::add_requirement(const std::string& requirement) {
    requirements.push_back(requirement);
}

void Domain::add_predicate(std::shared_ptr<Predicate> predicate) {
    predicates.push_back(predicate);
}

void Domain::add_action(std::shared_ptr<Action> action) {
    actions.push_back(action);
}

Predicate::Predicate(const std::string& name, const std::vector<std::string>& parameters) 
    : name(name), parameters(parameters) {}

Action::Action(const std::string& name, const std::vector<std::string>& parameters) 
    : name(name), parameters(parameters) {}

void Action::add_precondition_atom(const std::string& atom) {
    precondition_atoms.push_back(atom);
}

void Action::add_add_effect_atom(const std::string& atom) {
    add_effect_atoms.push_back(atom);
}

void Action::add_delete_effect_atom(const std::string& atom) {
    delete_effect_atoms.push_back(atom);
}

} // namespace pddl
