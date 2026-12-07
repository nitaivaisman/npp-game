#include "BreakStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

BreakStatement::BreakStatement(const Token& token): Statement(token, ASTNode::ASTType::BREAK_STATEMENT)
{
    if(_token.type != TokenType::BREAK)
    {
        throw ParserError(_token.location, "expected '" + tokensTypesToString[TokenType::BREAK] + "', got '" + tokensTypesToString[_token.type] + "'.");
    }
}

std::ostream& BreakStatement::print(std::ostream &os) const
{
    return os << "Break";
}
