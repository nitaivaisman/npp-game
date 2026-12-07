#pragma once
#include "../ASTNode.h"
#include "../Statement.h"

class ImportStatement : public Statement {
public:
    ImportStatement(const Token& token, const Token& module);

protected:
    std::ostream& print(std::ostream& os) const override;

private:
    Token _module;
};
