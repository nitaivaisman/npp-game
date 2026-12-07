#include "AssignmentExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"

AssignmentExpression::AssignmentExpression(const Token& token, Expression* left, Expression* right)
    : Expression(token, ASTNode::ASTType::ASSIGNMENT_EXPRESSION), _left(left), _right(right) {

    if (!_left || !_right) { throw std::invalid_argument("Assignment Expression should not have a null argument - value nor identifier"); }
}

AssignmentExpression::~AssignmentExpression() {
    delete _left;
    delete _right;
}

std::ostream& AssignmentExpression::print(std::ostream& os) const {
    // x++ / x-- are stored as x += 1 / x -= 1, but keep their original lexeme - show them as written
    if (_token.lexeme == "++" || _token.lexeme == "--") {
        return os << "(" << *_left << _token.lexeme << ")";
    }

    const char* op;
    switch (_token.type) {
    case TokenType::EQUAL:                op = " = ";  break;
    case TokenType::PLUS_EQUAL:           op = " += "; break;
    case TokenType::MINUS_EQUAL:          op = " -= "; break;
    case TokenType::MULTIPLICATION_EQUAL: op = " *= "; break;
    case TokenType::DIVISION_EQUAL:       op = " /= "; break;
    default:
        throw ParserError(_token.location, "Unknown token type");
    }

    return os << "(" << *_left << op << *_right << ")";
}
