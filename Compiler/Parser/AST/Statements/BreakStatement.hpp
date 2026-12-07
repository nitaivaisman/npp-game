#pragma once
#include "../Statement.h"
#include <ostream>
#include <stdexcept>

class BreakStatement : public Statement {    
public:
    BreakStatement(const Token& token);

protected:
    std::ostream& print(std::ostream& os) const override;

};
