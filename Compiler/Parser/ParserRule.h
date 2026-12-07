#pragma once
#include <array>
#include "../Lexer/Lexemes.h"
#include "AST/Expression.h"

class Parser;

enum class Precedence {
    NONE, // ) ] ; , : { } EOF
    ASSIGNMENT, // = += -= *= /=
    OR, // or
    AND, // and
    EQUALITY, // == !=
    COMPARISON, // < > <= >=
    TERM, // + -
    FACTOR, // * / %
    UNARY, // -x ! not ++x --x
    CALL, // ( [ . x++ x--
    PRIMARY // 1... bob
};

struct ParserRule {
    Precedence _precedence;
    ASTNode* (Parser::* _nud) (const Token&);
    ASTNode* (Parser::* _led) (const Token&, Expression*);
};

static std::array<ParserRule, static_cast<size_t>(TokenType::COUNT)> rules = {};

void setRule(TokenType type, ParserRule rule);
ParserRule& getRule(TokenType type);