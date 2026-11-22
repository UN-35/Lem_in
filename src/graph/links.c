/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   links.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

void	add_link(t_farm *f, int a, int b)
{
	int	*new;

	if (f->n_links == f->cap_links)
	{
		f->cap_links = f->cap_links * 2 + 64;
		new = xmalloc(f, sizeof(int) * 2 * f->cap_links);
		ft_memcpy(new, f->links, sizeof(int) * 2 * f->n_links);
		free(f->links);
		f->links = new;
	}
	f->links[2 * f->n_links] = a;
	f->links[2 * f->n_links + 1] = b;
	f->n_links++;
}

int	start_end_linked(t_farm *f)
{
	int	i;
	int	a;
	int	b;

	i = 0;
	while (i < f->n_links)
	{
		a = f->links[2 * i];
		b = f->links[2 * i + 1];
		if ((a == f->start && b == f->end) || (a == f->end && b == f->start))
			return (1);
		i++;
	}
	return (0);
}
