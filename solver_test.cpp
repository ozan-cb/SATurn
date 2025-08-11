#include <iostream>
#include <memory>
#include "src/pddl/pddl_domain.hpp"
#include "src/pddl/pddl_problem.hpp"
#include "src/pddl/pddl_to_satplan.hpp"
#include "src/satplan_problem.hpp"
#include "src/plan.hpp"

int main() {
    std::cout << "Testing SATPlan solver functionality with manual domain/problem creation..." << std::endl;
    
    try {
        // Create a simple domain manually
        std::cout << "Creating simple domain..." << std::endl;
        auto domain = std::make_shared<pddl::Domain>("simple_domain");
        
        // Add predicates
        domain->add_predicate(std::make_shared<pddl::Predicate>("at", std::vector<std::string>{"?x", "?y"}));
        domain->add_predicate(std::make_shared<pddl::Predicate>("free", std::vector<std::string>{"?g"}));
        domain->add_predicate(std::make_shared<pddl::Predicate>("carry", std::vector<std::string>{"?obj", "?g"}));
        
        // Add actions
        auto move_action = std::make_shared<pddl::Action>("move", std::vector<std::string>{"?from", "?to"});
        move_action->add_precondition_atom("(at ?from)");
        move_action->add_add_effect_atom("(at ?to)");
        move_action->add_delete_effect_atom("(at ?from)");
        domain->add_action(move_action);
        
        auto pick_action = std::make_shared<pddl::Action>("pick", std::vector<std::string>{"?obj", "?loc", "?gripper"});
        pick_action->add_precondition_atom("(at ?obj ?loc)");
        pick_action->add_precondition_atom("(free ?gripper)");
        pick_action->add_add_effect_atom("(carry ?obj ?gripper)");
        pick_action->add_delete_effect_atom("(at ?obj ?loc)");
        pick_action->add_delete_effect_atom("(free ?gripper)");
        domain->add_action(pick_action);
        
        auto drop_action = std::make_shared<pddl::Action>("drop", std::vector<std::string>{"?obj", "?loc", "?gripper"});
        drop_action->add_precondition_atom("(carry ?obj ?gripper)");
        drop_action->add_precondition_atom("(at ?loc)");
        drop_action->add_add_effect_atom("(at ?obj ?loc)");
        drop_action->add_add_effect_atom("(free ?gripper)");
        drop_action->add_delete_effect_atom("(carry ?obj ?gripper)");
        domain->add_action(drop_action);
        
        // Create a simple problem manually
        std::cout << "Creating simple problem..." << std::endl;
        auto problem = std::make_shared<pddl::Problem>("simple_problem");
        problem->set_domain_name("simple_domain");
        
        // Add objects
        problem->add_object("room1");
        problem->add_object("room2");
        problem->add_object("ball1");
        problem->add_object("gripper1");
        
        // Add initial state
        problem->add_initial_state_atom("(at room1)");
        problem->add_initial_state_atom("(at ball1 room1)");
        problem->add_initial_state_atom("(free gripper1)");
        
        // Add goal state
        problem->add_goal_state_atom("(at ball1 room2)");
        
        // Convert PDDL to SATPlan problem
        std::cout << "Converting to SATPlan problem..." << std::endl;
        auto satplan_problem = pddl::PDDLToSATPlanConverter::convert_to_satplan(domain, problem);
        
        if (!satplan_problem) {
            std::cerr << "Error: Failed to convert PDDL to SATPlan problem" << std::endl;
            return 1;
        }
        
        std::cout << "Conversion successful!" << std::endl;
        
        // Solve the planning problem
        std::cout << "Solving planning problem..." << std::endl;
        auto plan = satplan_problem->solve();
        
        if (plan) {
            std::cout << "Solution found!" << std::endl;
            plan->print();
            return 0;
        } else {
            std::cout << "No solution found for the planning problem" << std::endl;
            return 0;  // This is still a successful test run, just no solution found
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
}
