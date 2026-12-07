#pragma once
#include "../Statement.h"
#include "../Expression.h"

class ReturnStatement : public Statement {
public:
    ReturnStatement(const Token& token, Expression* value);
    ~ReturnStatement() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Expression* _value;
};
