#include <iostream>
#include "src/satplan_problem.hpp"
#include "src/proposition.hpp"
#include "src/action.hpp"
#include "src/plan.hpp"

int main() {
    std::cout << "SATPlan Framework Demo" << std::endl;
    
    // Create a SATPlan problem instance
    SATPlanProblem problem;
    
    // Create propositions for a simple planning problem
    // Let's use a blocks world example with two blocks A and B
    auto on_table_a = problem.add_proposition("on-table-a");
    auto on_table_b = problem.add_proposition("on-table-b");
    auto clear_a = problem.add_proposition("clear-a");
    auto clear_b = problem.add_proposition("clear-b");
    auto holding_a = problem.add_proposition("holding-a");
    auto holding_b = problem.add_proposition("holding-b");
    auto on_a_b = problem.add_proposition("on-a-b");
    auto on_b_a = problem.add_proposition("on-b-a");
    
    // Set initial state: both blocks are on the table, both are clear, nothing is holding
    // and neither block is stacked on the other
    std::vector<std::shared_ptr<Proposition>> true_props = {
        on_table_a, on_table_b, clear_a, clear_b
    };
    problem.set_initial_state(true_props, true);
    
    // Set holding propositions and stacking propositions to false
    std::vector<std::shared_ptr<Proposition>> false_props = {
        holding_a, holding_b, on_a_b, on_b_a
    };
    problem.set_initial_state(false_props, false);
    
    // Set goal state: block A is on block B
    std::vector<std::shared_ptr<Proposition>> goal_state = {
        on_a_b, clear_a
    };
    problem.set_goal_state(goal_state);
    
    // Add actions
    auto pick_up_a = problem.add_action("pick-up-a");
    pick_up_a->add_precondition(on_table_a);
    pick_up_a->add_precondition(clear_a);
    pick_up_a->add_delete_effect(on_table_a);
    pick_up_a->add_delete_effect(clear_a);
    pick_up_a->add_add_effect(holding_a);
    
    auto pick_up_b = problem.add_action("pick-up-b");
    pick_up_b->add_precondition(on_table_b);
    pick_up_b->add_precondition(clear_b);
    pick_up_b->add_delete_effect(on_table_b);
    pick_up_b->add_delete_effect(clear_b);
    pick_up_b->add_add_effect(holding_b);
    
    auto put_down_a = problem.add_action("put-down-a");
    put_down_a->add_precondition(holding_a);
    put_down_a->add_delete_effect(holding_a);
    put_down_a->add_add_effect(on_table_a);
    put_down_a->add_add_effect(clear_a);
    
    auto put_down_b = problem.add_action("put-down-b");
    put_down_b->add_precondition(holding_b);
    put_down_b->add_delete_effect(holding_b);
    put_down_b->add_add_effect(on_table_b);
    put_down_b->add_add_effect(clear_b);
    
    auto stack_a_on_b = problem.add_action("stack-a-on-b");
    stack_a_on_b->add_precondition(holding_a);
    stack_a_on_b->add_precondition(clear_b);
    stack_a_on_b->add_delete_effect(holding_a);
    stack_a_on_b->add_delete_effect(clear_b);
    stack_a_on_b->add_add_effect(on_a_b);
    stack_a_on_b->add_add_effect(clear_a);
    
    auto stack_b_on_a = problem.add_action("stack-b-on-a");
    stack_b_on_a->add_precondition(holding_b);
    stack_b_on_a->add_precondition(clear_a);
    stack_b_on_a->add_delete_effect(holding_b);
    stack_b_on_a->add_delete_effect(clear_a);
    stack_b_on_a->add_add_effect(on_b_a);
    stack_b_on_a->add_add_effect(clear_b);
    
    // Solve the planning problem
    auto plan = problem.solve();
    
    if (plan) {
        plan->print();
    } else {
        std::cout << "No plan found!" << std::endl;
    }
    
    return 0;
}
