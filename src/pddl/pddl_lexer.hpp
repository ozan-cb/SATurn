#ifndef PDDL_LEXER_HPP
#define PDDL_LEXER_HPP

#include <FlexLexer.h>
#include "pddl_parser.tab.hh"

namespace pddl {

class PDDLLexer : public yyFlexLexer {
public:
    PDDLLexer(std::istream* in) : yyFlexLexer(in) {}
    
    int yylex(pddl::PDDLParser::semantic_type* yylval, 
              pddl::PDDLParser::location_type* yylloc);
};

} // namespace pddl

#endif // PDDL_LEXER_HPP
