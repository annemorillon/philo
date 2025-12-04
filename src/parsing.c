/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:35:40 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/04 13:36:22 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	check_arg(char **argv)
{
	int	i;
	int	j;

	if (!argv[1])
		return (1);
	i = 1;
	while (argv[i])
	{
		j = 0;
		while (argv[i][j])
		{
			if (!('0' <= argv[i][j] && argv[i][j] <= '9'))
				return (1);
			j++;
		}
		if (ft_atoi(argv[i]) <= 0)
			return (1);
		i++;
	}
	return (0);
}

static int	init_var_philo(t_philo *philo, int i, t_philo *next, t_philo *prev)
{
	t_data	*data;

	data = philo->data;
	philo->philo_nb = i;
	philo->last_meal = data->start;
	philo->nb_meal = 0;
	philo->p_next = next;
	philo->p_prev = prev;
	if (pthread_mutex_init(&philo->mutex_fork, NULL) != 0)
	{
		data->n_global_philo = data->n_global_philo - i;
		return (1);
	}
	return (0);
}

static int	init_philo_2(t_data *data, int i)
{
	t_philo	**philo;

	philo = data->philo;
	if (i == 0)
	{
		if (init_var_philo(philo[i], i + 1, NULL, NULL) == 1)
			return (1);
	}
	else
	{
		philo[i - 1]->p_next = philo[i];
		if (init_var_philo(philo[i], i + 1, philo[0], philo[i - 1]) == 1)
			return (1);
		philo[0]->p_prev = philo[i];
	}
	return (0);
}

static int	init_philo(t_data *data)
{
	int	i;

	i = 0;
	data->philo = malloc(data->n_global_philo * sizeof(t_philo *));
	if (!data->philo)
		return (1);
	while (i < data->n_global_philo)
	{
		data->philo[i] = malloc(sizeof(t_philo));
		if (!data->philo[i])
			return (1);
		data->philo[i]->data = data;
		if (init_philo_2(data, i) == 1)
			return (1);
		i++;
	}
	return (0);
}

int	init_data(char **argv, t_data *data)
{
	data->start = get_time();
	data->n_global_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->nb_philo_eat_finish = 0;
	data->dead = 1;
	if (pthread_mutex_init(&data->mutex_write, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->mutex_var, NULL))
		return (1);
	if (pthread_mutex_init(&data->mutex_dead, NULL))
		return (1);
	if (pthread_mutex_init(&data->mutex_meal, NULL))
		return (1);
	if (!argv[5])
		data->nb_must_eat = -1;
	else
		data->nb_must_eat = ft_atoi(argv[5]);
	if (init_philo(data) == 1)
	{
		free_and_destroy(data);
		return (1);
	}
	return (0);
}
