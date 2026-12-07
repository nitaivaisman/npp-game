#include <fstream>
#include <iostream>
#include "../ErrorHandler/ErrorReporter.h"
#include "../Lexer/Lexer.h"
#include "../Parser/Parser.h"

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
    auto tokenizedTokens = lexer.tokenize();

    if (reporter.hasErrors()) {
        reporter.printAllErrors();
        return 1;
    }

    Parser parser(reporter);
    auto ast = parser.parse(tokenizedTokens);

    if (reporter.hasErrors()) {
        reporter.printAllErrors();
        return 1;
    }

    std::cout << *ast << std::endl;
    return 0;
}
