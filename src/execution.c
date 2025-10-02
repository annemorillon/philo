/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:08:26 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/02 11:23:12 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	philo_taken_fork(t_data *data, t_philo *philo, pthread_mutex_t *mutex)
{
	pthread_mutex_lock(mutex);
	if (data->nb_fork > 2)
	{
		data->nb_fork = data->nb_fork - 2;
		philo->have_fork = true;
	} 
	else
	{
		return ; // gestion d'erreur
	}
	display_time(data, philo, 0);
	printf("%d has taken a fork\n", philo->philo_nb);
	pthread_mutex_unlock(mutex);
	usleep(1);
	philo_eating(data, philo, mutex);
}

void	philo_eating(t_data *data, t_philo *philo, pthread_mutex_t *mutex)
{
	if (data->nb_times_each_philo_must_eat != -1)
	{
		// int i = 0;
		// while(i < data->nb_global_philo)
		// {
		// 	if (data->philo[i]->nb_meal == data->nb_times_each_philo_must_eat)
		// 		i++;
		// 	else
		// 		break ;
		// }
		// if (i == data->philo[i - 1]->nb_meal)
		// 	exit(EXIT_SUCCESS);
		// if (philo->nb_meal < data->nb_times_each_philo_must_eat)
		// {
		// 	pthread_mutex_lock(mutex);
		// 	display_time(data, philo, 1);
		// 	printf("%d is eating\n", philo->philo_nb);
		// 	pthread_mutex_unlock(mutex);
		// 	usleep(data->time_to_eat);
		// 	philo->nb_meal++;
		// }
		// else
		// 	philo_sleeping(data, philo, mutex);
		if (philo->nb_meal == data->nb_times_each_philo_must_eat)
			return ;
		if (philo->nb_meal < data->nb_times_each_philo_must_eat)
		{
			pthread_mutex_lock(mutex);
			display_time(data, philo, 1);
			printf("%d is eating\n", philo->philo_nb);
			pthread_mutex_unlock(mutex);
			usleep(data->time_to_eat);
			philo->nb_meal++;
		}
		else
			philo_sleeping(data, philo, mutex);
	}
	else
	{
		pthread_mutex_lock(mutex);
		display_time(data, philo, 1);
		printf("%d is eating\n", philo->philo_nb);
		pthread_mutex_unlock(mutex);
		usleep(data->time_to_eat);
		philo_sleeping(data, philo, mutex);
	}
}

void	philo_sleeping(t_data *data, t_philo *philo, pthread_mutex_t *mutex)
{
	pthread_mutex_lock(mutex);
	data->nb_fork = data->nb_fork + 2;
	display_time(data, philo, 0);
	printf("%d is sleeping\n", philo->philo_nb);
	pthread_mutex_unlock(mutex);
	usleep(data->time_to_sleep);
	philo_thinking(data, philo, mutex);
}

void	philo_thinking(t_data *data, t_philo *philo, pthread_mutex_t *mutex)
{
	pthread_mutex_lock(mutex);
	display_time(data, philo, 0);
	printf("%d is thinking\n", philo->philo_nb);
	pthread_mutex_unlock(mutex);
	usleep(1);
	while (data->nb_fork < 2)
	{
		if (data->nb_fork > 2)
		{
			philo_taken_fork(data, philo, mutex);
		}
	}
}

void	philo_died(t_data *data, t_philo *philo, pthread_mutex_t *mutex)
{
	pthread_mutex_lock(mutex);
	display_time(data, philo, 0);
	printf("%d died\n", philo->philo_nb);
	pthread_mutex_unlock(mutex);
}


// int main(int argc, char **argv)
// {
// 	struct timeval start;
// 	t_data data;
	
// 	(void) argc;
// 	init_data(argv, &data);
// 	data.start = start;
// 	if (gettimeofday(&data.start, NULL) != 0)
// 	{
// 		perror("gettimeofday");
// 		return 1;
// 	}
// 	sleep(2);
// 	philo_taken_fork(&data, data.philo[0], 0);
// 	// struct timeval end;
// }