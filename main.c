/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 16:40:13 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>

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

static int	direct_pipe_to_outfile(int pipefd[2], char *file_path)
{
	pipefd[0] = -1;
	pipefd[1] = open(file_path, (O_CREAT | O_WRONLY | O_TRUNC),
			(S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH));
	if (pipefd[1] < 0)
		return (perror("Outfile can't be opened"), 1);
	return (0);
}

static void	spawn_child(int pipefd[2][2], char **cmd_args, char ****arr_to_free)
{
	pid_t	cpid;
	int		exit_status;

	cpid = fork();
	if (cpid == -1)
	{
		perror("Error forking");
		free_arr_arr(arr_to_free);
		exit(1);
	}
	if (cpid == 0)
	{
		exit_status = execute_command(cmd_args, pipefd);
		free_arr_arr(arr_to_free);
		exit(exit_status);
	}
}

int	main(int argc, char const *argv[])
{
	char	***cmd_arr;
	int		pipefd[2][2];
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
		if (tmp != argc - 3 && pipe(pipefd[1]) == -1)
			return (perror("Error creating the pipe"),
				free_arr_arr(&cmd_arr), 1);
		else
			direct_pipe_to_outfile(pipefd[1], (char *)argv[argc - 1]);
		spawn_child(pipefd, cmd_arr[tmp], &cmd_arr);
		move_pipe(pipefd);
		wait(&wstatus);
	}
	close_pipe(pipefd);
	free_arr_arr(&cmd_arr);
	return (WEXITSTATUS(wstatus));
}
