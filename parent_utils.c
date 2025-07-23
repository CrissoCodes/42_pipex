/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parent_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 16:49:13 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 16:52:54 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int	write_infile_to_pipe(int pipefd[2], char *file_path)
{
	char	*infile;
	ssize_t	tmp;

	close(pipefd[0]);
	tmp = read_full_file(&infile, file_path);
	if (tmp < 0)
		return (1);
	write(pipefd[1], infile, tmp);
	close(pipefd[1]);
	free(infile);
	return (0);
}

static int	copy_to_fd(int fd_out, int fd_in)
{
	const size_t	buff_size = 1024;
	char			*buff;
	ssize_t			tmp;

	buff = ft_calloc(buff_size, sizeof(char));
	if (!buff)
		return (perror("Error allocating memory"), 1);
	tmp = read(fd_in, buff, buff_size);
	while (tmp > 0)
	{
		if (write(fd_out, buff, tmp) != tmp)
		{
			perror("Error writing to outfile");
			free(buff);
			return (1);
		}
		tmp = read(fd_in, buff, buff_size);
	}
	free(buff);
	return (0);
}

int	write_pipe_to_outfile(int pipefd[2], char *file_path)
{
	int	fd_out;
	int	err;

	close(pipefd[1]);
	fd_out = open(file_path, (O_CREAT | O_WRONLY | O_TRUNC),
			(S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH));
	if (fd_out < 0)
		return (perror("Outfile can't be opened"), 1);
	err = copy_to_fd(fd_out, pipefd[0]);
	close(pipefd[0]);
	return (err);
}
