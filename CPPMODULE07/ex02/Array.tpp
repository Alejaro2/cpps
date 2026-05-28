#include "Array.hpp"

template <typename T>
Array<T>::Array() : _array(NULL), _size(0) {}

template <typename T>
Array<T>::Array(unsigned int n) : _array(new T[n]()), _size(n) {}

template <typename T>
Array<T>::Array(const Array &other) : _array(NULL), _size(0)
{
	*this = other;
}

template <typename T>
Array<T>::~Array() {
    delete[] _array;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other) {
    if (this != &other) {
        delete[] _array;
        _array = new T[other._size];
        _size = other._size;
        unsigned int i = 0;
        while (i < _size) {
            _array[i] = other._array[i];
            i++;
        }
    }
    return *this;
}

template <typename T>
T& Array<T>::operator[](unsigned int i) {
    if (i >= _size) {
        throw std::out_of_range("Index out of bounds");
    }
    return _array[i];
}

template <typename T>
const T& Array<T>::operator[](unsigned int i) const {
    if (i >= _size) {
        throw std::out_of_range("Index out of bounds");
    }
    return _array[i];
}

template <typename T>
unsigned int Array<T>::size() const {
    return _size;
}