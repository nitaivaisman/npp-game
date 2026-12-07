#include "IfStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"

IfStatement::IfStatement(const Token& token, Expression* condition, Statement* then, Statement* elseStatement)
    : Statement(token, ASTNode::ASTType::IF_STATEMENT), _condition(condition), _thenStatement(then), _elseStatement(elseStatement) {

    if (!_condition || !_thenStatement) throw ParserError(_token.location, "unexpected token '" + tokensTypesToString[_token.type] + "'");;
}

IfStatement::~IfStatement() {
    delete _condition;
    delete _thenStatement;
    delete _elseStatement;
}

void IfStatement::compile(Translator &translator) const {
    _condition->compile(translator);

    size_t pos = translator.emitEmptyJump(Opcode::JMP_IF_FALSE);
    _thenStatement->compile(translator);

    size_t else_pos = 0;
    if (_elseStatement != nullptr) {
        else_pos = translator.emitEmptyJump(Opcode::JMP);
    }
    translator.patchEmptyJump(pos);

    if (_elseStatement != nullptr) {
        _elseStatement->compile(translator);
        translator.patchEmptyJump(else_pos);
    }
}

std::ostream& IfStatement::print(std::ostream& os) const {
    // an elif is an IfStatement whose token is ELIF, chained as the else of the previous one
    os << (_token.type == TokenType::ELIF ? "Elif " : "If ") << *_condition;
    os << *_thenStatement;

    if (_elseStatement) {
        if (_elseStatement->getASTType() == ASTNode::ASTType::IF_STATEMENT) {
            os << "\n" << *_elseStatement; // Elif - same level as the If
        } else {
            os << "\nElse" << *_elseStatement;
        }
    }

    return os;
}
