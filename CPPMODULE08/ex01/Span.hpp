#ifndef SPAN_HPP
# define SPAN_HPP

#include <vector>

class Span
{
private:
    std::vector<int> _numbers;
    unsigned int _N;

public:
    Span(unsigned int n);
    Span(const Span& copy);
    Span& operator=(const Span& copy);
    ~Span();

    void addNumber(int n);
    int shortestSpan() const;
    int longestSpan() const;

    template <typename It>
    void addRange(It begin, It end);

    class ContainerFullException : public std::exception
    {
    public:
        virtual const char* what() const throw();
    };

    class NotEnoughElementsException : public std::exception
    {
    public:
        virtual const char* what() const throw();
    };
};

#include "Span.tpp"

#endif
