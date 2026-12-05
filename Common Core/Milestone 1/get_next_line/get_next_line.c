/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:40:21 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/20 12:40:23 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_line(char *buff)
{
	int		counter;
	int		i;
	char	*line;

	counter = 0;
	i = 0;
	while (buff[counter] != '\n' && buff[counter])
		counter++;
	if (buff[counter] == '\n')
		counter++;
	line = malloc((counter + 1) * sizeof(char));
	if (!line)
		return (NULL);
	while (i < counter)
	{
		line[i] = buff[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*buffer_resize(char *buffer)
{
	int		size;
	int		i;
	char	*ptr;
	char	*new_buff;

	size = 0;
	i = 0;
	if (!ft_strchr(buffer, '\n'))
		return (free(buffer), NULL);
	ptr = ft_strchr(buffer, '\n') + 1;
	while (ptr[size] != '\0')
		size++;
	new_buff = malloc((size + 1) * sizeof(char));
	if (!new_buff)
		return (NULL);
	while (i < size)
	{
		new_buff[i] = ptr[i];
		i++;
	}
	new_buff[i] = '\0';
	free(buffer);
	return (new_buff);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*temp;
	int			bytes;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!buffer)
		buffer = ft_strdup("");
	temp = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!temp)
		return (NULL);
	while (!ft_strchr(buffer, '\n'))
	{
		bytes = read(fd, temp, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		temp[bytes] = '\0';
		buffer = ft_strjoin(buffer, temp);
	}
	if (buffer[0] == '\0')
		return (free(temp), free(buffer), buffer = NULL, NULL);
	line = get_line(buffer);
	buffer = buffer_resize(buffer);
	return (free(temp), line);
}
/*
int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDWR);
	if (fd < 0)
	{
		printf("Error in fd\n");
		return (0);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}*/
