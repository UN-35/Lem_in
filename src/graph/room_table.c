/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   room_table.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: student <student@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by student           #+#    #+#             */
/*   Updated: 2026/11/19 18:30:00 by student          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lem_in.h"

/*
** FNV-1a hash of a room name. The table uses open addressing (linear
** probing) and stores room indexes, -1 meaning an empty slot.
*/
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

static void	table_insert(t_farm *f, int room)
{
	unsigned int	slot;
	unsigned int	mask;

	mask = f->table_size - 1;
	slot = hash_name(f->rooms[room].name, f->rooms[room].len) & mask;
	while (f->table[slot] != -1)
		slot = (slot + 1) & mask;
	f->table[slot] = room;
}

static void	grow_table(t_farm *f)
{
	int	i;

	free(f->table);
	f->table = NULL;
	if (f->table_size == 0)
		f->table_size = 1024;
	else
		f->table_size *= 2;
	f->table = xmalloc(f, sizeof(int) * f->table_size);
	ft_memset(f->table, -1, sizeof(int) * f->table_size);
	i = 0;
	while (i < f->n_rooms)
	{
		table_insert(f, i);
		i++;
	}
}

int	find_room(t_farm *f, const char *name, int len)
{
	unsigned int	slot;
	unsigned int	mask;
	t_room			*r;

	if (f->table_size == 0)
		return (-1);
	mask = f->table_size - 1;
	slot = hash_name(name, len) & mask;
	while (f->table[slot] != -1)
	{
		r = &f->rooms[f->table[slot]];
		if (r->len == len && !ft_memcmp(r->name, name, len))
			return (f->table[slot]);
		slot = (slot + 1) & mask;
	}
	return (-1);
}

int	add_room(t_farm *f, char *name, int len)
{
	t_room	*new;

	if (f->n_rooms == f->cap_rooms)
	{
		f->cap_rooms = f->cap_rooms * 2 + 64;
		new = xmalloc(f, sizeof(t_room) * f->cap_rooms);
		ft_memcpy(new, f->rooms, sizeof(t_room) * f->n_rooms);
		free(f->rooms);
		f->rooms = new;
	}
	f->rooms[f->n_rooms].name = name;
	f->rooms[f->n_rooms].len = len;
	f->n_rooms++;
	if (f->n_rooms * 2 > f->table_size)
		grow_table(f);
	else
		table_insert(f, f->n_rooms - 1);
	return (f->n_rooms - 1);
}
