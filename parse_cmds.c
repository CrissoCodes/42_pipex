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

static ssize_t	word_len(char *str)
{
	ssize_t	len;
	char	quote;

	quote = 0;
	len = 0;
	while ((quote || str[len] != ' ') && str[len] != '\0')
	{
		if (!quote && (str[len] == '\"' || str[len] == '\''))
			quote = str[len];
		else if (quote && str[len] == quote)
			quote = 0;
		len++;
	}
	if (quote)
	{
		ft_putendl_fd("Error: unmatched '\"' or '\''", 2);
		return (-1);
	}
	return (len);
}

static ssize_t	count_args(char *args_str)
{
	ssize_t	count;
	ssize_t	wlen;

	count = 0;
	while (*args_str != '\0')
	{
		if (*args_str != ' ')
		{
			count++;
			wlen = word_len(args_str);
			if (wlen == -1)
				return (-1);
			args_str += wlen;
		}
		else
			args_str++;
	}
	return (count);
}

static char	*cpy_arg(char *str)
{
	char	*result;
	size_t	i;
	size_t	j; // I could store both indexes in a single variable
	char	quote;

	result = ft_calloc(word_len(str) + 1, sizeof(char)); // This reserves space also for the quotes that are cut from the result
	if (!result)
	{
		perror("Error allocating memory"); // I could make this shorter reporting the error during the return with the comma operator
		return (NULL);
	}
	i = 0;
	j = 0;
	quote = 0;
	while ((quote || str[i] != ' ') && str[i] != '\0')
	{
		if (!quote && (str[i] == '\"' || str[i] == '\''))
			quote = str[i];
		else if (quote && str[i] == quote)
			quote = 0;
		else
			result[j++] = str[i];
		i++;
	}
	//result[i] = '\0'; // This is technically not necessary because ft_calloc
	return (result);
}

static char	**split_args(char *args_str)
{
	char	**arr;
	ssize_t	arg_count;
	size_t	ind;

	arg_count = count_args(args_str);
	if (arg_count == -1)
		return (NULL);
	arr = (char **)ft_calloc(arg_count + 1, sizeof(char *)); // ft_calloc sets mem to NULL
	if (!arr)
		return (NULL);
	ind = 0;
	while (ind < arg_count)
	{
		while (*args_str == ' ')
			args_str++;
		arr[ind] = cpy_arg(args_str);
		if (arr[ind] == NULL)
		{
			free_arr(&arr);
			return (NULL);
		}
		args_str += word_len(args_str);
		ind++;
	}
	return (arr);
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
			free_arr_arr(&cmd_arr);
			return (NULL);
		}
		tmp++;
	}
	return (cmd_arr);
}
