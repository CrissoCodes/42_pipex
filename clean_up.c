/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 06:06:14 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/20 06:06:14 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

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
