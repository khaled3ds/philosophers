/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kadas <kadas@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 01:43:11 by kadas             #+#    #+#             */
/*   Updated: 2026/03/02 16:21:22 by kadas            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_fork
{
	pthread_mutex_t	mutex;
}					t_fork;

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	long long		last_meal_time;
	int				meals_eaten;
	t_fork			*left_fork;
	t_fork			*right_fork;
	struct s_data	*data;
}					t_philo;

typedef struct s_data
{
	pthread_t		monitor;
	int				num_philos;
	long long		time_to_die;
	long long		time_to_eat;
	long long		start_time;
	long long		time_to_sleep;
	int				meals_required;
	int				simulation_over;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	death_mutex;
	t_fork			*forks;
	t_philo			*philos;
}					t_data;
int					validnum(char *s);
long long			ft_atol(const char *nptr);
int					init_data(t_data *data, int argc, char **argv);
int					destroy_init_mutex(t_data *data, int i);
void				*philo_fun(void *arg);
void				free_data(t_data *data);
long long			time_in_ms(void);
int					simulation_over(t_data *data);
void				*mananger_fun(void *arg);
int					launch(t_data *data);
void				my_sleeper(long long timer, t_data *data);
int					is_simulation_finished(t_data *data);
void				eat(t_philo *philo);
#endif