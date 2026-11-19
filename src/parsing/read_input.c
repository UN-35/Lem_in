/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static void	grow_buffer(t_farm *f, size_t len, size_t new_cap)
{
	char	*new;

	new = xmalloc(f, new_cap);
	ft_memcpy(new, f->buf, len);
	free(f->buf);
	f->buf = new;
}

/*
** Read the whole standard input in one buffer (amortised doubling).
*/
static size_t	read_all(t_farm *f)
{
	size_t	len;
	size_t	cap;
	ssize_t	r;

	cap = READ_SIZE * 2;
	len = 0;
	f->buf = xmalloc(f, cap);
	r = 1;
	while (r > 0)
	{
		if (cap - len < READ_SIZE + 1)
		{
			grow_buffer(f, len, cap * 2);
			cap *= 2;
		}
		r = read(0, f->buf + len, READ_SIZE);
		if (r > 0)
			len += r;
	}
	if (r < 0)
		fatal(f);
	f->buf[len] = '\0';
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
** Split the buffer in place ('\n' -> '\0'). A NUL byte inside the input
** makes its line non compliant: reading stops before that line.
*/
void	read_input(t_farm *f)
{
	size_t	len;
	size_t	i;
	size_t	begin;

	len = read_all(f);
	f->lines = xmalloc(f, sizeof(char *) * count_lines(f->buf, len));
	i = 0;
	begin = 0;
	while (i < len && f->buf[i] != '\0')
	{
		if (f->buf[i] == '\n')
		{
			f->buf[i] = '\0';
			f->lines[f->n_lines++] = f->buf + begin;
			begin = i + 1;
		}
		i++;
	}
	if (i == len && begin < len)
		f->lines[f->n_lines++] = f->buf + begin;
}
