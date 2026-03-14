/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42amman.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 23:00:38 by kadas             #+#    #+#             */
/*   Updated: 2026/02/28 23:00:38 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	destroy_init_mutex(t_data *data, int i)
{
	while (--i >= 0)
	{
		pthread_mutex_destroy(&data->forks[i].mutex);
	}
	return (-1);
}

void	free_data(t_data *data)
{
	destroy_init_mutex(data, data->num_philos);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->death_mutex);
	if (data->philos)
		free(data->philos);
	if (data->forks)
		free(data->forks);
}
