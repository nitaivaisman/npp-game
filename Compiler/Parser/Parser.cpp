#include "Parser.h"
#include "AST/Expression.h"
#include "AST/Expressions/ArrayLiteralExpression.hpp"
#include "AST/Expressions/LiteralExpression.hpp"
#include "AST/Expressions/UnaryExpression.hpp"
#include "AST/Expressions/VariableExpression.hpp"
#include "AST/Statement.h"
#include "AST/Statements/BlockStatement.hpp"
#include "AST/Statements/IfStatement.hpp"
#include "ParserRule.h"
#include "AST/include.hpp"
#include <algorithm>
#include "AST/TypeSpecifier.hpp"

Parser::Parser(ErrorReporter& errorReporter): _errorReporter(errorReporter) {
    // Literals and identifiers (NUD only)
    setRule(TokenType::INTEGER_VALUE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::FLOAT_VALUE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::CHAR_VALUE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::STRING_VALUE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::TRUE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::FALSE, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::NUL, {Precedence::NONE, &Parser::literalNUD, nullptr});
    setRule(TokenType::IDENTIFIER, {Precedence::NONE, &Parser::identifierNUD, nullptr});

    // Prefix only: !x, not x, &x
    setRule(TokenType::EXCLAMATION_MARK, {Precedence::NONE, &Parser::prefixNUD, nullptr});
    setRule(TokenType::NOT, {Precedence::NONE, &Parser::prefixNUD, nullptr});
    setRule(TokenType::ADDRESS_OF, {Precedence::NONE, &Parser::prefixNUD, nullptr});

    // Both NUD and LED
    setRule(TokenType::LEFT_PARENTHESIS, {Precedence::CALL, &Parser::groupingNUD, &Parser::callLED}); // (a + b) / f(x)
    setRule(TokenType::LEFT_SQUARE_BRACKET, {Precedence::CALL, &Parser::arrayLiteralNUD, &Parser::indexLED}); // [1, 2] / arr[i]
    setRule(TokenType::INCREMENT, {Precedence::CALL, &Parser::prefixNUD, &Parser::postfixLED}); // ++x / x++
    setRule(TokenType::DECREMENT, {Precedence::CALL, &Parser::prefixNUD, &Parser::postfixLED}); // --x / x--
    setRule(TokenType::MINUS, {Precedence::TERM, &Parser::prefixNUD, &Parser::binaryLED}); // -x / a - b
    setRule(TokenType::STAR, {Precedence::FACTOR, &Parser::prefixNUD, &Parser::binaryLED}); // *p (dereference) / a * b

    // Member access
    setRule(TokenType::DOT, {Precedence::CALL, nullptr, &Parser::memberAccessLED});

    // Binary operators (LED only)
    setRule(TokenType::PLUS, {Precedence::TERM, nullptr, &Parser::binaryLED});
    setRule(TokenType::SLASH, {Precedence::FACTOR, nullptr, &Parser::binaryLED});
    setRule(TokenType::MODULUS, {Precedence::FACTOR, nullptr, &Parser::binaryLED});

    setRule(TokenType::LEFT_ANGLE_BRACKET, {Precedence::COMPARISON, nullptr, &Parser::binaryLED});
    setRule(TokenType::RIGHT_ANGLE_BRACKET, {Precedence::COMPARISON, nullptr, &Parser::binaryLED});
    setRule(TokenType::LESS_THAN_EQUAL, {Precedence::COMPARISON, nullptr, &Parser::binaryLED});
    setRule(TokenType::GREATER_THAN_EQUAL, {Precedence::COMPARISON, nullptr, &Parser::binaryLED});

    setRule(TokenType::EQUAL_EQUAL, {Precedence::EQUALITY, nullptr, &Parser::binaryLED});
    setRule(TokenType::NOT_EQUAL, {Precedence::EQUALITY, nullptr, &Parser::binaryLED});

    setRule(TokenType::AND, {Precedence::AND, nullptr, &Parser::binaryLED});
    setRule(TokenType::OR, {Precedence::OR, nullptr, &Parser::binaryLED});

    // Assignment operators (LED only)
    setRule(TokenType::EQUAL, {Precedence::ASSIGNMENT, nullptr, &Parser::assignmentLED});
    setRule(TokenType::PLUS_EQUAL, {Precedence::ASSIGNMENT, nullptr, &Parser::assignmentLED});
    setRule(TokenType::MINUS_EQUAL, {Precedence::ASSIGNMENT, nullptr, &Parser::assignmentLED});
    setRule(TokenType::MULTIPLICATION_EQUAL, {Precedence::ASSIGNMENT, nullptr, &Parser::assignmentLED});
    setRule(TokenType::DIVISION_EQUAL, {Precedence::ASSIGNMENT, nullptr, &Parser::assignmentLED});
}

