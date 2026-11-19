/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static void	print_move(t_farm *f, long id, int room)
{
	if (!f->out.first)
		out_char(&f->out, ' ');
	f->out.first = 0;
	out_char(&f->out, 'L');
	out_nbr(&f->out, id);
	out_char(&f->out, '-');
	out_str(&f->out, f->rooms[room].name, f->rooms[room].len);
}

static void	push_ant(t_sim *s, int id, int path, int pos)
{
	s->id[s->active] = id;
	s->path[s->active] = path;
	s->pos[s->active] = pos;
	s->active++;
}

/*
** Every ant already in a tunnel steps forward along its own path. Ants on
** the same path move in lockstep and paths share no room, so a room is
** always empty when an ant enters it. Arrived ants leave the active list,
** which stays ordered by ant number.
*/
static void	move_ants(t_farm *f)
{
	t_sim	*s;
	t_path	*p;
	int		i;
	int		count;

	s = &f->sim;
	count = s->active;
	s->active = 0;
	i = 0;
	while (i < count)
	{
		p = &f->best.paths[s->path[i]];
		print_move(f, s->id[i], p->rooms[s->pos[i] + 1]);
		if (s->pos[i] + 1 == p->len - 1)
			s->done++;
		else
			push_ant(s, s->id[i], s->path[i], s->pos[i] + 1);
		i++;
	}
}

/*
** Each path still owed ants sends one new ant out of start this turn.
*/
static void	launch_ants(t_farm *f, long *next_id)
{
	t_path	*p;
	int		i;

	i = 0;
	while (i < f->best.used)
	{
		p = &f->best.paths[i];
		if (p->ants > 0)
		{
			p->ants--;
			print_move(f, *next_id, p->rooms[0]);
			if (p->len == 1)
				f->sim.done++;
			else
				push_ant(&f->sim, (int)*next_id, i, 0);
			(*next_id)++;
		}
		i++;
	}
}

/*
** One output line per turn, until every ant has reached end.
*/
void	simulate(t_farm *f)
{
	long	next_id;

	next_id = 1;
	while (f->sim.done < f->ants)
	{
		f->out.first = 1;
		move_ants(f);
		launch_ants(f, &next_id);
		out_char(&f->out, '\n');
	}
}
