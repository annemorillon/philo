/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 14:56:16 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/26 14:56:16 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	index;
	unsigned int	len;
	char			*result;

	index = 0;
	len = ft_strlen(s) + 1;
	result = malloc(len * sizeof(char));
	if (result == NULL)
		return (NULL);
	while (index < len - 1)
	{
		result[index] = f(index, s[index]);
		index++;
	}
	result[index] = 0;
	return (result);
}
