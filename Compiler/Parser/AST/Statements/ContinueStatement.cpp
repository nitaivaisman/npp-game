#include "ContinueStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

ContinueStatement::ContinueStatement(const Token& token)
    : Statement(token, ASTNode::ASTType::CONTINUE_STATEMENT) {}

std::ostream& ContinueStatement::print(std::ostream& os) const {
    return os << "Continue";
}
