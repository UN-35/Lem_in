/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dijkstra.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** Cost of an arc: tunnels (arcs leaving an odd "out" node) cost 1, inner
** room arcs cost 0. A residual (odd) arc costs minus its forward twin.
*/
static long	arc_cost(t_graph *g, int e)
{
	if (e & 1)
		return (-(g->to[e] & 1));
	return (g->to[e ^ 1] & 1);
}

static void	init_dijkstra(t_farm *f, int src)
{
	int	i;

	i = 0;
	while (i < f->g.nodes)
	{
		f->fl.dist[i] = INF;
		f->fl.prev[i] = -1;
		i++;
	}
	f->fl.dist[src] = 0;
	f->fl.heap.size = 0;
	heap_push(&f->fl.heap, 0, src);
}

/*
** Reduced cost c(u,v) + pot(u) - pot(v) is never negative thanks to the
** Johnson potentials, which is what makes Dijkstra valid on the residual
** graph (whose reverse arcs have negative costs).
*/
static void	relax(t_farm *f, int u, long d)
{
	int		e;
	int		v;
	long	nd;

	e = f->g.head[u];
	while (e != -1)
	{
		if (f->g.cap[e] > 0)
		{
			v = f->g.to[e];
			nd = d + arc_cost(&f->g, e) + f->fl.pot[u] - f->fl.pot[v];
			if (nd < f->fl.dist[v])
			{
				f->fl.dist[v] = nd;
				f->fl.prev[v] = e;
				heap_push(&f->fl.heap, nd, v);
			}
		}
		e = f->g.next[e];
	}
}

/*
** Shortest augmenting path (in cost) from src to sink in the residual
** graph. Returns 1 if the sink is reachable.
*/
int	dijkstra(t_farm *f, int src, int sink)
{
	int		u;
	long	d;

	init_dijkstra(f, src);
	while (f->fl.heap.size > 0)
	{
		u = heap_pop(&f->fl.heap, &d);
		if (d <= f->fl.dist[u])
			relax(f, u, d);
	}
	return (f->fl.dist[sink] < INF);
}
