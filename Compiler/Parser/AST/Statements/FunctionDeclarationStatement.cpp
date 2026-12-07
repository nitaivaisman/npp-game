#include "FunctionDeclarationStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

Token FunctionDeclarationStatement::getName() const { return _name; }


bool FunctionDeclarationStatement::isDtor() const { return _dtorDeclaration; }

void FunctionDeclarationStatement::compile(Translator& translator) const {
    methodFunctionCompile(translator, std::nullopt , nullptr);
}

Word FunctionDeclarationStatement::methodFunctionCompile(Translator &translator, std::optional<Word> classID,
    std::function<void(Translator)> compileCtor) const {
    size_t uncalledSkip = translator.emitEmptyJump(Opcode::JMP);
    Word index;

    if (!classID.has_value()) {
        translator.beginFunction(_name, _parameters.size());
        index = translator.resolveFunction(_name.lexeme);
    }
    else index = translator.beginMethod(classID.value(), _name, _parameters.size());

    for (const auto& param : _parameters) {
        translator.declareLocal(param._name, param._type);
    }

    if (compileCtor) compileCtor();

    _block->compile(translator);
    translator.emitDefaultReturn(_returnType);
    translator.endFunction();
    translator.patchEmptyJump(static_cast<Word>(uncalledSkip));

    return index;
}

FunctionDeclarationStatement::FunctionDeclarationStatement(const Token& token, const Token& name,
                                                           std::vector<Parameter> parameters, TypeSpecifier returnType, BlockStatement* block, bool dtorDeclaration)
    : Statement(token, ASTNode::ASTType::FUNCTION_DECLARATION_STATEMENT), _parameters(std::move(parameters)),
    _returnType(std::move(returnType)), _name(name), _block(block), _dtorDeclaration(dtorDeclaration) {}

FunctionDeclarationStatement::~FunctionDeclarationStatement() {
    delete _block;
}

std::ostream& FunctionDeclarationStatement::print(std::ostream& os) const {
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

    os << "Func " << (_dtorDeclaration ? "~" : "") << _name.lexeme << "(";
    for (size_t i = 0; i < _parameters.size(); i++) {
        if (i > 0) os << ", ";
        os << _parameters[i]._name.lexeme << ": " << TypeName::of(_parameters[i]._type);
    }
    os << ") -> " << TypeName::of(_returnType);

    return os << *_block;
}
