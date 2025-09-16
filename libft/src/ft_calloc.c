/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 17:12:10 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/26 17:12:10 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

void	*ft_calloc(size_t num, size_t size)
{
	void	*tab;

	if (num != 0 && size > (size_t)-1 / num)
		return (NULL);
	tab = malloc((num) * size);
	if (tab == NULL)
		return (NULL);
	ft_bzero(tab, num * size);
	return (tab);
}
