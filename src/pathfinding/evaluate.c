/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   evaluate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static void	sort_paths(t_sol *s)
{
	int		i;
	int		j;
	t_path	tmp;

	i = 1;
	while (i < s->count)
	{
		tmp = s->paths[i];
		j = i - 1;
		while (j >= 0 && s->paths[j].len > tmp.len)
		{
			s->paths[j + 1] = s->paths[j];
			j--;
		}
		s->paths[j + 1] = tmp;
		i++;
	}
}

/*
** With the p shortest paths (total length S), path i receives
** T - len_i + 1 ants, so the smallest T that moves every ant is
** ceil((ants + S - p) / p) = (ants + S - 1) / p. A path is only worth it
** if it gets at least one ant (T >= its length).
*/
void	evaluate(t_sol *s, long ants)
{
	long	sum;
	long	t;
	int		p;

	sort_paths(s);
	sum = 0;
	p = 0;
	s->turns = -1;
	while (p < s->count)
	{
		sum += s->paths[p].len;
		t = (ants + sum - 1) / (p + 1);
		if (t < s->paths[p].len)
			break ;
		if (s->turns < 0 || t < s->turns)
		{
			s->turns = t;
			s->used = p + 1;
		}
		p++;
	}
}
