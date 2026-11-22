/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_run.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

void	v_puts(t_visu *v, const char *s)
{
	v_out(v, s, ft_strlen(s));
}

void	v_out_nbr(t_visu *v, long n)
{
	char	tmp[24];
	int		i;

	i = 24;
	if (n == 0)
		tmp[--i] = '0';
	while (n > 0 && i > 0)
	{
		tmp[--i] = '0' + n % 10;
		n /= 10;
	}
	v_out(v, tmp + i, 24 - i);
}

static void	restore_terminal(int sig)
{
	ft_putstr_fd("\033[0m\033[?25h\n", 1);
	exit(128 + sig);
}

static void	init_ants(t_visu *v)
{
	long	ant;

	v->pos = v_malloc(v, sizeof(int) * (v->ants + 1));
	v->from = v_malloc(v, sizeof(int) * (v->ants + 1));
	v->stamp = v_malloc(v, sizeof(int) * (v->ants + 1));
	ant = 0;
	while (ant <= v->ants)
	{
		v->pos[ant] = v->start;
		v->from[ant] = v->start;
		v->stamp[ant] = -1;
		ant++;
	}
}

/*
** Turn 0 shows the farm with every ant in start, then each output line of
** lem-in is replayed as one turn, animated in SUBSTEPS frames.
*/
void	v_run(t_visu *v)
{
	int	step;

	init_ants(v);
	signal(SIGINT, restore_terminal);
	v->started = 1;
	v_puts(v, "\033[?25l\033[2J");
	v_render(v, SUBSTEPS);
	usleep(v->delay * 1000);
	while (v->turn < v->n_turns)
	{
		v->turn++;
		v_apply_turn(v, v->lines[v->first_move + v->turn - 1]);
		step = 0;
		while (++step <= SUBSTEPS)
		{
			v_render(v, step);
			usleep(v->delay * 1000 / SUBSTEPS);
		}
	}
	v_puts(v, "\033[0m\033[?25h\n");
	v_out_nbr(v, v->arrived);
	v_puts(v, " ants reached end in ");
	v_out_nbr(v, v->n_turns);
	v_puts(v, " turns.\n");
	v_flush(v);
}
