#include "utils.hpp"
#include "proposition.hpp"
#include "action.hpp"
#include <cadical.hpp>

namespace satplan_utils {
    // Helper function to add a clause to the SAT solver
    void add_clause(CaDiCaL::Solver& solver, const std::vector<int>& literals) {
        for (int literal : literals) {
            solver.add(literal);
        }
        solver.add(0); // Terminate clause
    }
    
    // Helper function to add a unit clause (single literal) to the SAT solver
    void add_unit_clause(CaDiCaL::Solver& solver, int literal) {
        solver.add(literal);
        solver.add(0); // Terminate clause
    }
    
    // Helper function to add a binary clause (two literals) to the SAT solver
    void add_binary_clause(CaDiCaL::Solver& solver, int lit1, int lit2) {
        solver.add(lit1);
        solver.add(lit2);
        solver.add(0); // Terminate clause
    }
    
    // Helper function to add a ternary clause (three literals) to the SAT solver
    void add_ternary_clause(CaDiCaL::Solver& solver, int lit1, int lit2, int lit3) {
        solver.add(lit1);
        solver.add(lit2);
        solver.add(lit3);
        solver.add(0); // Terminate clause
    }
    
    // Get SAT variable for a proposition at time t
    int get_proposition_variable(std::shared_ptr<Proposition> prop, int t) {
        return prop->get_sat_variable(t);
    }
    
    // Get SAT variable for an action at time t
    int get_action_variable(std::shared_ptr<Action> action, int t, int horizon) {
        return action->get_sat_variable(t, horizon);
    }
}
