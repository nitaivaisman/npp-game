#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>

enum class TokenType {
    NONE, // Null Placeholder

    LET, // let
    SET, // set
    IDENTIFIER, // x

    INTEGER, // int
    FLOAT, // float
    BOOL, // bool
    CHAR, // char
    ARRAY, // array<...>
    STRING, // string<...>
    POINTER, // ptr<...>

    TRUE, // true
    FALSE, // false
    NUL, // null
    INTEGER_VALUE, // 1
    FLOAT_VALUE, // 1.0
    CHAR_VALUE, // 'a'
    STRING_VALUE, // "hello"

    PLUS, // +
    MINUS, // -
    STAR, // *
    SLASH, // /
    MODULUS, // %

    COLON, // :
    SEMICOLON, // ;
    COMMA, // ,
    DOT, // .
    THREE_DOTS, // ...
    EXCLAMATION_MARK, // !
    ADDRESS_OF, // &
    TILDA, // ~

    RIGHT_ARROW, // ->
    LEFT_ARROW, // <-
    LEFT_BRACE, // {
    RIGHT_BRACE, // }
    LEFT_PARENTHESIS, // (
    RIGHT_PARENTHESIS, // )
    LEFT_SQUARE_BRACKET, // [
    RIGHT_SQUARE_BRACKET, // ]
    LEFT_ANGLE_BRACKET, // <
    RIGHT_ANGLE_BRACKET, // >

    EQUAL, // =
    EQUAL_EQUAL, // ==
    NOT_EQUAL, // !=
    LESS_THAN_EQUAL, // <=
    GREATER_THAN_EQUAL, // >=

    PLUS_EQUAL, // +=
    MINUS_EQUAL, // -=
    MULTIPLICATION_EQUAL, // *=
    DIVISION_EQUAL, // /=
    INCREMENT, // ++
    DECREMENT, // --

    FUNC, // func
    RETURN, // return

    IF, // if
    ELIF, // elif
    ELSE, // else
    AND, // and
    OR, // or
    NOT, // not

    FOR, // for
    WHILE, // while
    BREAK, // break
    CONTINUE, // continue

    CLASS, // class
    PUBLIC, // public
    PRIVATE, // private

    IMPORT, // import

    END_OF_FILE, // EOF

    COUNT // Holds the size of the TokenType enum
};

struct SourceLocation {
    uint32_t line = 1;
    uint32_t column = 1;
};

struct Token {
    TokenType type;
    std::string lexeme;
    SourceLocation location;
};

static std::unordered_map<std::string, TokenType> tokens {
    {"let", TokenType::LET},
    {"set", TokenType::SET},

    {"int", TokenType::INTEGER},
    {"float", TokenType::FLOAT},
    {"bool", TokenType::BOOL},
    {"char", TokenType::CHAR},
    {"array", TokenType::ARRAY},
    {"string", TokenType::STRING},
    {"ptr", TokenType::POINTER},

    {"true", TokenType::TRUE},
    {"false", TokenType::FALSE},
    {"null", TokenType::NUL},

    {"+", TokenType::PLUS},
    {"-", TokenType::MINUS},
    {"*", TokenType::STAR},
    {"/", TokenType::SLASH},
    {"%", TokenType::MODULUS},

    {":", TokenType::COLON},
    {";", TokenType::SEMICOLON},
    {",", TokenType::COMMA},
    {".", TokenType::DOT},
    {"...", TokenType::THREE_DOTS},
    {"!", TokenType::EXCLAMATION_MARK},
    {"&", TokenType::ADDRESS_OF},
    {"~", TokenType::TILDA},

    {"->", TokenType::RIGHT_ARROW},
    {"<-", TokenType::LEFT_ARROW},
    {"{", TokenType::LEFT_BRACE},
    {"}", TokenType::RIGHT_BRACE},
    {"(", TokenType::LEFT_PARENTHESIS},
    {")", TokenType::RIGHT_PARENTHESIS},
    {"[", TokenType::LEFT_SQUARE_BRACKET},
    {"]", TokenType::RIGHT_SQUARE_BRACKET},
    {"<", TokenType::LEFT_ANGLE_BRACKET},
    {">", TokenType::RIGHT_ANGLE_BRACKET},

    {"=", TokenType::EQUAL},
    {"==", TokenType::EQUAL_EQUAL},
    {"!=", TokenType::NOT_EQUAL},
    {"<=", TokenType::LESS_THAN_EQUAL},
    {">=", TokenType::GREATER_THAN_EQUAL},

    {"+=", TokenType::PLUS_EQUAL},
    {"-=", TokenType::MINUS_EQUAL},
    {"*=", TokenType::MULTIPLICATION_EQUAL},
    {"/=", TokenType::DIVISION_EQUAL},
    {"++", TokenType::INCREMENT},
    {"--", TokenType::DECREMENT},

    {"func", TokenType::FUNC},
    {"return", TokenType::RETURN},

    {"if", TokenType::IF},
    {"elif", TokenType::ELIF},
    {"else", TokenType::ELSE},
    {"and", TokenType::AND},
    {"or", TokenType::OR},
    {"not", TokenType::NOT},

    {"for", TokenType::FOR},
    {"while", TokenType::WHILE},
    {"break", TokenType::BREAK},
    {"continue", TokenType::CONTINUE},

    {"class", TokenType::CLASS},
    {"public", TokenType::PUBLIC},
    {"private", TokenType::PRIVATE},

    {"import", TokenType::IMPORT},
};

