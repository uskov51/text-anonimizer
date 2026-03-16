#ifndef ANONIMIZER_HPP
#define ANONIMIZER_HPP

#include <fstream>

class Anonimizer {
public:
    static bool processFile(const char* inputFile, const char* outputFile);

private:
    static bool isSentenceEnding(char character);
    static bool isUpperCaseChar(char character);
    static bool isNumericChar(char character);
    static bool isAlphaChar(char character);
    static bool isSpaceChar(char character);
};

#endif