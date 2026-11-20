/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayouikan <ayouikan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 15:52:05 by ayouikan          #+#    #+#             */
/*   Updated: 2026/11/20 15:52:10 by ayouikan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_strdup(const char *s)
{
	char	*str;
	int		i;

	i = 0;
	str = malloc(ft_strlen(s) + 1);
	if (!str)
		return (NULL);
	while (s[i])
	{
		str[i] = s[i];
		i++;
	}
	str[i] = '\0';
	return (str);
}

static int	ft_read(int fd, char **storge)
{
	char	*buffer;
	char	*tmp;
	int		r_bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	while (!ft_strchr(*storge, '\n'))
	{
		r_bytes = read(fd, buffer, BUFFER_SIZE);
		if (r_bytes < 0)
			return (free(buffer), -1);
		if (r_bytes == 0)
			break ;
		buffer[r_bytes] = '\0';
		tmp = ft_strjoin(*storge, buffer);
		if (!tmp)
			return (free(buffer), -1);
		free(*storge);
		*storge = tmp;
	}
	free(buffer);
	return (0);
}

static char	*find_line(char *storge)
{
	char	*line;
	int		i;

	i = 0;
	while (storge[i] && storge[i] != '\n')
		i++;
	if (storge[i] == '\n')
		i++;
	line = ft_substr(storge, 0, i);
	return (line);
}

static char	*up_storge(char *storge)
{
	char	*up_storge;
	size_t	end;
	size_t	start;

	start = 0;
	while (storge[start] && storge[start] != '\n')
		start++;
	if (storge[start] == '\n')
		start++;
	end = ft_strlen(storge + start);
	up_storge = ft_substr(storge, start, end);
	free(storge);
	if (!up_storge || !up_storge[0])
	{
		free(up_storge);
		return (NULL);
	}
	return (up_storge);
}

char	*get_next_line(int fd)
{
	static char	*storge[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	if (!storge[fd])
		storge[fd] = ft_strdup("");
	if (!storge[fd])
		return (NULL);
	if (ft_read(fd, &storge[fd]) < 0)
		return (free(storge[fd]), storge[fd] = NULL, NULL);
	if (!storge[fd][0])
		return (free(storge[fd]), storge[fd] = NULL, NULL);
	line = find_line(storge[fd]);
	if (!line)
		return (free(storge[fd]), storge[fd] = NULL, NULL);
	storge[fd] = up_storge(storge[fd]);
	return (line);
}
