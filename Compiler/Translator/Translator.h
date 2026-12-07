#pragma once
#include "../Parser/AST/include.hpp"
#include "../ErrorHandler/ErrorReporter.h"
#include "Opcodes.h"
#include <unordered_map>
#include <vector>
#include <string>

class Translator {
public:
    Translator(ErrorReporter& reporter);
    // ~Translator();
    // void compile();

    void emit(Opcode opcode);
    void emit(Byte byte);
    void emit(Word word);
    void emit(DoubleWord doubleWord);

    Word emitEmptyJump(Opcode opcode);
    void patchEmptyJump(Word jmpPos); // fixes a jmp in jmpPos to jmp to current position.
    void emitJumpTo(Opcode opcode, size_t address);

    Word declareGlobal(const std::string& name);
    Word resolveGlobal(const std::string& name);

    size_t addConstant(const std::string& constant);
    void emit(const std::string& constant);

    void beginScope();
    void endScope();
    Word declareLocal(const Token& name, const TypeSpecifier& type);
    Word resolveLocal(const Token& name) const;

    void beginLoop();
    void endLoop();
    void patchContinues();
    void emitBreak();
    void emitContinue();
    void discardLocals(Word depth);

    void beginFunction(const Token& name, size_t arity);
    void endFunction();
    Word resolveFunction(const std::string& name);
    bool inFunction() const;
    void emitDefaultReturn(const TypeSpecifier& type);

    Word resolveClass(const std::string& name); // returns the class's id by name, or appends a new (undefined) class and returns its id.
    Word defineClass(const std::string& name);  // resolves the class, throws if it was already defined, marks it defined and returns its id.
    Word registerField(const ClassStatement::Field& field, Word classID);    // returns the field's slot index.
    Word registerMethod(const ClassStatement::Method& method, Word classID); // returns the method's index (ctor must be registered first -> index 0).
    Word beginMethod(Word classID, const Token& name, size_t arity);         // like beginFunction, but under "Class::name" and with 'this' as local 0. returns the function index.


    size_t currentAddress() const;
    Word getCurrentScope() const;
private:
    // Variables:
    struct LocalVariable {
        std::string name;
        TypeSpecifier type;
        Word depth;
    };

    std::unordered_map<std::string, Word> _globals;
    std::vector<LocalVariable> _locals;
    Word _scopeDepth;

    // Loops:

    struct LoopContext {
        Word scopeDepth;
        std::vector<Word> breakJumps;
        std::vector<Word> continueJumps;
    };

    std::vector<LoopContext> _loops;

    //classes:

    struct ClassInfo {
        std::string name;
        std::vector<ClassStatement::Method> methods;
        std::vector<ClassStatement::Field> fields;
        bool defined = false;
    };

    std::vector<ClassInfo> _classes;
    std::unordered_map<std::string, Word> _classIndex; //setting each class a unique index


    // Functions:

    struct FunctionInfo {
        std::string name;
        size_t address = 0;
        Word arity = 0;
        bool defined = false;
    };

    std::vector<FunctionInfo> _functions;
    std::unordered_map<std::string, Word> _functionIndex;

    struct FunctionContext {
        std::vector<LocalVariable> locals;
        Word scopeDepth;
        std::vector<LoopContext> loops;
    };

    std::vector<FunctionContext> _functionEnclosing;

    // Output:

    std::vector<Byte> _code;
    std::vector<std::string> _consts;
    size_t _maxStackSize= 0;

    ErrorReporter& _reporter;

    //compile methods
    // void CompileExpression(Expression* expr);
    // void CompileStatement(Statement* stmt);
    //
    // //statement compile
    // void compileVarDeclaration(Statement* stmt);
    // void compileFunctionDeclaration(Statement* stmt);
    // void compileClassDeclaration(Statement* stmt);
    // void compileWhileStatement(Statement* stmt);
    // void compileForStatement(Statement* stmt);
    // void compileReturnStatement(Statement* stmt);
    // void compileIfStatement(Statement* stmt);
    // void compileBlockStatement(Statement* stmt);
    // void compileImportStatement(Statement* stmt);
    //
    // //expression compile
    // void compileAssignExpression(Expression* expr);
    // void compileUnaryExpression(Expression* expr);
    // void compileBinaryExpression(Expression* expr);
    // void compileCallExpression(Expression* expr);
};



