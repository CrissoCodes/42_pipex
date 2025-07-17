/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/17 23:51:05 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>

static int	put_error(char *str)
{
	perror(str);
	return (1);
}

/*static ssize_t	spawn_children(size_t n_children, pid_t **cpids)
{
	ssize_t	tmp;

	*cpids = (pid_t *)ft_calloc(n_children, sizeof(pid_t));
	if (!(*cpids))
	{
		perror("Error allocating memory");
		return(-1);
	}
	tmp = 0;
	while ((tmp == 0 || (*cpids)[tmp - 1] != 0) && tmp < n_children)
	{
		ft_putendl_fd("Spawn child!", 1); // Remove
		(*cpids)[tmp] = fork();
		tmp++;
		wait(NULL);
	}
	if ((*cpids)[tmp - 1] != 0)
		return (0);
	return(tmp);
}*/

int	main(int argc, char const *argv[])
{
	int	pipefd[2][2];
	//pid_t	*cpids;
	pid_t	cpid;
	ssize_t	tmp;

	if (argc < 3)//(argc < 5)
	{
		ft_putendl_fd("Not enough arguments. \
(usage: ./pipex <infile> <cmd1> <cmd2> <outfile>)", 2);
		return (1);
	}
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
			ft_putendl_fd("Hello! I am a child!", 1); // Remove
			execute_command((char *)argv[2 + tmp], pipefd);
		}
		else if (tmp == 0)
		{
			ft_putendl_fd("Hello! I am the parent on first loop!", 1); // Remove
			write_infile_to_pipe(pipefd[0], (char *)argv[1]);
		}
		//ft_printf("Hello! I am the parent watching! %i\n", cpid); // Remove
		close(pipefd[0][0]);
		close(pipefd[0][1]);
		pipefd[0][0] = pipefd[1][0];
		pipefd[0][1] = pipefd[1][1];
		tmp++;
		wait(NULL);
	}
	// Write from pipe to outfile
	read_from_pipe(pipefd[0]);



	/*tmp = spawn_children(argc - 3, &cpids);
	if (tmp != 0)
		ft_putendl_fd("Hello! I am a child!", 1); // Remove
	if (tmp == 0)
	{
		ft_putendl_fd("Hello! I am the parent!", 1); // Remove
		parent_stuff(argc, argv); // Develop
	}*/
	return (0);
}
