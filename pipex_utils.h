/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 03:20:44 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/16 20:38:45 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_UTILS_H
# define PIPEX_UTILS_H
# include <sys/types.h>

int	parent_stuff(int argc, const char *argv[]);
ssize_t	read_full_file(char **file_content, char *path_to_file);
void	execute_command(char *cmd);

#endif
