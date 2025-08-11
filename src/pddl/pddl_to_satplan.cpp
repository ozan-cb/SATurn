#include "pddl_to_satplan.hpp"
#include "../proposition.hpp"
#include "../action.hpp"
#include "../satplan_problem.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iterator>

namespace pddl {

std::vector<std::string> PDDLToSATPlanConverter::parse_atom(const std::string& atom) {
    std::vector<std::string> parts;
    std::string cleaned_atom = atom;
    
    // Remove parentheses
    if (cleaned_atom.front() == '(') {
        cleaned_atom = cleaned_atom.substr(1);
    }
    if (cleaned_atom.back() == ')') {
        cleaned_atom = cleaned_atom.substr(0, cleaned_atom.length() - 1);
    }
    
    // Split by whitespace
    std::istringstream iss(cleaned_atom);
    std::copy(std::istream_iterator<std::string>(iss),
              std::istream_iterator<std::string>(),
              std::back_inserter(parts));
    
    return parts;
}

std::string PDDLToSATPlanConverter::ground_atom(const std::string& atom, 
                                                const std::map<std::string, std::string>& parameter_mapping) {
    std::vector<std::string> parts = parse_atom(atom);
    if (parts.empty()) {
        return atom;
    }
    
    std::string grounded_atom = "(" + parts[0]; // Predicate name
    for (size_t i = 1; i < parts.size(); ++i) {
        auto it = parameter_mapping.find(parts[i]);
        if (it != parameter_mapping.end()) {
            grounded_atom += " " + it->second; // Replace parameter with object
        } else {
            grounded_atom += " " + parts[i]; // Keep as is (might already be grounded)
        }
    }
    grounded_atom += ")";
    
    return grounded_atom;
}

std::shared_ptr<SATPlanProblem> PDDLToSATPlanConverter::convert_to_satplan(
    std::shared_ptr<Domain> domain,
    std::shared_ptr<Problem> problem) {
    
    auto satplan_problem = std::make_shared<SATPlanProblem>();
    
    // Create a mapping from objects to their indices for grounding
    std::map<std::string, int> object_indices;
    for (size_t i = 0; i < problem->objects.size(); ++i) {
        object_indices[problem->objects[i]] = i;
    }
    
    // Create propositions for all possible grounded predicates
    std::map<std::string, std::shared_ptr<Proposition>> proposition_map;
    
    // For each predicate in the domain, create grounded versions based on objects
    for (const auto& predicate : domain->predicates) {
        if (predicate->parameters.empty()) {
            // Proposition with no parameters
            std::string prop_name = "(" + predicate->name + ")";
            auto prop = satplan_problem->add_proposition(prop_name);
            proposition_map[prop_name] = prop;
        } else {
            // Create all combinations of objects for the predicate parameters
            // For simplicity, we'll assume all parameters can be filled with any object
            // In a more sophisticated implementation, we would handle typing
            
            // Generate grounded propositions
            for (const auto& obj1 : problem->objects) {
                if (predicate->parameters.size() == 1) {
                    std::string prop_name = "(" + predicate->name + " " + obj1 + ")";
                    auto prop = satplan_problem->add_proposition(prop_name);
                    proposition_map[prop_name] = prop;
                } else if (predicate->parameters.size() == 2) {
                    for (const auto& obj2 : problem->objects) {
                        std::string prop_name = "(" + predicate->name + " " + obj1 + " " + obj2 + ")";
                        auto prop = satplan_problem->add_proposition(prop_name);
                        proposition_map[prop_name] = prop;
                    }
                }
                // Add more cases for higher arity predicates if needed
            }
        }
    }
    
    
    // For each action in the domain, create grounded versions based on objects
    for (const auto& pddl_action : domain->actions) {
        // Generate all combinations of objects for the action parameters
        if (pddl_action->parameters.size() == 1) {
            for (const auto& obj1 : problem->objects) {
                std::map<std::string, std::string> parameter_mapping;
                parameter_mapping[pddl_action->parameters[0]] = obj1;
                
                std::string action_name = pddl_action->name + "-" + obj1;
                auto satplan_action = satplan_problem->add_action(action_name);
                
                // Add preconditions
                for (const auto& precondition : pddl_action->precondition_atoms) {
                    std::string grounded_precondition = ground_atom(precondition, parameter_mapping);
                    auto prop_it = proposition_map.find(grounded_precondition);
                    if (prop_it != proposition_map.end()) {
                        satplan_action->add_precondition(prop_it->second);
                    }
                }
                
                // Add add effects
                for (const auto& effect : pddl_action->add_effect_atoms) {
                    std::string grounded_effect = ground_atom(effect, parameter_mapping);
                    auto prop_it = proposition_map.find(grounded_effect);
                    if (prop_it != proposition_map.end()) {
                        satplan_action->add_add_effect(prop_it->second);
                    }
                }
                
                // Add delete effects
                for (const auto& effect : pddl_action->delete_effect_atoms) {
                    std::string grounded_effect = ground_atom(effect, parameter_mapping);
                    auto prop_it = proposition_map.find(grounded_effect);
                    if (prop_it != proposition_map.end()) {
                        satplan_action->add_delete_effect(prop_it->second);
                    }
                }
                
            }
        } else if (pddl_action->parameters.size() == 2) {
            for (const auto& obj1 : problem->objects) {
                for (const auto& obj2 : problem->objects) {
                    if (obj1 == obj2) continue; // Skip if same object (common constraint)
                    
                    std::map<std::string, std::string> parameter_mapping;
                    parameter_mapping[pddl_action->parameters[0]] = obj1;
                    parameter_mapping[pddl_action->parameters[1]] = obj2;
                    
                    std::string action_name = pddl_action->name + "-" + obj1 + "-" + obj2;
                    auto satplan_action = satplan_problem->add_action(action_name);
                    
                    // Add preconditions
                    for (const auto& precondition : pddl_action->precondition_atoms) {
                        std::string grounded_precondition = ground_atom(precondition, parameter_mapping);
                        auto prop_it = proposition_map.find(grounded_precondition);
                        if (prop_it != proposition_map.end()) {
                            satplan_action->add_precondition(prop_it->second);
                        }
                    }
                    
                    // Add add effects
                    for (const auto& effect : pddl_action->add_effect_atoms) {
                        std::string grounded_effect = ground_atom(effect, parameter_mapping);
                        auto prop_it = proposition_map.find(grounded_effect);
                        if (prop_it != proposition_map.end()) {
                            satplan_action->add_add_effect(prop_it->second);
                        }
                    }
                    
                    // Add delete effects
                    for (const auto& effect : pddl_action->delete_effect_atoms) {
                        std::string grounded_effect = ground_atom(effect, parameter_mapping);
                        auto prop_it = proposition_map.find(grounded_effect);
                        if (prop_it != proposition_map.end()) {
                            satplan_action->add_delete_effect(prop_it->second);
                        }
                    }
                    
                }
            }
        } else if (pddl_action->parameters.empty()) {
            // Action with no parameters
            auto satplan_action = satplan_problem->add_action(pddl_action->name);
            
            // Add preconditions
            for (const auto& precondition : pddl_action->precondition_atoms) {
                auto prop_it = proposition_map.find(precondition);
                if (prop_it != proposition_map.end()) {
                    satplan_action->add_precondition(prop_it->second);
                }
            }
            
            // Add add effects
            for (const auto& effect : pddl_action->add_effect_atoms) {
                auto prop_it = proposition_map.find(effect);
                if (prop_it != proposition_map.end()) {
                    satplan_action->add_add_effect(prop_it->second);
                }
            }
            
            // Add delete effects
            for (const auto& effect : pddl_action->delete_effect_atoms) {
                auto prop_it = proposition_map.find(effect);
                if (prop_it != proposition_map.end()) {
                    satplan_action->add_delete_effect(prop_it->second);
                }
            }
            
        }
    }
    
    // Set initial state
    std::vector<std::shared_ptr<Proposition>> initial_true_props;
    for (const auto& atom : problem->initial_state_atoms) {
        auto prop_it = proposition_map.find(atom);
        if (prop_it != proposition_map.end()) {
            initial_true_props.push_back(prop_it->second);
        }
    }
    satplan_problem->set_initial_state(initial_true_props, true);
    
    // Set goal state
    std::vector<std::shared_ptr<Proposition>> goal_true_props;
    for (const auto& atom : problem->goal_state_atoms) {
        auto prop_it = proposition_map.find(atom);
        if (prop_it != proposition_map.end()) {
            goal_true_props.push_back(prop_it->second);
        }
    }
    satplan_problem->set_goal_state(goal_true_props, true);
    
    return satplan_problem;
}

} // namespace pddl
