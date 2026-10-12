/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejaro2 <alejaro2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 13:59:14 by alejaro2          #+#    #+#             */
/*   Updated: 2026/10/11 13:59:51 by alejaro2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <string>
#include <stack>
#include <list>
#include <sstream>
#include <cctype>
#include <stdexcept>

class RPN
{
    private:
        std::string _expression;

        bool isOperator(char c) const;
        long applyOperator(char op, long a, long b) const;

    public:
        RPN();
        RPN(const std::string &expression);
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();

        long calculate() const;
};

#endif