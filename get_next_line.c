/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 16:10:31 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/21 18:51:46 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	check(char *save)
{
	int	i;

	i = 0;
	while (save[i])
	{
		if (save[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

static char	*separ(char	*line)
{
	int		i;
	char	*str;

	i = 0;
	while (line[i] != '\n' && line[i] != '\0')
		i++;
	if (line[i] == '\0')
		return (NULL);
	if (line[i + 1] == '\0')
		return (NULL);
	str = ft_strdup1(line + i + 1);
	if (str == NULL)
		return (NULL);
	line[i + 1] = '\0';
	return (str);
}

static char	*line_make(int fd, char *buf, char **save)
{
	char	*temp;
	int		size;

	while (1)
	{
		size = read(fd, buf, BUFFER_SIZE);
		if (size == -1)
			return (ft_error(save));
		if (size == 0)
			break ;
		buf[size] = '\0';
		if (*save == NULL)
			*save = ft_strdup1("");
		temp = *save;
		*save = ft_strjoin1(temp, buf);
		free(temp);
		if (*save == NULL)
			return (NULL);
		if (check(*save) != -1)
			return (*save);
	}
	return (*save);
}

static char	*get_line(char *buf, char **save, int fd)
{
	char	*line;

	if (*save == NULL)
		line = line_make(fd, buf, save);
	else
	{
		if (check(*save) != -1)
			line = *save;
		else
			line = line_make(fd, buf, save);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	char		*buf;
	char		*line;
	char		*temp;
	static char	*save;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	buf = (char *)malloc(BUFFER_SIZE + 1);
	if (buf == NULL)
		return (NULL);
	line = get_line(buf, &save, fd);
	free(buf);
	if (line == NULL)
		return (NULL);
	save = separ(line);
	temp = ft_strdup1(line);
	free(line);
	return (temp);
}
