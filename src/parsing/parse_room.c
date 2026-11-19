/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_room.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** Parse a signed integer starting at s[*i] that fits in an int.
*/
int	parse_int(const char *s, int *i, long *out)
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
	while (ft_isdigit(s[*i]))
	{
		n = n * 10 + (s[*i] - '0');
		if (n > INT_MAX_VAL + 1)
			return (0);
		(*i)++;
		digits++;
	}
	*out = n * sign;
	return (digits > 0 && *out <= INT_MAX_VAL);
}

static int	name_length(const char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != ' ')
		i++;
	return (i);
}

/*
** A room line is exactly "name x y" (single spaces, integer coordinates).
** The name cannot start with 'L' or '#'. Duplicated names are rejected.
*/
int	parse_room(t_farm *f, char *line)
{
	int		len;
	int		i;
	long	coord;
	int		room;

	len = name_length(line);
	if (len == 0 || line[len] != ' ' || line[0] == 'L' || line[0] == '#')
		return (0);
	i = len + 1;
	if (!parse_int(line, &i, &coord) || line[i] != ' ')
		return (0);
	i++;
	if (!parse_int(line, &i, &coord) || line[i] != '\0')
		return (0);
	if (find_room(f, line, len) >= 0)
		return (0);
	room = add_room(f, line, len);
	if (f->pending == CMD_START)
		f->start = room;
	else if (f->pending == CMD_END)
		f->end = room;
	f->pending = CMD_NONE;
	return (1);
}

/*
** A link line is "name1-name2". Since a name may itself contain '-',
** every '-' is tried as the separator until both sides are known rooms.
*/
int	parse_link(t_farm *f, char *line)
{
	int	i;
	int	len;
	int	a;
	int	b;

	len = ft_strlen(line);
	i = 0;
	while (i < len)
	{
		if (line[i] == '-' && i > 0 && i < len - 1)
		{
			a = find_room(f, line, i);
			b = find_room(f, line + i + 1, len - i - 1);
			if (a >= 0 && b >= 0)
			{
				if (a != b)
					add_link(f, a, b);
				return (1);
			}
		}
		i++;
	}
	return (0);
}
