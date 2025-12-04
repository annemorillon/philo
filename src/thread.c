/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 10:45:33 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/04 09:37:01 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	free_and_destroy(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_global_philo)
	{
		pthread_mutex_destroy(&data->philo[i]->mutex_fork);
		i++;
	}
	pthread_mutex_destroy(&data->mutex_write);
	pthread_mutex_destroy(&data->mutex_var);
	pthread_mutex_destroy(&data->mutex_dead);
	pthread_mutex_destroy(&data->mutex_meal);
	free_philo(data->philo, data);
}

int	create_thread(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < data->n_global_philo)
	{	
		philo = data->philo[i];
		if (pthread_create(&philo->thread, NULL, routine, (void *)philo) != 0)
		{
			ft_putstr_fd("error : pthread_create", 2);
			free_and_destroy(data);
			return (1);
		}
		i++;
	}
	if (pthread_create(&data->life, NULL, routine_died, (void *)data) != 0)
	{
		ft_putstr_fd("error : pthread_create", 2);
		free_and_destroy(data);
		return (1);
	}
	return (0);
}

int	join_thread(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_global_philo)
	{
		if (pthread_join(data->philo[i]->thread, NULL) != 0)
		{
			ft_putstr_fd("error : pthread_join", 2);
			free_and_destroy(data);
			return (1);
		}
		i++;
	}
	if (pthread_join(data->life, NULL) != 0)
	{
		ft_putstr_fd("error : pthread_join", 2);
		free_and_destroy(data);
		return (1);
	}
	return (0);
}
