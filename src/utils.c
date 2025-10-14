/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 11:12:16 by anmorill          #+#    #+#             */
/*   Updated: 2025/10/14 10:03:27 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_isdigit(int c)
{
	if ('0' <= c && c <= '9')
		return (1);
	return (0);
}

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
		i++;
	}
	return (s * r);
}

size_t	ft_strlen(const char *s)
{
	int	len;

	len = 0;
	if (!s)
		return (0);
	while (s[len])
		len++;
	return (len);
}

void	ft_putstr_fd(char *s, int fd)
{
	int		len;

	len = ft_strlen(s);
	write(fd, s, len);
}

// void	ft_putchar_fd(char c, int fd)
// {
// 	const void	*buf = &c;

// 	write(fd, buf, 1);
// }

// void	ft_putnbr_fd(int n, int fd)
// {
// 	if (n == -2147483648)
// 	{
// 		ft_putstr_fd("-2147483648", fd);
// 		return ;
// 	}
// 	if (n < 0)
// 	{
// 		ft_putchar_fd('-', fd);
// 		n = n * (-1);
// 	}
// 	if (n >= 0 && n <= 9)
// 	{
// 		ft_putchar_fd((n + '0'), fd);
// 	}
// 	else
// 	{
// 		ft_putnbr_fd(n / 10, fd);
// 		ft_putnbr_fd(n % 10, fd);
// 	}
// }

void	display_time(t_data *data, t_philo *philo, int eat)
{
	(void) philo;
	(void) eat;
	long long	diff_ms = get_time() - data->start;
	// if (eat == 1)
	// 	philo->last_meal = diff_ms;
	printf("%lld ms ", diff_ms);
}

//exit -> penser a utiliser pthread_mutex_destroy pour detruire les mutex

long long	get_time(void)
{
	struct timeval current_time;

	gettimeofday(&current_time, NULL);
	return ((long long)current_time.tv_sec * 1000) + (current_time.tv_usec / 1000);
}

void	get_time_action(t_philo *philo, long long time)
{
	long long	time_final;

	time_final = philo->last_meal + time * 1000;

	while (get_time() < time_final)
	{

	}
}

void	free_philo(t_philo **philo, t_data *data)
{
	int	i;

	i = 0;
	if (!philo || !*philo)
		return ;
	while (i < data->nb_global_philo)
	{
		if (philo[i])
			free(philo[i]);
		i++;
	}
	if (philo)
		free(philo);
	return ;
}