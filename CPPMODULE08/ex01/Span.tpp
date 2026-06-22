#ifndef SPAN_TPP
#define SPAN_TPP

#include <iterator>

template <typename It>
void Span::addRange(It begin, It end)
{
    if (_numbers.size() + std::distance(begin, end) > _N)
        throw ContainerFullException();
    _numbers.insert(_numbers.end(), begin, end);
}

#endif