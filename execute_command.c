/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:41:25 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/22 19:31:28 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

extern char	**environ;
//Enviroment

static char	**get_path(void)
{
	char	**path;
	size_t	ind;

	ind = 0;
	while (environ && environ[ind] && ft_strncmp(environ[ind], "PATH=", 5))
		ind++;
	if (!environ || !environ[ind])
		return (NULL);
	//ft_putendl_fd(environ[ind], 2); // Remove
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
	//ft_putendl_fd(root, 2); // Remove
	//ft_putendl_fd(branch, 2); // Remove
	//ft_putendl_fd(path, 2); // Remove
	return (path);
}

static void	close_pipe(int pipefd[3][2])
{
	close(pipefd[0][0]);
	close(pipefd[0][1]);
	close(pipefd[1][0]);
	close(pipefd[1][1]);
	close(pipefd[2][0]);
	close(pipefd[2][1]);
}

int	execute_command(char **cmd_args, int pipefd[3][2])
{
	char	**path;
	char	*cmd;
	size_t	tmp;
	int		fd_err;

	//ft_putendl_fd(cmd_args[0], 1); // Remove
	fd_err = dup(pipefd[2][1]);
	if (dup2(pipefd[1][1], STDOUT_FILENO) == -1
		|| dup2(pipefd[0][0], STDIN_FILENO) == -1
		|| fd_err == -1)
	{
		perror("Error bridging stdin/out to the pipe");
		close_pipe(pipefd);
		return (1);
	}
	close_pipe(pipefd);
	// Cannot parse command here. I would need to free after exec :/ <-- THIS IS A FUCKING LIE
	path = NULL;
	cmd = NULL;
	if (cmd_args[0][0] == '/' || cmd_args[0][0] == '.')
		cmd = cmd_args[0];
	else
	{
		path = get_path();
		tmp = 0;
		while (path && path[tmp])
		{
			cmd = path_join(path[tmp], cmd_args[0]);
			//ft_putendl_fd(cmd, 2); // Remove
			if (!access(cmd, X_OK))
				break ;
			free(cmd);
			cmd = NULL;
			tmp++;
		}
	}
	if (cmd)
		execve(cmd, cmd_args, environ);
	else
		ft_putendl_fd("No cmd", 2); // Remove
	perror("Error executing the command"); // Remove
	if (write(fd_err, "\001", 1) != 1)
		perror("Error piping exit status");
	close(fd_err);
	free(cmd);
	free_arr(&path);
	return (1);
}
