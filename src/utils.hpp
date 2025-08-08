#ifndef UTILS_HPP
#define UTILS_HPP

#include <cadical.hpp>
#include <vector>
#include <memory>

class Proposition;
class Action;

namespace satplan_utils {
    // Helper function to add a clause to the SAT solver
    void add_clause(CaDiCaL::Solver& solver, const std::vector<int>& literals);
    
    // Helper function to add a unit clause (single literal) to the SAT solver
    void add_unit_clause(CaDiCaL::Solver& solver, int literal);
    
    // Helper function to add a binary clause (two literals) to the SAT solver
    void add_binary_clause(CaDiCaL::Solver& solver, int lit1, int lit2);
    
    // Helper function to add a ternary clause (three literals) to the SAT solver
    void add_ternary_clause(CaDiCaL::Solver& solver, int lit1, int lit2, int lit3);
    
    // Get SAT variable for a proposition at time t
    int get_proposition_variable(std::shared_ptr<Proposition> prop, int t);
    
    // Get SAT variable for an action at time t with horizon T
    int get_action_variable(std::shared_ptr<Action> action, int t, int horizon);
}

#endif // UTILS_HPP
