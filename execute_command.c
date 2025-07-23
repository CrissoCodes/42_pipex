/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:41:25 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 00:27:24 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

//Enviroment
extern char	**environ;

static void	close_pipe(int pipefd[2][2])
{
	if (pipefd[0][0] != -1)
		close(pipefd[0][0]);
	if (pipefd[0][1] != -1)
		close(pipefd[0][1]);
	if (pipefd[1][0] != -1)
		close(pipefd[1][0]);
	if (pipefd[1][1] != -1)
		close(pipefd[1][1]);
}

static char	**get_path(void)
{
	char	**path;
	size_t	ind;

	ind = 0;
	while (environ && environ[ind] && ft_strncmp(environ[ind], "PATH=", 5))
		ind++;
	if (!environ || !environ[ind])
		return (NULL);
	path = ft_split((environ[ind] + 5), ':');
	return (path);
}

static char	*path_join(char *root, char *branch)
{
	char	*path;
	size_t	len_root;
	size_t	len_branch;

	len_root = ft_strlen(root);
	len_branch = ft_strlen(branch);
	path = ft_calloc(len_root + len_branch + 2, sizeof(char));
	if (!path)
		return (perror("Error allocating memory"), NULL);
	ft_strlcpy(path, root, len_root + 1);
	path[len_root] = '/';
	ft_strlcat(path, branch, len_branch + len_root + 2);
	return (path);
}

static char	*find_cmd_path(char *cmd_name)
{
	char	**path;
	char	*cmd_path;
	size_t	tmp;

	if (cmd_name[0] == '/' || cmd_name[0] == '.')
		return (cmd_name);
	cmd_path = NULL;
	path = get_path();
	tmp = 0;
	while (path && path[tmp])
	{
		cmd_path = path_join(path[tmp], cmd_name);
		if (!access(cmd_path, X_OK))
			break ;
		free(cmd_path);
		cmd_path = NULL;
		tmp++;
	}
	free_arr(&path);
	return (cmd_path);
}

int	execute_command(char **cmd_args, int pipefd[2][2])
{
	char	*cmd;

	if (dup2(pipefd[1][1], STDOUT_FILENO) == -1
		|| dup2(pipefd[0][0], STDIN_FILENO) == -1)
	{
		perror("Error bridging stdin/out to the pipe");
		close_pipe(pipefd);
		return (1);
	}
	close_pipe(pipefd);
	if (!cmd_args[0])
		return (ft_putendl_fd("Error: empty command", 2), 1);
	cmd = find_cmd_path(cmd_args[0]);
	if (cmd)
	{
		execve(cmd, cmd_args, environ);
		perror("Error executing the command");
	}
	else
	{
		ft_putstr_fd("Error: command not found: ", 2);
		ft_putendl_fd(cmd_args[0], 2);
	}
	free(cmd);
	return (127);
}
