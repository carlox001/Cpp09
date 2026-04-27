/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RNP.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 10:59:14 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/10 14:51:43 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RNP_HPP
 # define RNP_HPP
 # include <iostream>
 # include <stack>
 # include <cstdlib>

int	checkArgs(int ac, char *line);
int	operation(float first, float second, char op, float& res);
int	getElement(std::stack<float>& stack, float& num);
int	reversePolishNotation(char *line, float& res);
 
#endif
