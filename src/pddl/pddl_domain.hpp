#ifndef PDDL_DOMAIN_HPP
#define PDDL_DOMAIN_HPP

#include <string>
#include <vector>
#include <map>
#include <memory>

namespace pddl {

// Forward declarations
struct Predicate;
struct Action;

struct Domain {
    std::string name;
    std::vector<std::string> requirements;
    std::vector<std::shared_ptr<Predicate>> predicates;
    std::vector<std::shared_ptr<Action>> actions;
    
    Domain(const std::string& name);
    
    void add_requirement(const std::string& requirement);
    void add_predicate(std::shared_ptr<Predicate> predicate);
    void add_action(std::shared_ptr<Action> action);
};

struct Predicate {
    std::string name;
    std::vector<std::string> parameters;
    
    Predicate(const std::string& name, const std::vector<std::string>& parameters);
};

struct Action {
    std::string name;
    std::vector<std::string> parameters;
    std::vector<std::string> precondition_atoms;  // Simplified representation
    std::vector<std::string> add_effect_atoms;     // Simplified representation
    std::vector<std::string> delete_effect_atoms;  // Simplified representation
    
    Action(const std::string& name, const std::vector<std::string>& parameters);
    
    void add_precondition_atom(const std::string& atom);
    void add_add_effect_atom(const std::string& atom);
    void add_delete_effect_atom(const std::string& atom);
};

} // namespace pddl

#endif // PDDL_DOMAIN_HPP
