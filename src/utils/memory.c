/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

void	*xmalloc(t_farm *f, size_t size)
{
	void	*p;

	if (size == 0)
		size = 1;
	p = malloc(size);
	if (!p)
		fatal(f);
	return (p);
}

void	free_sol(t_sol *s)
{
	int	i;

	i = 0;
	while (s->paths && i < s->count)
	{
		free(s->paths[i].rooms);
		i++;
	}
	free(s->paths);
	s->paths = NULL;
	s->count = 0;
	s->used = 0;
	s->turns = 0;
}

static void	free_graph(t_farm *f)
{
	free(f->g.head);
	free(f->g.next);
	free(f->g.to);
	free(f->g.cap);
	free(f->fl.dist);
	free(f->fl.pot);
	free(f->fl.prev);
	free(f->fl.tmp);
	free(f->fl.heap.key);
	free(f->fl.heap.node);
	free(f->sim.id);
	free(f->sim.path);
	free(f->sim.pos);
}

void	free_farm(t_farm *f)
{
	free(f->buf);
	free(f->lines);
	free(f->rooms);
	free(f->table);
	free(f->links);
	free_graph(f);
	free_sol(&f->cur);
	free_sol(&f->best);
}

/*
** Any invalid farm or system failure ends here: nothing of the farm has
** been printed yet (output is only produced once the solution is ready).
*/
void	fatal(t_farm *f)
{
	free_farm(f);
	ft_putstr_fd("ERROR\n", 1);
	exit(1);
}
