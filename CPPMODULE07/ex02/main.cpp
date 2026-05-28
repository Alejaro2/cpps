#include "Array.hpp"
#include <iostream>

int main()
{
    std::cout << "---------------TEST 1: INT ARRAY---------------\n";
    
    // int
    std::cout << "Type: int\n";
    Array<int> intArray(5);
    unsigned int i = 0;
    while (i < intArray.size())
    {
        intArray[i] = i + 1;
        i++;
    }
    std::cout << "intArray contents: ";
    i = 0;
    while (i < intArray.size())
    {
        std::cout << intArray[i] << " ";
        i++;
    }
    std::cout << std::endl;
    std::cout << "--------------------------------------------\n";
    
    // empty array
    std::cout << "Type: empty array\n";
    Array<int> emptyArray;
    std::cout << "Empty array size: " << emptyArray.size() << std::endl;
    std::cout << "--------------------------------------------\n";
    
    // copy test
    std::cout << "Copy test (deep copy)\n";
    Array<int> copyArray = intArray;
    copyArray[0] = 42;
    std::cout << "Original[0]: " << intArray[0] << std::endl;
    std::cout << "Copy[0]: " << copyArray[0] << std::endl;
    std::cout << "--------------------------------------------\n";
    
    // string
    std::cout << "Type: std::string\n";
    Array<std::string> strArray(3);
    strArray[0] = "hello";
    strArray[1] = "cpp";
    strArray[2] = "array";
    for (unsigned int i = 0; i < strArray.size(); i++)
        std::cout << strArray[i] << " ";
    std::cout << std::endl;
    std::cout << "--------------------------------------------\n";
    
    // const array
    std::cout << "Type: const array\n";
    const Array<int> constArray(3);
    std::cout << "Const array size: " << constArray.size() << std::endl;
    std::cout << "--------------------------------------------\n";
    
    // exception
    std::cout << "Exception test\n";
    try
    {
        std::cout << intArray[8] << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }
    std::cout << "--------------------------------------------\n";
    
    return 0;
}