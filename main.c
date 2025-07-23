/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 16:56:11 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>

static char	***get_args(int argc, char const **argv)
{
	char	***cmd_arr;

	if (argc < 4)
	{
		ft_putendl_fd("Not enough arguments. \
(usage: ./pipex <infile> <cmd1> ... <cmdN> <outfile>)", 2);
		exit(1);
	}
	cmd_arr = parse_cmds((char **)argv, argc);
	if (!cmd_arr)
		exit(1);
	return (cmd_arr);
}

static pid_t	spawn_child(int pipefd[2][2], char ****arr_to_free)
{
	pid_t	cpid;

	if (pipe(pipefd[1]) == -1)
	{
		perror("Error creating the pipe");
		free_arr_arr(arr_to_free);
		exit(1);
	}
	cpid = fork();
	if (cpid == -1)
	{
		perror("Error forking");
		free_arr_arr(arr_to_free);
		exit(1);
	}
	return (cpid);
}

static void	exec_and_exit(char **cmd_args, int pipefd[2][2],
	char ****arr_to_free)
{
	int	wstatus;

	wstatus = execute_command(cmd_args, pipefd);
	free_arr_arr(arr_to_free);
	exit(wstatus);
}

static void	move_pipe(int pipefd[2][2])
{
	if (pipefd[0][0] != -1)
		close(pipefd[0][0]);
	if (pipefd[0][1] != -1)
		close(pipefd[0][1]);
	pipefd[0][0] = pipefd[1][0];
	pipefd[0][1] = pipefd[1][1];
}

int	main(int argc, char const *argv[])
{
	char	***cmd_arr;
	int		pipefd[2][2];
	pid_t	cpid;
	int		tmp;
	int		wstatus;

	cmd_arr = get_args(argc, argv);
	pipefd[0][1] = -1;
	pipefd[0][0] = open((char *)argv[1], O_RDONLY);
	if (pipefd[0][0] < 0)
		perror("Could not open infile");
	tmp = 0;
	while (tmp++ < argc - 3)
	{
		cpid = spawn_child(pipefd, &cmd_arr);
		if (cpid == 0)
			exec_and_exit(cmd_arr[tmp], pipefd, &cmd_arr);
		move_pipe(pipefd);
		wait(&wstatus);
	}
	free_arr_arr(&cmd_arr);
	if (write_pipe_to_outfile(pipefd[0], (char *)argv[argc - 1]))
		return (1);
	return (WEXITSTATUS(wstatus));
}
