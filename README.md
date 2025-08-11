# SATurn

This is a C++ implementation of a SAT-based AI planning framework called SATurn for solving planning problems using SAT solvers. SATurn is an automated planner that uses Boolean satisfiability techniques to find sequences of actions that achieve specified goals.

## What is a Planning Problem?

A planning problem involves finding a sequence of actions to achieve a specific goal from an initial state. Think of it as solving a puzzle where you need to figure out the steps to get from where you are to where you want to be.

For example, consider a robot in a house that needs to move a ball from room A to room B. The robot can perform actions like `move` (to change rooms), `pick` (to pick up objects), and `drop` (to put down objects). The planning problem would be to find the sequence of these actions that successfully moves the ball to room B.

## Overview

SATPlan is an approach to solving planning problems by encoding them as Boolean satisfiability (SAT) problems. This implementation uses the CaDiCaL SAT solver to find solutions to planning problems.

The framework works by:
1. Converting planning problems into SAT problems
2. Using a SAT solver to find satisfying assignments
3. Extracting action sequences (plans) from these assignments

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
./build/SATurn <pddl_file>
```

## Example Problem: Gripper Domain

The framework includes a classic "gripper" planning problem. This problem involves a robot with grippers that can carry balls between rooms.

### Domain Definition (gripper_domain.pddl)

```pddl
(define (domain gripper-strips)
  (:predicates (room ?r) (ball ?b) (gripper ?g) (at-robby ?r)
               (at ?b ?r) (free ?g) (carry ?o ?g))
  (:action move
   :parameters (?from ?to)
   :precondition (and (room ?from)
                      (room ?to)
                      (at-robby ?from))
   :effect (and (at-robby ?to)
                (not (at-robby ?from))))
  (:action pick
   :parameters (?obj ?room ?gripper)
   :precondition (and (ball ?obj)
                      (room ?room)
                      (gripper ?gripper)
                      (at ?obj ?room)
                      (at-robby ?room)
                      (free ?gripper))
   :effect (and (carry ?obj ?gripper)
                (not (at ?obj ?room))
                (not (free ?gripper))))
  (:action drop
   :parameters (?obj ?room ?gripper)
   :precondition (and (ball ?obj)
                      (room ?room)
                      (gripper ?gripper)
                      (carry ?obj ?gripper)
                      (at-robby ?room))
   :effect (and (at ?obj ?room)
                (free ?gripper)
                (not (carry ?obj ?gripper)))))
```

### Problem Definition (gripper_problem.pddl)

```pddl
(define (problem strips-gripper2)
    (:domain gripper-strips)
    (:objects rooma roomb ball1 ball2 left right)
    (:init (room rooma)
           (room roomb)
           (ball ball1)
           (ball ball2)
           (gripper left)
           (gripper right)
           (at-robby rooma)
           (free left)
           (free right)
           (at ball1 rooma)
           (at ball2 rooma))
    (:goal (at ball1 roomb)))
```

In this example:
- We have two rooms (`rooma` and `roomb`) and two balls (`ball1` and `ball2`)
- The robot starts in `rooma` with both grippers free
- Both balls start in `rooma`
- The goal is to move `ball1` to `roomb`

## Other Example Problems

You can define your own planning problems using the PDDL (Planning Domain Definition Language) format. Here are some simple examples:

### Blocks World

```pddl
(define (domain blocks-world)
  (:predicates (on ?x ?y) (ontable ?x) (clear ?x) (handempty) (holding ?x))
  (:action pick-up
   :parameters (?x)
   :precondition (and (ontable ?x) (clear ?x) (handempty))
   :effect (and (not (ontable ?x)) (not (clear ?x)) (not (handempty)) (holding ?x)))
  (:action put-down
   :parameters (?x)
   :precondition (holding ?x)
   :effect (and (not (holding ?x)) (clear ?x) (handempty) (ontable ?x)))
  (:action stack
   :parameters (?x ?y)
   :precondition (and (holding ?x) (clear ?y))
   :effect (and (not (holding ?x)) (not (clear ?y)) (clear ?x) (handempty) (on ?x ?y))))
```

### Simple Robot Navigation

```pddl
(define (domain robot-navigation)
  (:predicates (at ?x) (connected ?x ?y))
  (:action move
   :parameters (?from ?to)
   :precondition (and (at ?from) (connected ?from ?to))
   :effect (and (not (at ?from)) (at ?to))))
```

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
- C++ compiler with C++17 support
- Flex and Bison for PDDL parsing

## License

MIT License

Copyright (c) 2025 SATurn

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
