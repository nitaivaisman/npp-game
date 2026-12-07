#include "CallExpression.hpp"

#include "../../ParserRule.h"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

CallExpression::CallExpression(const Token& token, Expression* callee, const std::vector<Expression*>& arguments)
    : Expression(token, ASTNode::ASTType::CALL_EXPRESSION), _arguments(arguments), _callee(callee) {

    if (!_callee) { throw std::invalid_argument("Call Expression should not have a null callee"); }

    for (const auto& argument : _arguments) { if (!argument) throw std::invalid_argument("Argument should not have a null argument"); }
}

CallExpression::~CallExpression() {
    for (const auto& argument : _arguments) {
        delete argument;
    }

    delete _callee;
}

void CallExpression::compile(Translator& translator) const {
    for (const Expression* arg : _arguments) arg->compile(translator);
    translator.emit(Opcode::CALL);
    translator.emit(translator.resolveFunction(_callee->getToken().lexeme));
    translator.emit(static_cast<Byte>(_arguments.size()));
}

std::ostream& CallExpression::print(std::ostream& os) const {
    os << *_callee << "(";
    for (size_t i = 0; i < _arguments.size(); i++) {
        if (i > 0) os << ", ";
        os << *_arguments[i];
    }
    return os << ")";
}
