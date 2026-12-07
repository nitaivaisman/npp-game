#include "ReturnStatement.hpp"
#include "../../../Translator/Translator.h"
#include "../../../ErrorHandler/ParserError.h"

ReturnStatement::ReturnStatement(const Token& token, Expression* value)
    : Statement(token, ASTNode::ASTType::RETURN_STATEMENT), _value(value) {}

ReturnStatement::~ReturnStatement() {
    delete _value;
}

void ReturnStatement::compile(Translator& translator) const {
    if (!translator.inFunction()) throw std::runtime_error("'return' outside of a function!");

    if (_value) _value->compile(translator);
    else translator.emit(Opcode::NIL);

    translator.emit(Opcode::RET);
}

std::ostream& ReturnStatement::print(std::ostream& os) const {
    os << "Return";
    if (_value) os << " " << *_value;
    return os;
}
