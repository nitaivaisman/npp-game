#pragma once
#include "../ASTNode.h"
#include "../Statement.h"
#include "../Expression.h"
#include "../../../Translator/Translator.h"

class IfStatement : public Statement {
public:
    IfStatement(const Token& token, Expression* condition, Statement* then, Statement* elseStatement);
    ~IfStatement() override;

    void compile(Translator &translator) const override;
protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _condition;
    Statement* _thenStatement;
    Statement* _elseStatement;
};