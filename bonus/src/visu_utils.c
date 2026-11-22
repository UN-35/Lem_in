/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

void	*v_malloc(t_visu *v, size_t size)
{
	void	*p;

	if (size == 0)
		size = 1;
	p = malloc(size);
	if (!p)
		v_die(v, "out of memory");
	return (p);
}

void	v_free(t_visu *v)
{
	free(v->buf);
	free(v->lines);
	free(v->rooms);
	free(v->table);
	free(v->links);
	free(v->pos);
	free(v->from);
	free(v->stamp);
	free(v->scr.ch);
	free(v->scr.col);
	free(v->scr.base_ch);
	free(v->scr.base_col);
}

void	v_die(t_visu *v, const char *msg)
{
	if (v->started)
	{
		v_flush(v);
		ft_putstr_fd("\033[0m\033[?25h\n", 1);
	}
	ft_putstr_fd("visu-hex: ", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	v_free(v);
	exit(1);
}

void	v_flush(t_visu *v)
{
	int		done;
	ssize_t	r;

	done = 0;
	while (done < v->olen)
	{
		r = write(1, v->out + done, v->olen - done);
		if (r <= 0)
			break ;
		done += r;
	}
	v->olen = 0;
}

void	v_out(t_visu *v, const char *s, int len)
{
	int	chunk;

	while (len > 0)
	{
		if (v->olen == OUT_SIZE)
			v_flush(v);
		chunk = OUT_SIZE - v->olen;
		if (chunk > len)
			chunk = len;
		ft_memcpy(v->out + v->olen, s, chunk);
		v->olen += chunk;
		s += chunk;
		len -= chunk;
	}
}
