# SATPlan Implementation Plan

## Objective
Implement a SATPlan framework in C++ that can solve planning problems by encoding them as SAT problems.

## Approach
1. Create classes for propositions and actions
2. Implement SAT encoding for planning problems
3. Use a SAT solver to find solutions
4. Extract plans from SAT solutions

## Classes

### Proposition
- id: int
- name: string
- get_sat_variable(t): int

### Action
- id: int
- name: string
- preconditions: vector<Proposition>
- add_effects: vector<Proposition>
- delete_effects: vector<Proposition>
- get_sat_variable(t, horizon): int

### SATPlanProblem
- propositions: vector<Proposition>
- actions: vector<Action>
- initial_state: map<int, bool>
- goal_state: map<int, bool>
- add_proposition(name): Proposition
- add_action(name): Action
- set_initial_state(props, value): void
- set_goal_state(props, value): void
- encode_horizon(solver, horizon): void
- solve(): Plan

### Plan
- actions: vector<pair<Action, int>>
- horizon: int
- add_action(action, time): void
- print(): void

## SAT Encoding

### Proposition Variables
For a proposition with ID `i` at time `t`, the SAT variable is `i + max_proposition_id * t`.

### Action Variables
For an action with ID `i` at time `t` with horizon `h`, the SAT variable is `i + max_action_id * t + max_action_id * h * 10`.

### Constraints

1. **Initial State**: For each proposition in the initial state, add a unit clause constraining its value at time 0.

2. **Goal State**: For each proposition in the goal state, add a unit clause constraining its value at the horizon time step.

3. **Action Execution**: At each time step, exactly one action must be executed.
   - At most one: For each pair of actions at the same time step, add a binary clause constraining that both cannot be true.
   - At least one: For each time step, add a clause that is the disjunction of all action variables at that time step.

4. **Action Uniqueness**: Each action can be executed at most once.
   - For each action, and for each pair of time steps, add a binary clause constraining that the action cannot be executed at both time steps.

5. **Preconditions**: If an action is executed at time `t`, all of its preconditions must be true at time `t`.
   - For each action and each precondition, add a binary clause: `-action_var OR precondition_var`

6. **Effects**: 
   - Add effects: If an action is executed at time `t`, the propositions it adds must be true at time `t+1`.
     - For each action and each add effect, add a binary clause: `-action_var OR effect_var_t1`
   - Delete effects: If an action is executed at time `t`, the propositions it deletes must be false at time `t+1`.
     - For each action and each delete effect, add a binary clause: `-action_var OR -effect_var_t1`

7. **Frame Axioms**: Propositions that are not affected by any actions remain unchanged from one time step to the next.
   - For each proposition that is not affected by any actions at time `t`, add two binary clauses:
     - `-prop_var_t OR prop_var_t1`
     - `prop_var_t OR -prop_var_t1`
   - For each proposition that is affected by actions at time `t`, add more complex constraints to ensure it remains unchanged unless an affecting action is executed.
