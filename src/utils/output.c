/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

void	out_flush(t_out *o)
{
	int		done;
	ssize_t	r;

	done = 0;
	while (done < o->len)
	{
		r = write(1, o->buf + done, o->len - done);
		if (r <= 0)
			break ;
		done += r;
	}
	o->len = 0;
}

void	out_str(t_out *o, const char *s, int len)
{
	int	chunk;

	while (len > 0)
	{
		if (o->len == OUT_SIZE)
			out_flush(o);
		chunk = OUT_SIZE - o->len;
		if (chunk > len)
			chunk = len;
		ft_memcpy(o->buf + o->len, s, chunk);
		o->len += chunk;
		s += chunk;
		len -= chunk;
	}
}

void	out_char(t_out *o, char c)
{
	if (o->len == OUT_SIZE)
		out_flush(o);
	o->buf[o->len++] = c;
}

void	out_nbr(t_out *o, long n)
{
	char	tmp[24];
	int		i;

	i = 24;
	if (n == 0)
		tmp[--i] = '0';
	while (n > 0)
	{
		tmp[--i] = '0' + n % 10;
		n /= 10;
	}
	out_str(o, tmp + i, 24 - i);
}

/*
** Echo every accepted input line, then the mandatory empty line.
*/
void	print_farm(t_farm *f)
{
	int	i;

	i = 0;
	while (i < f->n_valid)
	{
		out_str(&f->out, f->lines[i], ft_strlen(f->lines[i]));
		out_char(&f->out, '\n');
		i++;
	}
	out_char(&f->out, '\n');
}
