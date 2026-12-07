#pragma once
#include <sstream>
#include "../Statement.h"
#include <cstddef>
#include "../../../ErrorHandler/ParserError.h"

class BlockStatement : public Statement {
public:
    BlockStatement(const Token& token, const std::vector<Statement*>& statements);
    BlockStatement(Statement* statement);
    ~BlockStatement() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;


private:
    std::vector<Statement*> _statements;
};
