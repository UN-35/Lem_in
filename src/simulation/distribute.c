/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   distribute.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** Path i (sorted by length) gets T - len_i + 1 ants. That may exceed the
** number of ants by less than "used": remove one ant from the longest
** paths until the count is exact.
*/
void	distribute(t_sol *s, long ants)
{
	int		i;
	long	total;

	i = 0;
	total = 0;
	while (i < s->used)
	{
		s->paths[i].ants = s->turns - s->paths[i].len + 1;
		total += s->paths[i].ants;
		i++;
	}
	i = s->used - 1;
	while (total > ants && i >= 0)
	{
		s->paths[i].ants--;
		total--;
		i--;
	}
}

/*
** At most one ant per room of the used paths can be on the way at once.
*/
void	prepare_simulation(t_farm *f)
{
	int	i;
	int	capacity;

	i = 0;
	capacity = 1;
	while (i < f->best.used)
	{
		capacity += f->best.paths[i].len;
		i++;
	}
	f->sim.id = xmalloc(f, sizeof(int) * capacity);
	f->sim.path = xmalloc(f, sizeof(int) * capacity);
	f->sim.pos = xmalloc(f, sizeof(int) * capacity);
	f->sim.active = 0;
	f->sim.done = 0;
}

/*
** start and end are directly linked: every ant crosses in a single turn.
*/
void	simulate_direct(t_farm *f)
{
	long	id;
	t_room	*end;

	end = &f->rooms[f->end];
	id = 1;
	while (id <= f->ants)
	{
		if (id > 1)
			out_char(&f->out, ' ');
		out_char(&f->out, 'L');
		out_nbr(&f->out, id);
		out_char(&f->out, '-');
		out_str(&f->out, end->name, end->len);
		id++;
	}
	out_char(&f->out, '\n');
}
