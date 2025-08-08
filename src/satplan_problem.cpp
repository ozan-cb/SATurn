#include "satplan_problem.hpp"
#include "proposition.hpp"
#include "action.hpp"
#include "utils.hpp"
#include "plan.hpp"
#include <cadical.hpp>
#include <iostream>
#include <memory>

SATPlanProblem::SATPlanProblem() : max_proposition_id(0), max_action_id(0) {}

// Add a proposition to the problem
std::shared_ptr<Proposition> SATPlanProblem::add_proposition(const std::string& name) {
    max_proposition_id++;
    auto prop = std::make_shared<Proposition>(name, max_proposition_id);
    propositions.push_back(prop);
    return prop;
}

// Set initial state
void SATPlanProblem::set_initial_state(const std::vector<std::shared_ptr<Proposition>>& props, bool value /* = true */) {
    for (const auto& prop : props) {
        initial_state[prop->get_id()] = value;
    }
}

// Set goal state
void SATPlanProblem::set_goal_state(const std::vector<std::shared_ptr<Proposition>>& props, bool value /* = true */) {
    for (const auto& prop : props) {
        goal_state[prop->get_id()] = value;
    }
}

// Add an action to the problem
std::shared_ptr<Action> SATPlanProblem::add_action(const std::string& name) {
    max_action_id++;
    auto action = std::make_shared<Action>(name, max_action_id);
    actions.push_back(action);
    return action;
}

