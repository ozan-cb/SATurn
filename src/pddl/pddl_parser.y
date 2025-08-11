%{
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdio>
#include <fstream>
#include <FlexLexer.h>
#include "pddl_domain.hpp"
#include "pddl_problem.hpp"

// Global variables for parsed objects
namespace pddl {
std::shared_ptr<Domain> current_domain = nullptr;
std::shared_ptr<Problem> current_problem = nullptr;
std::shared_ptr<Action> current_action = nullptr;
}

%}

%require "3.7"
%language "c++"
%define api.value.type variant
%define api.namespace {pddl}
%define api.parser.class {PDDLParser}

%parse-param {std::shared_ptr<pddl::Domain>& domain}
%parse-param {std::shared_ptr<pddl::Problem>& problem}

%code requires {
#include <string>
#include <vector>
#include <memory>
#include "pddl_domain.hpp"
#include "pddl_problem.hpp"
}

%code provides {
// Forward declaration of the lexer function expected by the parser
int yylex(pddl::PDDLParser::semantic_type* yylval,
          pddl::PDDLParser::location_type* yylloc);
}

%locations
%define parse.error verbose

// Token declarations
%token DEFINE PDDL_DOMAIN PROBLEM PREDICATES ACTION PARAMETERS PRECONDITION EFFECT
%token AND NOT OBJECTS INIT GOAL
%token LPAREN RPAREN DASH
%token <std::string> IDENTIFIER VARIABLE

// Type declarations for grammar rules
%type <std::string> domain_name problem_name
%type <std::vector<std::string>> parameter_list argument_list
%type <std::string> atom

// Grammar rules
%start pddl_file

%%

pddl_file
    : domain_definition
    | problem_definition
    ;

domain_definition
    : LPAREN DEFINE LPAREN PDDL_DOMAIN domain_name RPAREN domain_body RPAREN
    ;

domain_name
    : IDENTIFIER {
        pddl::current_domain = std::make_shared<pddl::Domain>($1);
        $$ = $1;
      }
    ;

domain_body
    : requirements predicates actions
    | requirements predicates
    | predicates actions
    | predicates
    ;

requirements
    : LPAREN ':' requirement_list RPAREN
    ;

requirement_list
    : IDENTIFIER {
        if (pddl::current_domain) {
          pddl::current_domain->add_requirement($1);
        }
      }
    | requirement_list IDENTIFIER {
        if (pddl::current_domain) {
          pddl::current_domain->add_requirement($2);
        }
      }
    ;

predicates
    : LPAREN ':' PREDICATES predicate_list RPAREN
    ;

predicate_list
    : predicate_declaration
    | predicate_list predicate_declaration
    ;

predicate_declaration
    : LPAREN IDENTIFIER parameter_list RPAREN {
        if (pddl::current_domain) {
          pddl::current_domain->add_predicate(std::make_shared<pddl::Predicate>($2, $3));
        }
      }
    | LPAREN IDENTIFIER RPAREN {
        if (pddl::current_domain) {
          pddl::current_domain->add_predicate(std::make_shared<pddl::Predicate>($2, std::vector<std::string>()));
        }
      }
    ;

parameter_list
    : VARIABLE {
        $$ = std::vector<std::string>(1, $1);
      }
    | parameter_list VARIABLE {
        $1.push_back($2);
        $$ = $1;
      }
    ;

actions
    : action_definition
    | actions action_definition
    ;

action_definition
    : LPAREN ':' ACTION IDENTIFIER action_body RPAREN {
        if (pddl::current_domain) {
          pddl::current_action = std::make_shared<pddl::Action>($4, std::vector<std::string>());
          pddl::current_domain->add_action(pddl::current_action);
        }
      }
    ;

action_body
    : parameters precondition effect
    | parameters precondition
    | parameters effect
    | parameters
    ;

parameters
    : LPAREN ':' PARAMETERS LPAREN parameter_declarations RPAREN RPAREN
    ;

parameter_declarations
    : VARIABLE {
        if (pddl::current_action) {
          pddl::current_action->parameters.push_back($1);
        }
      }
    | parameter_declarations VARIABLE {
        if (pddl::current_action) {
          pddl::current_action->parameters.push_back($2);
        }
      }
    ;

precondition
    : LPAREN ':' PRECONDITION precondition_expression RPAREN
    ;

