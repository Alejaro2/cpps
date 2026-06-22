#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Span.hpp"

static void printTitle(const std::string &title)
{
    std::cout << "\n=== " << title << " ===" << std::endl;
}

int main(void)
{
    std::srand(std::time(NULL));

    printTitle("Basic test");
    try
    {
        Span sp(5);
        sp.addNumber(6);
        sp.addNumber(3);
        sp.addNumber(17);
        sp.addNumber(9);
        sp.addNumber(11);

        std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
        std::cout << "Longest span: " << sp.longestSpan() << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    printTitle("Empty span");
    try
    {
        Span sp(5);
        std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    printTitle("One element");
    try
    {
        Span sp(5);
        sp.addNumber(42);
        std::cout << "Longest span: " << sp.longestSpan() << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    printTitle("Overflow test");
    try
    {
        Span sp(3);
        sp.addNumber(1);
        sp.addNumber(2);
        sp.addNumber(3);
        sp.addNumber(4);
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    printTitle("Range test with 10000 numbers");
    try
    {
        Span sp(10000);
        std::vector<int> numbers;

        for (int i = 0; i < 10000; ++i)
            numbers.push_back(i * 3 + 1);

        sp.addRange(numbers.begin(), numbers.end());

        std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
        std::cout << "Longest span: " << sp.longestSpan() << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    printTitle("Random test");
    try
    {
        Span sp(50);
        std::vector<int> numbers;

        for (int i = 0; i < 50; ++i)
            numbers.push_back(std::rand() % 1000);

        sp.addRange(numbers.begin(), numbers.end());

        std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
        std::cout << "Longest span: " << sp.longestSpan() << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}
