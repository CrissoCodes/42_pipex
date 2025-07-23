/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/22 22:53:16 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>

static int	put_error(char *str) // This can be replaced with the comma operator on return
{
	perror(str);
	return (1);
}

static int	check_args(int argc)
{
	if (argc < 3) //(argc < 5)
	{
		ft_putendl_fd("Not enough arguments. \
(usage: ./pipex <infile> <cmd1> <cmd2> <outfile>)", 2);
		exit(1);
	}
	return (0);
}

static void	move_pipe(int pipefd[2][2])
{
	close(pipefd[0][0]);
	close(pipefd[0][1]);
	pipefd[0][0] = pipefd[1][0];
	pipefd[0][1] = pipefd[1][1];
}

int	main(int argc, char const *argv[])
{
	char	***cmd_arr;
	int		pipefd[2][2];
	pid_t	cpid;
	ssize_t	tmp;
	int		wstatus;

	check_args(argc);
	cmd_arr = parse_cmds((char **)argv, argc);
	if (!cmd_arr)
		return (1);
	if (pipe(pipefd[0]) == -1)
		return (put_error("Error creating the pipe"));
	tmp = 0;
	while (tmp < argc - 3)
	{
		if (pipe(pipefd[1]) == -1)
			return (put_error("Error creating the pipe"));
		cpid = fork();
		if (cpid == -1)
			return (put_error("Error forking"));
		if (cpid == 0)
		{
			//ft_putendl_fd("Hello! I am a child!", 1); // Remove
			wstatus = execute_command(cmd_arr[tmp + 1], pipefd);
			free_arr_arr(&cmd_arr);
			return (wstatus);
		}
		else if (tmp == 0)
		{
			//ft_putendl_fd("Hello! I am the parent on first loop!", 1); // Remove
			write_infile_to_pipe(pipefd[0], (char *)argv[1]);
		}
		//ft_printf("Hello! I am the parent watching! %i\n", cpid); // Remove
		move_pipe(pipefd);
		tmp++;
		wait(&wstatus);
	}
	//ft_putendl_fd((char *)argv[argc - 1], 1); // Remove
	tmp = write_pipe_to_outfile(pipefd[0], (char *)argv[argc - 1]);
	free_arr_arr(&cmd_arr);
	if (tmp)
		return (1);
	return (WEXITSTATUS(wstatus));
}
