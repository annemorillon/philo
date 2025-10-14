/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:08:26 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/14 11:17:56 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	philo_taken_fork(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	int dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (philo->p_prev->fork == true && philo->fork == true && dead == 1)
	{
		pthread_mutex_lock(&philo->p_prev->mutex_fork);
		philo->p_prev->fork = false;
		pthread_mutex_unlock(&philo->p_prev->mutex_fork);
		pthread_mutex_lock(&philo->mutex_fork);
		philo->fork = false;
		pthread_mutex_unlock(&philo->mutex_fork);
		pthread_mutex_lock(&data->mutex_var);
		data->nb_fork = data->nb_fork - 2;
		philo->have_fork = true;
		pthread_mutex_unlock(&data->mutex_var);
		pthread_mutex_lock(&data->mutex_write);
		display_time(data, philo, 0);
		printf(GREEN "%d has taken a fork\n" RESET, philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
	}
	return ;
}

void	philo_eating(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	int dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data, philo, 1);
		printf(YELLOW "%d is eating\n" RESET, philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		pthread_mutex_lock(&data->mutex_var);
		philo->last_meal = get_time();
		pthread_mutex_unlock(&data->mutex_var);
		usleep(data->time_to_eat * 1000);
		pthread_mutex_lock(&philo->p_prev->mutex_fork);
		philo->p_prev->fork = true;
		pthread_mutex_unlock(&philo->p_prev->mutex_fork);
		pthread_mutex_lock(&philo->mutex_fork);
		philo->fork = true;
		pthread_mutex_unlock(&philo->mutex_fork);
		pthread_mutex_lock(&data->mutex_var);
		philo->nb_meal++;
		data->nb_fork = data->nb_fork + 2;
		philo->have_fork = false;
		pthread_mutex_unlock(&data->mutex_var);
	}
}

void	philo_sleeping(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	int dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data, philo, 0);
		printf(BLUE "%d is sleeping\n" RESET, philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		usleep(data->time_to_sleep * 1000);
	}
}

void	philo_thinking(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	int dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data, philo, 0);
		printf(MAGENTA "%d is thinking\n" RESET, philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		usleep(1 * 1000);
	}
}

void	philo_died(t_data *data, t_philo *philo)
{
	pthread_mutex_lock(&data->mutex_dead);
	data->dead = 0;
	pthread_mutex_unlock(&data->mutex_dead);
	pthread_mutex_lock(&data->mutex_write);
	display_time(data, philo, 0);
	printf(RED "%d died\n" RESET, philo->philo_nb);
	pthread_mutex_unlock(&data->mutex_write);
}
