/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_parse.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

int	v_parse_long(const char *s, int *i, long *out)
{
	long	n;
	int		sign;
	int		digits;

	sign = 1;
	if (s[*i] == '-' || s[*i] == '+')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	n = 0;
	digits = 0;
	while (ft_isdigit(s[*i]) && digits < 12)
	{
		n = n * 10 + (s[*i] - '0');
		(*i)++;
		digits++;
	}
	*out = n * sign;
	return (digits > 0 && !ft_isdigit(s[*i]));
}

static void	parse_room(t_visu *v, char *line)
{
	int		len;
	int		i;
	int		room;
	long	x;
	long	y;

	len = 0;
	while (line[len] && line[len] != ' ')
		len++;
	i = len + 1;
	if (!v_parse_long(line, &i, &x) || line[i] != ' ')
		v_die(v, "malformed room line");
	i++;
	if (!v_parse_long(line, &i, &y) || line[i] != '\0')
		v_die(v, "malformed room line");
	room = v_add_room(v, line, len);
	v->rooms[room].x = x;
	v->rooms[room].y = y;
	if (v->pending == 1)
		v->start = room;
	else if (v->pending == 2)
		v->end = room;
	v->pending = 0;
}

static void	parse_link(t_visu *v, char *line)
{
	int	i;
	int	len;
	int	a;
	int	b;

	len = ft_strlen(line);
	i = 1;
	while (i < len - 1)
	{
		if (line[i] == '-')
		{
			a = v_find_room(v, line, i);
			b = v_find_room(v, line + i + 1, len - i - 1);
			if (a >= 0 && b >= 0)
			{
				v->links[2 * v->n_links] = a;
				v->links[2 * v->n_links + 1] = b;
				v->n_links++;
				return ;
			}
		}
		i++;
	}
	v_die(v, "malformed link line");
}

static void	parse_farm_line(t_visu *v, char *line)
{
	int	i;
	int	spaces;

	if (line[0] == '#')
	{
		if (!ft_strcmp(line, "##start"))
			v->pending = 1;
		else if (!ft_strcmp(line, "##end"))
			v->pending = 2;
		return ;
	}
	i = 0;
	spaces = 0;
	while (line[i])
		spaces += (line[i++] == ' ');
	if (spaces == 2)
		parse_room(v, line);
	else
		parse_link(v, line);
}

/*
** lem-in output: [comments] ants, rooms, links, an empty line, the turns.
*/
void	v_parse_farm(t_visu *v)
{
	int	i;

	while (v->line < v->n_lines && v->lines[v->line][0] == '#')
		v->line++;
	if (v->line < v->n_lines && !ft_strcmp(v->lines[v->line], "ERROR"))
		v_die(v, "lem-in reported ERROR (invalid map)");
	i = 0;
	if (v->line >= v->n_lines || !v_parse_long(v->lines[v->line], &i, &v->ants)
		|| v->lines[v->line][i] != '\0' || v->ants <= 0)
		v_die(v, "missing or invalid number of ants");
	v->line++;
	v_alloc_rooms(v);
	while (v->line < v->n_lines && v->lines[v->line][0] != '\0')
		parse_farm_line(v, v->lines[v->line++]);
	if (v->start < 0 || v->end < 0)
		v_die(v, "no ##start or ##end room");
	v->first_move = v->line + 1;
	v->n_turns = v->n_lines - v->first_move;
	if (v->n_turns < 0)
		v->n_turns = 0;
}
