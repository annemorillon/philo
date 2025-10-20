/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:12:16 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/17 11:08:28 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_atoi(const char *nptr)
{
	int	i;
	int	r;
	int	s;

	i = 0;
	s = 1;
	r = 0;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
	{
		i++;
	}
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			s = s * -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		r = r * 10 + (nptr[i] - '0');
		if (r > 2147483647 || i > 10)
			return (-1);
		i++;
	}
	return (s * r);
}

void	ft_putstr_fd(char *s, int fd)
{
	int	len;

	len = 0;
	if (!s)
		return ;
	while (s[len])
		len++;
	write(fd, s, len);
}

void	display_time(t_data *data)
{
	long long	diff_ms;

	diff_ms = get_time() - data->start;
	printf("%lld ms ", diff_ms);
}

long long	get_time(void)
{
	struct timeval	current_time;
	long long		result;

	gettimeofday(&current_time, NULL);
	result = current_time.tv_sec * 1000 + current_time.tv_usec / 1000;
	return (result);
}

void	free_philo(t_philo **philo, t_data *data)
{
	int	i;

	i = 0;
	if (!philo || !*philo)
		return ;
	while (i < data->n_global_philo)
	{
		if (philo[i])
			free(philo[i]);
		i++;
	}
	if (philo)
		free(philo);
	return ;
}
