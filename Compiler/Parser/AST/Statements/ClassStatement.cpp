#include "ClassStatement.hpp"
#include "../../../ErrorHandler/ParserError.h"
#include "../../../Translator/Translator.h"

ClassStatement::ClassStatement(const Token& token, const Token& name, std::vector<Field> fields, std::vector<Method> methods): Statement(token, ASTNode::ASTType::CLASS_STATEMENT), _fields(fields), _methods(methods), _name(name)
{
    for(Field field : _fields)
    {
        if(!field.declaration)
        {
            throw ParserError(_token.location, "unexpected token '" + tokensTypesToString[_token.type] + "'");
        }
    }
    for(Method method : _methods)
    {
        if(!method.declaration)
        {
            throw ParserError(_token.location, "unexpected token '" + tokensTypesToString[_token.type] + "'");
        }
    }
}
ClassStatement::~ClassStatement()
{
    for(Field field : _fields){ delete field.declaration;}
    for(Method method : _methods){delete method.declaration;}
}

std::ostream& ClassStatement::print(std::ostream &os) const
{
    const std::string indent = "    ";

    os << "Class " << _name.lexeme;
    if (_fields.empty() && _methods.empty()) {
        return os << "\n" << indent << "(empty)";
    }

    // prints one member, indented one level, with its access modifier in front
    auto printMember = [&](const Statement& member, bool isPublic, const std::string& tag) {
        std::ostringstream child;
        child << (isPublic ? "public " : "private ") << member;

        std::istringstream lines(child.str());
        std::string line;
        bool first = true;
        while (std::getline(lines, line)) {
            os << "\n" << indent << line;
            if (first && !tag.empty()) os << "  [" << tag << "]";
            first = false;
        }
    };

    for (const Field& field : _fields) {
        printMember(*field.declaration, field.isPublic, "");
    }

    for (const Method& method : _methods) {
        std::string tag = method.type == FunctionType::CTOR ? "constructor"
                        : method.type == FunctionType::DTOR ? "destructor"
                        : "";
        printMember(*method.declaration, method.isPublic, tag);
    }

    return os;
}

void ClassStatement::compileCtor(Translator &translator) const {
    // runs inside the ctor (after its parameters, before its body): this.field = initial value, for every field.
    for (size_t i = 0; i < _fields.size(); i++) {
        translator.emit(Opcode::GET_LOCAL);
        translator.emit(static_cast<Word>(0)); // 'this' is always local 0 in a method.

        _fields[i].declaration->compileValue(translator);

        translator.emit(Opcode::SET_PROP);
        translator.emit(static_cast<Word>(i));
    }
}

void ClassStatement::compile(Translator& translator) const
{
    Word classID = translator.defineClass(_name.lexeme);

    for (const Field& field : _fields) {
        translator.registerField(field, classID); // field slot = its position in _fields.
    }

    // Methods in registration order: the ctor first (CREATE_OBJECT always calls method 0), then the rest in source order.
    // From here on, a method's position in orderedMethods IS its method index.
    std::vector<Method> orderedMethods;
    for (const Method& method : _methods) {
        if (method.type == FunctionType::CTOR) orderedMethods.push_back(method); // a 2nd ctor makes registerMethod throw.
    }
    if (orderedMethods.empty()) {
        orderedMethods.push_back(Method{nullptr, true, FunctionType::CTOR}); // placeholder for the default ctor.
    }
    for (const Method& method : _methods) {
        if (method.type != FunctionType::CTOR) orderedMethods.push_back(method);
    }

    for (const Method& method : orderedMethods) {
        translator.registerMethod(method, classID);
    }

    // Compiling the method bodies (each one is jumped over at runtime), collecting their function indexes.
    std::vector<Word> functionIndexes;
    for (const Method& method : orderedMethods) {
        if (!method.declaration) { // default ctor: only initializes the fields.
            Word skip = translator.emitEmptyJump(Opcode::JMP);
            functionIndexes.push_back(translator.beginMethod(classID, _name, 0));
            compileCtor(translator);
            translator.emit(Opcode::NIL);
            translator.emit(Opcode::RET);
            translator.endFunction();
            translator.patchEmptyJump(skip);
        }
        else if (method.type == FunctionType::CTOR) {
            functionIndexes.push_back(method.declaration->methodFunctionCompile(translator, classID, [&]() { compileCtor(translator); }));
        }
        else {
            functionIndexes.push_back(method.declaration->methodFunctionCompile(translator, classID, nullptr));
        }
    }

    // Building the class: blueprint, then binding every method to its method index.
    translator.emit(Opcode::DEFINE_CLASS);
    translator.emit(classID);

    for (size_t methodIndex = 0; methodIndex < functionIndexes.size(); methodIndex++) {
        translator.emit(Opcode::PUSH_INT);
        translator.emit(static_cast<DoubleWord>(functionIndexes[methodIndex])); // the method reference = its function index.
        translator.emit(Opcode::BIND_METHOD);
        translator.emit(static_cast<Word>(methodIndex)); // pops the method, leaves the class on the stack.
    }

    // Storing the class as a global under its name (this also pops it off the stack).
    Word globalIndex = translator.declareGlobal(_name.lexeme);
    translator.emit(Opcode::DEFINE_GLOBAL);
    translator.emit(globalIndex);


}