static std::unordered_map<TokenType, std::string> tokensTypesToString {
    {TokenType::LET, "let"},
    {TokenType::SET, "set"},

    {TokenType::INTEGER, "int"},
    {TokenType::FLOAT, "float"},
    {TokenType::BOOL, "bool"},
    {TokenType::CHAR, "char"},
    {TokenType::ARRAY, "array"},
    {TokenType::STRING, "string"},
    {TokenType::POINTER, "ptr"},

    {TokenType::TRUE, "true"},
    {TokenType::FALSE, "false"},
    {TokenType::NUL, "null"},

    {TokenType::PLUS, "+"},
    {TokenType::MINUS, "-"},
    {TokenType::STAR, "*"},
    {TokenType::SLASH, "/"},
    {TokenType::MODULUS, "%"},

    {TokenType::COLON, ":"},
    {TokenType::SEMICOLON, ";"},
    {TokenType::COMMA, ","},
    {TokenType::DOT, "."},
    {TokenType::THREE_DOTS, "..."},
    {TokenType::EXCLAMATION_MARK, "!"},
    {TokenType::ADDRESS_OF, "&"},
    {TokenType::TILDA, "~"},

    {TokenType::RIGHT_ARROW, "->"},
    {TokenType::LEFT_ARROW, "<-"},
    {TokenType::LEFT_BRACE, "{"},
    {TokenType::RIGHT_BRACE, "}"},
    {TokenType::LEFT_PARENTHESIS, "("},
    {TokenType::RIGHT_PARENTHESIS, ")"},
    {TokenType::LEFT_SQUARE_BRACKET, "["},
    {TokenType::RIGHT_SQUARE_BRACKET, "]"},
    {TokenType::LEFT_ANGLE_BRACKET, "<"},
    {TokenType::RIGHT_ANGLE_BRACKET, ">"},

    {TokenType::EQUAL, "="},
    {TokenType::EQUAL_EQUAL, "=="},
    {TokenType::NOT_EQUAL, "!="},
    {TokenType::LESS_THAN_EQUAL, "<="},
    {TokenType::GREATER_THAN_EQUAL, ">="},

    {TokenType::PLUS_EQUAL, "+="},
    {TokenType::MINUS_EQUAL, "-="},
    {TokenType::MULTIPLICATION_EQUAL, "*="},
    {TokenType::DIVISION_EQUAL, "/="},
    {TokenType::INCREMENT, "++"},
    {TokenType::DECREMENT, "--"},

    {TokenType::FUNC, "func"},
    {TokenType::RETURN, "return"},

    {TokenType::IF, "if"},
    {TokenType::ELIF, "elif"},
    {TokenType::ELSE, "else"},
    {TokenType::AND, "and"},
    {TokenType::OR, "or"},
    {TokenType::NOT, "not"},

    {TokenType::FOR, "for"},
    {TokenType::WHILE, "while"},
    {TokenType::BREAK, "break"},
    {TokenType::CONTINUE, "continue"},

    {TokenType::CLASS, "class"},
    {TokenType::PUBLIC, "public"},
    {TokenType::PRIVATE, "private"},

    {TokenType::IMPORT, "import"},

    {TokenType::IDENTIFIER, "identifier"},
    {TokenType::INTEGER_VALUE, "int value"},
    {TokenType::FLOAT_VALUE, "float value"},
    {TokenType::CHAR_VALUE, "char value"},
    {TokenType::STRING_VALUE, "string value"},

    {TokenType::END_OF_FILE, "[EOF]"}
};