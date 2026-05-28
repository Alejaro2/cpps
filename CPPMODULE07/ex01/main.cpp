#include <iostream>
#include "iter.hpp"

template <typename T>
void print(const T &a) {
    std::cout << a << std::endl;
}

void increment(int &a) {
    a++;
}

int main()
{
    std::cout <<    "---------------Running iter tests:-------------\n";

    // int (modifiable)
    std::cout << "Type: int (modifiable)\n";
    int arr[] = {1, 2, 3, 4};

    std::string str[] = {"hola", "como", "estas"};
    std::cout << "Before increment: ";
    iter(str, 3, print<std::string>);
    std::cout << std::endl;

    iter(arr, 4, increment);

    std::cout << "After increment:  ";
    iter(arr, 4, print<int>);
    std::cout << std::endl;

    std::cout << "-----------------------------------------------\n";

    // const int
    std::cout << "Type: const int\n";
    const int constArr[] = {10, 20, 30};

    std::cout << "Array values: ";
    iter(constArr, 3, print<int>);
    std::cout << std::endl;

    std::cout << "-----------------------------------------------\n";

    // std::string
    std::cout << "Type: std::string\n";
    std::string strArr[] = {"hello", "iter", "templates"};

    std::cout << "Array values: ";
    iter(strArr, 3, print<std::string>);
    std::cout << std::endl;

    return 0;
}