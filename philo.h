/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 11:46:29 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/12 12:15:57 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include "../libft/includes/libft.h"
# include "../libft/includes/get_next_line.h"

#include <stdbool.h> // boolean
#include <pthread.h> // thread && mutex
#include <sys/time.h> // gettimeofday

typedef struct s_philo
{
	bool			have_fork;
	bool			fork;
	int				philo_nb;
	int				nb_meal;
	long long		last_meal;
	pthread_mutex_t	mutex_fork;
	pthread_t		thread;
	pthread_t		life;
	struct s_philo	*p_next;
	struct s_philo	*p_prev;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	int				nb_fork;
	int				nb_times_each_philo_must_eat; // a raccourcir;
	int				nb_philo_eat_finish;
	int				nb_global_philo;
	pthread_mutex_t	mutex_write;
	pthread_mutex_t	mutex_var;
	pthread_mutex_t	mutex_dead;
	long long		start;
	int				dead;
	t_philo			**philo;
}	t_data;

// typedef struct s_arg
// {
// 	t_data	*data;
// 	t_philo	*philo;
// }	t_arg;

#define RED     "\033[31m" // dead
#define GREEN   "\033[32m" // has taken a fork
#define YELLOW  "\033[33m" // eating
#define BLUE    "\033[34m" // sleeping
#define MAGENTA "\033[35m" // thinking
#define RESET   "\033[0m"  // reset

// PARSING
int		check_arg(char **argv);
void	init_data(char **argv, t_data *data);

// EXECUTION
void	philo_taken_fork(t_data *data, t_philo *philo);
void	philo_eating(t_data *data, t_philo *philo);
void	philo_sleeping(t_data *data, t_philo *philo);
void	philo_thinking(t_data *data, t_philo *philo);
void	philo_died(t_data *data, t_philo *philo);

// UTILS
int		ft_isdigit(int c);
int		ft_atoi(const char *nptr);
void	ft_putstr_fd(char *s, int fd);
void	display_time(t_data *data, t_philo *philo, int eat);
long long	get_time(void);

#endif