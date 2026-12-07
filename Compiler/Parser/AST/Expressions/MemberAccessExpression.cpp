#include "MemberAccessExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"

MemberAccessExpression::MemberAccessExpression(const Token& token, Expression* left, Token member)
    : Expression(token, ASTNode::ASTType::MEMBER_ACCESS_EXPRESSION), _member(std::move(member)), _left(left) {

    if (!_left) { throw ParserError(_token.location, "Member access expression should have a value"); }
}

MemberAccessExpression::~MemberAccessExpression() {
    delete _left;
}

std::ostream& MemberAccessExpression::print(std::ostream& os) const {
    return os << *_left << "." << _member.lexeme;
}
