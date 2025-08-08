#ifndef PLAN_HPP
#define PLAN_HPP

#include <vector>
#include <memory>
#include <string>

class Action;

class Plan {
private:
    int horizon;
    std::vector<std::shared_ptr<Action>> actions;
    std::vector<int> time_steps;

public:
    Plan(int horizon);
    
    void add_action(std::shared_ptr<Action> action, int time_step);
    
    int get_horizon() const;
    
    const std::vector<std::shared_ptr<Action>>& get_actions() const;
    const std::vector<int>& get_time_steps() const;
    
    void print() const;
};

#endif // PLAN_HPP
