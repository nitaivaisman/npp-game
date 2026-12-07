#include "ArrayLiteralExpression.hpp"
#include "../../Parser.h"
#include "../../../ErrorHandler/ParserError.h"

ArrayLiteralExpression::ArrayLiteralExpression(const Token& token, const std::vector<Expression*>& values):
    Expression(token, ASTNode::ASTType::ARRAY_LITERAL_EXPRESSION), _values(values) {

    for (const auto& value : _values) {
        if (!value) {
            throw ParserError(_token.location, "Value for array literal expression required");
        }
    }
}

ArrayLiteralExpression::~ArrayLiteralExpression() {
    for (const auto& value : _values) {
        delete value;
    }
}

std::ostream& ArrayLiteralExpression::print(std::ostream& os) const {
    // string literals are stored as an array of chars - show them the way they were written
    if (_token.type == TokenType::STRING_VALUE) {
        return os << _token.lexeme;
    }

    os << "[";
    for (size_t i = 0; i < _values.size(); i++) {
        if (i > 0) os << ", ";
        os << *_values[i];
    }
    return os << "]";
}
