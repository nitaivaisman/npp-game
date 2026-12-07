#include "ExpressionStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

ExpressionStatement::ExpressionStatement(const Token& token, Expression* expression)
    : Statement(token, ASTNode::ASTType::EXPRESSION_STATEMENT), _expression(expression) {
    if (!_expression) throw std::invalid_argument("ExpressionStatement cannot be null");
}

ExpressionStatement::~ExpressionStatement() {
    delete _expression;
}

std::ostream& ExpressionStatement::print(std::ostream& os) const {
    return os << "Expr " << *_expression;
}
