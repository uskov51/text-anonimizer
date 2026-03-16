#include <iostream>
#include <cstdlib>
#include "anonimizer.hpp"

int main(int argumentCount, char* argumentValues[])
{
   
    if (argumentCount != 3)
    {
        std::cout << "\033[31mCorrect format: " << argumentValues[0] << " input.txt output.txt\033[0m" << std::endl;
        std::cout << "\033[33mExample: ./anonimizer.exe input.txt output.txt\033[0m" << std::endl;
        return EXIT_FAILURE;
    }


    const char* sourceFile = argumentValues[1];
    const char* destinationFile = argumentValues[2];

   
    if (Anonimizer::processFile(sourceFile, destinationFile))
    {
        std::cout << "\033[32mProgram completed successfully\033[0m" << std::endl;
        return EXIT_SUCCESS;
    }
    else
    {
        std::cout << "\033[32mProgram terminated with errors\033[0m" << std::endl;
        return EXIT_FAILURE;
    }
}