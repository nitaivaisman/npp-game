#include "ProgramStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

ProgramStatement::ProgramStatement(const std::vector<Statement*>& statements): Statement({TokenType::NONE, "", {0, 0}}, ASTNode::ASTType::PROGRAM), _statements(statements) {
        for(Statement* statement : _statements) {
            if(!statement) {
                throw ParserError(_token.location, "Irregular statement (nullptr)");
            }
        }
    }

ProgramStatement::~ProgramStatement() {
    for(Statement* statement : _statements) {
        delete statement;
    }
}

void ProgramStatement::compile(Translator& translator) const {
    for (const auto* stmt : _statements) {
        stmt->compile(translator);
    }

    translator.emit(Opcode::HALT);
}

std::ostream& ProgramStatement::print(std::ostream& os) const {
    os << "Program (" << _statements.size() << " statements)" << std::endl;
    for (const Statement* statement : _statements) {
        if (statement->getASTType() == ASTNode::ASTType::BLOCK_STATEMENT) os << "Block"; // a bare { ... }
        os << *statement << std::endl;
    }

    return os;
}
