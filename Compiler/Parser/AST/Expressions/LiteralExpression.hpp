#pragma once
#include <sstream>
#include "../Expression.h"
#include <iostream>

#include "../ASTNode.h"

class LiteralExpression : public Expression {
public:

    using T = union {
        int32_t asInt;
        float asFloat;
        bool asBool;
        char asChar;
        nullptr_t asNull;
    };

    LiteralExpression(const Token& token, T value);

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    T _value;
};
