/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static int	parse_ants(t_farm *f, char *line)
{
	int		i;
	long	n;

	i = 0;
	n = 0;
	while (ft_isdigit(line[i]))
	{
		n = n * 10 + (line[i] - '0');
		if (n > INT_MAX_VAL)
			return (0);
		i++;
	}
	if (i == 0 || line[i] != '\0' || n == 0)
		return (0);
	f->ants = n;
	f->state = ST_ROOMS;
	return (1);
}

/*
** "##start" / "##end" flag the next room. Any other "#..." line is a
** comment or an unknown command: it is kept and ignored.
*/
static int	parse_command(t_farm *f, char *line)
{
	int	is_start;

	is_start = !ft_strcmp(line, "##start");
	if (!is_start && ft_strcmp(line, "##end"))
		return (1);
	if (f->state != ST_ROOMS || f->pending != CMD_NONE)
		return (0);
	if (is_start && f->start >= 0)
		return (0);
	if (!is_start && f->end >= 0)
		return (0);
	f->pending = CMD_END;
	if (is_start)
		f->pending = CMD_START;
	return (1);
}

/*
** Returns 1 when the line is accepted, 0 when it is non compliant.
*/
static int	parse_line(t_farm *f, char *line)
{
	if (line[0] == '\0')
		return (0);
	if (line[0] == '#')
		return (parse_command(f, line));
	if (f->state == ST_ANTS)
		return (parse_ants(f, line));
	if (f->state == ST_ROOMS && parse_room(f, line))
		return (1);
	if (f->pending != CMD_NONE)
		return (0);
	if (parse_link(f, line))
	{
		f->state = ST_LINKS;
		return (1);
	}
	return (0);
}

/*
** The first non compliant line stops the reading: only the lines before
** it are used (and echoed). Then we check there is enough data.
*/
void	parse_farm(t_farm *f)
{
	while (f->n_valid < f->n_lines && parse_line(f, f->lines[f->n_valid]))
		f->n_valid++;
	if (f->ants <= 0 || f->start < 0 || f->end < 0)
		fatal(f);
}
