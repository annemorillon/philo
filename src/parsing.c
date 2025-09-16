/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:35:40 by anmorill          #+#    #+#             */
/*   Updated: 2025/09/16 18:59:49 by anmorill         ###   ########.fr       */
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

void	init_data(char **argv, t_data *data)
{
	data->number_philo = argv[2];
	data->time_to_die = argv[3];
	data->time_to_eat = argv[4];
	// data->time_to_thinking;
	data->time_to_sleep = argv[5];
	data->number_fork = argv[2];
	if (argv[6])
		data->number_times_each_philo_must_eat = argv[6]; // a raccourcir;
	data->number_times_each_philo_must_eat = -1;
}