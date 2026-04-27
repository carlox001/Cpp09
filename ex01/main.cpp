/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:58:07 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/10 14:51:51 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RNP.hpp"

int	main(int ac, char **av)
{
	if (checkArgs(ac, av[1]) == 1)
	{
		std::cerr << "Error: bad input" << std::endl;
		return (1);
	}
	float res = 0;
	if (reversePolishNotation(av[1], res) == 1)
		return (1);
	std::cout << res << std::endl;
	return (0);
}