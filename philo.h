/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 11:46:29 by anmorill          #+#    #+#             */
/*   Updated: 2025/09/16 18:57:22 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include "../libft/includes/libft.h"
# include "../libft/includes/get_next_line.h"

typedef struct s_data
{
	int	time_to_die;
	int	time_to_eat;
	// int	time_to_thinking;
	int	time_to_sleep;
	int	number_fork;
	int	number_times_each_philo_must_eat; // a raccourcir;
	int	number_philo
}	t_data;

// PARSING
int	check_arg(char **argv);

// EXECUTION

// UTILS


#endif