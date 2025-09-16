/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strrchr.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 19:53:57 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/23 19:53:57 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

char	*ft_strrchr(const char *str, int c)
{
	int		i;
	char	*last_occurrence;
	int		len;

	i = 0;
	len = ft_strlen(str);
	last_occurrence = NULL;
	if ((char)c == '\0')
		return ((char *)&str[len]);
	while (str[i])
	{
		if (str[i] == (char)c)
		{
			last_occurrence = (char *)&str[i];
		}
		i++;
	}
	return (last_occurrence);
}
