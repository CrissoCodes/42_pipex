/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_infile.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 18:28:44 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/10 18:48:49 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

ssize_t	read_full_file(char **file_content, int fd)
{
	char	*buff_read;
	ssize_t	bytes_read;
	ssize_t	file_len;

	bytes_read = 1024;
	while (bytes_read == 1024)
	{
		buff_read = (char *) malloc(bytes_read + 1);

	}

}
