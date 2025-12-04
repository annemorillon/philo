/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:08:26 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/04 15:15:00 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	philo_taken_fork(t_data *data, t_philo *philo)
{
	if (data->n_global_philo == 1)
	{
		philo_solo(data, philo);
		return ;
	}
	lock_two_forks(philo);
	pthread_mutex_lock(&data->mutex_write);
	if (!check_dead(data))
	{
		pthread_mutex_unlock(&data->mutex_write);
		return ;
	}
	display_time(data);
	printf("%d has taken a fork\n", philo->philo_nb);
	display_time(data);
	printf("%d has taken a fork\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
}

void	philo_eating(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_write);
	if (!check_dead(data))
	{
		unlock_two_forks(philo);
		pthread_mutex_unlock(&data->mutex_write);
		return ;
	}
	display_time(data);
	printf("%d is eating\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
	pthread_mutex_lock(&data->mutex_meal);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&data->mutex_meal);
	get_time_action(philo, data->time_to_eat);
	unlock_two_forks(philo);
	if (!check_dead(data))
		return ;
	pthread_mutex_lock(&data->mutex_var);
	philo->nb_meal++;
	pthread_mutex_unlock(&data->mutex_var);
}

void	philo_sleeping(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_write);
	if (!check_dead(data))
	{
		pthread_mutex_unlock(&data->mutex_write);
		return ;
	}
	display_time(data);
	printf("%d is sleeping\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
	get_time_action(philo, data->time_to_sleep);
}

void	philo_thinking(t_data *data, t_philo *philo)
{
	long long	time;

	pthread_mutex_lock(&data->mutex_write);
	if (!check_dead(data))
	{
		pthread_mutex_unlock(&data->mutex_write);
		return ;
	}
	display_time(data);
	printf("%d is thinking\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
	if (data->n_global_philo % 2 != 0)
	{
		time = data->time_to_eat * 2 - data->time_to_sleep - 1;
		if (time >= 1)
			get_time_action(philo, time);
	}
	else
	{
		time = data->time_to_eat - data->time_to_sleep - 1;
		if (time >= 1)
			get_time_action(philo, time);
	}
}

void	philo_died(t_data *data, t_philo *philo)
{
	int	nb_philo_eat_finish;

	pthread_mutex_lock(&data->mutex_var);
	nb_philo_eat_finish = data->nb_philo_eat_finish;
	pthread_mutex_unlock(&data->mutex_var);
	if (nb_philo_eat_finish != data->n_global_philo && check_dead(data))
	{
		pthread_mutex_lock(&data->mutex_dead);
		data->dead = 0;
		pthread_mutex_unlock(&data->mutex_dead);
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d died\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
	}
}
