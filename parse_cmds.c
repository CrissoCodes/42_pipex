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

#include "pipex_utils.h"
#include "libft.h"
#include <stdio.h>
#include <stdlib.h>

static char	subprocess_quotes(char *str, char *result)
{
	size_t	i;
	size_t	j;
	char	quote;

	i = 0;
	j = 0;
	quote = 0;
	while (str[i] != '\0')
	{
		if (!quote && (str[i] == '\"' || str[i] == '\''))
			quote = str[i];
		else if (quote && str[i] == quote)
			quote = 0;
		else if (quote && str[i] == ' ')
			result[j++] = quote;
		else
			result[j++] = str[i];
		i++;
	}
	result[i] = '\0';
	return (quote);
}

static char	*digest_quotes(char *str)
{
	char	*result;
	char	quote;

	result = ft_calloc(ft_strlen(str) + 1, sizeof(char));
	if (!result)
	{
		perror("Error allocating memory");
		return (NULL);
	}
	quote = subprocess_quotes(str, result);
	if (quote)
	{
		free(result);
		ft_putendl_fd("Error: unmatched '\"' or '\''", 2);
		return (NULL);
	}
	return (result);
}

static void	tr_back_to_spaces(unsigned int index, char *position)
{
	index = 0;
	if (*position == '\"' || *position == '\'') // This should only occurr with the correct quotes :/
		*position = ' ';
}

static char	**split_args(char *args_str)
{
	char	*digest;
	char	**args_arr;
	size_t	ind;

	digest = digest_quotes(args_str);
	if (!digest)
		return (NULL);
	args_arr = ft_split(digest, ' ');
	free(digest);
	if (!args_arr)
	{
		perror("Error allocating memory");
		return (NULL);
	}
	ind = 0;
	while (args_arr[ind])
	{
		ft_striteri(args_arr[ind], tr_back_to_spaces);
		ind++;
	}
	return (args_arr);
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
		if (!cmd_arr[tmp])
		{
			tmp = 0;
			while (cmd_arr[tmp])
				free_arr(&(cmd_arr[tmp++]));
			free(cmd_arr);
			return (NULL);
		}
		tmp++;
	}
	return (cmd_arr);
}
