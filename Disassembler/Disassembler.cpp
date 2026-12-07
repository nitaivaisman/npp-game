#include "Disassembler.h"
#include <fstream>
#include <iostream>
#include <format>
#include "Opcodes.h"

void Disassembler::Disassembler::Disassemble(const std::string& filename) {
    auto program = readFile(filename);

    constexpr size_t extraPadding = 14;
    const size_t width = program.name.length() + extraPadding * 2;

    printWelcome(program, width);
    printConstsSection(program.consts, width);
    printCodeSection(program.code, width);
}

Disassembler::Program Disassembler::Disassembler::readFile(const std::string& filename) {
    Program program;
    program.name = filename;

    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file) {
        throw std::runtime_error("Could not open file for reading");
    }

    char signature[4];
    file.read(signature, 4);

    if (std::string(signature) != std::string("NN\0\0")) {
        throw std::runtime_error("File does not contain the signature");
    }

    char stackSizeChar[sizeof(uint16_t)];
    file.read(stackSizeChar, sizeof(uint16_t));
    std::memcpy(&program.stackSize, stackSizeChar, sizeof(uint16_t));

    char constsLengthChar[sizeof(uint32_t)];
    file.read(constsLengthChar, sizeof(uint32_t));
    std::memcpy(&program.constSize, constsLengthChar, sizeof(uint32_t));

    if (program.constSize > 0) {
        char* constsChar = new char[program.constSize];
        file.read(constsChar, program.constSize);

        std::vector<uint8_t> consts(constsChar, constsChar + program.constSize);
        program.consts = consts;

        delete[] constsChar;
    }

    size_t codeStartpoint = sizeof(signature) + sizeof(uint16_t) + sizeof(uint32_t) + program.constSize;

    file.seekg(0, std::ios_base::end); // put curser at end of file
    size_t fileLength = file.tellg(); // get file length
    file.seekg(codeStartpoint, std::ios_base::beg); // put curser at start of code section

    size_t codeLength = fileLength - codeStartpoint;
    char* codeChar = new char[codeLength];
    file.read(codeChar, codeLength);

    std::vector<uint8_t> code(codeChar, codeChar + codeLength);
    program.code = code;

    delete[] codeChar;

    return program;
}

void Disassembler::Disassembler::printCodeSection(const std::vector<uint8_t>& code, size_t width) {

    // Code Section:
    std::cout << std::string(width, '-') << std::endl;
    printCentered("Code Section:", width);
    std::cout << std::string(width, '-') << std::endl;

    uint64_t count = 0;

    for (auto it = code.begin(); it != code.end();) {
        try {
            OpcodeInfo opcode = OpcodeTable.at(static_cast<Opcodes>(*it));
            std::cout << std::setw(16) << std::setfill('0') << std::hex << std::uppercase << count << "\t";
            std::cout << opcode << std::endl;

            ++it;
            ++count;

            for (int i = 0; i < opcode.paramSize; i++, ++it, ++count) {
                std::cout << std::setw(16) << std::setfill('0') << std::hex << count << "\t";
                std::cout << std::dec << std::setw(3) << std::setfill('0') << static_cast<uint32_t>(*it) << std::endl;
            }

        } catch (...) {
            throw std::runtime_error("Unknown Opcode");
        }
    }

    std::cout << std::endl;
}

void Disassembler::Disassembler::printWelcome(const Program& program, size_t width) {

    // Program Name:
    std::cout << std::string(width, '=') << std::endl;
    printCentered("Welcome To N++ Disassembler", width);
    std::cout << std::string(width, '=') << std::endl << std::endl;

    // Program Information:
    std::cout << std::string(width, '-') << std::endl;
    printCentered("Program Information:", width);
    std::cout << std::string(width, '-') << std::endl;

    printCentered("Program Name: " + program.name, width);
    printCentered("Stack Size: " + std::to_string(program.stackSize), width);
    printCentered("Consts Size: " + std::to_string(program.constSize), width);
    std::cout << std::endl;
}

void Disassembler::Disassembler::printConstsSection(const std::vector<uint8_t>& consts, size_t width) {
    // Consts Section:
    std::cout << std::string(width, '-') << std::endl;
    printCentered("Consts Section:", width);
    std::cout << std::string(width, '-') << std::endl;

    uint64_t count = 0;

    for (auto it = consts.begin(); it != consts.end();) {
        std::cout << std::setw(16) << std::setfill('0') << std::hex << std::uppercase << count << "\t";
        std::cout << std::dec << std::setw(3) << std::setfill('0') << static_cast<uint32_t>(*it) << " :: " << *it << std::endl;
    }
}
void Disassembler::Disassembler::printCentered(const std::string& text, size_t width) {
    if (text.length() >= width) {
        std::cout << text << std::endl;
        return;
    }

    size_t padding = (width - text.length()) / 2;
    std::cout << std::string(padding, ' ') << text << std::endl;
}
