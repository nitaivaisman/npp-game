#pragma once
#include "../ASTNode.h"
#include "../Statement.h"

class ErrorStatement : public Statement {
public:
    ErrorStatement(const Token& token);

protected:
    std::ostream& print(std::ostream& os) const override;
};
