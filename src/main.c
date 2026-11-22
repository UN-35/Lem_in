/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

static void	init_farm(t_farm *f)
{
	ft_memset(f, 0, sizeof(t_farm));
	f->start = -1;
	f->end = -1;
	f->state = ST_ANTS;
	f->pending = CMD_NONE;
}

/*
** read -> parse -> (direct link | min-cost flow + best path set) ->
** print the farm -> simulate. Nothing is printed before the solution is
** known, so an error never leaves a half-printed farm.
*/
int	main(void)
{
	t_farm	f;

	init_farm(&f);
	read_input(&f);
	parse_farm(&f);
	if (start_end_linked(&f))
	{
		print_farm(&f);
		simulate_direct(&f);
	}
	else
	{
		build_graph(&f);
		solve(&f);
		distribute(&f.best, f.ants);
		prepare_simulation(&f);
		print_farm(&f);
		simulate(&f);
	}
	out_flush(&f.out);
	free_farm(&f);
	return (0);
}
