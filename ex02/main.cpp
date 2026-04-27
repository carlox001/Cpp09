/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 14:52:52 by cazerini          #+#    #+#             */
/*   Updated: 2025/10/04 18:28:53 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"



int	main(int ac, char **av)
{
	if (checkArgs(ac, av[1]) == 1)
		return (1);
	
	std::vector<int>	v;
	initContainer(v, av[1]);
	if (checkDouble(v) == 1)
		return (1);

	std::cout << "Before v: ";
	printContainer(v);
	std::cout << std::endl;

	struct timeval	startV;
	gettimeofday(&startV, NULL);
	mergeInsertSort(v);
	struct timeval	endV;;
	gettimeofday(&endV, NULL);
	double timeV = static_cast<double>((endV.tv_sec - startV.tv_sec) * 1000000LL + (endV.tv_usec - startV.tv_usec)) / 1000000.0;

	std::cout << "After v:  ";
	printContainer(v);
	std::cout << std::endl;


	std::deque<int>		d;
	initContainer(d, av[1]);

	struct timeval	startD;
	gettimeofday(&startD, NULL);
	mergeInsertSort(d);
	struct timeval	endD;;
	gettimeofday(&endD, NULL);
	double timeD = static_cast<double>((endD.tv_sec - startD.tv_sec) * 1000000LL + (endD.tv_usec - startD.tv_usec)) / 1000000.0;
	
	std::cout << "Time to process a range of " << std::fixed << std::setprecision(10) << v.size()
	<< " elements with std::vector : " << timeV << " us" << std::endl;
	std::cout << "Time to process a range of " << std::fixed << std::setprecision(10) << d.size() 
	<< " elements with std::deque  : " << timeD << " us" << std::endl;

	return (0);
}
