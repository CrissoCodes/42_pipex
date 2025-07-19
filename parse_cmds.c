/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cmds.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 15:14:10 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/19 15:14:10 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdio.h>

static char	*strchr_set(char *str, char *set)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (ft_strchr(set, str[i]))
			return (&(str[i]));
	}
	return (NULL);
}

static char	**split_args(char *args_str)
{
	// AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAaaa
}

char	***parse_cmds(char **argv, int argc)
{
	char	***cmd_arr;
	size_t	tmp;

	cmd_arr = ft_calloc(argc, sizeof(char **));
	if (!cmd_arr)
	{
		perror("Error allocating memory");
		return (NULL);
	}
	cmd_arr[argc - 1] = NULL;
	tmp = 0;
	while (tmp < argc - 1)
	{
		cmd_arr[tmp] = split_args(argv[tmp + 1]);
	}
	return (cmd_arr);
}
