#include "ErrorReporter.h"
#include <iostream>
#include <ranges>

ErrorReporter::ErrorReporter(const std::string& fileContent): ErrorReporter(fileContent, -1) {}

ErrorReporter::ErrorReporter(const std::string& fileContent, size_t maxErrors): _maxErrors(maxErrors) {
    for (const auto& line : std::views::split(fileContent, '\n')) {
        _fileContentLines.emplace_back(line.begin(), line.end());
    }
}

void ErrorReporter::reportError(const CompilerError::Error& error) {
    _errors.push(error);

    if (_errors.size() > _maxErrors && _maxErrors != -1) {
        printAllErrors();
        exit(1); // Exits with error.
    }

}

void ErrorReporter::printAllErrors(){
    while (!_errors.empty()) {
        auto error = _errors.front();
        _errors.pop();

        if (error.location.line > _fileContentLines.size()) std::cerr << "** Error Finding Code Line: " << error.location.line << " **" << std::endl;
        else {
            std::cerr << _fileContentLines[error.location.line - 1] << std::endl;
            std::cerr << std::string(error.location.column - 1, ' ') << '^' << std::endl;
        }

        switch (error.type) {
        case CompilerError::ErrorType::LEXER_ERROR:
            std::cerr << "Lexer Error: ";
            break;
        case CompilerError::ErrorType::PARSER_ERROR:
            std::cerr << "Parser Error: ";
            break;
        case CompilerError::ErrorType::UNKNOWN:
            std::cerr << "Unknown Error: ";
            break;
        }
        
        std::cerr << error.message << std::endl << std::endl << std::endl;
    }
}
