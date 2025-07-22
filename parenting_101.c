/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parenting_101.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 16:49:13 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/18 18:35:22 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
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
int	write_pipe_to_outfile(int pipefd[2], char *file_path)
{
	const size_t	buff_size = 1024;
	char			*buff;
	int				fd_out;
	ssize_t			tmp;

	close(pipefd[1]);
	fd_out = open(file_path, O_CREAT|O_WRONLY|O_TRUNC); // O_WRONLY or O_RDWR for correct permissions?
	if (fd_out < 0)
	{
		perror("Outfile can't be opened");
		return (1);
	}
	buff = ft_calloc(buff_size, sizeof(char));
	if (!buff)
	{
		perror("Error allocating memory");
		return (1);
	}
	tmp = read(pipefd[0], buff, buff_size);
	while (tmp > 0)
	{
		if (write(fd_out, buff, tmp) != tmp)
		{
			perror("Error writing to outfile");
			free(buff);
			return (1);
		}
		tmp = read(pipefd[0], buff, buff_size);
	}
	close(pipefd[0]);
	free(buff);
	return (0);
}

/*int	parent_stuff(int argc, const char *argv[])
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
//	tmp = access((char *)argv[argc - 1], W_OK);
//	if (tmp == 0)
//		ft_putendl_fd("File can be accessed", 1);
//	else
//		perror("File can't be accessed");
	fd_out = open((char *)argv[argc - 1], O_RDWR | O_CREAT);
	if (fd_out < 0)
	{
		perror("Outfile can't be opened");
		return (1);
	}
	write(fd_out, infile, tmp);
	close(fd_out);
	return (0);
}*/
