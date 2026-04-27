/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 14:53:40 by cazerini          #+#    #+#             */
/*   Updated: 2025/10/04 17:41:16 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
 # define PMERGEME_HPP
 # include <iostream>
 # include <vector>
 # include <deque>
 # include <cstdlib>
 # include <algorithm>
 # include <cmath>
 # include <unistd.h>
 # include <sys/time.h>
 # include <iomanip>

int			checkArgs(int ac, char *av);

template <typename T>
void	printContainer(T c)
{
	for (size_t j = 0; j < c.size(); j++)
		std::cout << c[j] << " ";
	std::cout << std::endl;
}

template <typename T>
int	checkDouble(T& c)
{
	int	i = 0;
	while (i < static_cast<int>(c.size()))
	{
		int	k = 0;
		while (k < static_cast<int>(c.size()))
		{
			if (c[i] == c[k] && i != k)
			{
				std::cerr << "Error: double number." << std::endl;
				return (1);
			}
			k++;
		}
		i++;
	}
	return (0);
}

template <typename T>
void	initContainer(T& c, char *av)
{
	int	i = 0;
	while (av[i] != '\0')
	{
		if (std::isdigit(av[i]) != 0)
		{
			std::string	num;
			while (av[i] != ' ' && av[i] != '\0')
			{
				num += av[i];
				i++;
			}
			c.push_back(atoi(num.c_str()));
		}
		i++;
	}
}

template <typename T>
void	sortPairs(T& max, T& min)
{
	size_t i = 0;
	while ((i + 1) < max.size())
	{
		if (max[i] < max[i + 1])
		{
			min.push_back(max[i]);
			max.erase(max.begin() + i);
		}
		else
		{
			min.push_back(max[i + 1]);
			max.erase(max.begin() + i + 1);
		}
		i++;
	}
	if (i < max.size())
	{
		min.push_back(max[i]);
		max.erase(max.begin() + i);
	}
	
	// std::cout << "min -->";
	// printContainer(min);
	// std::cout << "max -->";
	// printContainer(max);
}

template <typename T>
void	jacobshtalSearch(T& jacSeq, T& c)
{
	int	n1 = 1;
	int	n2 = 1;
	jacSeq.push_back(0);
	jacSeq.push_back(n2);

	while (1)
	{
		size_t	next = n2 + 2 * n1;
		if (next > c.size())
			break ;
		n1 = n2;
		n2 = next;
		jacSeq.push_back(next);
	}
}

template <typename T>
void	insertNumbers(T& max, T& min)
{
	T	jacSeq;
	jacobshtalSearch(jacSeq, min);

	int	k = 1;
	for (int i = 0; i < static_cast<int>(min.size()); i++)
	{
		if (i + 1 == jacSeq[k])
		{
			int	diff = jacSeq[k] - jacSeq[k - 1];
			for (int j = 0; j < diff; j++)
			{
				int	idx = i - j;
				typename T::iterator low = lower_bound(max.begin(), max.end(), min[idx]);
				max.insert(low , min[idx]);
			}
			k++;
		}
		if (k + 1 > static_cast<int>(jacSeq.size()) && i + 1 < static_cast<int>(min.size()))
		{
			typename T::iterator low = lower_bound(max.begin(), max.end(), min[i + 1]);
			max.insert(low, min[i + 1]);
		}
	}
	// std::cout << "after insert: ";
	// printContainer(max);
}

template <typename T>
void	mergeInsertSort(T& max)
{
	if (max.size() == 1)
		return ;

	T	min;
	sortPairs(max, min);
	if (static_cast<double>(max.size()) / 2 >= 1.5)
		mergeInsertSort(max);
	insertNumbers(max, min);
}
 
#endif