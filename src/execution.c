/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:08:26 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/08 15:27:06 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	philo_taken_fork(t_data *data, t_philo *philo)
{
	if (philo->p_prev->fork == true && philo->fork == true)
	{
		pthread_mutex_lock(&philo->p_prev->mutex_l_fork);
		philo->p_prev->fork = false;
		pthread_mutex_unlock(&philo->p_prev->mutex_l_fork);
		pthread_mutex_lock(&philo->mutex_r_fork);
		philo->fork = false;
		pthread_mutex_unlock(&philo->mutex_r_fork);
	
		pthread_mutex_lock(&data->mutex_var);
		data->nb_fork = data->nb_fork - 2;
		philo->have_fork = true;
		pthread_mutex_unlock(&data->mutex_var);

		pthread_mutex_lock(&data->mutex_write);
		display_time(data, philo, 0);
		printf("%d has taken a fork\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
	}
	return ;
}

void	philo_eating(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_write);
	display_time(data, philo, 1);
	printf("%d is eating\n", philo->philo_nb);
	// printf("last meal av : %d\n", philo->last_meal);
	philo->last_meal = get_time();
	// printf("last meal ap : %d\n\n", philo->last_meal);
	pthread_mutex_unlock(&data->mutex_write);

	usleep(data->time_to_eat);
	
	pthread_mutex_lock(&data->mutex_var);
	philo->nb_meal++;
	data->nb_fork = data->nb_fork + 2;
	philo->have_fork = false;
	pthread_mutex_unlock(&data->mutex_var);
	
	if (philo->p_prev->fork == false && philo->fork == false)
	{
		pthread_mutex_lock(&philo->p_prev->mutex_l_fork);
		philo->p_prev->fork = true;
		pthread_mutex_unlock(&philo->p_prev->mutex_l_fork);
		pthread_mutex_lock(&philo->mutex_r_fork);
		philo->fork = true;
		pthread_mutex_unlock(&philo->mutex_r_fork);
	}
}

void	philo_sleeping(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_write);
	display_time(data, philo, 0);
	printf("%d is sleeping\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
	
	usleep(data->time_to_sleep);
}

void	philo_thinking(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_write);
	display_time(data, philo, 0);
	printf("%d is thinking\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
}

void	philo_died(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	display_time(data, philo, 0);
	printf("%d died\n", philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_dead);
}
