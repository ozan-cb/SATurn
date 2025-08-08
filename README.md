# SATPlan Framework

This is a C++ implementation of a SATPlan framework for solving planning problems using SAT solvers.

## Overview

SATPlan is a approach to solving planning problems by encoding them as Boolean satisfiability (SAT) problems. This implementation uses the CaDiCaL SAT solver to find solutions to planning problems.

## Features

- Proposition representation with unique IDs and SAT variable encoding
- Action representation with preconditions, add effects, and delete effects
- Planning problem encoding as SAT with:
  - Initial state constraints
  - Goal state constraints
  - Action execution constraints (exactly one action per time step)
  - Action uniqueness constraints (each action can be executed at most once)
  - Precondition constraints (actions can only be executed if their preconditions are met)
  - Effect constraints (actions change the state according to their add/delete effects)
  - Frame axioms (propositions not affected by actions remain unchanged)
- Plan extraction from SAT solutions
- Iterative horizon increasing to find minimal plans

## Building and Running

To build and run the project:

```bash
./build.sh
./build/satplan
```

## Example Problem

The framework includes a simple blocks world planning problem with two blocks (A and B) and six actions:
- pick-up-a
- pick-up-b
- put-down-a
- put-down-b
- stack-a-on-b
- stack-b-on-a

The initial state has both blocks on the table and clear, with nothing being held. The goal state is to have block A on block B while keeping block A clear.

## Implementation Details

### Propositions

Propositions are represented by the `Proposition` class, which includes:
- A name for the proposition
- A unique ID
- A method to get the SAT variable for the proposition at a given time step

### Actions

Actions are represented by the `Action` class, which includes:
- A name for the action
- A unique ID
- Precondition propositions
- Add effect propositions
- Delete effect propositions
- A method to get the SAT variable for the action at a given time step

### Planning Problems

Planning problems are represented by the `SATPlanProblem` class, which includes:
- Methods to add propositions and actions
- Methods to set initial and goal states
- A method to encode the planning problem as SAT for a given horizon
- A method to solve the planning problem by finding a minimal plan

### SAT Encoding

The planning problem is encoded as SAT with the following constraints:

1. **Initial State Constraints**: Propositions that are true/false in the initial state are constrained to have the appropriate truth values at time 0.

2. **Goal State Constraints**: Propositions that are true/false in the goal state are constrained to have the appropriate truth values at the horizon time step.

3. **Action Execution Constraints**: At each time step, exactly one action must be executed. This is encoded using:
   - At most one action can be executed (pairwise constraints)
   - At least one action must be executed (disjunction of all action variables)

4. **Action Uniqueness Constraints**: Each action can be executed at most once across all time steps. This is encoded using pairwise constraints.

5. **Precondition Constraints**: If an action is executed at a time step, all of its preconditions must be true at that time step. This is encoded as: `-action_var OR precondition_var`

6. **Effect Constraints**: 
   - Add effects: If an action is executed at a time step, the propositions it adds must be true at the next time step. This is encoded as: `-action_var OR effect_var_t1`
   - Delete effects: If an action is executed at a time step, the propositions it deletes must be false at the next time step. This is encoded as: `-action_var OR -effect_var_t1`

7. **Frame Axioms**: Propositions that are not affected by any actions remain unchanged from one time step to the next. This is encoded using bidirectional implications.

### Plan Solving

The `solve` method in `SATPlanProblem` works by:
1. Trying horizons from 1 to 10
2. For each horizon, encoding the planning problem as SAT
3. Using the SAT solver to find a solution
4. If a solution is found, extracting the plan and verifying that it achieves the goal
5. If the goal is achieved, returning the plan
6. If no solution is found or the goal is not achieved, trying the next horizon

## Dependencies

- CaDiCaL SAT solver (https://github.com/arminbiere/cadical)
- CMake
- C++ compiler with C++11 support

## License

This project is licensed under the MIT License.
