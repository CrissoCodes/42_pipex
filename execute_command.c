/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:41:25 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/18 15:27:30 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdlib.h>

extern char	**environ;
//Enviroment

void	execute_command(char *cmd, int pipefd[2][2])
{
	char	*args[] = {"/usr/bin/cat", NULL}; //{"./tests/test_cmd.out", NULL};
	int		tmp;

	ft_putendl_fd(cmd, 1); // Remove
	dup2(pipefd[1][1], STDOUT_FILENO);
	ft_putendl_fd(cmd, 2); // Remove
	dup2(pipefd[0][0], STDIN_FILENO);
	ft_putendl_fd("coso1", 1); // Remove
	ft_putendl_fd("coso2", 2); // Remove
	close(pipefd[0][0]);
	close(pipefd[0][1]);
	close(pipefd[1][0]);
	close(pipefd[1][1]);
	//if(read_from_pipe(pipefd) != 0)
	//	ft_putendl_fd("Error reading from pipe", 2);
	//parse_command()
	execve(args[0], args, environ);
	ft_putendl_fd("Why am I even here?", 2); // Should I leave this as a failsafe?
	exit(1); // Should I leave this as a failsafe?
}
