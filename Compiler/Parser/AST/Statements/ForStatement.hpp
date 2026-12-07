#pragma once
#include "BlockStatement.hpp"
#include "../ASTNode.h"
#include "../Statement.h"
#include "../Expression.h"

class ForStatement : public Statement {
public:
    ForStatement(const Token& token, Statement* init, Expression* stopCondition, Expression* change, BlockStatement* block);
    ~ForStatement() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Statement* _init;
    Expression* _stopCondition;
    Expression* _change;
    BlockStatement* _block;

};