ASTNode* Parser::parse(const std::vector<Token>& tokens) {
    _tokens = tokens;
    _currentToken = _tokens.begin();

    std::vector<Statement*> statements;

    while (_currentToken->type != TokenType::END_OF_FILE) {
        statements.push_back(parseStatement());
    }

    return new ProgramStatement(statements);
}

/* ==============================
 *       Helper Functions
 * ==============================
 */

void Parser::consumeToken(const TokenType type) {
    if (_currentToken->type != type) {
        std::string errorMessage = "expected '" + tokensTypesToString[type] + "', got '" + tokensTypesToString[_currentToken->type] + "'.";
        throw ParserError(_currentToken->location, errorMessage);
    }

    if (_currentToken->type != TokenType::END_OF_FILE) ++_currentToken;
}

bool Parser::checkToken(TokenType type) const {
    return _currentToken->type == type;
}

bool Parser::matchToken(TokenType type) {
    if (_currentToken->type == type) {
        if (_currentToken->type != TokenType::END_OF_FILE) ++_currentToken;
        return true;
    }
    return false;
}

Token Parser::popToken(TokenType type) {
    if (_currentToken->type == type) {
        return *_currentToken++;
    }

    std::string errorMessage = "expected '" + tokensTypesToString[type] + "', got '" + tokensTypesToString[_currentToken->type] + "'.";
    throw ParserError(_currentToken->location, errorMessage);
}

Token Parser::popTypeToken() {
    if (_currentToken->type == TokenType::INTEGER ||
        _currentToken->type == TokenType::FLOAT ||
        _currentToken->type == TokenType::BOOL ||
        _currentToken->type == TokenType::CHAR ||
        _currentToken->type == TokenType::ARRAY ||
        _currentToken->type == TokenType::STRING ||
        _currentToken->type == TokenType::POINTER) {
        return *_currentToken++;
    }

    throw ParserError(_currentToken->location, "expected type, got '" + tokensTypesToString[_currentToken->type] + "'.");
}

std::optional<size_t> Parser::parseSize() {
    if (matchToken(TokenType::THREE_DOTS)) {return std::nullopt;} //null optional
    Token size = popToken(TokenType::INTEGER_VALUE);
    return std::stoul(size.lexeme);
}

TypeSpecifier Parser::parseType() {
    //macros for this function
    using Type = TypeSpecifier;
    using Kind = kinds;

    Type type;

    if (checkToken(TokenType::IDENTIFIER)) {
        type.kind = Kind::CLASS;
        type.token = popToken(TokenType::IDENTIFIER);
        return type;
    }

    type.token = popTypeToken();

    switch (type.token.type) {
    case TokenType::ARRAY:
        type.kind = Kind::ARRAY;
        consumeToken(TokenType::LEFT_ANGLE_BRACKET);
        type.element = std::make_unique<Type>(parseType()); //
        consumeToken(TokenType::COMMA);
        type.size = parseSize();
        consumeToken(TokenType::RIGHT_ANGLE_BRACKET);
        break;

    case TokenType::STRING:
        type.kind = Kind::ARRAY;
        type.element = std::make_unique<Type>();
        type.element->kind = Kind::PRIMITIVE;
        type.element->token = {TokenType::CHAR, "char", type.token.location};
        consumeToken(TokenType::LEFT_ANGLE_BRACKET);
        type.size = parseSize(); // N
        consumeToken(TokenType::RIGHT_ANGLE_BRACKET);
        break;

    case TokenType::POINTER:
        type.kind = Kind::ARRAY;
        consumeToken(TokenType::LEFT_ANGLE_BRACKET);
        if (!matchToken(TokenType::THREE_DOTS)) {
            type.element = std::make_unique<Type>(parseType());
        }
        type.size = std::nullopt;
        consumeToken(TokenType::RIGHT_ANGLE_BRACKET);
        break;

    default:
        type.kind = Kind::PRIMITIVE;
        break;
    }

    return type;
}

void Parser::stepToken() {
    if (_currentToken->type != TokenType::END_OF_FILE) ++_currentToken;
}

Token Parser::peekToken() const { return *_currentToken; }

