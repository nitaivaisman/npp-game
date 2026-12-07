#include "Translator.h"

Translator::Translator(ErrorReporter& reporter) : _scopeDepth(0), _reporter(reporter) {}

void Translator::emit(Opcode opcode) {
    emit(static_cast<Byte>(opcode));
}

void Translator::emit(Byte byte) {
    _code.push_back(byte);
}

void Translator::emit(Word word) {
    emit(static_cast<Byte>(word & 0xFF));
    emit(static_cast<Byte>((word >> 8) & 0xFF));
}

void Translator::emit(DoubleWord doubleWord) {
    emit(static_cast<Byte>(doubleWord & 0xFF));
    emit(static_cast<Byte>((doubleWord >> 8) & 0xFF));
    emit(static_cast<Byte>((doubleWord >> 16) & 0xFF));
    emit(static_cast<Byte>((doubleWord >> 24) & 0xFF));
}

Word Translator::emitEmptyJump(Opcode opcode) {
    emit(opcode);
    emit(static_cast<Word>(0xFFFF));
    return static_cast<Word>(_code.size() - 2);
}

void Translator::patchEmptyJump(Word jmpPos) { // patches an empty jump to jump to the current position.
    auto offset = static_cast<Word>(_code.size() - (jmpPos + 2));
    _code[jmpPos] = static_cast<Byte>(offset & 0xFF);
    _code[jmpPos + 1] = static_cast<Byte>((offset >> 8) & 0xFF);
}

void Translator::emitJumpTo(Opcode opcode, size_t address) {
    emit(opcode);
    Word offset = static_cast<Word>(static_cast<DoubleWord>(address) - static_cast<DoubleWord>(currentAddress() + 2));
    emit(offset);
}

size_t Translator::addConstant(const std::string& constant) {
    auto currentConsts = std::find(_consts.begin(), _consts.end(), constant);

    if (currentConsts != _consts.end()) {
        return std::distance(_consts.begin(), currentConsts);
    }

    _consts.push_back(constant);
    return _consts.size() - 1;
}

void Translator::emit(const std::string& constant) {
    size_t index = addConstant(constant);
    emit(Opcode::PUSH_CONSTS);
    emit(static_cast<Word>(index));
}

void Translator::beginScope() {
    _scopeDepth++;
}

void Translator::endScope() {
    _scopeDepth--;

    while (!_locals.empty() && _locals.back().depth > _scopeDepth) {
        emit(Opcode::POP);
        _locals.pop_back();
    }
}

Word Translator::declareLocal(const Token& name, const TypeSpecifier& type) {
    for (int i = static_cast<int>(_locals.size()) - 1; i >= 0 && _locals[i].depth == _scopeDepth; i--) { // searching through all of the current scope.
        if (_locals[i].name == name.lexeme) throw std::runtime_error("Variable already declared in this scope!");
    }
    _locals.push_back({name.lexeme, type, _scopeDepth});
    return static_cast<Word>(_locals.size() - 1); // the index of the new variable;
}

Word Translator::resolveLocal(const Token& name) const {
    for (int i = static_cast<int>(_locals.size()) - 1; i >= 0; i--) { // searching through all of the variables - but allowing only with the same scope or lower.
        if (_locals[i].name == name.lexeme) return static_cast<Word>(i);
    }
    return -1; // variable not declared in the current scope - try globals.
}

void Translator::beginLoop() {
    _loops.push_back({_scopeDepth, {}, {}});
}

void Translator::endLoop() {
    for (Word jumpAddress : _loops.back().breakJumps) patchEmptyJump(jumpAddress); // patches all of the break statement to jump to end of loop.
    _loops.pop_back();
}

void Translator::patchContinues() {
    for (Word jumpAddress : _loops.back().continueJumps) patchEmptyJump(jumpAddress); // patches all of the break statement to jump to start of current loop (current pos).
    _loops.back().continueJumps.clear();
}

void Translator::emitBreak() {
    if (_loops.empty()) throw std::runtime_error("'break' outside of a loop!");
    discardLocals(_loops.back().scopeDepth); // pushes pops for all of the declared variables in this loop until this point.
    _loops.back().breakJumps.push_back(emitEmptyJump(Opcode::JMP));
}

void Translator::emitContinue() {
    if (_loops.empty()) throw std::runtime_error("'continue' outside of a loop!");
    discardLocals(_loops.back().scopeDepth); // pushes pops for all of the declared variables in this loop until this point.
    _loops.back().continueJumps.push_back(emitEmptyJump(Opcode::JMP));
}

void Translator::discardLocals(Word depth) {
    for (int i = static_cast<int>(_locals.size() - 1); i >= 0 && _locals[i].depth > depth; i--) {
        emit(Opcode::POP);
    }
}

