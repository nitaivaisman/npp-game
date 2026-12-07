#include "IndexExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"

IndexExpression::IndexExpression(const Token& token, Expression* left, Expression* index)
    : Expression(token, ASTNode::ASTType::INDEX_EXPRESSION), _left(left), _index(index) {

    if (!_left || !_index) { throw ParserError(_token.location, "Index expression required"); }
}

IndexExpression::~IndexExpression() {
    delete _left;
    delete _index;
}

std::ostream& IndexExpression::print(std::ostream& os) const {
    return os << *_left << "[" << *_index << "]";
}
