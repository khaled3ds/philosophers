/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mananger_routine.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 04:33:49 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:25:07 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	print_sim(t_data *data, int i)
{
	pthread_mutex_lock(&data->print_mutex);
	printf("%lld %d died\n", time_in_ms() - data->start_time,
		data->philos[i].id);
	pthread_mutex_unlock(&data->print_mutex);
}

static int	simulation_loop(t_data *data, int *counter)
{
	int	i;

	i = -1;
	while (++i < data->num_philos)
	{
		pthread_mutex_lock(&data->death_mutex);
		if (data->philos[i].meals_eaten >= data->meals_required
			&& data->meals_required != -1)
			(*counter)++;
		if (data->time_to_die < time_in_ms() - data->philos[i].last_meal_time)
		{
			if (data->simulation_over)
			{
				pthread_mutex_unlock(&data->death_mutex);
				return (1);
			}
			data->simulation_over = 1;
			pthread_mutex_unlock(&data->death_mutex);
			print_sim(data, i);
			return (1);
		}
		pthread_mutex_unlock(&data->death_mutex);
	}
	return (0);
}

int	simulation_over(t_data *data)
{
	int	counter;

	counter = 0;
	pthread_mutex_lock(&data->death_mutex);
	if (data->simulation_over)
	{
		pthread_mutex_unlock(&data->death_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->death_mutex);
	if (simulation_loop(data, &counter))
		return (1);
	if (counter == data->num_philos)
	{
		pthread_mutex_lock(&data->death_mutex);
		data->simulation_over = 1;
		pthread_mutex_unlock(&data->death_mutex);
		return (1);
	}
	return (0);
}

void	*mananger_fun(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (1)
	{
		if (simulation_over(data))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
