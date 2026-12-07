#include "../Lexer/Lexer.h"
#include "../Lexer/Lexemes.h"
#include <iostream>
#include <fstream>

int main() {
    std::ifstream file("../Compiler/Tests/code.npp", std::ios::binary | std::ios::ate); // opens file at the end in binary mode
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg); // goes back to the beginning of the file

    std::string buffer;
    buffer.resize(size);

    if (!file.read(&buffer[0], size)) {
        buffer = "";
    }

    ErrorReporter reporter(buffer);

    Lexer lexer(buffer, reporter);
    auto result = lexer.tokenize();

    for (const auto& token : result) {
        std::cout << static_cast<int32_t>(token.type) << " | At: " << token.location.line << ":" << token.location.column << " | Lexemes: " << token.lexeme << std::endl;
    }
}
