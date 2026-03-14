/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 03:33:05 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:20:15 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	eat_helper1(t_philo *philo, t_fork **first, t_fork **second)
{
	if (philo->left_fork < philo->right_fork)
	{
		*first = philo->left_fork;
		*second = philo->right_fork;
	}
	else
	{
		*first = philo->right_fork;
		*second = philo->left_fork;
	}
}

static void	eat_helper2(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->print_mutex);
	if (!is_simulation_finished(philo->data))
		printf("%lld %d is eating\n",
			time_in_ms() - philo->data->start_time,
			philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->last_meal_time = time_in_ms();
	pthread_mutex_unlock(&philo->data->death_mutex);
	my_sleeper(philo->data->time_to_eat, philo->data);
	pthread_mutex_lock(&philo->data->death_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->death_mutex);
}

void	eat(t_philo *philo)
{
	t_fork	*first;
	t_fork	*second;

	if (is_simulation_finished(philo->data))
		return ;
	eat_helper1(philo, &first, &second);
	pthread_mutex_lock(&first->mutex);
	pthread_mutex_lock(&philo->data->print_mutex);
	if (!is_simulation_finished(philo->data))
		printf("%lld %d has taken a fork\n", time_in_ms()
			- philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	pthread_mutex_lock(&second->mutex);
	pthread_mutex_lock(&philo->data->print_mutex);
	if (!is_simulation_finished(philo->data))
		printf("%lld %d has taken a fork\n", time_in_ms()
			- philo->data->start_time, philo->id);
	pthread_mutex_unlock(&philo->data->print_mutex);
	eat_helper2(philo);
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
}
