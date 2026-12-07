#pragma once
#include <string>
#include <vector>
#include <queue>
#include "CompilerError.h"

class ErrorReporter {
public:
    ErrorReporter(const std::string& fileContent); // no max errors;
    ErrorReporter(const std::string& fileContent, size_t maxErrors); // max errors: -1 no max. 0 every error stops the code. every other integer is the amount of allowed errors.

    void reportError(const CompilerError::Error& error);
    void printAllErrors();
    bool hasErrors() const { return !_errors.empty(); };
private:
    std::queue<CompilerError::Error> _errors;
    std::vector<std::string> _fileContentLines;
    size_t _maxErrors;
};
