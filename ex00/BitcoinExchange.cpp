/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 10:59:50 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/09 12:48:20 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int	checkFile(std::string data)
{
	if (access(data.c_str(), R_OK) == -1)
	{
		std::cerr << "Error: could not open file" << std::endl;
		return (1);
	}
	return (0);
}

int	checkArguments(int ac, char **av)
{
	if (ac < 2)
	{
		std::cerr << "Error: could not open file" << std::endl;
		return (1);
	}
	else if (ac > 2)
	{
		std::cerr << "Error: wrong number of arguments [Only input file required]" << std::endl;
		return (1);
	}
	if (checkFile("data.csv") == 1)
		return (1);
	if (checkFile(av[1]) == 1)
		return (1);
	return (0);
}

std::map<std::string, float>	saveData( void )
{
	std::map<std::string, float>	m;
	std::fstream					data; 
	char							buff[100];

	data.open("data.csv", std::fstream::in);
	data.getline(buff, 100);
	while(buff[0] != '\0')
	{
		data.getline(buff, 100);
		std::string	line = static_cast<std::string>(buff);
		std::string	date = line.substr(0, line.find(','));
		std::string	value = line.substr(line.find(',') + 1, line.length());
		float		exchangeRate = atof(value.c_str());
		m.insert(std::pair<std::string, float>(date, exchangeRate));
	}
	return (m);
}

int	checkDay(std::string year, std::string month, std::string day)
{
	if (atoi(month.c_str()) == 4 || atoi(month.c_str()) == 6 ||\
		atoi(month.c_str()) == 9 || atoi(month.c_str()) == 11)
	{
		if (atoi(day.c_str()) <= 0 || atoi(day.c_str()) > 30)
			return (1);
	}
	else if (((atoi(year.c_str()) % 4 == 0 && atoi(year.c_str()) % 100 != 0) ||\
		atoi(year.c_str()) % 400 == 0) && atoi(month.c_str()) == 2)
	{
		if (atoi(day.c_str()) <= 0 || atoi(day.c_str()) > 29)
			return (1);
	}
	else if (atoi(month.c_str()) == 2)
	{
		if (atoi(day.c_str()) <= 0 || atoi(day.c_str()) > 28)
			return (1);
	}
	else
	{
		if (atoi(day.c_str()) <= 0 || atoi(day.c_str()) > 31)
			return (1);
	}
	return (0);
}

int	checkFirstInfo(std::string date)
{
	if (date.length() != 10)
		return (1);
	std::string	year = date.substr(0, date.find('-'));
	for (int i = 0; year[i]; i++)
	{
		if (std::isdigit(year[i]) == 0)
			return (1);
	}
	if (atoi(year.c_str()) < 2009)
		return (1);
	std::string	month = date.substr(date.find('-') + 1, date.rfind('-') - date.find('-') - 1);
	for (int i = 0; month[i]; i++)
	{
		if (std::isdigit(month[i]) == 0)
			return (1);
	}
	if (atoi(month.c_str()) <= 0 || atoi(month.c_str()) > 12)
		return (1);
	std::string	day = date.substr(date.rfind('-') + 1, date.rfind('-') - date.find(' '));
	for (int i = 0; day[i]; i++)
	{
		if (std::isdigit(day[i]) == 0)
			return (1);
	}
	if (checkDay(year, month, day) == 1)
		return (1);
	return (0);
}

int	checkSecondInfo(std::string value)
{
	int	points = 0;
	int	plus = 0;
	int	minus = 0;

	for (size_t i = 0; value[i]; i++)
	{
		if (value[i] == '.')
			points++;
		if (value[i] == '+')
			plus++;
		if (value[i] == '-')
			minus++;
		if (((value[i] != '+' || (value[i] == '+' && i != 0)) &&\
			(value[i] != '-' || (value[i] == '-' && i != 0)) &&\
			(value[i] != '.' || (value[i] == '.' && (i == 0 || i == value.length() - 1))) &&\
			std::isdigit(value[i]) == 0) || points > 1 || plus > 1 || minus > 1)
		{
			std::cerr << "Error: bad input => " << value << std::endl;
			return (1);
		}
	}
	if (atof(value.c_str()) < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return (1);
	}
	if (atof(value.c_str()) > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return (1);
	}
	return (0);
}

float	searchExchangeRate(std::string date, std::map<std::string, float> data)
{
	std::map<std::string, float>::iterator	it = data.begin();
	float									saveValue;
	std::string								year = date.substr(0, date.find('-'));
	std::string								month = date.substr(date.find('-') + 1, date.rfind('-') - date.find('-') - 1);
	std::string								day = date.substr(date.rfind('-') + 1, date.rfind('-') - date.find(' '));

	while (it != data.end())
	{
		std::string	dataYear = it->first.substr(0, it->first.find('-'));
		std::string	dataMonth = it->first.substr(it->first.find('-') + 1, it->first.rfind('-') - it->first.find('-') - 1);
		std::string	dataDay = it->first.substr(it->first.rfind('-') + 1, it->first.rfind('-') - it->first.find(' '));
		if (atoi(dataYear.c_str()) < atoi(year.c_str()) ||\
			(atoi(dataYear.c_str()) == atoi(year.c_str()) && atoi(dataMonth.c_str()) < atoi(month.c_str())) ||\
			(atoi(dataYear.c_str()) == atoi(year.c_str()) && atoi(dataMonth.c_str()) == atoi(month.c_str()) && atoi(dataDay.c_str()) <= atoi(day.c_str())))
			saveValue = it->second;
		else
			break ;
		it++;
	}
	return (saveValue);
}

int	inputCheck(std::map<std::string, float>& data, char *file)
{
	std::map<std::string, float>	m;
	std::fstream					input; 
	char							buff[100];

	(void)data;
	input.open(file, std::fstream::in);
	input.getline(buff, 100);
	while(1)
	{
		input.getline(buff, 100);
		if (buff[0] == '\0')
			break ;
		std::string	line = static_cast<std::string>(buff);
		std::string	date = line.substr(0, line.find(' '));
		if (checkFirstInfo(date) == 1)
		{
			std::cerr << "Error: bad input => " << date << std::endl;
			continue ;
		}
		std::string	value = line.substr(line.rfind('|') + 2, line.length() - line.rfind('|') + 2);
		if (checkSecondInfo(value) == 1)
			continue ;
		float	exchangeRate = searchExchangeRate(date, data);
		std::cout << date << " => " << atof(value.c_str()) << " = " << exchangeRate * atof(value.c_str()) << std::endl;
	}
	return (0);
}