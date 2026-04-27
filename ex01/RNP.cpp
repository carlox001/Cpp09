/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RNP.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:58:57 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/10 14:51:28 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RNP.hpp"

int	checkArgs(int ac, char *line)
{
	if (ac != 2)
		return (1);
	int	i = 0;
	while (line[i] != '\0')
	{
		if (line[i] != '+' && line[i] != '-' &&\
			line[i] != '*' && line[i] != '/' &&\
			line[i] != ' ' && (line[i] < '0' || line[i] > '9'))
			return (1);
		if ((line[i] == '+' || line[i] == '-' ||\
			line[i] == '*' || line[i] == '/' ||\
			(line[i] >= '0' && line[i] <= '9')) &&\
			(line[i + 1] != ' ' && line[i + 1] != '\0'))
				return (1);
		i++;
	}
	return (0);
}

int	operation(float first, float second, char op, float& res)
{
	if (op == '+')
		res = first + second;
	else if (op == '-')
		res = first - second;
	else if (op == '*')
		res = first * second;
	else if (op == '/')
	{
		if (second == 0)
		{
			std::cout << "Error: invalid operation" << std::endl;
			return (1);
		}
		else
			res = first / second;
	}
	return (0);
}

int	getElement(std::stack<float>& stack, float& num)
{
	if (stack.empty())
	{
		std::cerr << "Error: invalid use of notation" << std::endl;
		return (1);
	}
	num = stack.top();
	stack.pop();
	return (0);
}

int	reversePolishNotation(char *line, float& res)
{
	std::stack<float>	stack;
	int					i = 0;

	while (line[i])
	{
		if (line[i] >= '0' && line[i] <= '9')
			stack.push(atof(line + i));
		if (line[i] == '+' || line[i] == '-' ||\
			line[i] == '*' || line[i] == '/')
		{
			float	second = 0;
			if (getElement(stack, second) == 1)
				return (1);
			float	first = 0;
			if (getElement(stack, first) == 1)
				return (1);
			if (operation(first, second, line[i], res) == 1)
				return (1);
			stack.push(res);
		}
		i++;
	}
	return (0);
}