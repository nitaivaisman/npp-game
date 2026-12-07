#include "UnaryExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

UnaryExpression::UnaryExpression(const Token& token, Expression* value)
    : Expression(token, ASTNode::ASTType::UNARY_EXPRESSION), _value(value) {

    if (!_value) { throw ParserError(_token.location,"Unary Operation with zero parameters!"); }
}

UnaryExpression::~UnaryExpression() {
    delete _value;
}

void UnaryExpression::compile(Translator& translator) const {
    if (_token.type != TokenType::ADDRESS_OF) _value->compile(translator);

    switch (_token.type) {
    case TokenType::NOT:
    case TokenType::EXCLAMATION_MARK: translator.emit(Opcode::NOT); break; // '!' and 'not' are the same operator
    case TokenType::MINUS:            translator.emit(Opcode::NEG); break;
    case TokenType::INCREMENT:        translator.emit(Opcode::PUSH_INT); translator.emit(static_cast<DoubleWord>(1)); translator.emit(Opcode::ADD); break;
    case TokenType::DECREMENT:        translator.emit(Opcode::PUSH_INT); translator.emit(static_cast<DoubleWord>(1)); translator.emit(Opcode::SUB); break;
    case TokenType::ADDRESS_OF: { // "address of" must read from the instruction opcodes and not from the stack.
        auto localIndex = translator.resolveLocal(_value->getToken());
        if (localIndex == -1) {
            translator.emit(Opcode::GET_ADDR_GLOBAL);
            translator.emit(translator.resolveGlobal(_value->getToken().lexeme));
        } else {
            translator.emit(Opcode::GET_ADDR_LOCAL);
            translator.emit(localIndex);
        }

        break;
    }
    case TokenType::STAR:             translator.emit(Opcode::LOAD_PTR); break;
    default:
        throw ParserError(_token.location, "Irregular Expression");
    }
}

std::ostream& UnaryExpression::print(std::ostream& os) const {
    const char* op;
    switch (_token.type) {
    case TokenType::NOT:
    case TokenType::EXCLAMATION_MARK: op = "not "; break; // '!' and 'not' are the same operator
    case TokenType::MINUS:            op = "-";    break;
    case TokenType::INCREMENT:        op = "++";   break;
    case TokenType::DECREMENT:        op = "--";   break;
    case TokenType::ADDRESS_OF:       op = "&";    break;
    case TokenType::STAR:             op = "*";    break;
    default:
        throw ParserError(_token.location, "Irregular Expression");
    }

    return os << "(" << op << *_value << ")";
}
