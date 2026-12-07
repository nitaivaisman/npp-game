#include "ForStatement.hpp"
#include "../../../Translator/Translator.h"
#include "../../../ErrorHandler/ParserError.h"

ForStatement::ForStatement(const Token& token, Statement* init, Expression* stopCondition, Expression* change,
    BlockStatement* block): Statement(token, ASTNode::ASTType::FOR_STATEMENT),
    _init(init), _stopCondition(stopCondition), _change(change), _block(block) {
    if (!_block || !_init || !_stopCondition || !_change) {
        throw std::invalid_argument("IfStatement expects all parameters");
    }
}

ForStatement::~ForStatement() {
    delete _init;
    delete _stopCondition;
    delete _change;
    delete _block;
}

void ForStatement::compile(Translator& translator) const {
    translator.beginScope();
    _init->compile(translator);

    size_t loopStart = translator.currentAddress();
    _stopCondition->compile(translator);
    Word exitJump = translator.emitEmptyJump(Opcode::JMP_IF_FALSE);

    translator.beginLoop();
    _block->compile(translator);
    translator.patchContinues();
    _change->compile(translator);
    translator.emit(Opcode::POP); // pops change value in the stack
    translator.emitJumpTo(Opcode::JMP, loopStart);
    translator.patchEmptyJump(exitJump);
    translator.endLoop();
    translator.endScope();
}

std::ostream& ForStatement::print(std::ostream& os) const {
    os << "For (" << *_init << "; " << *_stopCondition << "; " << *_change << ")";
    return os << *_block;
}
