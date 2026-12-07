#include "VariableDeclarationStatement.hpp"
#include "../../../Translator/Translator.h"
#include "../../../Translator/Opcodes.h"
#include "../../../ErrorHandler/ParserError.h"

VariableDeclarationStatement::VariableDeclarationStatement(const Token& token, const Token& variable, Expression* value, bool constValue, TypeSpecifier variableType)
    : Statement(token, ASTNode::ASTType::VARIABLE_DECLARATION_STATEMENT), _variable(variable), _constValue(constValue), _value(value), _variableType(std::move(variableType)) {
    if (_variable.type == TokenType::NONE) throw ParserError(_token.location, "unexpected token '" + tokensTypesToString[_token.type] + "'");;
}

VariableDeclarationStatement::~VariableDeclarationStatement() {
    delete _value;
}

void VariableDeclarationStatement::compile(Translator& translator) const {
    compileValue(translator);

    if (translator.getCurrentScope() == 0) { // global scope
        Word index = translator.declareGlobal(_token.lexeme);
        translator.emit(Opcode::DEFINE_GLOBAL);
        translator.emit(index);
    } else {
        Word index = translator.declareLocal(_token, _variableType);
    }
}

void VariableDeclarationStatement::compileValue(Translator& translator) const { // pushes the initial value (or the type's default) onto the stack.
    if (_value) {
        _value->compile(translator);
    }
    else { // for example: let x: int;
        switch (_variableType.token.type) {
            case TokenType::INTEGER:
                translator.emit(Opcode::PUSH_INT);
                translator.emit(static_cast<DoubleWord>(0)); // default value
                break;
            case TokenType::FLOAT:
                translator.emit(Opcode::PUSH_FLOAT);
                translator.emit(static_cast<DoubleWord>(0.0f)); // default value
                break;
            case TokenType::BOOL:
                translator.emit(Opcode::PUSH_BOOL);
                translator.emit(static_cast<Byte>(0));
                break;
            case TokenType::CHAR:
                translator.emit(Opcode::PUSH_CHAR);
                translator.emit(static_cast<Byte>(0));
                break;
            case TokenType::POINTER:
                translator.emit(Opcode::PUSH_PTR);
                translator.emit(static_cast<DoubleWord>(0));
                break;

            case TokenType::ARRAY:
            case TokenType::STRING:
                //todo: handle this
            default:
                if (_variableType.kind == kinds::CLASS) {
                    translator.emit(Opcode::NIL);
                }
                else{ throw std::runtime_error("unknown type"); }
                break;
        }
    }
}

std::ostream& VariableDeclarationStatement::print(std::ostream& os) const {
    // turns a TypeSpecifier back into the way it is written: int, array<int, 3>, string<...>, ptr<ptr<int>>
    struct TypeName {
        static std::string of(const TypeSpecifier& type) {
            std::string size = type.size ? std::to_string(*type.size) : "...";
            switch (type.token.type) {
            case TokenType::ARRAY:   return "array<" + of(*type.element) + ", " + size + ">";
            case TokenType::STRING:  return "string<" + size + ">";
            case TokenType::POINTER: return "ptr<" + (type.element ? of(*type.element) : std::string("...")) + ">";
            default:                 return type.token.lexeme; // primitive or class name
            }
        }
    };

    os << (_constValue ? "Set " : "Let ") << _variable.lexeme << ": " << TypeName::of(_variableType);
    if (_value) os << " = " << *_value;
    return os;
};
