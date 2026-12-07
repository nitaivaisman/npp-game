#pragma once
#include <cstddef>
#include <string>
#include <vector>
#include "Lexemes.h"
#include "../ErrorHandler/ErrorReporter.h"

class Lexer {
public:
    Lexer(const std::string& src, ErrorReporter& reporter);
    std::vector<Token> tokenize();
private:
    ErrorReporter& _errorReporter;

    std::string _source;
    std::vector<Token> _tokens;

    size_t current = 0;
    uint32_t line = 1;
    uint32_t column = 1;

    bool isAtEnd() const;
    char peek() const;
    char peekNext() const;
    char advance();
    bool match(char expected);
    void addToken(TokenType type, const std::string& lexeme, SourceLocation location);

    void scanWord(SourceLocation start);
    void scanNumber(SourceLocation start);
    void scanSymbol(SourceLocation start);

    void synchronize();
};
