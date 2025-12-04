/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:36:23 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/04 15:15:47 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	loop(t_data *data, t_philo *philo, int nb_philo_eat_finish)
{
	while (check_dead(data))
	{
		philo_taken_fork(data, philo);
		if (!check_dead(data))
		{
			if (philo->philo_nb != 1)
				unlock_two_forks(philo);
			return ;
		}
		philo_eating(data, philo);
		if (data->nb_must_eat >= 0 && philo->nb_meal == data->nb_must_eat)
		{
			pthread_mutex_lock(&data->mutex_var);
			data->nb_philo_eat_finish++;
			pthread_mutex_unlock(&data->mutex_var);
		}
		pthread_mutex_lock(&data->mutex_var);
		nb_philo_eat_finish = data->nb_philo_eat_finish;
		pthread_mutex_unlock(&data->mutex_var);
		if (nb_philo_eat_finish == data->n_global_philo)
			return ;
		philo_sleeping(data, philo);
		philo_thinking(data, philo);
	}
}

void	*routine(void *arg)
{
	t_philo	*philo;
	t_data	*data;
	int		nb_philo_eat_finish;

	philo = (t_philo *)arg;
	data = philo->data;
	pthread_mutex_lock(&data->mutex_var);
	nb_philo_eat_finish = 0;
	pthread_mutex_unlock(&data->mutex_var);
	if (data->n_global_philo % 2 == 0)
	{
		if (philo->philo_nb % 2 == 0)
			get_time_action(philo, data->time_to_eat);
		loop(data, philo, nb_philo_eat_finish);
	}
	else
	{
		if (philo->philo_nb % 2 == 0 && data->time_to_eat < data->time_to_die)
			usleep (1000);
		loop(data, philo, nb_philo_eat_finish);
	}
	return (0);
}

int	loop_dead(t_data *data, int i)
{
	long long	time_last_meal;
	int			nb_philo_eat;

	pthread_mutex_lock(&data->mutex_meal);
	time_last_meal = get_time() - data->philo[i]->last_meal;
	pthread_mutex_unlock(&data->mutex_meal);
	if (time_last_meal > data->time_to_die)
	{
		philo_died(data, data->philo[i]);
		return (1);
	}
	pthread_mutex_lock(&data->mutex_var);
	nb_philo_eat = data->nb_philo_eat_finish;
	pthread_mutex_unlock(&data->mutex_var);
	if (nb_philo_eat == data->n_global_philo)
		return (1);
	return (0);
}

void	*routine_died(void *arg)
{
	t_data		*data;
	int			i;

	data = (t_data *) arg;
	while (check_dead(data))
	{
		i = 0;
		while (i < data->n_global_philo)
		{
			if (loop_dead(data, i))
				return (NULL);
			i++;
		}
		usleep(100);
	}
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 5 || argc > 6)
	{
		ft_putstr_fd("usage: ./philo <nb_philo> <time_to_die> ", 2);
		ft_putstr_fd("<time_to_eat> <time_to_sleep> [meals]\n", 2);
		return (1);
	}
	if (check_arg(argv) == 1 && argv[5] != 0)
		return (ft_putstr_fd("args: error\n", 2), 1);
	if (init_data(argv, &data) == 1)
		return (ft_putstr_fd("init: error\n", 2), 1);
	if (!data.philo && !data.philo[0])
		return (ft_putstr_fd("init: error\n", 2), 1);
	if (create_thread(&data) == 1)
		return (1);
	if (join_thread(&data) == 1)
		return (1);
	if (data.nb_philo_eat_finish == data.n_global_philo)
		printf(">>>> end of simulation\n");
	free_and_destroy(&data);
	return (0);
}
