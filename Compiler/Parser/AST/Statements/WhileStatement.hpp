#pragma once
#include "BlockStatement.hpp"
#include "../Statement.h"
#include "../Expression.h"

class WhileStatement : public Statement {
public:
    WhileStatement(const Token& token, Expression* stopCondition, BlockStatement* block);
    ~WhileStatement() override;

protected:
    std::ostream& print(std::ostream& os) const override;

    void compile(Translator &translator) const override;
private:
    BlockStatement* _block;
    Expression* _stopCondition;

};
