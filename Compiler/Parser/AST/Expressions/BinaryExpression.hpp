#pragma once
#include "../Expression.h"

class BinaryExpression : public Expression {
public:
    BinaryExpression(const Token& token, Expression* left, Expression* right);
    ~BinaryExpression() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _left; // forces the child to be expression - not a statement
    Expression* _right;
};
