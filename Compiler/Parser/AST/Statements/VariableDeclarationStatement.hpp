#pragma once
#include "../Statement.h"
#include "../Expression.h"
#include <memory>
#include <optional>
#include "../TypeSpecifier.hpp"

class VariableDeclarationStatement : public Statement {
public:

    VariableDeclarationStatement(const Token& token, const Token& variable, Expression* value, bool constValue, TypeSpecifier variableType);
    ~VariableDeclarationStatement() override;

    void compile(Translator &translator) const override;
    void compileValue(Translator& translator) const; // pushes the initial value (or the type's default) onto the stack.
protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Token _variable;
    bool _constValue;
    Expression* _value;
    TypeSpecifier _variableType;
};