void Parser::checkIsObject(ASTNode* node) {
    if (node->getASTType() != ASTNode::ASTType::VARIABLE_EXPRESSION &&
        node->getASTType() != ASTNode::ASTType::CALL_EXPRESSION &&
        node->getASTType() != ASTNode::ASTType::INDEX_EXPRESSION &&
        node->getASTType() != ASTNode::ASTType::MEMBER_ACCESS_EXPRESSION &&
        node->getASTType() != ASTNode::ASTType::UNARY_EXPRESSION) {
        throw ParserError(node->getToken().location, "Expected object!");
    }
}

void Parser::synchronize() {
    int braceCount = 0;
    while (peekToken().type != TokenType::END_OF_FILE) {
        switch (peekToken().type) {
        case TokenType::SEMICOLON:
            stepToken();
            if (braceCount == 0) return;
            break;
        case TokenType::RIGHT_BRACE:
            if (braceCount == 0) return;
            braceCount--;
            stepToken();
            if (braceCount == 0) return;
            break;
        case TokenType::LET:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::SET:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::FUNC:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::CLASS:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::IF:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::WHILE:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::FOR:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::BREAK:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::CONTINUE:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::RETURN:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::IMPORT:
            if (braceCount == 0) return;
            stepToken();
            break;
        case TokenType::LEFT_BRACE:
            braceCount++;
            stepToken();
            break;
        case TokenType::END_OF_FILE:
            _errorReporter.reportError(ParserError(peekToken().location, "'{' never closed!").getError());
            return;
        default:
            stepToken();
        }
    }
}

/* ==============================
 *       Statement Parser
 * ==============================
 */

Statement* Parser::parseStatement() {

    try {
        switch (peekToken().type) {
        case TokenType::LET:
            return parseVariableDeclarationStatement();
        case TokenType::SET:
            return parseVariableDeclarationStatement();
        case TokenType::FUNC:
            return parseFunctionDeclarationStatement();
        case TokenType::CLASS:
            return parseClassDeclarationStatement();
        case TokenType::BREAK:
            return parseSingleWordStatement();
        case TokenType::CONTINUE:
            return parseSingleWordStatement();
        case TokenType::RETURN:
            return parseSingleWordStatement();
        case TokenType::IMPORT:
            return parseImportStatement();
        case TokenType::IF:
            return parseIfStatement();
        case TokenType::WHILE:
            return parseWhileStatement();
        case TokenType::FOR:
            return parseForStatement();
        case TokenType::LEFT_BRACE:
            return parseBlockStatement();

        default:
            return parseExpressionStatement();
        }
    } catch (const CompilerError& e) {
        _errorReporter.reportError(e.getError());
        synchronize();
        return new ErrorStatement(peekToken());

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        exit(-1);
    }

}

Statement* Parser::parseVariableDeclarationStatement() {
    bool constValue = checkToken(TokenType::SET);
    stepToken();

    Token name = popToken(TokenType::IDENTIFIER);
    consumeToken(TokenType::COLON);
    auto type = parseType();

    Expression* value = nullptr;
    if (matchToken(TokenType::EQUAL)) {
        value = parseExpression(Precedence::NONE);
    }

    consumeToken(TokenType::SEMICOLON);
    return new VariableDeclarationStatement(name, name, value, constValue, std::move(type));
}

Statement* Parser::parseFunctionDeclarationStatement() {
    Token functionToken = popToken(TokenType::FUNC);
    bool dtor = matchToken(TokenType::TILDA);
    Token callee = popToken(TokenType::IDENTIFIER);

    consumeToken(TokenType::LEFT_PARENTHESIS);

    std::vector<FunctionDeclarationStatement::Parameter> parameters;
    if (!matchToken(TokenType::RIGHT_PARENTHESIS)) {
        do {
            Token name = popToken(TokenType::IDENTIFIER); // x
            consumeToken(TokenType::COLON); // :
            auto type = parseType();

            parameters.push_back({name, std::move(type)});
        } while (matchToken(TokenType::COMMA));
        consumeToken(TokenType::RIGHT_PARENTHESIS);
    }

    consumeToken(TokenType::RIGHT_ARROW);
    auto returnType = parseType();

    return new FunctionDeclarationStatement(functionToken, callee, std::move(parameters), std::move(returnType), dynamic_cast<BlockStatement*>(parseBlockStatement()), dtor);
}

