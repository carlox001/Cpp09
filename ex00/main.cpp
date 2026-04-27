/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 10:58:01 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/09 13:32:37 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int	main(int ac, char **av)
{
	if (checkArguments(ac, av) == 1)
		return (0);
	std::map<std::string, float> data = saveData();
	if (inputCheck(data, av[1]) == 1)
		return (1);
	return (0);
}