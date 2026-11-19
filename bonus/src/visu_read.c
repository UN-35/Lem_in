/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_read.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static void	grow_buffer(t_visu *v, size_t len, size_t new_cap)
{
	char	*new;

	new = v_malloc(v, new_cap);
	ft_memcpy(new, v->buf, len);
	free(v->buf);
	v->buf = new;
}

static size_t	read_all(t_visu *v)
{
	size_t	len;
	size_t	cap;
	ssize_t	r;

	cap = READ_SIZE * 2;
	len = 0;
	v->buf = v_malloc(v, cap);
	r = 1;
	while (r > 0)
	{
		if (cap - len < READ_SIZE + 1)
		{
			grow_buffer(v, len, cap * 2);
			cap *= 2;
		}
		r = read(0, v->buf + len, READ_SIZE);
		if (r > 0)
			len += r;
	}
	if (r < 0)
		v_die(v, "read error");
	v->buf[len] = '\0';
	return (len);
}

static int	count_lines(const char *buf, size_t len)
{
	size_t	i;
	int		n;

	i = 0;
	n = 1;
	while (i < len)
	{
		if (buf[i] == '\n')
			n++;
		i++;
	}
	return (n);
}

/*
** Read the whole output of lem-in and split it into lines in place.
*/
void	v_read_input(t_visu *v)
{
	size_t	len;
	size_t	i;
	size_t	begin;

	len = read_all(v);
	v->lines = v_malloc(v, sizeof(char *) * count_lines(v->buf, len));
	i = 0;
	begin = 0;
	while (i < len && v->buf[i] != '\0')
	{
		if (v->buf[i] == '\n')
		{
			v->buf[i] = '\0';
			v->lines[v->n_lines++] = v->buf + begin;
			begin = i + 1;
		}
		i++;
	}
	if (begin < i)
		v->lines[v->n_lines++] = v->buf + begin;
}
