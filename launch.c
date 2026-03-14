/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 02:37:26 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:20:48 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_philos_last_meal_time(t_data *data, long long start_time)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].last_meal_time = start_time;
		i++;
	}
}

static int	init_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_create(&data->philos[i].thread, NULL, philo_fun,
				&data->philos[i]))
			return (1);
		i++;
	}
	if (pthread_create(&data->monitor, NULL, mananger_fun, data))
		return (1);
	i = 0;
	while (i < data->num_philos)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	pthread_join(data->monitor, NULL);
	return (0);
}

int	launch(t_data *data)
{
	data->start_time = time_in_ms();
	init_philos_last_meal_time(data, data->start_time);
	if (init_threads(data))
		return (1);
	return (0);
}
