#pragma once
#include "VariableExpression.hpp"
#include "../ASTNode.h"
#include "../Expression.h"

class AssignmentExpression : public Expression {
public:
    AssignmentExpression(const Token& token, Expression* left, Expression* right);
    ~AssignmentExpression() override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _left;
    Expression* _right;
};
