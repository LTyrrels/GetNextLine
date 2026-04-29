/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jducamp <jamy.ducamp@learner.42.tech>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:31:53 by jducamp           #+#    #+#             */
/*   Updated: 2026/04/27 07:35:27 by jducamp          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

typedef struct s_list
{
	char			data[BUFFER_SIZE];
	unsigned int	size;
	struct s_list	*next;
}	t_list;

int				new_line(t_list *list);
void			append_list(t_list **list, char *buffer, unsigned int size);
void			copy_list(t_list *list, char *line);
void			free_list(t_list *list);
unsigned int	len_list(t_list *list);
char			*get_next_line(int fd);
t_list			*clean_list(t_list *list);
#endif
