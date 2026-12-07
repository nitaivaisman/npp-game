#pragma once
#include "../Statement.h"
#include "../../../ErrorHandler/ParserError.h"

class ProgramStatement: public Statement {
public:
    ProgramStatement(const std::vector<Statement*>& statements);

    ~ProgramStatement() override;

    void compile(Translator& translator) const override;

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    std::vector<Statement*> _statements;
};
