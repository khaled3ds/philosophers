/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 05:04:58 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:23:39 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	numofdigits(char *s)
{
	int	i;
	int	counter;

	if (!s)
		return (0);
	i = 0;
	counter = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	while (s[i] == '0')
		i++;
	while (s[i])
	{
		i++;
		counter++;
	}
	if (counter > 10)
		return (0);
	return (1);
}

static int	isnum(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long long	ft_atol(const char *nptr)
{
	long long	sum;
	int			i;
	int			flag;

	flag = 1;
	i = 0;
	sum = 0;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			flag *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		sum = sum * 10 + (nptr[i] - '0');
		i++;
	}
	return (flag * sum);
}

int	validnum(char *s)
{
	long long	n;

	if (!s)
		return (0);
	n = ft_atol(s);
	if (isnum(s) && ((n >= 1) && (n <= 2147483647)) && numofdigits(s))
		return (1);
	return (0);
}
