/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:08:26 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/20 16:31:04 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	philo_taken_fork(t_data *data, t_philo *philo, int dead)
{
	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (philo->p_prev->fork == true && philo->fork == true && dead == 1)
	{
		pthread_mutex_lock(&philo->p_prev->mutex_fork);
		philo->p_prev->fork = false;
		pthread_mutex_unlock(&philo->p_prev->mutex_fork);
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d has taken a fork\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		pthread_mutex_lock(&philo->mutex_fork);
		philo->fork = false;
		pthread_mutex_unlock(&philo->mutex_fork);
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d has taken a fork\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		pthread_mutex_lock(&data->mutex_var);
		philo->have_fork = true;
		pthread_mutex_unlock(&data->mutex_var);
	}
	return ;
}

void	philo_eating(t_data *data, t_philo *philo, int dead)
{
	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d is eating\n", philo->philo_nb);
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
		philo->have_fork = false;
		pthread_mutex_unlock(&data->mutex_var);
	}
}

void	philo_sleeping(t_data *data, t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d is sleeping\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		usleep(data->time_to_sleep * 1000);
	}
}

void	philo_thinking(t_data *data, t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_write);
		display_time(data);
		printf("%d is thinking\n", philo->philo_nb);
		pthread_mutex_unlock(&data->mutex_write);
		usleep(10 * 1000);
	}
}

void	philo_died(t_data *data, t_philo *philo)
{
	int	dead;
	int	nb_philo_eat_finish;

	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (dead == 1)
	{
		pthread_mutex_lock(&data->mutex_var);
		nb_philo_eat_finish = data->nb_philo_eat_finish;
		pthread_mutex_unlock(&data->mutex_var);
		if (nb_philo_eat_finish != data->n_global_philo)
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
}
