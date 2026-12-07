#include "WhileStatement.hpp"
#include "../../../Translator/Translator.h"
#include "../../../ErrorHandler/ParserError.h"

WhileStatement::WhileStatement(const Token& token, Expression* stopCondition, BlockStatement* block)
    : Statement(token, ASTNode::ASTType::WHILE_STATEMENT), _block(block), _stopCondition(stopCondition) {

    if (!_block || !_stopCondition) {
        throw ParserError(_token.location, "unexpected token '" + tokensTypesToString[_token.type] + "'");;
    }
}

WhileStatement::~WhileStatement() {
    delete _block;
    delete _stopCondition;
}

void WhileStatement::compile(Translator &translator) const {
    size_t start = translator.currentAddress();
    _stopCondition->compile(translator);
    Word exitJump = translator.emitEmptyJump(Opcode::JMP_IF_FALSE);
    translator.beginLoop();
    _block->compile(translator);
    translator.patchContinues(); // all continues would be sent to here.
    translator.emitJumpTo(Opcode::JMP, start);
    translator.patchEmptyJump(exitJump);
    translator.endLoop(); // all breaks would be sent to here.
}

std::ostream& WhileStatement::print(std::ostream& os) const {
    os << "While " << *_stopCondition;
    return os << *_block;
}
