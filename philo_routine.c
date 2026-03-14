/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 03:13:15 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:23:13 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	sleep_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	if (philo->data->simulation_over)
	{
		pthread_mutex_unlock(&philo->data->death_mutex);
		return ;
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%lld %d is sleeping\n",
		time_in_ms() - philo->data->start_time,
		philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	my_sleeper(philo->data->time_to_sleep, philo->data);
}

static void	think(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_mutex);
	if (philo->data->simulation_over)
	{
		pthread_mutex_unlock(&philo->data->death_mutex);
		return ;
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%lld %d is thinking\n",
		time_in_ms() - philo->data->start_time,
		philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	if (philo->data->num_philos % 2 != 0)
		my_sleeper((philo->data->time_to_die - (philo->data->time_to_eat
					+ philo->data->time_to_sleep)) / 2, philo->data);
}

static void	*one_philo_case(t_philo *philo)
{
	pthread_mutex_lock(&philo->left_fork->mutex);
	printf("%lld %d has taken a fork\n", time_in_ms() - philo->data->start_time,
		philo->id);
	my_sleeper(philo->data->time_to_die, philo->data);
	pthread_mutex_unlock(&philo->left_fork->mutex);
	return (NULL);
}

void	*philo_fun(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_philos == 1)
		return (one_philo_case(philo));
	if (philo->id % 2 == 0)
		my_sleeper(philo->data->time_to_eat / 2, philo->data);
	while (!is_simulation_finished(philo->data))
	{
		pthread_mutex_lock(&philo->data->death_mutex);
		if (philo->data->meals_required != -1
			&& philo->meals_eaten >= philo->data->meals_required)
		{
			pthread_mutex_unlock(&philo->data->death_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->data->death_mutex);
		eat(philo);
		sleep_philo(philo);
		think(philo);
	}
	return (NULL);
}
