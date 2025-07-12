/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_infile.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crirodr2 <crirodr2@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 18:28:44 by crirodr2          #+#    #+#             */
/*   Updated: 2025/07/12 07:48:22 by crirodr2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

static const size_t	g_read_size = 1024;

static ssize_t	safe_read(int	fd, char **buff_read)
{
	char			*buff_read;
	ssize_t			tmp;

	buff_read = (char *) ft_calloc(g_read_size + 1, sizeof(char));
	if (!buff_read)
		return (-1);
	tmp = 0;
	while (tmp <= g_read_size)
		buff_read[tmp++] = '\0';
	tmp = read(fd, buff_read, g_read_size);
	if (tmp < 0)
	{
		free(buff_read);
		*buff_read = NULL;
		return (-1);
	}
	return (tmp);
}

static ssize_t	file_to_lst(t_list	**content_buff, int fd)
{
	t_list			*last_node;
	char			*buff_read;
	ssize_t			bytes_read;
	size_t			n_buffs;

	*content_buff = ft_lstnew(NULL);
	last_node = *content_buff;
	bytes_read = g_read_size;
	n_buffs = 0;
	while (bytes_read == g_read_size)
	{
		bytes_read = safe_read(fd, *buff_read);
		ft_lstadd_back(&last_node, ft_lstnew(buff_read));
		if (!buff_read || !last_node || !last_node->next)
		{
			perror("Error reading the file to memory"); // Check I don't use extra functions between error and msg
			free(buff_read);
			ft_lstclear(content_buff, free);
			return (-1);
		}
		last_node = last_node->next;
		n_buffs++;
	}
	last_node = *content_buff; // Because l.48; Contradicting l.81*82
	*content_buff = (*content_buff)->next;
	ft_lstdelone(last_node, free);
	return ((n_buffs - 1) * g_read_size + bytes_read);
}

static char	*list_join(t_list *list, ssize_t str_len)
{
	char	*full_str;
	size_t	ind_l;
	size_t	ind_b;

	if (str_len < 0)
		return (NULL);
	full_str = (char *) ft_calloc(str_len + 1, sizeof(char));
	if (!full_str)
		return (NULL);
	if (!list->content) // Because l.48; Contradicting l.66-68
		list = list->next;
	while (list)
	{
		ind_b = 0;
		while (list->content && (list->next && ind_b < g_read_size) ||
			(ind_b < (str_len % g_read_size)))
			full_str[ind_l++] = ((char *)(list->content))[ind_b++];
		list = list->next;
	}
	full_str[ind_l] = '\0';
	return (full_str);
}

ssize_t	read_full_file(char **file_content, char *path_to_file)
{
	int		fd;
	t_list	*content_lst;
	ssize_t	file_len;

	*file_content = NULL;
	fd = access(path_to_file, R_OK);
	if (fd == 0)
		fd = open(path_to_file, O_RDONLY);
	if (fd < 0)
	{
		perror("Could not open fdf map file");
		return (1);
	}
	file_len = file_to_lst(&content_lst, fd); // Err = -1
	*file_content = list_join(content_lst, file_len); // Err = Null
	ft_lstclear(content_lst, free);
	if (*file_content == NULL && file_len != -1)
		file_len = -1;
	return (file_len);
}
