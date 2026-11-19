/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_render.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static const char	*color_code(int c)
{
	if (c == C_LINK)
		return ("\033[0;2;37m");
	if (c == C_ROOM)
		return ("\033[0;36m");
	if (c == C_START)
		return ("\033[0;1;32m");
	if (c == C_END)
		return ("\033[0;1;31m");
	if (c == C_ANT)
		return ("\033[0;1;33m");
	return ("\033[0m");
}

/*
** An ant that moves this turn slides from its previous room to its new
** one over SUBSTEPS frames. Ants waiting in start or already in end are
** not drawn (they are counted in the status bar).
*/
static void	draw_ant(t_visu *v, long ant, int step)
{
	t_pt	a;
	t_pt	b;
	t_pt	p;

	b = v->rooms[v->pos[ant]].cell;
	if (v->stamp[ant] == v->turn)
	{
		a = v->rooms[v->from[ant]].cell;
		p.x = a.x + (b.x - a.x) * step / SUBSTEPS;
		p.y = a.y + (b.y - a.y) * step / SUBSTEPS;
	}
	else if (v->pos[ant] != v->start && v->pos[ant] != v->end)
		p = b;
	else
		return ;
	if (p.x < 0 || p.y < 0 || p.x >= v->scr.w || p.y >= v->scr.h)
		return ;
	v->scr.ch[p.y * v->scr.w + p.x] = '@';
	v->scr.col[p.y * v->scr.w + p.x] = C_ANT;
}

static void	emit_grid(t_visu *v)
{
	int		i;
	int		color;
	int		size;

	v_puts(v, "\033[H");
	color = -1;
	size = v->scr.w * v->scr.h;
	i = 0;
	while (i < size)
	{
		if (v->scr.col[i] != color)
		{
			color = v->scr.col[i];
			v_puts(v, color_code(color));
		}
		v_out(v, &v->scr.ch[i], 1);
		if (++i % v->scr.w == 0)
			v_out(v, "\n", 1);
	}
}

static void	emit_status(t_visu *v)
{
	v_puts(v, "\033[0m\033[K turn ");
	v_out_nbr(v, v->turn);
	v_puts(v, "/");
	v_out_nbr(v, v->n_turns);
	v_puts(v, "   in start: ");
	v_out_nbr(v, v->ants - v->launched);
	v_puts(v, "   on the way: ");
	v_out_nbr(v, v->launched - v->arrived);
	v_puts(v, "   arrived: ");
	v_out_nbr(v, v->arrived);
	v_puts(v, " / ");
	v_out_nbr(v, v->ants);
	v_puts(v, "\n\033[K \033[1;32mS\033[0m start  \033[1;31mE\033[0m end  ");
	v_puts(v, "\033[36mo\033[0m room  \033[1;33m@\033[0m ant   Ctrl+C: quit");
	v_flush(v);
}

void	v_render(t_visu *v, int step)
{
	long	ant;

	ft_memcpy(v->scr.ch, v->scr.base_ch, v->scr.w * v->scr.h);
	ft_memcpy(v->scr.col, v->scr.base_col, v->scr.w * v->scr.h);
	ant = 1;
	while (ant <= v->ants)
	{
		draw_ant(v, ant, step);
		ant++;
	}
	emit_grid(v);
	emit_status(v);
}