precondition_expression
    : atom {
        if (pddl::current_action) {
          pddl::current_action->add_precondition_atom($1);
        }
      }
    | LPAREN AND precondition_atom_list RPAREN {
        // Handle AND precondition list
      }
    ;

precondition_atom_list
    : atom {
        if (pddl::current_action) {
          pddl::current_action->add_precondition_atom($1);
        }
      }
    | precondition_atom_list atom {
        if (pddl::current_action) {
          pddl::current_action->add_precondition_atom($2);
        }
      }
    ;

effect
    : LPAREN ':' EFFECT effect_expression RPAREN
    ;

effect_expression
    : atom {
        if (pddl::current_action) {
          pddl::current_action->add_add_effect_atom($1);
        }
      }
    | LPAREN NOT atom RPAREN {
        if (pddl::current_action) {
          pddl::current_action->add_delete_effect_atom($3);
        }
      }
    | LPAREN AND effect_atom_list RPAREN {
        // Handle AND effect list
      }
    ;

effect_atom_list
    : effect_atom
    | effect_atom_list effect_atom
    ;

effect_atom
    : atom {
        if (pddl::current_action) {
          pddl::current_action->add_add_effect_atom($1);
        }
      }
    | LPAREN NOT atom RPAREN {
        if (pddl::current_action) {
          pddl::current_action->add_delete_effect_atom($3);
        }
      }
    ;

atom
    : LPAREN IDENTIFIER RPAREN {
        $$ = "(" + $2 + ")";
      }
    | LPAREN IDENTIFIER argument_list RPAREN {
        $$ = "(" + $2;
        for (const auto& arg : $3) {
          $$ += " " + arg;
        }
        $$ += ")";
      }
    ;

argument_list
    : VARIABLE {
        $$ = std::vector<std::string>(1, $1);
      }
    | IDENTIFIER {
        $$ = std::vector<std::string>(1, $1);
      }
    | argument_list VARIABLE {
        $1.push_back($2);
        $$ = $1;
      }
    | argument_list IDENTIFIER {
        $1.push_back($2);
        $$ = $1;
      }
    ;

problem_definition
    : LPAREN DEFINE LPAREN PROBLEM problem_name RPAREN problem_body RPAREN
    ;

problem_name
    : IDENTIFIER {
        pddl::current_problem = std::make_shared<pddl::Problem>($1);
        $$ = $1;
      }
    ;

problem_body
    : problem_domain objects init goal
    | problem_domain objects init
    | problem_domain init goal
    | problem_domain init
    | objects init goal
    | objects init
    | init goal
    | init
    ;

problem_domain
    : LPAREN ':' PDDL_DOMAIN IDENTIFIER RPAREN {
        if (pddl::current_problem) {
          pddl::current_problem->set_domain_name($4);
        }
      }
    ;

objects
    : LPAREN ':' OBJECTS object_list RPAREN
    ;

object_list
    : IDENTIFIER {
        if (pddl::current_problem) {
          pddl::current_problem->add_object($1);
        }
      }
    | object_list IDENTIFIER {
        if (pddl::current_problem) {
          pddl::current_problem->add_object($2);
        }
      }
    ;

init
    : LPAREN ':' INIT init_atom_list RPAREN
    ;

init_atom_list
    : atom {
        if (pddl::current_problem) {
          pddl::current_problem->add_initial_state_atom($1);
        }
      }
    | init_atom_list atom {
        if (pddl::current_problem) {
          pddl::current_problem->add_initial_state_atom($2);
        }
      }
    ;

goal
    : LPAREN ':' GOAL goal_expression RPAREN
    ;

goal_expression
    : atom {
        if (pddl::current_problem) {
          pddl::current_problem->add_goal_state_atom($1);
        }
      }
    | LPAREN AND goal_atom_list RPAREN {
        // Handle AND goal list
      }
    ;

goal_atom_list
    : atom {
        if (pddl::current_problem) {
          pddl::current_problem->add_goal_state_atom($1);
        }
      }
    | goal_atom_list atom {
        if (pddl::current_problem) {
          pddl::current_problem->add_goal_state_atom($2);
        }
      }
    ;

%%

void yyerror(pddl::PDDLParser::location_type* loc, std::shared_ptr<pddl::Domain>& domain, 
             std::shared_ptr<pddl::Problem>& problem, const char* s) {
    std::cerr << "Error: " << s << " at line " << loc->begin.line << std::endl;
}
