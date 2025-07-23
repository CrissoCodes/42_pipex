/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 03:20:44 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/23 16:23:33 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_UTILS_H
# define PIPEX_UTILS_H

char	***parse_cmds(char **argv, int argc);
int		write_pipe_to_outfile(int pipefd[2], char *file_path);
int		execute_command(char **cmd_args, int pipefd[2][2]);
void	move_pipe(int pipefd[2][2]);
void	close_pipe(int pipefd[2][2]);
void	free_arr(char	***arr);
void	free_arr_arr(char	****arr);

#endif