Statement* Parser::parseClassDeclarationStatement() {
    Token classToken = popToken(TokenType::CLASS);
    Token name = popToken(TokenType::IDENTIFIER);

    consumeToken(TokenType::LEFT_BRACE);

    struct classBody {
        bool _public;
        Statement* _statement;
    };

    std::vector<classBody> body;

    while (!checkToken(TokenType::END_OF_FILE) && !matchToken(TokenType::RIGHT_BRACE)) {
        bool publicToken = checkToken(TokenType::PUBLIC);
        consumeToken(publicToken ? TokenType::PUBLIC : TokenType::PRIVATE);

        body.push_back({publicToken, parseStatement()});
    }


    consumeToken(TokenType::SEMICOLON);

    std::vector<ClassStatement::Field> classFields;
    std::vector<ClassStatement::Method> classMethods;

    for (const auto& part : body) {
        switch (part._statement->getASTType()) {
        case ASTNode::ASTType::FUNCTION_DECLARATION_STATEMENT:
        {
            auto* method = dynamic_cast<FunctionDeclarationStatement*>(part._statement);

            ClassStatement::FunctionType functionType = ClassStatement::FunctionType::GENERAL;
            std::string methodName = method->getName().lexeme;

            if (methodName == name.lexeme) {
                if (method->isDtor()) {
                    functionType = ClassStatement::FunctionType::DTOR;
                } else {
                    functionType = ClassStatement::FunctionType::CTOR;
                }
            }

            classMethods.push_back({method, part._public, functionType});
            break;
        }

        case ASTNode::ASTType::VARIABLE_DECLARATION_STATEMENT:
        {
            auto* variable = dynamic_cast<VariableDeclarationStatement*>(part._statement);
            classFields.push_back({variable, part._public});
            break;
        }

        default:
            throw ParserError(peekToken().location, "Classes should hold variable and function declarations only!");
        }
    }

    return new ClassStatement(classToken, name, classFields, classMethods);
}

Statement* Parser::parseImportStatement() { // When Linker would be added this function would be changed!
    Token token = peekToken();
    stepToken();

    Token module = popToken(TokenType::STRING_VALUE);

    consumeToken(TokenType::SEMICOLON);

    return new ImportStatement(token, module);
}

Statement* Parser::parseExpressionStatement() {
    Token token = peekToken();
    Statement* statement = new ExpressionStatement(token, parseExpression(Precedence::NONE));

    consumeToken(TokenType::SEMICOLON);

    return statement;
}

Statement* Parser::parseSingleWordStatement() {
    Token token = peekToken();
    stepToken();

    Statement* statement = nullptr;
    switch (token.type) {
    case TokenType::BREAK:
        statement = dynamic_cast<Statement*>(new BreakStatement(token));
        break;
    case TokenType::CONTINUE:
        statement = dynamic_cast<Statement*>(new ContinueStatement(token));
        break;
    case TokenType::RETURN:
    {
        Expression* expression = nullptr;

        if (!checkToken(TokenType::SEMICOLON)) {
            expression = parseExpression(Precedence::NONE);
        }

        statement = dynamic_cast<Statement*>(new ReturnStatement(token, expression));
    }
    }

    consumeToken(TokenType::SEMICOLON);
    return statement;
}

Statement* Parser::parseIfStatement()
{
    Token ifToken = *_currentToken; // saving token for statement ctor
    consumeToken(_currentToken->type); //not using TokenType::IF cause it has to accept ELIF too.

    consumeToken(TokenType::LEFT_PARENTHESIS);

    Expression* condition = parseExpression(Precedence::NONE); // parsing the condition

    consumeToken(TokenType::RIGHT_PARENTHESIS);

    Statement* then = parseBlockStatement();


    Statement* elseBlock = nullptr;
    //parsing elif statement if there is one
    if(checkToken(TokenType::ELIF) )
    {
        elseBlock = parseIfStatement(); //recursively calls parseIf for every ELIF token it finds
    }
    //parsing else statement if there is one
    else if(matchToken(TokenType::ELSE))
    {
        elseBlock = parseBlockStatement();
    }
    return new IfStatement(ifToken, condition, then, elseBlock);
}

Statement* Parser::parseForStatement() {
    Token forToken = *_currentToken; // saving token for statement ctor
    consumeToken(TokenType::FOR);

    consumeToken(TokenType::LEFT_PARENTHESIS);
    Statement* init = parseVariableDeclarationStatement();
    Expression* condition = parseExpression(Precedence::NONE);
    consumeToken(TokenType::SEMICOLON);
    Expression* step = parseExpression(Precedence::NONE);

    consumeToken(TokenType::RIGHT_PARENTHESIS);

    Statement* body = parseBlockStatement();

    return new ForStatement(forToken, init, condition, step, dynamic_cast<BlockStatement*>(body));
}

