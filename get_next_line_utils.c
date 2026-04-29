/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jducamp <jamy.ducamp@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:31:44 by jducamp           #+#    #+#             */
/*   Updated: 2026/04/27 21:39:49 by jducamp          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

int	new_line(t_list *list)
{
	unsigned int	i;

	while (list)
	{
		i = 0;
		while (i < list->size)
		{
			if (list->data[i] == '\n')
				return (1);
			i++;
		}
		list = list->next;
	}
	return (0);
}

void	append_list(t_list **list, char *buffer, unsigned int size)
{
	t_list			*new;
	t_list			*tmp;
	unsigned int	i;

	new = malloc(sizeof(t_list));
	if (!new)
		return ;
	i = 0;
	while (i < size)
	{
		new->data[i] = buffer[i];
		i++;
	}
	new->size = size;
	new->next = NULL;
	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

unsigned int	len_list(t_list *list)
{
	unsigned int	len;
	unsigned int	i;

	len = 0;
	while (list)
	{
		i = 0;
		while (i < list->size)
		{
			len++;
			if (list->data[i] == '\n')
				return (len);
			i++;
		}
		list = list->next;
	}
	return (len);
}

void	copy_list(t_list *list, char *line)
{
	unsigned int	i;
	int				j;

	j = 0;
	while (list)
	{
		i = 0;
		while (i < list->size)
		{
			line[j] = list->data[i];
			if (list->data[i] == '\n')
			{
				line[j++] = '\n';
				line[j] = '\0';
				return ;
			}
			j++;
			i++;
		}
		list = list->next;
	}
	line[j] = '\0';
}

void	free_list(t_list *list)
{
	t_list	*tmp;

	while (list)
	{
		tmp = list->next;
		free(list);
		list = tmp;
	}
}
