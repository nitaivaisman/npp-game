#pragma once
#include "../ASTNode.h"
#include "../Statement.h"
#include "../Expression.h"

class ExpressionStatement : public Statement {
public:
    ExpressionStatement(const Token& token, Expression* expression);
    ~ExpressionStatement() override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _expression;
};
