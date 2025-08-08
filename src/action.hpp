#ifndef ACTION_HPP
#define ACTION_HPP

#include <string>
#include <vector>
#include <memory>

class Proposition;

class Action {
private:
    std::string name;
    int id;
    std::vector<std::shared_ptr<Proposition>> preconditions;
    std::vector<std::shared_ptr<Proposition>> add_effects;
    std::vector<std::shared_ptr<Proposition>> delete_effects;

public:
    Action(const std::string& name, int id);
    
    const std::string& get_name() const;
    int get_id() const;
    
        // Get SAT variable for this action at time t with horizon T
        int get_sat_variable(int t, int horizon) const;
    
    // Adders for preconditions and effects
    void add_precondition(std::shared_ptr<Proposition> prop);
    void add_add_effect(std::shared_ptr<Proposition> prop);
    void add_delete_effect(std::shared_ptr<Proposition> prop);
    
    // Getters for preconditions and effects
    const std::vector<std::shared_ptr<Proposition>>& get_preconditions() const;
    const std::vector<std::shared_ptr<Proposition>>& get_add_effects() const;
    const std::vector<std::shared_ptr<Proposition>>& get_delete_effects() const;
};

#endif // ACTION_HPP
