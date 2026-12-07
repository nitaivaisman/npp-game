#pragma once
#include <sstream>
#include "../Statement.h"
#include "FunctionDeclarationStatement.hpp"
#include "VariableDeclarationStatement.hpp"
#include <ostream>
#include <stdexcept>
#include <vector>

class ClassStatement : public Statement {
public:
    enum FunctionType
    {
        CTOR,
        DTOR,
        GENERAL
    };

    struct Field
    {
        VariableDeclarationStatement* declaration;
        bool isPublic;
    };

    struct Method
    {
        FunctionDeclarationStatement* declaration;
        bool isPublic;
        FunctionType type;
    };

    ClassStatement(const Token& token, const Token& name, std::vector<Field> fields, std::vector<Method> methods);
    ~ClassStatement() override;

    void compile(Translator &translator) const override;
protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::vector<Field> _fields;
    std::vector<Method> _methods;
    Token _name;

    void compileCtor(Translator &translator) const;
};
