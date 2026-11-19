/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_layout.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static long	scale(long value, long min, long max, int size)
{
	if (max == min)
		return (size / 2);
	return ((value - min) * (size - 1) / (max - min));
}

/*
** Map room coordinates onto the terminal grid (the map fills the screen).
*/
static void	place_rooms(t_visu *v)
{
	long	box[4];
	int		i;

	box[0] = v->rooms[0].x;
	box[1] = v->rooms[0].x;
	box[2] = v->rooms[0].y;
	box[3] = v->rooms[0].y;
	i = -1;
	while (++i < v->n_rooms)
	{
		box[0] -= (v->rooms[i].x < box[0]) * (box[0] - v->rooms[i].x);
		box[1] += (v->rooms[i].x > box[1]) * (v->rooms[i].x - box[1]);
		box[2] -= (v->rooms[i].y < box[2]) * (box[2] - v->rooms[i].y);
		box[3] += (v->rooms[i].y > box[3]) * (v->rooms[i].y - box[3]);
	}
	i = -1;
	while (++i < v->n_rooms)
	{
		v->rooms[i].cell.x = scale(v->rooms[i].x, box[0], box[1], v->scr.w);
		v->rooms[i].cell.y = scale(v->rooms[i].y, box[2], box[3], v->scr.h);
	}
}

static void	alloc_screen(t_visu *v)
{
	v->scr.ch = v_malloc(v, v->scr.w * v->scr.h);
	v->scr.col = v_malloc(v, v->scr.w * v->scr.h);
	v->scr.base_ch = v_malloc(v, v->scr.w * v->scr.h);
	v->scr.base_col = v_malloc(v, v->scr.w * v->scr.h);
	ft_memset(v->scr.base_ch, ' ', v->scr.w * v->scr.h);
	ft_memset(v->scr.base_col, C_NONE, v->scr.w * v->scr.h);
}

/*
** Static map, drawn once: tunnels first, rooms over them, then start (S)
** and end (E) on top.
*/
static void	draw_map(t_visu *v)
{
	int	i;

	i = -1;
	while (++i < v->n_links)
		v_draw_line(&v->scr, v->rooms[v->links[2 * i]].cell,
			v->rooms[v->links[2 * i + 1]].cell);
	i = -1;
	while (++i < v->n_rooms)
		v_put_cell(&v->scr, v->rooms[i].cell, 'o', C_ROOM);
	v_put_cell(&v->scr, v->rooms[v->start].cell, 'S', C_START);
	v_put_cell(&v->scr, v->rooms[v->end].cell, 'E', C_END);
}

/*
** The map uses the whole terminal, minus two lines for the status bar.
*/
void	v_setup_screen(t_visu *v)
{
	struct winsize	ws;

	v->scr.w = 80;
	v->scr.h = 22;
	if (ioctl(1, TIOCGWINSZ, &ws) == 0 && ws.ws_col >= 20 && ws.ws_row >= 8)
	{
		v->scr.w = ws.ws_col;
		v->scr.h = ws.ws_row - 2;
	}
	alloc_screen(v);
	place_rooms(v);
	draw_map(v);
}
