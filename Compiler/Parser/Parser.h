#pragma once
#include "AST/Statement.h"
#include "AST/Statements/ForStatement.hpp"
#include "AST/Statements/IfStatement.hpp"
#include "ParserRule.h"
#include "../Lexer/Lexemes.h"
#include "AST/include.hpp"
#include "AST/TypeSpecifier.hpp"
#include <optional>
#include "../ErrorHandler/include.h"

class Parser {
public:
    Parser(ErrorReporter& errorReporter);
    ASTNode* parse(const std::vector<Token>& tokens);

private:
    ErrorReporter& _errorReporter;
    std::vector<Token> _tokens;
    std::vector<Token>::iterator _currentToken;

    void consumeToken(TokenType type); // checks if the current token is the same type. If yes, advanced one token. If not, raises an error.
    bool checkToken(TokenType type) const; // returns if the current token is the same type
    bool matchToken(TokenType type); // returns if the current token is the same type. If yes, consumes it.
    Token popToken(TokenType type); // checks if the current token is the same type. If yes advanced one, and returns it. If not, raises an error.
    Token popTypeToken(); // checks if the current token is a type (int, float, ...). If yes advanced one and returns it. If not raises an error.
    void stepToken();
    Token peekToken() const;

    std::optional<size_t> parseSize();
    TypeSpecifier parseType(); // parses a full type, including nested ones: int, array<int, 3>, string<5>, ptr<...>, Person

    static void checkIsObject(ASTNode* node);

    Expression* parseExpression(Precedence precedence);
    Statement* parseStatement();

    void synchronize(); // steps until a valid point of return after an error

private: // NUD functions:
    ASTNode* literalNUD(const Token& token);
    ASTNode* identifierNUD(const Token& token);
    ASTNode* arrayLiteralNUD(const Token& token);
    ASTNode* prefixNUD(const Token& token);
    ASTNode* groupingNUD(const Token& token); // ( ... )

private: // LED functions:
    ASTNode* binaryLED(const Token& token, Expression* left);
    ASTNode* assignmentLED(const Token& token, Expression* left);
    ASTNode* callLED(const Token& token, Expression* left);
    ASTNode* indexLED(const Token& token, Expression* left);
    ASTNode* memberAccessLED(const Token& token, Expression* left);
    ASTNode* postfixLED(const Token& token, Expression* left);

private: // Statement Declaration Functions
    Statement* parseVariableDeclarationStatement();
    Statement* parseFunctionDeclarationStatement();
    Statement* parseClassDeclarationStatement();
    Statement* parseIfStatement();
    Statement* parseForStatement();
    Statement* parseWhileStatement();
    Statement* parseImportStatement();
    Statement* parseBlockStatement();
    Statement* parseExpressionStatement();
    Statement* parseSingleWordStatement();
};
