/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 19:52:44 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/23 19:52:44 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	i;
	size_t	tlen;

	i = 0;
	tlen = ft_strlen(s) - start;
	if (len < tlen)
		tlen = len;
	if (start > ft_strlen(s))
		tlen = 0;
	str = NULL;
	str = malloc((tlen + 1) * sizeof(char));
	if (!str)
		return (NULL);
	if (start < ft_strlen(s))
	{
		while (i < tlen && s[i])
		{
			str[i] = s[i + start];
			i++;
		}
	}
	str[i] = 0;
	return (str);
}
