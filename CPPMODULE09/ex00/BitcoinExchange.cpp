/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alejaro2 <alejaro2@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/04 19:38:41 by alejaro2          #+#    #+#             */
/*   Updated: 2026/10/10 12:10:39 by alejaro2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
    _database = other._database;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        _database = other._database;
    return *this;
}

void BitcoinExchange::loadDatabase(const std::string &file)
{
    std::ifstream filename(file.c_str());

    if (!filename.is_open())
        throw std::runtime_error("Error: could not open database file");

    std::string line;
    
    while (std::getline(filename, line))
    {
        std::istringstream stream(line);
        
        std::string date;
        double value;
        
        std::getline(stream, date, ',');
        
        if (!(stream >> value))
            continue;

        _database[date] = value;
    }
}
bool BitcoinExchange::isValidDate(const std::string &date)
{
    if (date.length() != 10)
        return false;

    if (date[4] != '-' || date[7] != '-')
        return false;

    for (std::string::size_type i = 0; i < date.length(); i++)
    {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(date[i]))
            return false;
    }

    std::istringstream dateStream(date);
    int year;
    int month;
    int day;
    char separator;

    dateStream >> year;
    dateStream >> separator;
    dateStream >> month;
    dateStream >> separator;
    dateStream >> day;

    if (month < 1 || month > 12)
        return false;

    int max_day = 31;

    if (month == 4 || month == 6 || month == 9 || month == 11)
        max_day = 30;
    else if (month == 2)
    {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
            max_day = 29;
        else
            max_day = 28;
    }

    if (day < 1 || day > max_day)
        return false;

    return true;
}

void BitcoinExchange::processInput(const std::string &file)
{
    std::ifstream input(file.c_str());

    if (!input.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    bool firstLine = true;

    while (std::getline(input, line))
    {
        if (firstLine)
        {
            firstLine = false;
            if (line == "date | value")
                continue;
        }

        std::string::size_type pos = line.find(" | ");

        if (pos == std::string::npos)
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date = line.substr(0, pos);
        std::string valueStr = line.substr(pos + 3);

        std::istringstream stream(valueStr);
        double value;
        char extra;

        if (!(stream >> value))
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (stream >> extra)
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        if (!isValidDate(date))
        {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        if (value < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }

        std::map<std::string, double>::iterator it = _database.lower_bound(date);

        if (it == _database.end() || it->first != date)
        {
            if (it == _database.begin())
            {
                std::cerr << "Error: no data for date => " << date << std::endl;
                continue;
            }
            --it;
        }

        std::cout << date << " => " << value << " = " << value * it->second << std::endl;
    }
    if (firstLine)
        std::cerr << "Error: empty file." << std::endl;
}
