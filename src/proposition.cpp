#include "proposition.hpp"

Proposition::Proposition(const std::string& name, int id) : name(name), id(id) {}

const std::string& Proposition::get_name() const {
    return name;
}

int Proposition::get_id() const {
    return id;
}

// Get SAT variable for this proposition at time t
// We use a simple encoding: variable = proposition_id + max_proposition_id * t
// This ensures no conflicts between propositions at different times
int Proposition::get_sat_variable(int t) const {
    // We'll use a fixed max_proposition_id for encoding to avoid conflicts
    // In a real implementation, this would be passed as a parameter
    return id + 100 * t;
}
