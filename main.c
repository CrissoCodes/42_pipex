/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/14 13:49:32 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_utils.h"
#include "libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int	main(int argc, char const *argv[])
{
	char	*infile;
	int		fd_out;
	ssize_t	tmp;

	if (argc < 3)//(argc < 5)
	{
		ft_putendl_fd("Not enough arguments. \
(usage: ./pipex <infile> <cmd1> <cmd2> <outfile>)", 2);
		return (1);
	}
	/*tmp = access((char *)argv[argc - 1], W_OK);
	if (tmp == 0)
		ft_putendl_fd("File can be accessed", 1);
	else
		perror("File can't be accessed");*/
	fd_out = open((char *)argv[argc - 1], O_RDWR | O_CREAT);
	if (fd_out < 0)
	{
		perror("Outfile can't be opened");
		return (1);
	}
	tmp = read_full_file(&infile, (char *)argv[1]);
	if (tmp < 0)
	{
		close(fd_out);
		return (1);
	}
	//ft_printf("[%s]\n", infile); // Remove
	write(fd_out, infile, tmp);
	close(fd_out);
	return (0);
}
