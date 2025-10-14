/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:35:40 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/14 10:04:16 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	check_arg(char **argv)
{
	int	i;
	int	j;

	if (!argv[1])
		return (1); // gestion d'erreur
	i = 1;
	while (argv[i])
	{
		j = 0;
		while(argv[i][j])
		{
			if (ft_isdigit(argv[i][j]) == 0)
				return (1); //gestion d'erreur
			j++;
		}
		if (ft_atoi(argv[i]) < 0)
			return (1);
		i++;
	}
	return (0);
}

static void	init_philo(t_philo *philo, int i, t_philo *next, t_philo *prev, t_data *data)
{
	philo->have_fork = false;
	philo->fork = true;
	philo->philo_nb = i;
	philo->data = data;
	philo->last_meal = philo->data->start;
	philo->nb_meal = 0;
	philo->p_next = next;
	philo->p_prev = prev;
	pthread_mutex_init(&philo->mutex_fork, NULL); // POSE PROBLEME !
}

void	init_data(char **argv, t_data *data)
{
	int	i;

	data->nb_global_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->nb_fork = ft_atoi(argv[1]);
	data->nb_philo_eat_finish = 0;
	data->dead = 1;
	pthread_mutex_init(&data->mutex_write, NULL);
	pthread_mutex_init(&data->mutex_var, NULL);
	pthread_mutex_init(&data->mutex_dead, NULL);
	if (!argv[5])
		data->nb_times_each_philo_must_eat = -1;
	else
		data->nb_times_each_philo_must_eat = ft_atoi(argv[5]); // a raccourcir;
	data->philo = malloc(data->nb_global_philo * sizeof(t_philo *));
	if (!data->philo)
		return ; // gestion d'erreur
	i = 0;
	while (i < data->nb_global_philo)
	{
		data->philo[i] = malloc(sizeof(t_philo)); // POSE PROBLEME !
		if (!data->philo[i])
		{
			free_philo(data->philo, data);
			// while (i > 0)
			// {
			// 	if (data->philo[i])
			// 		free(data->philo[i]);
			// 	i--;
			// }
			// free(data->philo);
			data->philo = NULL;
			return ; //gestion d'erreur
		}
		if (i == 0)
			init_philo(data->philo[i], i + 1, NULL, NULL, data);
		else
		{
			data->philo[i - 1]->p_next = data->philo[i];
			init_philo(data->philo[i], i + 1, data->philo[0], data->philo[i - 1], data);
			data->philo[0]->p_prev = data->philo[i];
		}
		i++;
	}
}
