#pragma once
#include <functional>

#include "BlockStatement.hpp"
#include "VariableDeclarationStatement.hpp"
#include "../ASTNode.h"
#include "../Statement.h"
#include "../TypeSpecifier.hpp"
#include <optional>
#include "../../../Translator/Opcodes.h"
#include "../../../Translator/Translator.h"

class FunctionDeclarationStatement : public Statement {
public:

    struct Parameter {
        Token _name;
        TypeSpecifier _type;
    };

    FunctionDeclarationStatement(const Token& token, const Token& name, std::vector<Parameter> parameters, TypeSpecifier returnType, BlockStatement* block, bool dtorDeclaration);
    ~FunctionDeclarationStatement() override;

    Token getName() const;
    bool isDtor() const;

    void compile(Translator& translator) const override;
    Word methodFunctionCompile(Translator& translator, std::optional<Word> classID, std::function<void(Translator)> compileCtor) const;


protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::vector<Parameter> _parameters;
    TypeSpecifier _returnType;
    Token _name;
    BlockStatement* _block;
    bool _dtorDeclaration;
};
