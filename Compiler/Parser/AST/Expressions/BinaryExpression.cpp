#include "BinaryExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

BinaryExpression::BinaryExpression(const Token& token, Expression* left, Expression* right) :
    Expression(token, ASTNode::ASTType::BINARY_EXPRESSION), _left(left), _right(right) {

    if (!_left || !_right) { throw ParserError(_token.location, "Binary Operation with one or less parameters!"); }
}

BinaryExpression::~BinaryExpression() {
    delete _left;
    delete _right;
}

void BinaryExpression::compile(Translator& translator) const {
    _left->compile(translator);
    _right->compile(translator);

    switch (_token.type) {
    case TokenType::PLUS:                translator.emit(Opcode::ADD);   break;
    case TokenType::MINUS:               translator.emit(Opcode::SUB);   break;
    case TokenType::STAR:                translator.emit(Opcode::MUL);   break;
    case TokenType::SLASH:               translator.emit(Opcode::DIV);   break;
    case TokenType::MODULUS:             translator.emit(Opcode::MOD);   break;
    case TokenType::LEFT_ANGLE_BRACKET:  translator.emit(Opcode::LESS);   break;
    case TokenType::RIGHT_ANGLE_BRACKET: translator.emit(Opcode::GREATER);   break;
    case TokenType::LESS_THAN_EQUAL:     translator.emit(Opcode::GREATER); translator.emit(Opcode::NOT); break; // !(a < b) == a >= b
    case TokenType::GREATER_THAN_EQUAL:  translator.emit(Opcode::LESS); translator.emit(Opcode::NOT); break;
    case TokenType::EQUAL_EQUAL:         translator.emit(Opcode::EQUAL);  break;
    case TokenType::NOT_EQUAL:           translator.emit(Opcode::EQUAL); translator.emit(Opcode::NOT); break;
    case TokenType::AND:                 translator.emit(Opcode::MUL); break; // while regarding booleans multiplication is basically "and"
    case TokenType::OR:                  translator.emit(Opcode::ADD);  break; // while regarding booleans addition is basically "or".
    default:
        throw ParserError(_token.location, "Irregular Expression");
    }
}

std::ostream& BinaryExpression::print(std::ostream& os) const {
    const char* op;
    switch (_token.type) {
    case TokenType::PLUS:                op = " + ";   break;
    case TokenType::MINUS:               op = " - ";   break;
    case TokenType::STAR:                op = " * ";   break;
    case TokenType::SLASH:               op = " / ";   break;
    case TokenType::MODULUS:             op = " % ";   break;
    case TokenType::LEFT_ANGLE_BRACKET:  op = " < ";   break;
    case TokenType::RIGHT_ANGLE_BRACKET: op = " > ";   break;
    case TokenType::LESS_THAN_EQUAL:     op = " <= ";  break;
    case TokenType::GREATER_THAN_EQUAL:  op = " >= ";  break;
    case TokenType::EQUAL_EQUAL:         op = " == ";  break;
    case TokenType::NOT_EQUAL:           op = " != ";  break;
    case TokenType::AND:                 op = " and "; break;
    case TokenType::OR:                  op = " or ";  break;
    default:
        throw ParserError(_token.location, "Irregular Expression");
    }

    // always parenthesised, so the printed text shows exactly how the tree was built
    return os << "(" << *_left << op << *_right << ")";
}
