/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:41:25 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/16 20:41:26 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>
#include <stdlib.h>

extern char **environ;
//Enviroment
void	execute_command(char *cmd)
{
	char	*args[] = {"/usr/bin/ls", NULL};
	//parse_command()
	execve(args[0], args, environ);
	ft_putendl_fd("Why am I even here?", 2); // Should I leave this as a failsafe?
	exit(1); // Should I leave this as a failsafe?
}
