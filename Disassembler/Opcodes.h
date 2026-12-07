#pragma once
#include <cstdint>
#include "Disassembler.h"
#include <map>
#include <string>

namespace Disassembler {

    struct OpcodeInfo {
        uint8_t opcode;
        std::string name;
        uint8_t paramSize;

        friend std::ostream& operator<<(std::ostream& os, const OpcodeInfo& info) {
            os << std::dec << std::setw(3) << std::setfill('0') << static_cast<uint32_t>(info.opcode) << " :: " << info.name;
            return os;
        }
    };

    enum Opcodes {
        PUSH,
        ADD,
        SUB,
        MUL,
        DIV,
        HALT
    };

    std::map<Opcodes, OpcodeInfo> OpcodeTable = {
        {PUSH, {
            0,
            "PUSH",
            4 }},

        {ADD, {
            1,
            "ADD",
            0 }},

        {SUB, {
            2,
            "SUB",
            0 }},

        {MUL, {
            3,
            "MUL",
            0 }},

        {DIV, {
            4,
            "DIV",
            0 }},

        {HALT, {
            5,
            "HALT",
            0 }}
    };
}
