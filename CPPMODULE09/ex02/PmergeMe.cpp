/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejaro2 <alejaro2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 12:08:57 by alejaro2          #+#    #+#             */
/*   Updated: 2026/10/12 16:11:32 by alejaro2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe(){}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        _vec = other._vec;
        _deq = other._deq;
    }
    return *this;
}

PmergeMe::~PmergeMe(){}

static bool isValidNumber(const std::string &str)
{
    if (str.empty() || str.length() > 10)
        return false;

    for (std::string::size_type i = 0; i < str.length(); i++)
    {
        if (!std::isdigit(str[i]))
            return false;
    }

    std::istringstream stream(str);
    long value;
    stream >> value;

    return (value >= 0 && value <= INT_MAX);
}

static int toInt(const std::string &str)
{
    std::istringstream stream(str);
    int value;
    stream >> value;
    return value;
}

void PmergeMe::sortVector(std::vector<int> &v)
{
    if (v.size() < 2)
        return;

    std::vector<int> bigs;
    std::vector<int> smalls;

    for (std::vector<int>::size_type i = 0; i + 1 < v.size(); i += 2)
    {
        if (v[i] > v[i + 1])
        {
            bigs.push_back(v[i]);
            smalls.push_back(v[i + 1]);
        }
        else
        {
            bigs.push_back(v[i + 1]);
            smalls.push_back(v[i]);
        }
    }

    bool hasLeftover = (v.size() % 2 == 1);
    int leftover = 0;
    if (hasLeftover)
        leftover = v.back();

    std::vector<int> sortedBigs = bigs;
    sortVector(sortedBigs);

    std::vector<int> pend;
    std::vector<bool> used(bigs.size(), false);

    for (std::vector<int>::size_type k = 0; k < sortedBigs.size(); k++)
    {
        for (std::vector<int>::size_type j = 0; j < bigs.size(); j++)
        {
            if (!used[j] && bigs[j] == sortedBigs[k])
            {
                used[j] = true;
                pend.push_back(smalls[j]);
                break;
            }
        }
    }

    std::vector<int> chain;
    chain.push_back(pend[0]);
    chain.insert(chain.end(), sortedBigs.begin(), sortedBigs.end());

    std::vector<int>::size_type total = pend.size();
    if (hasLeftover)
        total++;

    std::vector<int>::size_type done = 1;
    std::vector<int>::size_type prevJ = 1;
    std::vector<int>::size_type currJ = 3;

    while (done < total)
    {
        std::vector<int>::size_type limit = std::min(currJ, total);

        for (std::vector<int>::size_type k = limit; k > done; k--)
        {
            int value;
            std::vector<int>::iterator bound;

            if (k <= pend.size())
            {
                value = pend[k - 1];
                bound = std::lower_bound(chain.begin(), chain.end(), sortedBigs[k - 1]);
            }
            else
            {
                value = leftover;
                bound = chain.end();
            }

            std::vector<int>::iterator pos = std::lower_bound(chain.begin(), bound, value);
            chain.insert(pos, value);
        }

        done = limit;
        std::vector<int>::size_type nextJ = currJ + 2 * prevJ;
        prevJ = currJ;
        currJ = nextJ;
    }

    v = chain;
}

void PmergeMe::sortDeque(std::deque<int> &d)
{
    if (d.size() < 2)
        return;

    std::deque<int> bigs;
    std::deque<int> smalls;

    for (std::deque<int>::size_type i = 0; i + 1 < d.size(); i += 2)
    {
        if (d[i] > d[i + 1])
        {
            bigs.push_back(d[i]);
            smalls.push_back(d[i + 1]);
        }
        else
        {
            bigs.push_back(d[i + 1]);
            smalls.push_back(d[i]);
        }
    }

    bool hasLeftover = (d.size() % 2 == 1);
    int leftover = 0;
    if (hasLeftover)
        leftover = d.back();

    std::deque<int> sortedBigs = bigs;
    sortDeque(sortedBigs);

    std::deque<int> pend;
    std::deque<bool> used(bigs.size(), false);

    for (std::deque<int>::size_type k = 0; k < sortedBigs.size(); k++)
    {
        for (std::deque<int>::size_type j = 0; j < bigs.size(); j++)
        {
            if (!used[j] && bigs[j] == sortedBigs[k])
            {
                used[j] = true;
                pend.push_back(smalls[j]);
                break;
            }
        }
    }

    std::deque<int> chain;
    chain.push_back(pend[0]);
    chain.insert(chain.end(), sortedBigs.begin(), sortedBigs.end());

    std::deque<int>::size_type total = pend.size();
    if (hasLeftover)
        total++;

    std::deque<int>::size_type done = 1;
    std::deque<int>::size_type prevJ = 1;
    std::deque<int>::size_type currJ = 3;

    while (done < total)
    {
        std::deque<int>::size_type limit = std::min(currJ, total);

        for (std::deque<int>::size_type k = limit; k > done; k--)
        {
            int value;
            std::deque<int>::iterator bound;

            if (k <= pend.size())
            {
                value = pend[k - 1];
                bound = std::lower_bound(chain.begin(), chain.end(), sortedBigs[k - 1]);
            }
            else
            {
                value = leftover;
                bound = chain.end();
            }

            std::deque<int>::iterator pos = std::lower_bound(chain.begin(), bound, value);
            chain.insert(pos, value);
        }

        done = limit;
        std::deque<int>::size_type nextJ = currJ + 2 * prevJ;
        prevJ = currJ;
        currJ = nextJ;
    }

    d = chain;
}

void PmergeMe::run(int argc, char **argv)
{
    if (argc < 2)
        throw std::runtime_error("Error");

    for (int i = 1; i < argc; i++)
    {
        if (!isValidNumber(argv[i]))
            throw std::runtime_error("Error");
    }

    std::cout << "Before:";
    for (int i = 1; i < argc; i++)
        std::cout << " " << argv[i];
    std::cout << std::endl;

    std::clock_t startVec = std::clock();
    for (int i = 1; i < argc; i++)
        _vec.push_back(toInt(argv[i]));
    sortVector(_vec);
    std::clock_t endVec = std::clock();

    std::clock_t startDeq = std::clock();
    for (int i = 1; i < argc; i++)
        _deq.push_back(toInt(argv[i]));
    sortDeque(_deq);
    std::clock_t endDeq = std::clock();

    std::cout << "After: ";
    for (std::vector<int>::size_type i = 0; i < _vec.size(); i++)
        std::cout << " " << _vec[i];
    std::cout << std::endl;

    double timeVec = static_cast<double>(endVec - startVec) * 1000000.0 / CLOCKS_PER_SEC;
    double timeDeq = static_cast<double>(endDeq - startDeq) * 1000000.0 / CLOCKS_PER_SEC;

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Time to process a range of " << _vec.size()
              << " elements with std::vector : " << timeVec << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size()
              << " elements with std::deque  : " << timeDeq << " us" << std::endl;
}