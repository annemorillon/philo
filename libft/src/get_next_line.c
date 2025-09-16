/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 16:47:06 by anmorill          #+#    #+#             */
/*   Updated: 2025/09/02 10:01:12 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/get_next_line.h"

static void	ft_check_free(char *s)
{
	if (s)
		free(s);
}

static char	*ft_last_line(char **stash)
{
	char	*line;

	line = ft_strndup(*stash, ft_strlen(*stash));
	free(*stash);
	*stash = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;
	char		*tmp;
	int			end;

	if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
		return (free(stash[fd]), NULL);
	stash[fd] = ft_read_line(stash[fd], fd);
	if (!stash[fd])
		return (free(stash[fd]), stash[fd] = NULL, NULL);
	end = ft_position(stash[fd], '\n');
	if (end >= 0)
	{
		line = ft_substr(stash[fd], 0, end + 1);
		if (!line)
			return (ft_check_free(stash[fd]), NULL);
		tmp = ft_substr(stash[fd], end + 1, ft_strlen(stash[fd]) - (end + 1));
		if (!tmp)
			return (ft_check_free(stash[fd]), NULL);
		return (free(stash[fd]), stash[fd] = tmp, line);
	}
	else
		return (ft_last_line(&stash[fd]));
	return (line);
}

char	*ft_read_line(char *stash, int fd)
{
	char	*buf;
	int		nb_read;
	char	*tmp;

	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	nb_read = 1;
	while (ft_position(stash, '\n') == -1 && nb_read > 0)
	{
		nb_read = read (fd, buf, BUFFER_SIZE);
		if (nb_read < 0 || (nb_read == 0
				&& ft_position(stash, '\n') == -1 && ft_strlen(stash) == 0))
			return (free(buf), free(stash), stash = NULL, NULL);
		buf[nb_read] = 0;
		if (!stash)
			stash = ft_strndup(buf, nb_read);
		else
		{
			tmp = ft_strjoin(stash, buf);
			free(stash);
			stash = tmp;
		}
	}
	return (free(buf), stash);
}
