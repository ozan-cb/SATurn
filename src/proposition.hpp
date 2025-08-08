#ifndef PROPOSITION_HPP
#define PROPOSITION_HPP

#include <string>

class Proposition {
private:
    std::string name;
    int id;

public:
    Proposition(const std::string& name, int id);
    
    const std::string& get_name() const;
    int get_id() const;
    
    // Get SAT variable for this proposition at time t
    int get_sat_variable(int t) const;
};

#endif // PROPOSITION_HPP
