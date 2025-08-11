#include "pddl_lexer.hpp"
#include "pddl_parser.tab.hh"

namespace pddl {

int PDDLLexer::yylex(pddl::PDDLParser::semantic_type* yylval, 
                    pddl::PDDLParser::location_type* yylloc) {
    // Call the generated lexer
    return yyFlexLexer::yylex();
}

} // namespace pddl

// Global lexer instance
pddl::PDDLLexer* lexer_instance = nullptr;

// Global yylex function that connects to the lexer
int yylex(pddl::PDDLParser::semantic_type* yylval, 
         pddl::PDDLParser::location_type* yylloc) {
    if (lexer_instance) {
        return lexer_instance->yylex(yylval, yylloc);
    }
    return 0;
}
