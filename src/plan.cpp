#include "plan.hpp"
#include "action.hpp"
#include <iostream>

Plan::Plan(int horizon) : horizon(horizon) {}

void Plan::add_action(std::shared_ptr<Action> action, int time_step) {
    actions.push_back(action);
    time_steps.push_back(time_step);
}

int Plan::get_horizon() const {
    return horizon;
}

const std::vector<std::shared_ptr<Action>>& Plan::get_actions() const {
    return actions;
}

const std::vector<int>& Plan::get_time_steps() const {
    return time_steps;
}

void Plan::print() const {
    std::cout << "Plan found with horizon " << horizon << ":" << std::endl;
    for (size_t i = 0; i < actions.size(); i++) {
        std::cout << "  Time " << time_steps[i] << ": " << actions[i]->get_name() << std::endl;
    }
}
