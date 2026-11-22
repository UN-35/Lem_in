/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** Binary min-heap of (key, node) pairs used by Dijkstra ("lazy deletion":
** outdated entries are simply skipped when popped).
*/
void	heap_push(t_heap *h, long key, int node)
{
	int	i;
	int	parent;

	if (h->size >= h->cap)
		return ;
	i = h->size;
	h->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (h->key[parent] <= key)
			break ;
		h->key[i] = h->key[parent];
		h->node[i] = h->node[parent];
		i = parent;
	}
	h->key[i] = key;
	h->node[i] = node;
}

static void	sift_down(t_heap *h, long key, int node)
{
	int	i;
	int	child;

	i = 0;
	while (2 * i + 1 < h->size)
	{
		child = 2 * i + 1;
		if (child + 1 < h->size && h->key[child + 1] < h->key[child])
			child++;
		if (key <= h->key[child])
			break ;
		h->key[i] = h->key[child];
		h->node[i] = h->node[child];
		i = child;
	}
	h->key[i] = key;
	h->node[i] = node;
}

int	heap_pop(t_heap *h, long *key)
{
	int	top;

	top = h->node[0];
	*key = h->key[0];
	h->size--;
	if (h->size > 0)
		sift_down(h, h->key[h->size], h->node[h->size]);
	return (top);
}
