#include "Lexer.h"
#include <cctype>
#include <stdexcept>

#include "../ErrorHandler/LexerError.h"

Lexer::Lexer(const std::string& src, ErrorReporter& reporter): _source(src), _errorReporter(reporter) {}

bool Lexer::isAtEnd() const {
    return current >= _source.size();
}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return _source[current];
}

char Lexer::peekNext() const {
    if (current + 1 >= _source.size()) return '\0';
    return _source[current + 1];
}

char Lexer::advance() {
    char c = _source[current++];

    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }

    return c;
}

bool Lexer::match(char expected) {
    if (peek() != expected) return false;

    advance();
    return true;
}

void Lexer::addToken(TokenType type, const std::string& lexeme, SourceLocation location) {
    _tokens.push_back({type, lexeme, location});
}

void Lexer::scanWord(SourceLocation start) 
{
    size_t startIndex = current; //holding the starting index of the token for substr
    
    while(std::isalpha(static_cast<unsigned char>(peek())) ||
    std::isdigit(static_cast<unsigned char>(peek())) ||
    peek() == '_')
    {
        advance();
    }
    
    
    std::string lexeme = _source.substr(startIndex, current - startIndex);
    if(tokens.find(lexeme) == tokens.end())
    {
        addToken(TokenType::IDENTIFIER, lexeme, start); //if lexeme doesnt exist in the token map - its an identifier for the lexer
    }
    else {
        addToken(tokens.at(lexeme), lexeme, start);
    }
}

void Lexer::scanNumber(SourceLocation start)
{
    size_t startIndex = current;
    TokenType type = TokenType::INTEGER_VALUE;

    while (std::isdigit(static_cast<unsigned char>(peek())))
    {
        advance();
    }

    // only if the '.' is followed by a digit, so "5." / "5..." stay an int
    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext())))
    {
        type = TokenType::FLOAT_VALUE;
        advance(); // skip '.'

        while (std::isdigit(static_cast<unsigned char>(peek())))
        {
            advance();
        }
    }

    // a letter or '_' next to a number is invalid.
    if (std::isalpha(static_cast<unsigned char>(peek())) || peek() == '_')
    {
        while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_')
        {
            advance();
        }

        throw LexerError(start, "Invalid number literal '" + _source.substr(startIndex, current - startIndex) + "'.");
    }

    addToken(type, _source.substr(startIndex, current - startIndex), start);
}

void Lexer::scanSymbol(SourceLocation start)
{
    size_t startIndex = current;
    char c = peek();

    // string ("...") and char ('.') literals
    if (c == '"' || c == '\'')
    {
        advance(); // opening quote

        while (!isAtEnd() && peek() != c)
        {
            // skip the character after a backslash so \" or \' doesn't end the literal
            if (advance() == '\\' && !isAtEnd())
            {
                advance();
            }
        }

        if (isAtEnd())
        {

            throw LexerError(start, std::string("Unterminated ") + (c == '"' ? "string" : "char") + " literal.");
        }

        advance(); // closing quote

        addToken(c == '"' ? TokenType::STRING_VALUE : TokenType::CHAR_VALUE,
            _source.substr(startIndex, current - startIndex), start);
        return;
    }

    // operators / punctuation: longest match first (3 chars, then 2, then 1) against the tokens map.
    // keywords in the map can't match here since they start with a letter, and letters never reach scanSymbol.
    for (size_t length = 3; length > 0; length--)
    {
        std::string candidate = _source.substr(current, length);
        auto it = tokens.find(candidate);

        if (it != tokens.end())
        {
            // candidate.size(), not length - near the end of the file substr returns fewer chars than asked for
            for (size_t i = 0; i < candidate.size(); i++)
            {
                advance();
            }

            addToken(it->second, candidate, start);
            return;
        }
    }

    throw LexerError(start, std::string("Unexpected character '") + c + "'.");
}

void Lexer::synchronize() {
    char c = peek();

    while (!(c == ' ' || c == '\t' || c == '\r' || c == '\n') && !isAtEnd()) {
        advance();
        c = peek();
    }
}

std::vector<Token> Lexer::tokenize() {
    while (!isAtEnd()) {
        try {
            SourceLocation start{line, column};
            char c = peek();

            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                advance();
            }
            else if (c == '/' && peekNext() == '/') //skipping documentation that has no reason to be tokenized
            {
                while (!isAtEnd() && peek() != '\n') advance();
            }
            else if (c == '/' && peekNext() == '*') //also skipping documentation, this time the form with the * thats used to comment for multiple lines
            {
                advance();
                advance();
                while (!isAtEnd() && !(peek() == '*' && peekNext() == '/')) {
                    advance();}
                if (!isAtEnd())
                {
                    advance();
                    advance();
                }
            }
            else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_')
            {
                scanWord(start);
            }
            else if (std::isdigit(static_cast<unsigned char>(c)))
            {
                scanNumber(start);
            }
            else
            {
                scanSymbol(start);
            }
        } catch (const CompilerError& err) {
            _errorReporter.reportError(err.getError());
            synchronize();
        }
    }

    _tokens.push_back({TokenType::END_OF_FILE, "", {line, column}});

    return _tokens;
}