Statement* Parser::parseWhileStatement()
{
    Token whileToken = *_currentToken;
    consumeToken(TokenType::WHILE);

    consumeToken(TokenType::LEFT_PARENTHESIS);
    Expression* condition = parseExpression(Precedence::NONE);
    consumeToken(TokenType::RIGHT_PARENTHESIS);

    Statement* body = parseBlockStatement();

    return new WhileStatement(whileToken, condition, dynamic_cast<BlockStatement*>(body));
}

Statement* Parser::parseBlockStatement()
{
    Token braceToken = popToken(TokenType::LEFT_BRACE); // saving token for statement ctor

    std::vector<Statement*> statements;
    // no EOF token yet, so check for the end of the token list before looking at the current token
    while (!checkToken(TokenType::END_OF_FILE) && !checkToken(TokenType::RIGHT_BRACE))
    {
        statements.push_back(parseStatement()); // nested blocks / if / while / for are handled recursively
    }

    consumeToken(TokenType::RIGHT_BRACE);

    return new BlockStatement(braceToken, statements);
}

/* ==============================
 *     Expression Parser
 * ==============================
 *
 * Each LED function gets two parameters: the Token and the ASTNode to it's left.
 * Each NUD function gets one parameter: the Token.
 *
 */

Expression* Parser::parseExpression(Precedence precedence)
{
    Token token = *_currentToken;
    stepToken();

    ParserRule& rule = getRule(token.type);
    if (rule._nud == nullptr)
    {
        throw ParserError(token.location, "expected expression");
    }

    auto* left = dynamic_cast<Expression*>((this->*rule._nud)(token)); // check the nud function needed for this t token

    while (precedence < getRule(peekToken().type)._precedence)
    {
        Token op = peekToken();
        stepToken();
        left = dynamic_cast<Expression*>((this->*getRule(op.type)._led)(op, left));
    }
    return left;
}

/*
 * Expression Parser NUD
 */

ASTNode* Parser::literalNUD(const Token& token)
{
    switch (token.type)
    {
        case TokenType::CHAR_VALUE:
        {
            LiteralExpression::T value;
            value.asChar = token.lexeme[1];
            if (token.lexeme[1] == '\\')
            {
                switch (token.lexeme[2])
                {
                case 'n':  value.asChar = '\n'; break;
                case 't':  value.asChar = '\t'; break;
                case 'r':  value.asChar = '\r'; break;
                case '0':  value.asChar = '\0'; break;
                case '\\': value.asChar = '\\'; break;
                case '"':  value.asChar = '"';  break;
                case '\'': value.asChar = '\''; break;
                default:
                    throw ParserError(token.location, "Unknown escape sequence in char literal");
                }
            }
            return new LiteralExpression(token, value);
        }
        case TokenType::INTEGER_VALUE:
        {
            LiteralExpression::T value;
            value.asInt = std::stoi(token.lexeme);
            return new LiteralExpression(token, value);
        }
        case TokenType::FLOAT_VALUE:
        {
            LiteralExpression::T value;
            value.asFloat = std::stof(token.lexeme);
            return new LiteralExpression(token, value);
        }
        case TokenType::STRING_VALUE:
        {
            std::vector<Expression*> chars;

            for (size_t i = 1; i + 1 < token.lexeme.size(); ++i)
            {
                char c = token.lexeme[i];

                if (c == '\\')
                {
                    ++i;
                    switch (token.lexeme[i])
                    {
                        case 'n':  c = '\n'; break;
                        case 't':  c = '\t'; break;
                        case 'r':  c = '\r'; break;
                        case '0':  c = '\0'; break;
                        case '\\': c = '\\'; break;
                        case '"':  c = '"';  break;
                        case '\'': c = '\''; break;
                        default:
                            throw ParserError(token.location, "Unknown escape sequence in string literal");
                    }
                }

                Token charToken = {TokenType::CHAR_VALUE, std::string(1, c), token.location};

                LiteralExpression::T value;
                value.asChar = c;
                chars.push_back(new LiteralExpression(charToken, value));
            }

            return new ArrayLiteralExpression(token, chars);
        }
        case TokenType::TRUE:
        {
            LiteralExpression::T value;
            value.asBool = true;
            return new LiteralExpression(token, value);
        }
        case TokenType::FALSE:
        {
            LiteralExpression::T value;
            value.asBool = false;
            return new LiteralExpression(token, value);
        }
        case TokenType::NUL: {
            LiteralExpression::T value;
            value.asNull = nullptr;
            return new LiteralExpression(token, value);
        }

    default: throw ParserError(_currentToken->location, "Unknown token Type");
    }
}

