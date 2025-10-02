/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 18:36:23 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/02 11:28:22 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	create_while(t_data *data, t_philo *philo, int start)
{
	(void) start;
	
	// philo->mutex = NULL;
	// pthread_mutex_init(&philo->mutex, NULL);
	// pthread_mutex_t	mutex;
	// pthread_mutex_init(&mutex, NULL);
	
	if (start == 0) // commencer par prendre une fourchette
	{
		philo_taken_fork(data, philo, &data->mutex);
	}
	if (start != 0) // commencer par dormir
	{
		philo_sleeping(data, philo, &data->mutex);
	}
}

void *routine(void *arg)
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

	i = 0;
	while (i < data.nb_global_philo)
	{
		pthread_mutex_destroy(&data.mutex);
		i++;
	}
	return (0);
}
