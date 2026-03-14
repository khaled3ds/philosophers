/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 22:10:55 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:20:30 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_mutex(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i].mutex, NULL) != 0)
			return (destroy_init_mutex(data, i));
		i++;
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (destroy_init_mutex(data, i));
	if (pthread_mutex_init(&data->death_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_mutex);
		return (destroy_init_mutex(data, i));
	}
	return (0);
}

static void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].left_fork = &data->forks[i];
		if (i != data->num_philos - 1)
			data->philos[i].right_fork = &data->forks[i + 1];
		else
			data->philos[i].right_fork = &data->forks[0];
		data->philos[i].data = data;
		data->philos[i].meals_eaten = 0;
		i++;
	}
}

int	init_data(t_data *data, int argc, char **argv)
{
	data->num_philos = ft_atol(argv[1]);
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_eat = ft_atol(argv[3]);
	data->time_to_sleep = ft_atol(argv[4]);
	if (argc == 6)
		data->meals_required = ft_atol(argv[5]);
	else
		data->meals_required = -1;
	data->simulation_over = 0;
	data->forks = malloc(sizeof(t_fork) * data->num_philos);
	if (!data->forks)
		return (-1);
	data->philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!data->philos)
		return (-1);
	if (init_mutex(data) == -1)
		return (-1);
	init_philos(data);
	return (0);
}
