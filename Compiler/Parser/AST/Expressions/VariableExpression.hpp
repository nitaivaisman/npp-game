#pragma once
#include "../ASTNode.h"
#include "../Expression.h"

class VariableExpression : public Expression {
public:
    VariableExpression(const Token& token);

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::string _variableName;
};
