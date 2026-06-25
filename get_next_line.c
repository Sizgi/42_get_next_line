/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 19:54:44 by sizgi             #+#    #+#             */
/*   Updated: 2024/11/27 17:42:59 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*remaining_check(char **remaining, char *line, int i)
{
	int		len;
	char	*temp;

	len = ft_strlen(*remaining);
	line = ft_strjoin(NULL, *remaining, 0, i + 1);
	if (!line)
		return (fail_check(NULL, remaining));
	if (len > i + 1)
	{
		temp = *remaining;
		*remaining = ft_strjoin(NULL, *remaining, i + 1, len);
		free(temp);
		if (!*remaining)
			return (fail_check(line, remaining));
	}
	else
	{
		if (remaining)
		{
			free(*remaining);
			*remaining = NULL;
		}
	}
	return (line);
}

static char	*r_writer(int bytes_to_read, char *line, char *small_buffer,
		char **remaining)
{
	int		index;
	char	*temp;

	index = new_line_check(small_buffer);
	temp = line;
	line = ft_strjoin(line, small_buffer, 0, (index + 1));
	free(temp);
	if (line == NULL)
		return (fail_check(small_buffer, remaining));
	if (index + 1 < bytes_to_read)
	{
		*remaining = ft_strjoin(NULL, small_buffer, index + 1, bytes_to_read);
		if (*remaining == NULL)
		{
			free(line);
			free(small_buffer);
			return (NULL);
		}
	}
	free(small_buffer);
	return (line);
}

static char	*ft_bytes_check(int bytes_to_read, char *line, char *small_buffer)
{
	if ((bytes_to_read == 0) && line)
	{
		free(small_buffer);
		return (line);
	}
	if (bytes_to_read <= 0)
	{
		free(small_buffer);
		if (line)
			free(line);
	}
	return (NULL);
}

static char	*line_rdr(char *line, int bytes_to_read, int fd, char **remaining)
{
	char	*small_buffer;
	char	*temp;
	int		index;

	while (1)
	{
		small_buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
		if (!small_buffer)
			return (fail_check(line, remaining));
		bytes_to_read = read(fd, small_buffer, BUFFER_SIZE);
		if (bytes_to_read <= 0 || (bytes_to_read == 0 && line))
			return (ft_bytes_check(bytes_to_read, line, small_buffer));
		index = new_line_check(small_buffer);
		if (index < 0)
		{
			temp = line;
			line = ft_strjoin(temp, small_buffer, 0, bytes_to_read);
			free(small_buffer);
			free(temp);
			if (!line)
				return (NULL);
		}
		else
			return (r_writer(bytes_to_read, line, small_buffer, remaining));
	}
}

char	*get_next_line(int fd)
{
	int			bytes_to_read;
	char		*line;
	int			index;
	static char	*remaining;

	line = NULL;
	bytes_to_read = 0;
	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	index = new_line_check(remaining);
	if (remaining && index > -1)
		return (remaining_check(&remaining, line, index));
	else if (remaining)
	{
		bytes_to_read = ft_strlen(remaining);
		line = ft_strjoin(line, remaining, 0, bytes_to_read);
		if (!line)
			return (fail_check(NULL, &remaining));
		free(remaining);
		remaining = NULL;
	}
	return (line_rdr(line, bytes_to_read, fd, &remaining));
}
// int	main(void)
// {
// 	int		fd;
// 	char	*text_line;
// 	int		count;
// 	#include <fcntl.h>
// 	#include <stdio.h>
// 	count = 0;
// 	// text_line = get_next_line(0);
// 	// printf("%s", text_line);
// 	fd = open("3.txt", O_RDONLY);
// 	if (fd == -1)
// 	{
// 		printf("no file");
// 		return (0);
// 	}
// 	while ((text_line = get_next_line(fd)) != NULL)
// 	{
// 		printf("Line %d: %s", ++count, text_line);
// 		free(text_line);
// 	}
// 	close(fd);
// 	return (0);
// }
