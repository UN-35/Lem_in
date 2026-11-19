/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu_rooms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visu.h"

static unsigned int	hash_name(const char *name, int len)
{
	unsigned int	h;
	int				i;

	h = 2166136261u;
	i = 0;
	while (i < len)
	{
		h ^= (unsigned char)name[i];
		h *= 16777619u;
		i++;
	}
	return (h);
}

/*
** The farm cannot hold more rooms or links than there are lines, so all
** arrays are sized from the line count once and never need to grow.
*/
void	v_alloc_rooms(t_visu *v)
{
	v->rooms = v_malloc(v, sizeof(t_vroom) * (v->n_lines + 1));
	v->links = v_malloc(v, sizeof(int) * 2 * (v->n_lines + 1));
	v->table_size = 1024;
	while (v->table_size < 2 * v->n_lines)
		v->table_size *= 2;
	v->table = v_malloc(v, sizeof(int) * v->table_size);
	ft_memset(v->table, -1, sizeof(int) * v->table_size);
}

int	v_find_room(t_visu *v, const char *name, int len)
{
	unsigned int	slot;
	unsigned int	mask;
	t_vroom			*r;

	mask = v->table_size - 1;
	slot = hash_name(name, len) & mask;
	while (v->table[slot] != -1)
	{
		r = &v->rooms[v->table[slot]];
		if (r->len == len && !ft_memcmp(r->name, name, len))
			return (v->table[slot]);
		slot = (slot + 1) & mask;
	}
	return (-1);
}

int	v_add_room(t_visu *v, char *name, int len)
{
	unsigned int	slot;
	unsigned int	mask;

	if (len == 0 || v_find_room(v, name, len) >= 0)
		v_die(v, "invalid or duplicated room");
	v->rooms[v->n_rooms].name = name;
	v->rooms[v->n_rooms].len = len;
	mask = v->table_size - 1;
	slot = hash_name(name, len) & mask;
	while (v->table[slot] != -1)
		slot = (slot + 1) & mask;
	v->table[slot] = v->n_rooms;
	v->n_rooms++;
	return (v->n_rooms - 1);
}
