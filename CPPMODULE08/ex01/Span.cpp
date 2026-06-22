#include "Span.hpp"
#include <algorithm>

Span::Span(unsigned int n) : _numbers(), _N(n)
{
}

Span::Span(const Span &copy) : _numbers(copy._numbers), _N(copy._N)
{
}

Span &Span::operator=(const Span &copy)
{
    if (this != &copy)
    {
        _numbers = copy._numbers;
        _N = copy._N;
    }
    return *this;
}

Span::~Span(void)
{
}

void Span::addNumber(int n)
{
    if (_numbers.size() >= _N)
        throw ContainerFullException();
    _numbers.push_back(n);
}

int Span::shortestSpan() const
{
    if (_numbers.size() < 2)
        throw NotEnoughElementsException();

    std::vector<int> tmp = _numbers;
    std::sort(tmp.begin(), tmp.end());

    int shortest = tmp[1] - tmp[0];
    for (std::size_t i = 1; i + 1 < tmp.size(); ++i)
    {
        int diff = tmp[i + 1] - tmp[i];
        if (diff < shortest)
            shortest = diff;
    }
    return shortest;
}

int Span::longestSpan() const
{
    if (_numbers.size() < 2)
        throw NotEnoughElementsException();

    int minIt = *std::min_element(_numbers.begin(), _numbers.end());
    int maxIt = *std::max_element(_numbers.begin(), _numbers.end());

    return maxIt - minIt;
}

const char *Span::ContainerFullException::what() const throw()
{
    return "Span is full";
}

const char *Span::NotEnoughElementsException::what() const throw()
{
    return "Not enough elements to find a span";
}