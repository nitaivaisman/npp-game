#pragma once
#include "CompilerError.h"

class ParserError : public CompilerError {
public:
    ParserError(const SourceLocation location, const std::string& message): CompilerError(location, message) {}

    const Error getError() const override {
        return {_location, _message, ErrorType::PARSER_ERROR};
    }
};