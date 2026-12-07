#include "VariableExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"

VariableExpression::VariableExpression(const Token& token)
    : Expression(token, ASTNode::ASTType::VARIABLE_EXPRESSION), _variableName(token.lexeme) {}

std::ostream& VariableExpression::print(std::ostream& os) const {
    return os << _variableName;
}
