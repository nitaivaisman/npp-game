#include "ErrorStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

ErrorStatement::ErrorStatement(const Token& token)
        : Statement(token, ASTNode::ASTType::ERROR_STATEMENT) {}

std::ostream& ErrorStatement::print(std::ostream& os) const {
    return os << "<error>";
}
