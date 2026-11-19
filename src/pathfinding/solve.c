/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static void	update_potentials(t_farm *f)
{
	int	v;

	v = 0;
	while (v < f->g.nodes)
	{
		if (f->fl.dist[v] < INF)
			f->fl.pot[v] += f->fl.dist[v];
		v++;
	}
}

static void	augment(t_farm *f, int src, int sink)
{
	int	v;
	int	e;

	v = sink;
	while (v != src)
	{
		e = f->fl.prev[v];
		f->g.cap[e]--;
		f->g.cap[e ^ 1]++;
		v = f->g.to[e ^ 1];
	}
}

static void	keep_best(t_farm *f)
{
	t_sol	tmp;

	if (f->best.count == 0 || f->cur.turns < f->best.turns)
	{
		tmp = f->best;
		f->best = f->cur;
		f->cur = tmp;
	}
	free_sol(&f->cur);
}

/*
** Pruning. The next path costs d and later ones cost at least d, so any
** set of p > k paths has total length >= cost + (p - k) * d and needs at
** least (ants + total) / p - 1 turns. If even that lower bound cannot beat
** the best solution, adding paths is pointless.
*/
static int	worth_trying(t_farm *f, long k, long cost, long d)
{
	long	a;

	a = f->ants + cost - k * d;
	if (a >= 0)
		return (d <= f->best.turns);
	return (f->ants + cost + d < (f->best.turns + 1) * (k + 1));
}

/*
** Successive shortest paths (min-cost flow): after k augmentations the
** flow is the set of k vertex-disjoint paths with the smallest total
** length. Each set is evaluated and the one giving the fewest turns kept.
*/
void	solve(t_farm *f)
{
	int		src;
	int		sink;
	long	k;
	long	cost;

	src = 2 * f->start + 1;
	sink = 2 * f->end;
	k = 0;
	cost = 0;
	while (k < f->ants && dijkstra(f, src, sink))
	{
		update_potentials(f);
		if (k > 0 && !worth_trying(f, k, cost, f->fl.pot[sink]))
			break ;
		cost += f->fl.pot[sink];
		augment(f, src, sink);
		k++;
		extract_paths(f, (int)k);
		evaluate(&f->cur, f->ants);
		keep_best(f);
	}
	if (f->best.count == 0)
		fatal(f);
}
