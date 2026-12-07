cmake_minimum_required(VERSION 4.2.2)
project(Test LANGUAGES CXX)

add_executable(Test
        ../Lexer/Lexer.cpp
        ../Lexer/Lexemes.h

        ../Parser/Parser.cpp
        ../Parser/ParserRule.cpp

        ../Parser/AST/Statement.h
        ../Parser/AST/Expression.h
        ../Parser/AST/ASTNode.h
        ../Parser/AST/include.hpp
        ../Parser/AST/TypeSpecifier.hpp

        ../Parser/AST/Statements/BlockStatement.hpp
        ../Parser/AST/Statements/BlockStatement.cpp
        ../Parser/AST/Statements/BreakStatement.hpp
        ../Parser/AST/Statements/BreakStatement.cpp
        ../Parser/AST/Statements/ClassStatement.hpp
        ../Parser/AST/Statements/ClassStatement.cpp
        ../Parser/AST/Statements/ContinueStatement.hpp
        ../Parser/AST/Statements/ContinueStatement.cpp
        ../Parser/AST/Statements/ExpressionStatement.hpp
        ../Parser/AST/Statements/ExpressionStatement.cpp
        ../Parser/AST/Statements/ForStatement.hpp
        ../Parser/AST/Statements/ForStatement.cpp
        ../Parser/AST/Statements/FunctionDeclarationStatement.hpp
        ../Parser/AST/Statements/FunctionDeclarationStatement.cpp
        ../Parser/AST/Statements/IfStatement.hpp
        ../Parser/AST/Statements/IfStatement.cpp
        ../Parser/AST/Statements/ImportStatement.hpp
        ../Parser/AST/Statements/ImportStatement.cpp
        ../Parser/AST/Statements/ReturnStatement.hpp
        ../Parser/AST/Statements/ReturnStatement.cpp
        ../Parser/AST/Statements/VariableDeclarationStatement.hpp
        ../Parser/AST/Statements/VariableDeclarationStatement.cpp
        ../Parser/AST/Statements/WhileStatement.hpp
        ../Parser/AST/Statements/WhileStatement.cpp
        ../Parser/AST/Statements/ProgramStatement.hpp
        ../Parser/AST/Statements/ProgramStatement.cpp
        ../Parser/AST/Statements/ErrorStatement.hpp
        ../Parser/AST/Statements/ErrorStatement.cpp

        ../Translator/Translator.cpp
        ../Translator/Translator.h

        ../Parser/AST/Expressions/ArrayLiteralExpression.hpp
        ../Parser/AST/Expressions/ArrayLiteralExpression.cpp
        ../Parser/AST/Expressions/AssignmentExpression.hpp
        ../Parser/AST/Expressions/AssignmentExpression.cpp
        ../Parser/AST/Expressions/BinaryExpression.hpp
        ../Parser/AST/Expressions/BinaryExpression.cpp
        ../Parser/AST/Expressions/CallExpression.hpp
        ../Parser/AST/Expressions/CallExpression.cpp
        ../Parser/AST/Expressions/IndexExpression.hpp
        ../Parser/AST/Expressions/IndexExpression.cpp
        ../Parser/AST/Expressions/LiteralExpression.hpp
        ../Parser/AST/Expressions/LiteralExpression.cpp
        ../Parser/AST/Expressions/MemberAccessExpression.hpp
        ../Parser/AST/Expressions/MemberAccessExpression.cpp
        ../Parser/AST/Expressions/UnaryExpression.hpp
        ../Parser/AST/Expressions/UnaryExpression.cpp
        ../Parser/AST/Expressions/VariableExpression.hpp
        ../Parser/AST/Expressions/VariableExpression.cpp

        ../ErrorHandler/CompilerError.h
        ../ErrorHandler/ParserError.h
        ../ErrorHandler/ErrorReporter.cpp
        ../ErrorHandler/ErrorReporter.h
        ../ErrorHandler/include.h

        ParserTest.cpp
)