// Encode the problem as SAT for a given horizon
void SATPlanProblem::encode_horizon(CaDiCaL::Solver& solver, int horizon) {
    std::cout << "Encoding problem with horizon " << horizon << std::endl;
    
    // Add initial state constraints
    std::cout << "Adding initial state constraints:" << std::endl;
    for (const auto& entry : initial_state) {
        int prop_id = entry.first;
        bool value = entry.second;
        std::cout << "  Proposition ID " << prop_id << " = " << value << std::endl;
        
        // Find the proposition with this id
        std::shared_ptr<Proposition> prop = nullptr;
        for (const auto& p : propositions) {
            if (p->get_id() == prop_id) {
                prop = p;
                break;
            }
        }
        
        if (prop) {
            std::cout << "  Found proposition: " << prop->get_name() << std::endl;
            if (value) {
                satplan_utils::add_unit_clause(solver, prop->get_sat_variable(0));
            } else {
                satplan_utils::add_unit_clause(solver, -prop->get_sat_variable(0));
            }
        } else {
            std::cout << "  Proposition not found!" << std::endl;
        }
    }
    
    // Add goal state constraints
    std::cout << "Adding goal state constraints:" << std::endl;
    for (const auto& entry : goal_state) {
        int prop_id = entry.first;
        bool value = entry.second;
        std::cout << "  Proposition ID " << prop_id << " = " << value << std::endl;
        
        // Find the proposition with this id
        std::shared_ptr<Proposition> prop = nullptr;
        for (const auto& p : propositions) {
            if (p->get_id() == prop_id) {
                prop = p;
                break;
            }
        }
        
        if (prop) {
            std::cout << "  Found proposition: " << prop->get_name() << std::endl;
            int prop_var = prop->get_sat_variable(horizon);
            std::cout << "  Adding goal constraint for variable " << prop_var << std::endl;
            if (value) {
                satplan_utils::add_unit_clause(solver, prop_var);
            } else {
                satplan_utils::add_unit_clause(solver, -prop_var);
            }
        } else {
            std::cout << "  Proposition not found!" << std::endl;
        }
    }
    
    // Add constraint that exactly one action is executed at each time step
    std::cout << "Adding constraint that exactly one action is executed at each time step:" << std::endl;
    for (int t = 0; t < horizon; t++) {
        std::cout << "  Time step " << t << std::endl;
        std::vector<int> action_vars;
        for (const auto& action : actions) {
            int action_var = action->get_sat_variable(t, horizon);
            action_vars.push_back(action_var);
            std::cout << "    Action " << action->get_name() << " has variable " << action_var << std::endl;
        }
        
        // At most one action can be executed (using pairwise constraints)
        for (size_t i = 0; i < action_vars.size(); i++) {
            for (size_t j = i + 1; j < action_vars.size(); j++) {
                satplan_utils::add_binary_clause(solver, -action_vars[i], -action_vars[j]);
            }
        }
        
        // At least one action must be executed (disjunction of all action variables)
        satplan_utils::add_clause(solver, action_vars);
    }
    
    // Add constraint that each action can be executed at most once
    std::cout << "Adding constraint that each action can be executed at most once:" << std::endl;
    for (const auto& action : actions) {
        std::cout << "  Action " << action->get_name() << std::endl;
        std::vector<int> action_vars;
        for (int t = 0; t < horizon; t++) {
            int action_var = action->get_sat_variable(t, horizon);
            action_vars.push_back(action_var);
        }
        
        // At most one of these action variables can be true
        for (size_t i = 0; i < action_vars.size(); i++) {
            for (size_t j = i + 1; j < action_vars.size(); j++) {
                satplan_utils::add_binary_clause(solver, -action_vars[i], -action_vars[j]);
            }
        }
    }
    
    // Add action precondition constraints
    std::cout << "Adding action precondition constraints:" << std::endl;
    for (int t = 0; t < horizon; t++) {
        for (const auto& action : actions) {
            int action_var = action->get_sat_variable(t, horizon);
            for (const auto& precondition : action->get_preconditions()) {
                int precondition_var = precondition->get_sat_variable(t);
                std::cout << "  Action " << action->get_name() << " at time " << t << " requires " << precondition->get_name() << std::endl;
                // If action is executed, then precondition must be true
                // This is equivalent to: -action_var OR precondition_var
                satplan_utils::add_binary_clause(solver, -action_var, precondition_var);
            }
        }
    }
    
    // Add action effect constraints
    std::cout << "Adding action effect constraints:" << std::endl;
    for (int t = 0; t < horizon; t++) {
        for (const auto& action : actions) {
            int action_var = action->get_sat_variable(t, horizon);
            // Add effects
            for (const auto& effect : action->get_add_effects()) {
                int effect_var_t = effect->get_sat_variable(t);
                int effect_var_t1 = effect->get_sat_variable(t+1);
                std::cout << "  Action " << action->get_name() << " at time " << t << " adds " << effect->get_name() << std::endl;
                // If action is executed, then effect must be true at next time step
                // This is equivalent to: -action_var OR effect_var_t1
                satplan_utils::add_binary_clause(solver, -action_var, effect_var_t1);
                
                // If action is executed, then effect was false at current time step (or we don't add this constraint)
                // Actually, we should ensure that if the action is executed, the effect changes from false to true
                // But this is complex to encode, so we'll just ensure the effect is true at t+1 if action is executed
            }
            
            // Delete effects
            for (const auto& effect : action->get_delete_effects()) {
                int effect_var_t = effect->get_sat_variable(t);
                int effect_var_t1 = effect->get_sat_variable(t+1);
                std::cout << "  Action " << action->get_name() << " at time " << t << " deletes " << effect->get_name() << std::endl;
                // If action is executed, then effect must be false at next time step
                // This is equivalent to: -action_var OR -effect_var_t1
                satplan_utils::add_binary_clause(solver, -action_var, -effect_var_t1);
                
                // If action is executed, then effect was true at current time step (or we don't add this constraint)
                // Actually, we should ensure that if the action is executed, the effect changes from true to false
                // But this is complex to encode, so we'll just ensure the effect is false at t+1 if action is executed
            }
        }
    }
    
    // Add frame axioms: propositions not affected by actions remain unchanged
    std::cout << "Adding frame axioms:" << std::endl;
    for (int t = 0; t < horizon; t++) {
        std::cout << "  Time step " << t << std::endl;
        for (const auto& prop : propositions) {
            int prop_var_t = prop->get_sat_variable(t);
            int prop_var_t1 = prop->get_sat_variable(t+1);
            
            // Collect all actions that affect this proposition at time t
            std::vector<int> affecting_actions;
            for (const auto& action : actions) {
                int action_var = action->get_sat_variable(t, horizon);
                // Check if this action has an add or delete effect on this proposition
                for (const auto& effect : action->get_add_effects()) {
                    if (effect->get_id() == prop->get_id()) {
                        affecting_actions.push_back(action_var);
                        break;
                    }
                }
                
                for (const auto& effect : action->get_delete_effects()) {
                    if (effect->get_id() == prop->get_id()) {
                        affecting_actions.push_back(action_var);
                        break;
                    }
                }
            }
            
            if (affecting_actions.empty()) {
                std::cout << "    Proposition " << prop->get_name() << " is not affected by any action" << std::endl;
                // prop_t -> prop_t+1
                satplan_utils::add_binary_clause(solver, -prop_var_t, prop_var_t1);
                // prop_t+1 -> prop_t
                satplan_utils::add_binary_clause(solver, prop_var_t, -prop_var_t1);
            } else {
                std::cout << "    Proposition " << prop->get_name() << " is affected by an action" << std::endl;
                // If any action affecting this proposition is executed, 
                // then the proposition value at t+1 can be different from t
                // Otherwise, it must remain the same
                
                // prop_t AND NOT(any affecting action) -> prop_t+1
                // This is equivalent to: prop_t+1 OR NOT(prop_t) OR (any affecting action)
                std::vector<int> clause1 = {prop_var_t1, -prop_var_t};
                clause1.insert(clause1.end(), affecting_actions.begin(), affecting_actions.end());
                satplan_utils::add_clause(solver, clause1);
                
                // prop_t+1 AND NOT(any affecting action) -> prop_t
                // This is equivalent to: prop_t OR NOT(prop_t+1) OR (any affecting action)
                std::vector<int> clause2 = {prop_var_t, -prop_var_t1};
                clause2.insert(clause2.end(), affecting_actions.begin(), affecting_actions.end());
                satplan_utils::add_clause(solver, clause2);
            }
        }
    }
}

