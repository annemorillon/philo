/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 11:46:29 by anmorill          #+#    #+#             */
/*   Updated: 2025/12/04 13:25:00 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_philo
{
	int				philo_nb;
	int				nb_meal;
	long long		last_meal;
	pthread_mutex_t	mutex_fork;
	pthread_t		thread;
	struct s_philo	*p_next;
	struct s_philo	*p_prev;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	int				nb_must_eat;
	int				nb_philo_eat_finish;
	int				n_global_philo;
	pthread_mutex_t	mutex_write;
	pthread_mutex_t	mutex_var;
	pthread_mutex_t	mutex_dead;
	pthread_mutex_t	mutex_meal;
	pthread_t		life;
	long long		start;
	int				dead;
	int				can_start;
	t_philo			**philo;
}	t_data;

// #define RED     "\033[31m" // dead
// #define GREEN   "\033[32m" // has taken a fork
// #define YELLOW  "\033[33m" // eating
// #define BLUE    "\033[34m" // sleeping
// #define MAGENTA "\033[35m" // thinking
// #define RESET   "\033[0m"  // reset

/****************************************************************************/
/*									MAIN									*/
/****************************************************************************/
void		*routine(void *arg);
void		*routine_died(void *arg);

/****************************************************************************/
/*									THREAD									*/
/****************************************************************************/
void		free_and_destroy(t_data *data);
int			create_thread(t_data *data);
int			join_thread(t_data *data);

/****************************************************************************/
/*									PARSING									*/
/****************************************************************************/
int			check_arg(char **argv);
int			init_data(char **argv, t_data *data);

/****************************************************************************/
/*									EXECUTION								*/
/****************************************************************************/
void		philo_taken_fork(t_data *data, t_philo *philo);
void		philo_eating(t_data *data, t_philo *philo);
void		philo_sleeping(t_data *data, t_philo *philo);
void		philo_thinking(t_data *data, t_philo *philo);
void		philo_died(t_data *data, t_philo *philo);

/****************************************************************************/
/*									EXEC_UTILS								*/
/****************************************************************************/
void		unlock_two_forks(t_philo *philo);
void		lock_two_forks(t_philo *philo);
void		philo_solo(t_data *data, t_philo *philo);
void		get_time_action(t_philo *philo, long long time);
int			check_dead(t_data *data);

/****************************************************************************/
/*									UTILS									*/
/****************************************************************************/
int			ft_atoi(const char *nptr);
void		ft_putstr_fd(char *s, int fd);
void		display_time(t_data *data);
long long	get_time(void);
void		free_philo(t_philo **philo, t_data *data);

#endif
