#pragma once
#include "../Expression.h"

class ArrayLiteralExpression : public Expression {
public:
    ArrayLiteralExpression(const Token& token, const std::vector<Expression*>& values);
    ~ArrayLiteralExpression() override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::vector<Expression*> _values;
};
