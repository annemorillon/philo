/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 19:52:05 by anmorill          #+#    #+#             */
/*   Updated: 2025/04/23 19:52:05 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/libft.h"

static int	ft_wordlen(const char *s, char c)
{
	int	len;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	return (len);
}

static int	ft_numbwords(const char *s1, char s2)
{
	int	i;
	int	index;
	int	count;

	i = 0;
	index = 0;
	count = 0;
	if (!s1)
		return (0);
	while (s1[i])
	{
		if (s1[i] != s2 && index == 0)
		{
			count++;
			index = 1;
		}
		else if (s1[i] == s2)
			index = 0;
		i++;
	}
	return (count);
}

static char	*ft_strndup_split(const char *src, int len)
{
	char	*dest;
	int		i;

	dest = malloc((len + 1) * sizeof(char));
	if (!dest)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

static void	ft_free_tab(char **s, int len)
{
	while (len--)
	{
		free(s[len]);
	}
	free(s);
}

char	**ft_split(char const *s, char c)
{
	char	**spt;
	int		i;
	int		j;
	int		wordlen;

	i = 0;
	j = 0;
	spt = malloc((ft_numbwords(s, c) + 1) * sizeof(char *));
	if (!spt)
		return (NULL);
	while (s[i])
	{
		while (s[i] == c)
			i++;
		if (s[i])
		{
			wordlen = ft_wordlen(&s[i], c);
			spt[j] = ft_strndup_split(&s[i], wordlen);
			if (spt[j] == NULL)
				return (ft_free_tab(spt, j), NULL);
			i += wordlen;
			j++;
		}
	}
	return (spt[j] = NULL, spt);
}
