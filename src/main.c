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
		if (data->nb_fork >= 2)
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

void *check_died(void *arg)
{
	t_philo *philo = (t_philo *) arg;
	t_data *data = philo->data;

	while (1)
	{
		struct timeval now;
		if (gettimeofday(&now, NULL) != 0)
		{
			perror("gettimeofday");
		}
		long time_last_meal = get_time() - philo->last_meal;
		pthread_mutex_lock(&data->mutex_write);
		printf("%ld\n", time_last_meal);
		pthread_mutex_unlock(&data->mutex_write);
		if (time_last_meal > data->time_to_die)
		{
			philo_died(data, philo);
			exit(1); // check error
		}
	}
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

	// printf("fork : %d\n", data.philo[0]->p_next->fork);

	// a transferer dans la fonction qui creer les threads
	int i = 0;
	while (i < data.nb_global_philo)
	{	
		if (pthread_create(&data.philo[i]->thread, NULL, routine, (void *)data.philo[i]) != 0) // gestion d'erreur si le thread fonctionne pas
		{
			perror("pthread_create");
			exit(1); // gerer le free du tab philo
		}
		if (pthread_create(&data.philo[i]->life, NULL, check_died, (void *)data.philo[i]) != 0) // gestion d'erreur si le thread fonctionne pas
		{
			perror("pthread_create");
			exit(1); // gerer le free du tab philo
		}
		i++;
	}
	i = 0;
	while (i < data.nb_global_philo)
	{
		pthread_join(data.philo[i]->thread, NULL); // proteger le thread_join // gerer le free du tab philo
		i++;
	}
	i = 0;
	while(i < data.nb_global_philo)
	{
		pthread_mutex_destroy(&data.philo[i]->mutex_l_fork); // erreur ?
		pthread_mutex_destroy(&data.philo[i]->mutex_r_fork);
		i++;
	}
	pthread_mutex_destroy(&data.mutex_write);
	pthread_mutex_destroy(&data.mutex_var);
	pthread_mutex_destroy(&data.mutex_dead);
	return (0);
}
