/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jducamp <jamy.ducamp@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:31:33 by jducamp           #+#    #+#             */
/*   Updated: 2026/04/27 21:54:16 by jducamp          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

t_list	*clean_list(t_list *list)
{
	t_list			*new;
	unsigned int	i;

	new = NULL;
	while (list)
	{
		i = 0;
		while (i < list->size)
		{
			if (list->data[i++] == '\n')
			{
				if (i < list->size)
					append_list(&new, &list->data[i], list->size - i);
				list = list->next;
				while (list)
				{
					append_list(&new, list->data, list->size);
					list = list->next;
				}
				return (new);
			}
		}
		list = list->next;
	}
	return (NULL);
}

void	read_list(int fd, t_list **list, char *buffer)
{
	int	bytes;
	int	found;
	int	i;

	found = 0;
	while (!found)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		append_list(list, buffer, bytes);
		i = 0;
		while (i < bytes)
		{
			if (buffer[i] == '\n')
			{
				found = 1;
				break ;
			}
			i++;
		}
	}
}

char	*get_next_line(int fd)
{
	char			*buffer;
	char			*line;
	static t_list	*list;
	t_list			*new_list;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read_list(fd, &list, buffer);
	free(buffer);
	if (!list)
		return (NULL);
	line = malloc(len_list(list) + 1);
	if (!line)
		return (NULL);
	copy_list(list, line);
	new_list = clean_list(list);
	free_list(list);
	list = new_list;
	return (line);
}
/*#include <stdio.h>
#include <fcntl.h>
int main()
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s\n", line);
        free(line);
    }
    close(fd);
    return (0);
}*/
