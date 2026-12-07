#include "ImportStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

ImportStatement::ImportStatement(const Token& token, const Token& module)
    : Statement(token, ASTNode::ASTType::IMPORT_STATEMENT), _module(module) {}

std::ostream& ImportStatement::print(std::ostream& os) const {
    return os << "Import " << _module.lexeme;
}
