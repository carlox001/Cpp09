/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cazerini <cazerini@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 11:00:25 by cazerini          #+#    #+#             */
/*   Updated: 2025/09/09 12:48:59 by cazerini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
 # define BITCOINEXCHANGE_HPP
 # include <iostream>
 # include <unistd.h>
 # include <bits/stdc++.h>

int								checkFile(std::string data);
int								checkArguments(int ac, char **av);
std::map<std::string, float>	saveData( void );
int								checkDay(std::string year, std::string month, std::string day);
int								checkFirstInfo(std::string date);
int								checkSecondInfo(std::string value);
float							searchExchangeRate(std::string date, std::map<std::string, float> data);
int								inputCheck(std::map<std::string, float>& data, char *file);

#endif