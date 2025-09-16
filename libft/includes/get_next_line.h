/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmorill <anmorill@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 16:48:20 by anmorill          #+#    #+#             */
/*   Updated: 2025/06/04 19:19:39 by anmorill         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

# include <stdlib.h>
# include <unistd.h>
# include "libft.h"

char	*get_next_line(int fd);
char	*ft_strndup(const char *src, int len);
int		ft_position(const char *str, char c);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	extract_line(int end, int nb_read, char *line, char *stash);
char	*ft_read_line(char *stash, int fd);

#endif