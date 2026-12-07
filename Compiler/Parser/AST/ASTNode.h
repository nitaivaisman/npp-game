#pragma once
#include <utility>
#include <vector>
#include <iostream>
#include "../../Lexer/Lexemes.h"

class Translator;

class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void compile(Translator& translator) const = 0;

    enum class ASTType {
        NONE,
        PROGRAM,

        ARRAY_LITERAL_EXPRESSION,
        ASSIGNMENT_EXPRESSION,
        BINARY_EXPRESSION,
        CALL_EXPRESSION,
        INDEX_EXPRESSION,
        LITERAL_EXPRESSION,
        MEMBER_ACCESS_EXPRESSION,
        PARAM_NODE_EXPRESSION,
        UNARY_EXPRESSION,
        VARIABLE_EXPRESSION,
        ERROR_EXPRESSION,

        BLOCK_STATEMENT,
        BREAK_STATEMENT,
        CLASS_STATEMENT,
        CONTINUE_STATEMENT,
        EXPRESSION_STATEMENT,
        FOR_STATEMENT,
        IF_STATEMENT,
        IMPORT_STATEMENT,
        RETURN_STATEMENT,
        VARIABLE_DECLARATION_STATEMENT,
        FUNCTION_DECLARATION_STATEMENT,
        WHILE_STATEMENT,
        ERROR_STATEMENT,
    };

    ASTType getASTType() const {
        return _type;
    }

    Token getToken() const {
        return _token;
    }

    friend std::ostream& operator<<(std::ostream& os, const ASTNode& expr) {
        return expr.print(os);
    }

    ASTNode(Token token, ASTType type): _token(std::move(token)), _type(type) {}

protected:
    ASTType _type;
    Token _token;

    virtual std::ostream& print(std::ostream&) const = 0;
};
