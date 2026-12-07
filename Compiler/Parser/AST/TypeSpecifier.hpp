#pragma once
#include <cstddef>
#include <memory>
#include <optional>
#include "../../Lexer/Lexemes.h"

enum kinds {
    PRIMITIVE,
    ARRAY,
    CLASS
};

struct TypeSpecifier {
    kinds kind;
    Token token;
    std::shared_ptr<TypeSpecifier> element; // the nested type for non-primitive variables that have one
    std::optional<size_t> size; // using std::optional instead of a regular size_t for <...> in the syntax.
};