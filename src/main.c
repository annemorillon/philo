/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:36:23 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/02 14:00:33 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	create_while(t_data *data, t_philo *philo, int start)
{	
	if (start == 0) // commencer par prendre une fourchette
	{
		philo_taken_fork(data, philo, &data->mutex_write);
		while (1)
		{
			philo_eating(data, philo, &data->mutex_write);
			if (philo->nb_meal == data->nb_times_each_philo_must_eat)
				break ;
			philo_sleeping(data, philo, &data->mutex_write);
			philo_thinking(data, philo, &data->mutex_write);
			while (data->nb_fork < 2)
				usleep(1);
			if (data->nb_fork > 2)
					philo_taken_fork(data, philo, &data->mutex_write);
		}
	}
	if (start != 0) // commencer par dormir
	{
		philo_sleeping(data, philo, &data->mutex_write);
		while (1)
		{
			philo_thinking(data, philo, &data->mutex_write);
			while (data->nb_fork < 2)
				usleep(1);
			if (data->nb_fork > 2)
					philo_taken_fork(data, philo, &data->mutex_write);
			philo_eating(data, philo, &data->mutex_write);
			if (philo->nb_meal == data->nb_times_each_philo_must_eat)
				break ;
			philo_sleeping(data, philo, &data->mutex_write);
		}
	}
}

void *routine(void *arg) // routine + create while = 1 seule fonction
{
	t_arg *arg2 = (t_arg *) arg;
	t_data *data = arg2->data;
	t_philo *philo = arg2->philo;

	if (philo->philo_nb % 2 == 0)
	{
		create_while(data, philo, 1);
	}
	else
	{
		create_while(data, philo, 0);
	}
	return (0);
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
		t_arg arg;
		
		arg.data = &data;
		arg.philo = data.philo[i];
		pthread_create(&data.philo[i]->thread, NULL, routine, (void *) &arg); // gestion d'erreur si le thread fonctionne pas
		i++;
	}
	i = 0;
	while (i < data.nb_global_philo)
	{
		pthread_join(data.philo[i]->thread, NULL); // proteger le thread_join
		i++;
	}
	pthread_mutex_destroy(&data.mutex_l_fork);
	pthread_mutex_destroy(&data.mutex_r_fork);
	pthread_mutex_destroy(&data.mutex_write);
	pthread_mutex_destroy(&data.mutex_dead);
	// pthread_mutex_destroy(&data.mutex);
	return (0);
}
