/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/14 17:27:51 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

static ssize_t	spawn_children(size_t n_children, pid_t **cpids)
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
	}
	if ((*cpids)[tmp - 1] != 0)
		return (0);
	return(tmp);
}

int	main(int argc, char const *argv[])
{
	pid_t	*cpids;
	ssize_t	tmp;

	if (argc < 3)//(argc < 5)
	{
		ft_putendl_fd("Not enough arguments. \
(usage: ./pipex <infile> <cmd1> <cmd2> <outfile>)", 2);
		return (1);
	}
	tmp = spawn_children(argc - 3, &cpids);
	if (tmp != 0)
		ft_putendl_fd("Hello! I am a child!", 1); // Remove
	if (tmp == 0)
	{
		ft_putendl_fd("Hello! I am the parent!", 1); // Remove
		parent_stuff(argc, argv); // Develop
	}
	return (0);
}
