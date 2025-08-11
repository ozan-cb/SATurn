# PDDL Parser Implementation Plan (Flex/Bison)

## Objective
Replace the current hand-written PDDL parser with a proper parser implementation using Flex/Bison that can handle the full PDDL syntax.

## Approach
1. Start with minimal grammar and tests
2. Gradually expand the grammar to support more PDDL features
3. Maintain compatibility with existing data structures
4. Ensure robust error handling and reporting

## Phase 1: Foundation and Testing

### 1.1 Create Test Framework
- Set up Google Test or Catch2 for unit testing
- Create test cases for the gripper domain/problem files
- Add tests for basic PDDL syntax elements

### 1.2 Minimal Lexer Implementation
Create `src/pddl/pddl_lexer.l` with basic tokens:
- Keywords: `define`, `domain`, `problem`, `predicates`, `action`, `parameters`, `precondition`, `effect`, `and`, `not`
- Punctuation: `(`, `)`, `-`
- Identifiers: predicate names, action names, parameter names
- Whitespace and comment handling

### 1.3 Minimal Parser Implementation
Create `src/pddl/pddl_parser.y` with basic grammar rules:
- Domain definition structure
- Predicate declarations
- Simple action definitions
- Problem definition structure
- Object declarations
- Initial state atoms
- Goal state atoms

## Phase 2: Grammar Expansion

### 2.1 Enhanced Domain Grammar
- Requirements section
- Types section
- Constants section
- Extended predicate parameter typing
- More complex action preconditions and effects

### 2.2 Enhanced Problem Grammar
- Domain reference validation
- Typed objects
- Complex initial state expressions
- Complex goal expressions

### 2.3 Error Handling
- Syntax error reporting with line numbers
- Semantic error checking
- Recovery mechanisms

## Phase 3: Integration and Optimization

### 3.1 Integration with Existing Code
- Replace current parser implementation
- Maintain same API interface
- Ensure compatibility with pddl_to_satplan converter

### 3.2 Performance Optimization
- Efficient AST construction
- Memory management
- Parser speed improvements

## File Structure
```
src/pddl/
├── pddl_lexer.l          # Flex lexer definition
├── pddl_parser.y         # Bison parser definition
├── pddl_parser.hpp      # Updated parser interface
├── pddl_parser.cpp      # Updated parser implementation
├── pddl_domain.hpp      # Domain data structures (existing)
├── pddl_domain.cpp      # Domain implementation (existing)
├── pddl_problem.hpp     # Problem data structures (existing)
├── pddl_problem.cpp     # Problem implementation (existing)
└── pddl_to_satplan.hpp  # Converter (existing)
```

## Test Cases

### Basic Domain Parsing
```pddl
(define (domain gripper-strips)
  (:predicates (room ?r) (ball ?b) (gripper ?g) (at-robby ?r)
               (at ?b ?r) (free ?g) (carry ?o ?g))
  (:action move
   :parameters (?from ?to)
   :precondition (and (room ?from) (room ?to) (at-robby ?from))
   :effect (and (at-robby ?to) (not (at-robby ?from))))
)
```

### Basic Problem Parsing
```pddl
(define (problem strips-gripper2)
  (:domain gripper-strips)
  (:objects rooma roomb ball1 ball2 left right)
  (:init (room rooma) (room roomb) (ball ball1) (ball ball2)
         (gripper left) (gripper right) (at-robby rooma)
         (free left) (free right) (at ball1 rooma) (at ball2 rooma))
  (:goal (at ball1 roomb))
)
```

## Implementation Steps

### Step 1: Create Basic Lexer
- Define tokens for keywords, identifiers, and punctuation
- Handle whitespace and comments correctly
- Test lexer output with sample PDDL files

### Step 2: Create Basic Parser Grammar
- Define grammar rules for domain and problem structure
- Implement AST node creation
- Test parsing with basic examples

### Step 3: Integrate with Existing Data Structures
- Map parser output to Domain and Problem classes
- Ensure all existing functionality is preserved
- Test with current main.cpp

### Step 4: Expand Grammar Support
- Add support for typed parameters
- Add support for complex logical expressions
- Add support for numeric expressions (if needed)

### Step 5: Add Error Handling
- Implement detailed error messages
- Add syntax validation
- Test error cases

### Step 6: Comprehensive Testing
- Test with various PDDL domains/problems
- Performance testing
- Edge case handling

## Build System Updates
- Update CMakeLists.txt to include flex/bison compilation
- Ensure generated files are properly included
- Maintain backward compatibility

## Expected Benefits
- More robust parsing with better error reporting
- Easier to extend for additional PDDL features
- Standardized parser implementation
- Better maintainability
