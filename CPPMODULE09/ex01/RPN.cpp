/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejaro2 <alejaro2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 14:11:06 by alejaro2          #+#    #+#             */
/*   Updated: 2026/10/11 16:43:05 by alejaro2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const std::string &expression) : _expression(expression) {}

RPN::RPN(const RPN &other) : _expression(other._expression) {}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _expression = other._expression;
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(char c) const
{
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

long RPN::applyOperator(char op, long a, long b) const
{
    if (op == '+')
        return a + b;
    if (op == '-')
        return a - b;
    if (op == '*')
        return a * b;
    if (b == 0)
        throw std::runtime_error("Error: division by zero");
    return a / b;
}

long RPN::calculate() const
{
    std::stack<long, std::list<long> > numbers;
    std::istringstream stream(_expression);
    std::string token;

    while (stream >> token)
    {
        if (token.length() != 1)
            throw std::runtime_error("Error: invalid token");

        char c = token[0];

        if (std::isdigit(c))
            numbers.push(c - '0');
        else if (isOperator(c))
        {
            if (numbers.size() < 2)
                throw std::runtime_error("Error: not enough operands");

            long b = numbers.top();
            numbers.pop();
            long a = numbers.top();
            numbers.pop();

            numbers.push(applyOperator(c, a, b));
        }
        else
            throw std::runtime_error("Error");
    }

    if (numbers.size() != 1)
        throw std::runtime_error("Error: invalid expression");

    return numbers.top();
}