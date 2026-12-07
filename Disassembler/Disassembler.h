#pragma once
#include <map>
#include <string>

namespace Disassembler {

    struct Program {
        std::string name;
        std::uint16_t stackSize;
        std::uint32_t constSize;
        std::vector<uint8_t> consts;
        std::vector<uint8_t> code;
    };

    class Disassembler {
    public:
        static void Disassemble(const std::string& filename);

    private:
        static Program readFile(const std::string& filename);
        static void printCodeSection(const std::vector<uint8_t>& code, size_t width);
        static void printWelcome(const Program& program, size_t width);
        static void printConstsSection(const  std::vector<uint8_t>& consts, size_t width);

        static void printCentered(const std::string& text, size_t width);

    };
}
