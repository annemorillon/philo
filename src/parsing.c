/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:35:40 by anmorill          #+#    #+#             */
/*   Updated: 2025/09/30 15:23:30 by anmorill         ###   ########.fr       */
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
		i++;
	}
	return (0);
}

static void	init_philo(t_philo *philo, int i)
{
	philo->have_fork = false;
	philo->philo_nb = i;
	philo->last_meal = 0;
	philo->nb_meal = 0;
	pthread_mutex_init(&philo->mutex, NULL);
}

void	init_data(char **argv, t_data *data)
{
	int	i;

	data->nb_global_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->nb_fork = ft_atoi(argv[1]);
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
		data->philo[i] = malloc(sizeof(t_philo));
		init_philo(data->philo[i], i + 1);
		i++;
	}
}
