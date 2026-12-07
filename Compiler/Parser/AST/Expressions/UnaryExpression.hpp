#pragma once
#include "../Expression.h"

class UnaryExpression : public Expression {
public:
    UnaryExpression(const Token& token, Expression* value);
    ~UnaryExpression() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _value;
};
