/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 03:20:44 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/22 17:27:28 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_UTILS_H
# define PIPEX_UTILS_H
# include <sys/types.h>

//int		parent_stuff(int argc, const char *argv[]);
char	***parse_cmds(char **argv, int argc);
int		write_infile_to_pipe(int pipefd[2], char *file_path);
int		write_pipe_to_outfile(int pipefd[2], char *file_path);
ssize_t	read_full_file(char **file_content, char *path_to_file);
int		execute_command(char **cmd_args, int pipefd[3][2]);
int		read_from_pipe(int pipefd[2]);
void	free_arr(char	***arr);
void	free_arr_arr(char	****arr);

#endif
