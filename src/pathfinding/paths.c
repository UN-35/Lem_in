/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   paths.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** From room r, follow the tunnel that carries flow (a forward arc whose
** residual twin has capacity) and return the next room, or -1.
*/
static int	next_room(t_graph *g, int room)
{
	int	e;

	e = g->head[2 * room + 1];
	while (e != -1)
	{
		if (!(e & 1) && g->cap[e ^ 1] > 0)
			return (g->to[e] / 2);
		e = g->next[e];
	}
	return (-1);
}

static void	follow(t_farm *f, int room, t_path *p)
{
	int	len;

	len = 0;
	while (room >= 0 && len < f->n_rooms)
	{
		f->fl.tmp[len] = room;
		len++;
		if (room == f->end)
			break ;
		room = next_room(&f->g, room);
	}
	p->rooms = xmalloc(f, sizeof(int) * len);
	ft_memcpy(p->rooms, f->fl.tmp, sizeof(int) * len);
	p->len = len;
	p->ants = 0;
}

/*
** Decompose the current flow into k paths. A path stores the rooms
** visited after start, end included, so its length is its number of moves.
*/
void	extract_paths(t_farm *f, int k)
{
	int	e;
	int	n;

	f->cur.paths = xmalloc(f, sizeof(t_path) * k);
	ft_memset(f->cur.paths, 0, sizeof(t_path) * k);
	f->cur.count = k;
	n = 0;
	e = f->g.head[2 * f->start + 1];
	while (e != -1 && n < k)
	{
		if (!(e & 1) && f->g.cap[e ^ 1] > 0)
		{
			follow(f, f->g.to[e] / 2, &f->cur.paths[n]);
			n++;
		}
		e = f->g.next[e];
	}
	f->cur.count = n;
}
