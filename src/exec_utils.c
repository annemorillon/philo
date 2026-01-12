/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:10:22 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/12 15:55:39 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	lock_two_forks(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (!check_dead(philo->data))
		return ;
	if (philo->philo_nb != philo->data->n_global_philo)
	{
		pthread_mutex_lock(&philo->mutex_fork);
		pthread_mutex_lock(&philo->p_prev->mutex_fork);
	}
	else
	{
		pthread_mutex_lock(&philo->p_prev->mutex_fork);
		pthread_mutex_lock(&philo->mutex_fork);
	}
}

void	unlock_two_forks(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (philo->philo_nb != philo->data->n_global_philo)
	{
		pthread_mutex_unlock(&philo->p_prev->mutex_fork);
		pthread_mutex_unlock(&philo->mutex_fork);
	}
	else
	{
		pthread_mutex_unlock(&philo->mutex_fork);
		pthread_mutex_unlock(&philo->p_prev->mutex_fork);
	}
}

void	philo_solo(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&philo->mutex_fork);
	pthread_mutex_unlock(&philo->mutex_fork);
	pthread_mutex_lock(&data->mutex_write);
	display_time(data);
	printf("%d has taken a fork\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
	while (check_dead(data))
		usleep(100);
	return ;
}

void	get_time_action(t_philo *philo, long long time)
{
	long long	time_final;

	time_final = get_time() + time;
	while (get_time() < time_final)
	{
		if (!check_dead(philo->data))
			return ;
		usleep(1000);
	}
}

int	check_dead(t_data *data)
{
	int	dead;

	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	return (dead);
}
