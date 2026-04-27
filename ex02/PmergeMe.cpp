/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 14:54:54 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/22 15:38:44 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int	checkArgs(int ac, char *av)
{
	if (ac != 2)
	{
		std::cerr << "Error: invalid number of arguments" << std::endl;
		return (1);
	}
	int	i = 0;
	while (av[i] != '\0')
	{
		if (std::isdigit(av[i]) == 0 && av[i] != ' ')
		{
			std::cerr << "Error: invalid input" << std::endl;
			return (1);
		}
		i++;
	}
	return (0);
}
