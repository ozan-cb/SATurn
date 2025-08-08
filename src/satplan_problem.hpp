#ifndef SATPLAN_PROBLEM_HPP
#define SATPLAN_PROBLEM_HPP

#include <vector>
#include <memory>
#include <map>
#include <string>
#include <cadical.hpp>

// Forward declarations
class Proposition;
class Action;
class Plan;

class SATPlanProblem {
private:
    std::vector<std::shared_ptr<Proposition>> propositions;
    std::vector<std::shared_ptr<Action>> actions;
    std::map<int, bool> initial_state; // proposition_id -> truth_value
    std::map<int, bool> goal_state;    // proposition_id -> truth_value
    int max_proposition_id;
    int max_action_id;

public:
    SATPlanProblem();
    
    // Add a proposition to the problem
    std::shared_ptr<Proposition> add_proposition(const std::string& name);
    
    // Set initial state
    void set_initial_state(const std::vector<std::shared_ptr<Proposition>>& props, bool value = true);
    
    // Set goal state
    void set_goal_state(const std::vector<std::shared_ptr<Proposition>>& props, bool value = true);
    
    // Add an action to the problem
    std::shared_ptr<Action> add_action(const std::string& name);
    
    // Encode the problem as SAT for a given horizon
    void encode_horizon(CaDiCaL::Solver& solver, int horizon);
    
    // Solve the problem to find a minimal plan
    std::shared_ptr<Plan> solve();
};

#endif // SATPLAN_PROBLEM_HPP
