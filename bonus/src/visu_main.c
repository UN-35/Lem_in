/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static int	parse_delay(const char *s, int *delay)
{
	long	n;
	int		i;

	n = 0;
	i = 0;
	while (ft_isdigit(s[i]))
	{
		n = n * 10 + (s[i] - '0');
		if (n > MAX_DELAY)
			return (0);
		i++;
	}
	if (i == 0 || s[i] != '\0')
		return (0);
	*delay = (int)n;
	return (1);
}

static void	init_visu(t_visu *v)
{
	ft_memset(v, 0, sizeof(t_visu));
	v->start = -1;
	v->end = -1;
	v->delay = DEFAULT_DELAY;
}

/*
** Usage: ./lem-in < map | ./visu-hex [delay_ms_per_turn]
*/
int	main(int ac, char **av)
{
	t_visu	v;

	init_visu(&v);
	if (ac > 2 || (ac == 2 && !parse_delay(av[1], &v.delay)))
	{
		ft_putstr_fd("usage: ./lem-in < map | ./visu-hex [delay_ms 0-", 2);
		ft_putstr_fd("10000]\n", 2);
		return (1);
	}
	v_read_input(&v);
	v_parse_farm(&v);
	v_setup_screen(&v);
	v_run(&v);
	v_free(&v);
	return (0);
}
