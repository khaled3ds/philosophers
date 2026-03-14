/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 04:06:37 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:23:26 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	time_in_ms(void)
{
	struct timeval	tv;
	long long		current_time;

	gettimeofday(&tv, NULL);
	current_time = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (current_time);
}

void	my_sleeper(long long timer, t_data *data)
{
	long long	start;

	start = time_in_ms();
	while (time_in_ms() - start < timer)
	{
		if (is_simulation_finished(data))
			return ;
		usleep(100);
	}
}

int	is_simulation_finished(t_data *data)
{
	int	res;

	pthread_mutex_lock(&data->death_mutex);
	res = data->simulation_over;
	pthread_mutex_unlock(&data->death_mutex);
	return (res);
}
