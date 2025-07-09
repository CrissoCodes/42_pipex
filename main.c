/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:17:09 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/09 18:23:41 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	main(int argc, char const *argv[])
{
	if (argc < 5)
	{
		ft_putendl_fd("Not enough arguments. \
			(usage: ./pipex <infile> <cmd1> <cmd2> <outfile>)", 2);
		return (1);
	}
	return (0);
}
