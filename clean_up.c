/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 06:06:14 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 16:40:34 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>
#include <unistd.h>

void	move_pipe(int pipefd[2][2])
{
	if (pipefd[0][0] != -1)
		close(pipefd[0][0]);
	if (pipefd[0][1] != -1)
		close(pipefd[0][1]);
	pipefd[0][0] = pipefd[1][0];
	pipefd[0][1] = pipefd[1][1];
}

void	close_pipe(int pipefd[2][2])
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

void	free_arr(char	***arr)
{
	size_t	i;

	if (!(*arr))
		return ;
	i = 0;
	while ((*arr)[i])
		free((*arr)[i++]);
	free(*arr);
	*arr = NULL;
}

void	free_arr_arr(char	****arr)
{
	size_t	i;

	if (!(*arr))
		return ;
	i = 0;
	while ((*arr)[i])
		free_arr(&((*arr)[i++]));
	free(*arr);
	*arr = NULL;
}
