#include <iostream>
#include <list>
#include <stack>
#include "MutantStack.hpp"

static void printTitle(const std::string& title)
{
    std::cout << "\n" << "====== " << title << " ======" << std::endl;
}

int main()
{
    printTitle("BASIC STACK TEST");
    {
        MutantStack<int> mstack;

        mstack.push(5);
        mstack.push(17);

        std::cout << "Top element: " << mstack.top() << std::endl;

        mstack.pop();
        std::cout << "Size after pop: " << mstack.size() << std::endl;
    }

    printTitle("ITERATOR TEST");
    {
        MutantStack<int> mstack;

        mstack.push(22);
        mstack.push(11);
        mstack.push(5);
        mstack.push(2);
        mstack.push(0);

        std::cout << "Forward iteration: ";
        MutantStack<int>::iterator it = mstack.begin();
        MutantStack<int>::iterator ite = mstack.end();
        while (it != ite)
        {
            std::cout << *it << " ";
            ++it;
        }
        std::cout << std::endl;
    }

    printTitle("REVERSE ITERATOR TEST");
    {
        MutantStack<int> mstack;

        mstack.push(10);
        mstack.push(20);
        mstack.push(30);

        std::cout << "Reverse iteration: ";
        MutantStack<int>::reverse_iterator it = mstack.rbegin();
        MutantStack<int>::reverse_iterator ite = mstack.rend();
        while (it != ite)
        {
            std::cout << *it << " ";
            ++it;
        }
        std::cout << std::endl;
    }

    printTitle("CONST ITERATOR TEST");
    {
        MutantStack<int> temp;
        temp.push(1);
        temp.push(2);
        temp.push(3);

        const MutantStack<int> mstack(temp);

        std::cout << "Const iteration: ";
        MutantStack<int>::const_iterator it = mstack.begin();
        MutantStack<int>::const_iterator ite = mstack.end();
        while (it != ite)
        {
            std::cout << *it << " ";
            ++it;
        }
        std::cout << std::endl;
    }

    printTitle("CONST REVERSE ITERATOR TEST");
    {
        MutantStack<int> temp;
        temp.push(10);
        temp.push(20);
        temp.push(30);

        const MutantStack<int> mstack(temp);

        std::cout << "Const reverse iteration: ";
        MutantStack<int>::const_reverse_iterator it = mstack.rbegin();
        MutantStack<int>::const_reverse_iterator ite = mstack.rend();
        while (it != ite)
        {
            std::cout << *it << " ";
            ++it;
        }
        std::cout << std::endl;
    }

    printTitle("COPY TEST");
    {
        MutantStack<int> mstack;
        mstack.push(10);
        mstack.push(20);
        mstack.push(30);

        std::stack<int> copy(mstack);

        std::cout << "Top of copied std::stack: "
                  << copy.top() << std::endl;
    }

    printTitle("COMPARISON WITH std::list");
    {
        MutantStack<int> mstack;
        std::list<int> lst;

        mstack.push(1);
        mstack.push(2);
        mstack.push(3);

        lst.push_back(1);
        lst.push_back(2);
        lst.push_back(3);

        std::cout << "MutantStack: ";
        MutantStack<int>::iterator it = mstack.begin();
        MutantStack<int>::iterator ite = mstack.end();
        while (it != ite)
        {
            std::cout << *it << " ";
            ++it;
        }

        std::cout << "\nstd::list:   ";
        std::list<int>::iterator lit = lst.begin();
        std::list<int>::iterator lite = lst.end();
        while (lit != lite)
        {
            std::cout << *lit << " ";
            ++lit;
        }
        std::cout << std::endl;
    }

    return 0;
}
