#include "action.hpp"
#include "proposition.hpp"

Action::Action(const std::string& name, int id) : name(name), id(id) {}

const std::string& Action::get_name() const {
    return name;
}

int Action::get_id() const {
    return id;
}

// Get SAT variable for this action at time t
// We use the encoding: variable = 1000 + action_id * 100 + t
int Action::get_sat_variable(int t, int horizon) const {
    // We don't actually need the horizon parameter for this encoding
    return 1000 + id * 100 + t;
}

// Adders for preconditions and effects
void Action::add_precondition(std::shared_ptr<Proposition> prop) {
    preconditions.push_back(prop);
}

void Action::add_add_effect(std::shared_ptr<Proposition> prop) {
    add_effects.push_back(prop);
}

void Action::add_delete_effect(std::shared_ptr<Proposition> prop) {
    delete_effects.push_back(prop);
}

// Getters for preconditions and effects
const std::vector<std::shared_ptr<Proposition>>& Action::get_preconditions() const {
    return preconditions;
}

const std::vector<std::shared_ptr<Proposition>>& Action::get_add_effects() const {
    return add_effects;
}

const std::vector<std::shared_ptr<Proposition>>& Action::get_delete_effects() const {
    return delete_effects;
}