ASTNode* Parser::identifierNUD(const Token& token)
{
    return new VariableExpression(token);
}

ASTNode* Parser::arrayLiteralNUD(const Token& token)
{
    std::vector<Expression*> elements;

    if(!checkToken(TokenType::RIGHT_SQUARE_BRACKET)) {
        do{
            elements.push_back(parseExpression(Precedence::ASSIGNMENT));
        }while(matchToken(TokenType::COMMA));
    }

    consumeToken(TokenType::RIGHT_SQUARE_BRACKET);
    return new ArrayLiteralExpression(token, elements);
}

ASTNode* Parser::prefixNUD(const Token& token)
{
    Expression* exp = parseExpression(Precedence::UNARY);
    return new UnaryExpression(token, exp);
}

ASTNode* Parser::groupingNUD(const Token& token)
{
    Expression* inner = parseExpression(Precedence::NONE); // reads everything up to ')'
    consumeToken(TokenType::RIGHT_PARENTHESIS);
    return inner; // no new node - parentheses only affect the tree's shape
}

/*
 * Expression Parser LED
 */

ASTNode* Parser::binaryLED(const Token& token, Expression* left) {
    const ParserRule& rule = getRule(token.type);
    Expression* right = parseExpression(rule._precedence);

    return new BinaryExpression(token, left, right); // '+' / '-' ... token, left value, right value
}

ASTNode* Parser::assignmentLED(const Token& token, Expression* left) {
    checkIsObject(left);

    Expression* right = parseExpression(Precedence::NONE); // one bellow ASSIGNMENT

    return new AssignmentExpression(token, left, right); // '=' / '+=' ... token, variable to change, value
}

ASTNode* Parser::callLED(const Token& token, Expression* left) {
    checkIsObject(left);
    if (left->getToken().lexeme == "new") {
        Expression* count = parseExpression(Precedence::ASSIGNMENT);
        consumeToken(TokenType::COMMA);
        int size = 0;

        Token sizeToken = popTypeToken();
        switch (sizeToken.type) {
        case TokenType::INTEGER: size = 4; break;
        case TokenType::FLOAT: size = 4; break;
        case TokenType::CHAR: size = 1; break;
        case TokenType::BOOL: size = 1; break;
        case TokenType::POINTER: size = 4; break;
        default: throw ParserError(_currentToken->location, "Unknown token type");
        }

        sizeToken.type = TokenType::INTEGER_VALUE;

        consumeToken(TokenType::RIGHT_PARENTHESIS);
        return new CallExpression(token, left, {count, new LiteralExpression(sizeToken, {size})});
    }

    std::vector<Expression*> arguments;
    if (!checkToken(TokenType::RIGHT_PARENTHESIS)) {
        do {
            arguments.push_back(parseExpression(Precedence::ASSIGNMENT));
        } while (matchToken(TokenType::COMMA));
    }

    consumeToken(TokenType::RIGHT_PARENTHESIS);

    return new CallExpression(token, left, arguments); // '(' token, callee, arguments
}

ASTNode* Parser::indexLED(const Token& token, Expression* left) {
    checkIsObject(left);

    Expression* index = parseExpression(Precedence::ASSIGNMENT);
    consumeToken(TokenType::RIGHT_SQUARE_BRACKET);

    return new IndexExpression(token, left, index); // '[' token, variable, index
}

ASTNode* Parser::memberAccessLED(const Token& token, Expression* left) {
    checkIsObject(left);

    Token member = *_currentToken;
    consumeToken(TokenType::IDENTIFIER);

    return new MemberAccessExpression(token, left, member); // '.' token, variable, identifier token (name)
}

ASTNode* Parser::postfixLED(const Token& token, Expression* left) {
    checkIsObject(left);

    Token newToken = {
        (token.type == TokenType::INCREMENT ? TokenType::PLUS_EQUAL : TokenType::MINUS_EQUAL),
        token.lexeme,
        token.location
    };

    Token one = {
        TokenType::INTEGER_VALUE,
        token.lexeme,
        token.location
    };

    return new AssignmentExpression(newToken, left, new LiteralExpression(one, {1})); // '+' / '-' token, variable, literal(type, size - 1)
}