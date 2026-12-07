#include "ParserRule.h"

void setRule(TokenType type, ParserRule rule) {
    rules[static_cast<size_t>(type)] = rule;
}

ParserRule& getRule(TokenType type) {
    return rules[static_cast<size_t>(type)];
}
