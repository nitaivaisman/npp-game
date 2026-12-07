#pragma once
#include "../ASTNode.h"
#include "../Expression.h"

class IndexExpression : public Expression {
public:
    IndexExpression(const Token& token, Expression* left, Expression* index);
    ~IndexExpression() override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _left;
    Expression* _index;
};
