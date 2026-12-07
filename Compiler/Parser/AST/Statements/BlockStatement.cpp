#include "BlockStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

BlockStatement::BlockStatement(const Token& token, const std::vector<Statement*>& statements): Statement(token, ASTNode::ASTType::BLOCK_STATEMENT), _statements(statements)
{
    for(Statement* i : _statements) {
        if(!i) {
            throw ParserError(_token.location, "Irregular statement (nullptr)");
        }
    }
}

BlockStatement::BlockStatement(Statement* statement): Statement(statement->getToken(), ASTNode::ASTType::BLOCK_STATEMENT) {
    _statements.push_back(statement);
}

BlockStatement::~BlockStatement()
{
    for(Statement* i : _statements)
    {
        delete i;
    }
}

void BlockStatement::compile(Translator& translator) const {
    translator.beginScope();
    for (const auto* stmt : _statements) {
        stmt->compile(translator);
    }
    translator.endScope();
}

std::ostream& BlockStatement::print(std::ostream& os) const
{
    // The block prints only its body: every statement on a new line, one indentation level deeper.
    // The owner (func / if / for / while / a bare block) prints the header line before it.
    const std::string indent = "    ";

    if (_statements.empty()) {
        return os << "\n" << indent << "(empty)";
    }

    for (const Statement* statement : _statements) {
        std::ostringstream child;
        if (statement->getASTType() == ASTNode::ASTType::BLOCK_STATEMENT) child << "Block"; // a bare { ... }
        child << *statement;

        // indent every line of the child, so nested blocks keep moving right
        std::istringstream lines(child.str());
        std::string line;
        while (std::getline(lines, line)) {
            os << "\n" << indent << line;
        }
    }
    return os;
}
