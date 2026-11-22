/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static void	move_ant(t_visu *v, long ant, int room)
{
	if (ant < 1 || ant > v->ants || room < 0)
		v_die(v, "malformed move");
	v->from[ant] = v->pos[ant];
	v->pos[ant] = room;
	v->stamp[ant] = v->turn;
	if (v->from[ant] == v->start)
		v->launched++;
	if (room == v->end)
		v->arrived++;
}

/*
** A turn line is "Lx-room Ly-room ...". Room names may contain '-', so
** the name is everything between the first '-' and the next space.
*/
void	v_apply_turn(t_visu *v, char *line)
{
	int		i;
	int		begin;
	long	ant;

	i = 0;
	while (line[i])
	{
		if (line[i] != 'L')
			v_die(v, "malformed move");
		i++;
		if (!v_parse_long(line, &i, &ant) || line[i] != '-')
			v_die(v, "malformed move");
		begin = ++i;
		while (line[i] && line[i] != ' ')
			i++;
		move_ant(v, ant, v_find_room(v, line + begin, i - begin));
		if (line[i] == ' ')
			i++;
	}
}
