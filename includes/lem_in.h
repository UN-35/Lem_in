/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lem_in.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEM_IN_H
# define LEM_IN_H

# include <stdlib.h>
# include <unistd.h>
# include "libft.h"

# define READ_SIZE 65536
# define OUT_SIZE 65536
# define INF 0x3FFFFFFFFFFFFFFFL
# define INT_MAX_VAL 2147483647L

# define ST_ANTS 0
# define ST_ROOMS 1
# define ST_LINKS 2

# define CMD_NONE 0
# define CMD_START 1
# define CMD_END 2

/*
** A room: its name points inside the input buffer (not NUL-terminated).
*/
typedef struct s_room
{
	char	*name;
	int		len;
}	t_room;

/*
** Residual graph stored as a "forward star": arc a and its reverse a ^ 1.
** Every room r is split in two nodes: in = 2 * r, out = 2 * r + 1.
*/
typedef struct s_graph
{
	int		nodes;
	int		arcs;
	int		*head;
	int		*next;
	int		*to;
	int		*cap;
}	t_graph;

typedef struct s_heap
{
	long	*key;
	int		*node;
	int		size;
	int		cap;
}	t_heap;

typedef struct s_flow
{
	long	*dist;
	long	*pot;
	int		*prev;
	int		*tmp;
	t_heap	heap;
}	t_flow;

typedef struct s_path
{
	int		*rooms;
	int		len;
	long	ants;
}	t_path;

typedef struct s_sol
{
	t_path	*paths;
	int		count;
	int		used;
	long	turns;
}	t_sol;

typedef struct s_sim
{
	int		*id;
	int		*path;
	int		*pos;
	int		active;
	long	done;
}	t_sim;

typedef struct s_out
{
	char	buf[OUT_SIZE];
	int		len;
	int		first;
}	t_out;

typedef struct s_farm
{
	char	*buf;
	char	**lines;
	int		n_lines;
	int		n_valid;
	int		state;
	int		pending;
	long	ants;
	t_room	*rooms;
	int		n_rooms;
	int		cap_rooms;
	int		*table;
	int		table_size;
	int		*links;
	int		n_links;
	int		cap_links;
	int		start;
	int		end;
	t_graph	g;
	t_flow	fl;
	t_sol	cur;
	t_sol	best;
	t_sim	sim;
	t_out	out;
}	t_farm;

/* parsing */
void	read_input(t_farm *f);
void	parse_farm(t_farm *f);
int		parse_room(t_farm *f, char *line);
int		parse_link(t_farm *f, char *line);
int		parse_int(const char *s, int *i, long *out);

/* graph */
int		find_room(t_farm *f, const char *name, int len);
int		add_room(t_farm *f, char *name, int len);
void	add_link(t_farm *f, int a, int b);
void	build_graph(t_farm *f);
int		start_end_linked(t_farm *f);

/* pathfinding */
void	heap_push(t_heap *h, long key, int node);
int		heap_pop(t_heap *h, long *key);
int		dijkstra(t_farm *f, int src, int sink);
void	solve(t_farm *f);
void	extract_paths(t_farm *f, int k);
void	evaluate(t_sol *s, long ants);

/* simulation */
void	distribute(t_sol *s, long ants);
void	prepare_simulation(t_farm *f);
void	simulate(t_farm *f);
void	simulate_direct(t_farm *f);

/* utils */
void	*xmalloc(t_farm *f, size_t size);
void	fatal(t_farm *f);
void	free_farm(t_farm *f);
void	free_sol(t_sol *s);
void	out_str(t_out *o, const char *s, int len);
void	out_char(t_out *o, char c);
void	out_nbr(t_out *o, long n);
void	out_flush(t_out *o);
void	print_farm(t_farm *f);

#endif
