#include "anonimizer.hpp"
#include <iostream>

bool Anonimizer::isSentenceEnding(char character) {
    return character == '.' || character == '!' || character == '?';
}

bool Anonimizer::isUpperCaseChar(char character) {
    return character >= 'A' && character <= 'Z';
}

bool Anonimizer::isNumericChar(char character) {
    return character >= '0' && character <= '9';
}

bool Anonimizer::isAlphaChar(char character) {
    return (character >= 'a' && character <= 'z') ||
        (character >= 'A' && character <= 'Z');
}

bool Anonimizer::isSpaceChar(char character) {
    return character == ' ' || character == '\t' ||
        character == '\n' || character == '\r';
}

bool Anonimizer::processFile(const char* inputFilename, const char* outputFilename) {
    std::ifstream inputStream(inputFilename);
    if (!inputStream.is_open()) {
        std::cerr << "\033[31mError: Cannot open input file\033[0m" << std::endl;
        return false;
    }

    std::ofstream outputStream(outputFilename);
    if (!outputStream.is_open()) {
        std::cerr << "\033[31mError: Cannot create output file\033[0m" << std::endl;
        inputStream.close();
        return false;
    }

    char currentCharacter;
    bool insideNumber = false;
    bool sentenceStart = true;

    while (inputStream.get(currentCharacter)) {
     
        if (isNumericChar(currentCharacter)) {
            insideNumber = true;
            continue;
        }

        if (insideNumber) {
           
            if (isSpaceChar(currentCharacter)) {
                outputStream.put(currentCharacter);
            }
            else {
                outputStream.put(' ');
                outputStream.put(currentCharacter);
            }
            insideNumber = false;
            continue;
        }

        
        if (isUpperCaseChar(currentCharacter) && !sentenceStart) {
    
            char nextCharacter;
            while (inputStream.get(nextCharacter) &&
                (isAlphaChar(nextCharacter) || nextCharacter == '_')) {
              
            }

            
            if (inputStream) {
                if (isSpaceChar(nextCharacter)) {
                    outputStream.put(nextCharacter);
                }
                else {
                    inputStream.putback(nextCharacter);
                }
            }
            continue;
        }

        
        if (isSentenceEnding(currentCharacter)) {
            sentenceStart = true;
        }
        else if (!isSpaceChar(currentCharacter)) {
            sentenceStart = false;
        }

      
        outputStream.put(currentCharacter);
    }

    if (insideNumber) {
        outputStream.put(' ');
    }

    inputStream.close();
    outputStream.close();

    return true;
}