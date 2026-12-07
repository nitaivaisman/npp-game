#include "LiteralExpression.hpp"
#include "../../../ErrorHandler/ParserError.h"

std::ostream& LiteralExpression::print(std::ostream& os) const {
    switch (_token.type) {
    case TokenType::INTEGER_VALUE:
        os << _value.asInt;
        break;
    case TokenType::FLOAT_VALUE:
    {
        std::ostringstream number;
        number << _value.asFloat;
        std::string text = number.str();
        if (text.find_first_of(".en") == std::string::npos) text += ".0"; // 0 -> 0.0, so floats never look like ints
        os << text;
        break;
    }
    case TokenType::TRUE:
    case TokenType::FALSE:
        os << (_value.asBool ? "true" : "false");
        break;
    case TokenType::CHAR_VALUE:
        os << '\'';
        switch (_value.asChar) {
        case '\n': os << "\\n";  break;
        case '\t': os << "\\t";  break;
        case '\r': os << "\\r";  break;
        case '\0': os << "\\0";  break;
        case '\\': os << "\\\\"; break;
        case '\'': os << "\\'";  break;
        default:   os << _value.asChar; break;
        }
        os << '\'';
        break;
    case TokenType::NUL:
        os << "null";
        break;
    default:
        throw ParserError(_token.location, "Irregular Expression");
    }

    return os;
}

LiteralExpression::LiteralExpression(const Token& token, T value):
    Expression(token, ASTNode::ASTType::LITERAL_EXPRESSION), _value(value) {}
