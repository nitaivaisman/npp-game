#pragma once
#include "../ASTNode.h"
#include "../Statement.h"

class ContinueStatement : public Statement {
public:
    ContinueStatement(const Token& token);

protected:
    std::ostream& print(std::ostream& os) const override;
};
