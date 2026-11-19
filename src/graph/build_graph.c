/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_graph.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** Add arc u -> v with capacity cap, and its residual twin v -> u (cap 0).
** Arcs leaving an "out" node (odd) are tunnels and cost 1; arcs leaving
** an "in" node (even) are the inner room arcs and cost 0 (see arc_cost).
*/
static void	add_arc(t_graph *g, int u, int v, int cap)
{
	g->to[g->arcs] = v;
	g->cap[g->arcs] = cap;
	g->next[g->arcs] = g->head[u];
	g->head[u] = g->arcs;
	g->arcs++;
	g->to[g->arcs] = u;
	g->cap[g->arcs] = 0;
	g->next[g->arcs] = g->head[v];
	g->head[v] = g->arcs;
	g->arcs++;
}

static void	alloc_graph(t_farm *f)
{
	t_graph	*g;
	int		max_arcs;

	g = &f->g;
	g->nodes = 2 * f->n_rooms;
	max_arcs = 2 * f->n_rooms + 4 * f->n_links;
	g->head = xmalloc(f, sizeof(int) * g->nodes);
	ft_memset(g->head, -1, sizeof(int) * g->nodes);
	g->next = xmalloc(f, sizeof(int) * max_arcs);
	g->to = xmalloc(f, sizeof(int) * max_arcs);
	g->cap = xmalloc(f, sizeof(int) * max_arcs);
	f->fl.dist = xmalloc(f, sizeof(long) * g->nodes);
	f->fl.pot = xmalloc(f, sizeof(long) * g->nodes);
	ft_memset(f->fl.pot, 0, sizeof(long) * g->nodes);
	f->fl.prev = xmalloc(f, sizeof(int) * g->nodes);
	f->fl.tmp = xmalloc(f, sizeof(int) * (f->n_rooms + 1));
	f->fl.heap.key = xmalloc(f, sizeof(long) * (max_arcs + g->nodes));
	f->fl.heap.node = xmalloc(f, sizeof(int) * (max_arcs + g->nodes));
	f->fl.heap.cap = max_arcs + g->nodes;
}

/*
** Each room r becomes in(2r) -> out(2r+1) with capacity 1, so that a room
** is used by at most one path (vertex-disjoint paths). A tunnel a-b gives
** out(a) -> in(b) and out(b) -> in(a). Arcs entering start or leaving end
** are useless for the flow and are skipped.
*/
void	build_graph(t_farm *f)
{
	int	i;
	int	a;
	int	b;

	alloc_graph(f);
	i = 0;
	while (i < f->n_rooms)
	{
		add_arc(&f->g, 2 * i, 2 * i + 1, 1);
		i++;
	}
	i = 0;
	while (i < f->n_links)
	{
		a = f->links[2 * i];
		b = f->links[2 * i + 1];
		if (b != f->start && a != f->end)
			add_arc(&f->g, 2 * a + 1, 2 * b, 1);
		if (a != f->start && b != f->end)
			add_arc(&f->g, 2 * b + 1, 2 * a, 1);
		i++;
	}
}
