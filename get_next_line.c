/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pdauga <pdauga@student.42lyon.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 10:07:39 by pdauga            #+#    #+#             */
/*   Updated: 2026/04/28 17:08:50 by pdauga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_re_and_clean(char **save, ssize_t nl_index)
{
	char	*res;
	char	*temp;

	res = malloc(sizeof(char) * (nl_index + 2));
	if (!res)
		return (NULL);
	ft_memcpy(res, *save, nl_index + 1);
	res[nl_index + 1] = '\0';
	temp = ft_strdup(&(*save)[nl_index + 1]);
	free(*save);
	if (!temp || temp[0] == '\0')
	{
		free(temp);
		*save = NULL;
	}
	else
		*save = temp;
	return (res);
}

static char	*ft_add_buffer(char *save, char *buffer, ssize_t n_bytes)
{
	char	*temp;

	if (save == NULL)
		return (ft_strjoin("", buffer, n_bytes));
	temp = ft_strjoin(save, buffer, n_bytes);
	if (!temp)
		return (NULL);
	free(save);
	save = temp;
	return (save);
}

static char	*put_last_line(char **save)
{
	char	*res;

	res = ft_strdup(*save);
	free(*save);
	*save = NULL;
	return (res);
}

static char	*ft_return_values(int flag, char *buffer, char **save, int fd)
{
	free(buffer);
	if (flag == 1)
	{
		return (ft_re_and_clean(&(save[fd]), ft_nl(save[fd])));
	}
	else if (flag == 2)
	{
		return (put_last_line(&(save[fd])));
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	char		*buffer;
	static char	*save[1024];
	ssize_t		n_bytes;

	buffer = malloc(BUFFER_SIZE);
	if (ft_nl(save[fd]) != -1)
		return (ft_return_values(1, buffer, save, fd));
	n_bytes = read(fd, buffer, BUFFER_SIZE);
	while (n_bytes > 0)
	{
		save[fd] = ft_add_buffer(save[fd], buffer, n_bytes);
		if (ft_nl(save[fd]) != -1)
			return (ft_return_values(1, buffer, save, fd));
		n_bytes = read(fd, buffer, BUFFER_SIZE);
	}
	if (n_bytes < 0 && save[fd])
		free(save[fd]);
	if (ft_nl(save[fd]) != -1 && n_bytes != -1)
		return (ft_return_values(1, buffer, save, fd));
	if (save[fd] != NULL && save[fd][0] != '\0' && n_bytes != -1)
		return (ft_return_values(2, buffer, save, fd));
	save[fd] = NULL;
	free(buffer);
	return (NULL);
}
// Uncomment the main function to test the get_next_line function with a filename and a number of lines to read.

/*
#include <stdio.h>
#include <fcntl.h>

int	main(int ac, char **av)
{
	int		i;
	char	*res;
	int		fd;
	char	*res2;

	i = 0;
	if (ac != 3)
		return (-1);
	fd = open(av[1], O_RDONLY);
	if (fd != -1)
	{
		while (i++ < atoi(av[2]))
		{
			res = get_next_line(fd);
			if (!res)
			{
				printf("======NULL à la ligne%d======\n", i);
				free(res);
				break ;
			}
			else
			{
				printf("%d\t:|%s", i, res);
				free(res);
			}
		}
	}
	else
		printf("Error opening file\n");
	close(fd);
	return (0);
}*/