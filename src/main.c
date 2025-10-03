/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:36:23 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/03 14:08:57 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

// void	create_while(void *arg)
// {
// 	t_arg *arg2 = (t_arg *) arg;
// 	t_data *data = arg2->data;
// 	t_philo *philo = arg2->philo;

// 	while (1)
// 	{
// 		philo_eating(data, philo, &data->mutex_write);
// 		if (philo->nb_meal == data->nb_times_each_philo_must_eat)
// 			break ;
// 		philo_sleeping(data, philo, &data->mutex_write);
// 		philo_thinking(data, philo, &data->mutex_write);
// 		while (data->nb_fork < 2)
// 			usleep(1);
// 		if (data->nb_fork > 2)
// 				philo_taken_fork(data, philo);
// 	}
// }

void *routine(void *arg)
{
	t_philo *philo = (t_philo *) arg;
	t_data *data = philo->data;

	if (philo->philo_nb % 2 == 0) // commencer par dormir
	{
		philo_sleeping(data, philo);
		while (1)
		{
			philo_thinking(data, philo);
			if (data->nb_fork >= 2) // && philo->nb_meal != data->nb_times_each_philo_must_eat)
				philo_taken_fork(data, philo);
			if (philo->have_fork == true)
				philo_eating(data, philo);
			if (data->nb_times_each_philo_must_eat > 0 && philo->nb_meal == data->nb_times_each_philo_must_eat)
			{
				pthread_mutex_lock(&data->mutex_var);
				data->nb_philo_eat_finish++;
				pthread_mutex_unlock(&data->mutex_var);
				if (data->nb_philo_eat_finish == data->nb_global_philo)
					exit(EXIT_SUCCESS);
				return (NULL);
			}
			philo_sleeping(data, philo);
		}
	}
	else // commencer par manger
	{
		if (data->nb_fork > 2)
			philo_taken_fork(data, philo);
		while (1)
		{
			if (philo->have_fork == true) // && philo->nb_meal != data->nb_times_each_philo_must_eat)
				philo_eating(data, philo);
			if (data->nb_times_each_philo_must_eat > 0 && philo->nb_meal == data->nb_times_each_philo_must_eat)
			{
				pthread_mutex_lock(&data->mutex_var);
				data->nb_philo_eat_finish++;
				pthread_mutex_unlock(&data->mutex_var);
				if (data->nb_philo_eat_finish == data->nb_global_philo)
					exit(EXIT_SUCCESS);
				return (NULL);
			}
			philo_sleeping(data, philo);
			philo_thinking(data, philo);
			if (data->nb_fork >= 2) // && philo->nb_meal != data->nb_times_each_philo_must_eat)
				philo_taken_fork(data, philo);
		}
	}
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_data	data;
	struct timeval	start;
	
	if (gettimeofday(&start, NULL) != 0)
	{
		perror("gettimeofday");
		return (1);
	}
	data.start = start;
	if (argc < 5 || argc > 7)
		return (1); // gestion d'erreur
	if (check_arg(argv) == 1)
		ft_putstr_fd("error\n", 2); // gestion d'erreur
	init_data(argv, &data);

	// a transferer dans la fonction qui creer les threads
	int i = 0;
	while (i < data.nb_global_philo)
	{	
		if (pthread_create(&data.philo[i]->thread, NULL, routine, (void *)data.philo[i]) != 0) // gestion d'erreur si le thread fonctionne pas
		{
			perror("pthread_create");
			exit(1);
		}
		i++;
	}
	i = 0;
	while (i < data.nb_global_philo)
	{
		pthread_join(data.philo[i]->thread, NULL); // proteger le thread_join
		i++;
	}
	i = 0;
	while(i < data.nb_global_philo)
	{
		pthread_mutex_destroy(&data.philo[i]->mutex_l_fork);
		pthread_mutex_destroy(&data.philo[i]->mutex_r_fork);
		i++;
	}
	pthread_mutex_destroy(&data.mutex_write);
	pthread_mutex_destroy(&data.mutex_var);
	pthread_mutex_destroy(&data.mutex_dead);
	return (0);
}
