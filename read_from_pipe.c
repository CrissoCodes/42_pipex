/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_from_pipe.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 21:54:26 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/17 23:30:32 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	read_from_pipe(int pipefd[2])
{
	char buf;

	if (close(pipefd[1]) == -1) /* Close unused write end */
		return (1);

	//ft_putchar_fd('a', 1);
	while (read(pipefd[0], &buf, 1) > 0) // If nothing is writen to the pipe it will wait forever
	{
		//ft_putchar_fd('a', 1);
		if (write(STDOUT_FILENO, &buf, 1) != 1)
			return (1);
	}
	if (write(STDOUT_FILENO, "\n", 1) != 1)
		return (1);
	if (close(pipefd[0]) == -1)
		return (1);
	return (0);
}