void Translator::beginFunction(const Token& name, size_t arity) {
    Word index = resolveFunction(name.lexeme);
    if (_functions[index].defined) throw std::runtime_error("Function already declared!");
    
    _functions[index].address = currentAddress();
    _functions[index].arity = static_cast<Word>(arity);
    _functions[index].defined = true;

    _functionEnclosing.push_back({_locals, _scopeDepth, _loops}); // saving current position (loops, depths and locals).
    _locals.clear(); // clearing the current position for the new function.
    _loops.clear();
    _scopeDepth = 1;
}

void Translator::endFunction() {
    FunctionContext& outer = _functionEnclosing.back();
    _locals = outer.locals;
    _loops = outer.loops;
    _scopeDepth = outer.scopeDepth;
    _functionEnclosing.pop_back();

}

Word Translator::resolveFunction(const std::string& name) {
    auto it = _functionIndex.find(name);
    if (it != _functionIndex.end()) return it->second;
    _functions.push_back({name});
    return _functionIndex[name] = static_cast<Word>(_functions.size() - 1);
}

bool Translator::inFunction() const {
    return !_functionEnclosing.empty();
}

void Translator::emitDefaultReturn(const TypeSpecifier& type) {
    switch (type.token.type) {
    case TokenType::INTEGER:
        emit(Opcode::PUSH_INT);
        emit(static_cast<DoubleWord>(0));
        break;

    case TokenType::FLOAT:
        emit(Opcode::PUSH_FLOAT);
        emit(static_cast<DoubleWord>(0.0));
        break;

    case TokenType::BOOL:
        emit(Opcode::PUSH_BOOL);
        emit(static_cast<Byte>(0));
        break;

    case TokenType::CHAR:
        emit(Opcode::PUSH_CHAR);
        emit(static_cast<Byte>(0));
        break;

    case TokenType::POINTER:
        emit(Opcode::PUSH_PTR);
        emit(static_cast<DoubleWord>(0));
        break;
    case TokenType::NUL:
        emit(Opcode::NIL);
        break;
    default:
        emit(Opcode::PUSH_PTR);
        emit(static_cast<DoubleWord>(0));
    }
    emit(Opcode::RET);
}

Word Translator::resolveClass(const std::string& name) {
    auto it = _classIndex.find(name);
    if (it != _classIndex.end()) return it->second;

    ClassInfo info;
    info.name = name;
    _classes.push_back(info);
    return _classIndex[name] = static_cast<Word>(_classes.size() - 1); // the id is the class's position in _classes.
}

Word Translator::defineClass(const std::string& name) {
    Word classID = resolveClass(name);
    if (_classes[classID].defined) throw std::runtime_error("Class '" + name + "' already declared!");
    _classes[classID].defined = true;
    return classID;
}

Word Translator::registerField(const ClassStatement::Field& field, Word classID) {
    _classes[classID].fields.push_back(field);
    return static_cast<Word>(_classes[classID].fields.size() - 1); // the field's slot index.
}

Word Translator::registerMethod(const ClassStatement::Method& method, Word classID) {
    std::vector<ClassStatement::Method>& methods = _classes[classID].methods;

    if (method.type == ClassStatement::CTOR || method.type == ClassStatement::DTOR) { //checking for more than 1 CTOR/DTOR
        for (const ClassStatement::Method& existing : methods) {
            if (existing.type == method.type) {
                throw std::runtime_error(std::string("Class '") + _classes[classID].name + "' already has a "
                                         + (method.type == ClassStatement::CTOR ? "constructor!" : "destructor!"));
            }
        }
    }
    // CREATE_OBJECT always calls method 0, so the ctor has to be the first method registered.
    if (method.type == ClassStatement::CTOR && !methods.empty()) {
        throw std::runtime_error("Constructor must be registered before any other method!");
    }

    methods.push_back(method);
    return static_cast<Word>(methods.size() - 1); // the method's index.
}

Word Translator::beginMethod(Word classID, const Token& name, size_t arity) {
    Token mangledName = name;
    mangledName.lexeme = _classes[classID].name + "::" + name.lexeme;

    beginFunction(mangledName, arity + 1);

    Token classToken = name;
    classToken.type = TokenType::IDENTIFIER;
    classToken.lexeme = _classes[classID].name;

    Token thisToken = name;
    thisToken.type = TokenType::IDENTIFIER;
    thisToken.lexeme = "this";

    declareLocal(thisToken, TypeSpecifier{kinds::CLASS, classToken, nullptr, std::nullopt});

    return resolveFunction(mangledName.lexeme); // the function index (for BIND_METHOD).
}

size_t Translator::currentAddress() const {
    return _code.size() * sizeof(Opcode);
}

Word Translator::getCurrentScope() const { return _scopeDepth; }

Word Translator::declareGlobal(const std::string& name) {
    if (_globals.contains(name)) {
        throw std::runtime_error("variable already exists!");
    }
    Word number = _globals.size();
    _globals[name] = number;

    return number;
}
Word Translator::resolveGlobal(const std::string& name) {
    return _globals[name];
}