// Solve the problem to find a minimal plan
std::shared_ptr<Plan> SATPlanProblem::solve() {
    // Try horizons from 1 to 10 (or some reasonable limit)
    for (int horizon = 1; horizon <= 10; horizon++) {
        std::cout << "Trying horizon " << horizon << std::endl;
        
        CaDiCaL::Solver solver;
        encode_horizon(solver, horizon);
        
        int result = solver.solve();
        
        if (result == 10) { // satisfiable
            std::cout << "Found solution at horizon " << horizon << std::endl;
            auto plan = std::make_shared<Plan>(horizon);
            
            // Extract the plan from the SAT solution
            std::cout << "Extracting plan:" << std::endl;
            for (int t = 0; t < horizon; t++) {
                std::cout << "  Time step " << t << std::endl;
                for (const auto& action : actions) {
                    int action_var = action->get_sat_variable(t, horizon);
                    std::cout << "    Action " << action->get_name() << " has variable " << action_var << " with value " << solver.val(action_var) << std::endl;
                    if (solver.val(action_var) > 0) {
                        std::cout << "      Adding action " << action->get_name() << " at time " << t << std::endl;
                        plan->add_action(action, t);
                    }
                }
            }
            
            // Verify that the plan achieves the goal
            bool goal_achieved = true;
            for (const auto& entry : goal_state) {
                int prop_id = entry.first;
                bool value = entry.second;
                
                // Find the proposition with this id
                std::shared_ptr<Proposition> prop = nullptr;
                for (const auto& p : propositions) {
                    if (p->get_id() == prop_id) {
                        prop = p;
                        break;
                    }
                }
                
                if (prop) {
                    int prop_var = prop->get_sat_variable(horizon);
                    int sat_value = solver.val(prop_var);
                    
                    // The SAT solver returns the variable number if true, negative of variable number if false
                    bool prop_value = (sat_value > 0);
                    
                    if (prop_value != value) {
                        goal_achieved = false;
                        break;
                    }
                }
            }
            
            if (goal_achieved) {
                return plan;
            } else {
                std::cout << "Solution does not achieve goal, trying next horizon" << std::endl;
                continue;
            }
        } else if (result == 20) { // unsatisfiable
            std::cout << "No solution at horizon " << horizon << std::endl;
            continue;
        } else {
            std::cout << "Solver returned unknown result at horizon " << horizon << std::endl;
            continue;
        }
    }
    
    // No solution found within the horizon limit
    return nullptr;
}
