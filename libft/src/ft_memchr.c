/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memchr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 19:52:50 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/23 19:52:50 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

void	*ft_memchr(const void *ptr, int value, size_t num)
{
	size_t			i;
	unsigned char	*result;

	i = 0;
	result = (unsigned char *)ptr;
	while (i < num)
	{
		if (result[i] == (unsigned char)value)
		{
			return (&result[i]);
		}
		i++;
	}
	return (NULL);
}
