/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:41:25 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/18 20:49:50 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

extern char	**environ;
//Enviroment

/*static char	**get_path()
{

}*/

static void	close_pipe(int pipefd[2][2])
{
	close(pipefd[0][0]);
	close(pipefd[0][1]);
	close(pipefd[1][0]);
	close(pipefd[1][1]);
}

int	execute_command(char **cmd_args, int pipefd[2][2])
{
	char	*args[] = {"/usr/bin/ca", "-E", NULL}; //{"./tests/test_cmd.out", NULL};
	int		tmp;

	ft_putendl_fd(cmd_args[0], 1); // Remove
	if (dup2(pipefd[1][1], STDOUT_FILENO) == -1
		|| dup2(pipefd[0][0], STDIN_FILENO) == -1)
	{
		perror("Error bridging stdin/out to the pipe");
		close_pipe(pipefd);
		exit(1);
	}
	//ft_putendl_fd(cmd, 2); // Remove;
	//ft_putendl_fd("coso1", 1); // Remove
	//ft_putendl_fd("coso2", 2); // Remove
	close_pipe(pipefd);
	// Cannot parse command here. I would need to free after exec :/
	execve(args[0], args, environ);
	perror("Error executing the command"); // Remove
	return (1);
}
