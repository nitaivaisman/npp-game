#pragma once
#include "CompilerError.h"

class LexerError : public CompilerError {
public:
    LexerError(const SourceLocation location, const std::string& message): CompilerError(location, message) {}

    const Error getError() const override {
        return {_location, _message, ErrorType::LEXER_ERROR};
    }
};