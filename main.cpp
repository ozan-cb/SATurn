#include <iostream>
#include <cadical.hpp>

int main() {
    std::cout << "Hello, satplan!" << std::endl;
    
    // Create a cadical solver instance
    CaDiCaL::Solver solver;
    
    // Add a simple formula: (x1 OR x2) AND (NOT x1 OR x2) AND (x1 OR NOT x2)
    // This formula is satisfiable with x1 = true, x2 = true
    solver.add(1);
    solver.add(2);
    solver.add(0); // Terminate first clause
    
    solver.add(-1);
    solver.add(2);
    solver.add(0); // Terminate second clause
    
    solver.add(1);
    solver.add(-2);
    solver.add(0); // Terminate third clause
    
    // Solve the formula
    int result = solver.solve();
    
    if (result == 10) {
        std::cout << "Formula is satisfiable" << std::endl;
        // Get the value of variable 1 and 2 in the solution
        std::cout << "x1 = " << solver.val(1) << std::endl;
        std::cout << "x2 = " << solver.val(2) << std::endl;
    } else if (result == 20) {
        std::cout << "Formula is unsatisfiable" << std::endl;
    } else {
        std::cout << "Solver returned unknown result" << std::endl;
    }
    
    return 0;
}
