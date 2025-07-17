/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parenting_101.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 16:49:13 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/17 23:13:13 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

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

int	parent_stuff(int argc, const char *argv[])
{
	char	*infile;
	int		fd_out;
	ssize_t	tmp;

		tmp = read_full_file(&infile, (char *)argv[1]);
		if (tmp < 0)
		{
			close(fd_out);
			return (1);
		}
		//ft_printf("[%s]\n", infile); // Remove
		/*tmp = access((char *)argv[argc - 1], W_OK);
		if (tmp == 0)
			ft_putendl_fd("File can be accessed", 1);
		else
			perror("File can't be accessed");*/
		fd_out = open((char *)argv[argc - 1], O_RDWR | O_CREAT);
		if (fd_out < 0)
		{
			perror("Outfile can't be opened");
			return (1);
		}
		write(fd_out, infile, tmp);
		close(fd_out);
	return (0);
}
