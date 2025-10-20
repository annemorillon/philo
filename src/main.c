/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:36:23 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/20 16:32:20 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

static int	routine_2(t_data *data, t_philo *philo, int dead)
{
	while (dead == 1)
	{
		if ((philo->nb_meal < data->nb_must_eat \
		|| data->nb_must_eat == -1) && data->n_global_philo >= 2)
			philo_taken_fork(data, philo, dead);
		if (philo->have_fork == true)
			philo_eating(data, philo, dead);
		if (data->nb_must_eat > 0 && philo->nb_meal == data->nb_must_eat)
		{
			pthread_mutex_lock(&data->mutex_var);
			data->nb_philo_eat_finish++;
			pthread_mutex_unlock(&data->mutex_var);
			return (1);
		}
		philo_sleeping(data, philo);
		philo_thinking(data, philo);
		while (data->n_global_philo >= 2 \
		&& (philo->p_prev->fork == 0 || philo->fork == 0))
			usleep (1 * 1000);
		pthread_mutex_lock(&data->mutex_dead);
		dead = data->dead;
		pthread_mutex_unlock(&data->mutex_dead);
	}
	return (0);
}

void	*routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;
	int		dead;

	philo = (t_philo *) arg;
	data = philo->data;
	pthread_mutex_lock(&data->mutex_dead);
	dead = data->dead;
	pthread_mutex_unlock(&data->mutex_dead);
	if (philo->philo_nb % 2 == 0)
		usleep(10 * 1000);
	routine_2(data, philo, dead);
	return (NULL);
}

void	*check_died(void *arg)
{
	t_philo		*philo;
	t_data		*data;
	long long	time_last_meal;
	int			nb_philo_eat_finish;

	philo = (t_philo *) arg;
	data = philo->data;
	while (1)
	{
		usleep(5 * 1000);
		pthread_mutex_lock(&data->mutex_var);
		time_last_meal = get_time() - philo->last_meal;
		pthread_mutex_unlock(&data->mutex_var);
		if (time_last_meal > data->time_to_die)
		{
			philo_died(data, philo);
			return (NULL);
		}
		pthread_mutex_lock(&data->mutex_var);
		nb_philo_eat_finish = data->nb_philo_eat_finish;
		pthread_mutex_unlock(&data->mutex_var);
		if (nb_philo_eat_finish == data->n_global_philo)
			return (NULL);
	}
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 5 || argc > 6)
	{
		ft_putstr_fd("usage: number_of_philosophers + time_to_die + ", 2);
		ft_putstr_fd("time_to_eat + time_to_sleep ", 2);
		ft_putstr_fd("[number_of_times_each_philosopher_must_eat]\n", 2);
		return (1);
	}
	if (check_arg(argv) == 1)
		return (ft_putstr_fd("args: error\n", 2), 1);
	if (init_data(argv, &data) == 1)
		return (ft_putstr_fd("init: error\n", 2), 1);
	if (!data.philo[0])
		return (ft_putstr_fd("init: error\n", 2), 1);
	if (create_thread(&data) == 1)
		return (1);
	if (join_thread(&data) == 1)
		return (1);
	free_and_destroy(&data);
	return (0);
}
