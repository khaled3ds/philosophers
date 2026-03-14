/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 05:20:52 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:21:01 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	isvalid(int argc, char **argv)
{
	int	i;

	i = 1;
	if (argc != 5 && argc != 6)
		return (0);
	while (argv[i])
	{
		if (!validnum(argv[i]))
			return (0);
		i++;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (!isvalid(argc, argv))
		return (write(2, "Error\n", 6));
	if (init_data(&data, argc, argv) == -1)
	{
		if (data.philos)
			free(data.philos);
		if (data.forks)
			free(data.forks);
		return (write(2, "Error\n", 6));
	}
	launch(&data);
	free_data(&data);
	return (0);
}
