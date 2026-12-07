#pragma once
#include <cstdint>

using Byte = std::int8_t;
using Word = std::int16_t;
using DoubleWord = std::int32_t;

enum class Opcode : Byte {
    // Section 1: Stack
    HALT,
    PUSH_INT,
    PUSH_FLOAT,
    PUSH_BOOL,
    PUSH_CHAR,
    PUSH_PTR,
    POP,

    // Section 2: Constants & Variables
    PUSH_CONSTS,
    GET_LOCAL,
    SET_LOCAL,
    GET_GLOBAL,
    SET_GLOBAL,
    DEFINE_GLOBAL,

    // Section 3: Literals & Arithmetic
    NIL,
    TRUE,
    FALSE,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    INT_TO_FLOAT,
    FLOAT_TO_INT,
    NEG,

    // Section 4: Logic & Comparison
    NOT,
    EQUAL,
    GREATER,
    LESS,

    // Section 5: Jumps
    AJMP,
    AJMP_IF_FALSE,
    AJMP_IF_TRUE,
    JMP,
    JMP_IF_FALSE,
    JMP_IF_TRUE,

    // Section 6: Functions
    CALL,
    CALL_NATIVE,
    RET,

    // Section 7: Memory, Arrays & Pointers
    NEW,
    GET_INDEX,
    SET_INDEX,
    GET_ADDR_LOCAL,
    GET_ADDR_GLOBAL,
    LOAD_PTR,
    STORE_PTR,
    INIT_ARRAY,

    // Section 8: Classes
    DEFINE_CLASS,
    BIND_METHOD,
    CREATE_OBJECT,
    GET_PROP,
    SET_PROP,
    CALL_METHOD,
};
