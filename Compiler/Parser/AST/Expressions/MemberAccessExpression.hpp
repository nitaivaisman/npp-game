#pragma once
#include <utility>

#include "../Expression.h"

class MemberAccessExpression : public Expression {
public:
    MemberAccessExpression(const Token& token, Expression* left, Token member);
    ~MemberAccessExpression() override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Token _member;
    Expression* _left;
};
