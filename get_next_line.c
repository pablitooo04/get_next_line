/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pdauga <pdauga@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 10:07:39 by pdauga            #+#    #+#             */
/*   Updated: 2025/11/17 16:48:29 by pdauga           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

ssize_t	ft_read_file(int fd, char *buffer, ssize_t buffer_size)
{
	ssize_t	n_bytes;

	n_bytes = read(fd, buffer, buffer_size);
	return (n_bytes);
}

char	*ft_return_and_clean(char **save, ssize_t nl_index)
{
	char	*res;
	char	*temp;

	res = malloc(sizeof(char) * (nl_index + 2));
	if (!res)
		return (NULL);
	ft_memcpy(res, *save, nl_index + 1);
	res[nl_index + 1] = '\0';
	temp = ft_strdup(&(*save)[nl_index + 1]);
	if (!temp)
	{
		free(res);
		return (NULL);
	}
	free(*save);
	*save = temp;
	return (res);
}

char	*ft_add_buffer(char *save, char *buffer, ssize_t n_bytes)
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

char	*put_last_line(char *save)
{
	char	*res;

	res = ft_strdup(save);
	if (!res)
		return (NULL);
	free(save);
	return (res);
}

char	*get_next_line(int fd)
{
	char		buffer[BUFFER_SIZE];
	static char	*save;
	ssize_t		n_bytes;
	ssize_t		nl_index;

	if (save && save[0] && ft_nl_in_save(save) != -1)
		return (ft_return_and_clean(&save, ft_nl_in_save(save)));
	n_bytes = ft_read_file(fd, buffer, BUFFER_SIZE);
	nl_index = ft_nl_in_save(save);
	while (nl_index == -1 && n_bytes > 0)
	{
		save = ft_add_buffer(save, buffer, n_bytes);
		if (!save)
			return (NULL);
		nl_index = ft_nl_in_save(save);
		if (nl_index != -1)
			return (ft_return_and_clean(&save, nl_index));
		n_bytes = ft_read_file(fd, buffer, BUFFER_SIZE);
	}
	if (nl_index != -1)
		return (ft_return_and_clean(&save, nl_index));
	if (save != NULL && save[0] != '\0')
		return (put_last_line(save));
	free(save);
	return (NULL);
}

int	main(int ac, char **av)
{
	int		i;
	char	*res;
	int		fd;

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
				printf("%d\n", i);
				break ;
			}
			printf("%s",res);
			if (res)
				free(res);
		}
	}
	close(fd);
	return (0);
}
