/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_draw.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

void	v_put_cell(t_scr *s, t_pt p, char c, char color)
{
	if (p.x < 0 || p.y < 0 || p.x >= s->w || p.y >= s->h)
		return ;
	s->base_ch[p.y * s->w + p.x] = c;
	s->base_col[p.y * s->w + p.x] = color;
}

/*
** Bresenham's line algorithm: draws a tunnel between two room cells.
*/
void	v_draw_line(t_scr *s, t_pt a, t_pt b)
{
	t_pt	d;
	t_pt	dir;
	int		err;
	int		e2;

	d.x = (b.x - a.x) * (1 - 2 * (b.x < a.x));
	d.y = -(b.y - a.y) * (1 - 2 * (b.y < a.y));
	dir.x = 1 - 2 * (b.x < a.x);
	dir.y = 1 - 2 * (b.y < a.y);
	err = d.x + d.y;
	while (!(a.x == b.x && a.y == b.y))
	{
		v_put_cell(s, a, '.', C_LINK);
		e2 = 2 * err;
		if (e2 >= d.y)
		{
			err += d.y;
			a.x += dir.x;
		}
		if (e2 <= d.x)
		{
			err += d.x;
			a.y += dir.y;
		}
	}
}
