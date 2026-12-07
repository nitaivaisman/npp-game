#pragma once
#include <ostream>
#include "../Lexer/Lexemes.h"


class CompilerError : public std::exception {
public:

    enum class ErrorType {
        UNKNOWN,
        LEXER_ERROR,
        PARSER_ERROR,
    };

    struct Error {
        SourceLocation location;
        std::string message;
        ErrorType type;
    };

    virtual const Error getError() const = 0;

protected:

    CompilerError(const SourceLocation location, const std::string& message)
        : _location(location), _message(message) {}


    SourceLocation _location;
    std::string _message;

};
