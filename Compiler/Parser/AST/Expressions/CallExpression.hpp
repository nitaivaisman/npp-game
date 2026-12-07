#pragma once
#include "../ASTNode.h"
#include "../Expression.h"

class CallExpression : public Expression {
public:
    CallExpression(const Token& token, Expression* callee, const std::vector<Expression*>& arguments);
    ~CallExpression() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::vector<Expression*> _arguments;
    Expression* _callee;
};
