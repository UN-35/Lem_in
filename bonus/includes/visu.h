/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visu.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoelansa <yoelansa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:30:00 by yoelansa          #+#    #+#             */
/*   Updated: 2026/11/22 10:00:00 by yoelansa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VISU_H
# define VISU_H

# include <stdlib.h>
# include <unistd.h>
# include <signal.h>
# include <sys/ioctl.h>
# include "libft.h"

# define READ_SIZE 65536
# define OUT_SIZE 65536
# define SUBSTEPS 4
# define DEFAULT_DELAY 400
# define MAX_DELAY 10000

# define C_NONE 0
# define C_LINK 1
# define C_ROOM 2
# define C_START 3
# define C_END 4
# define C_ANT 5

typedef struct s_pt
{
	int	x;
	int	y;
}	t_pt;

typedef struct s_vroom
{
	char	*name;
	int		len;
	long	x;
	long	y;
	t_pt	cell;
}	t_vroom;

/*
** The screen is a grid of characters and colors. "base" holds the static
** map (tunnels and rooms); each frame copies it and draws the ants on top.
*/
typedef struct s_scr
{
	int		w;
	int		h;
	char	*ch;
	char	*col;
	char	*base_ch;
	char	*base_col;
}	t_scr;

typedef struct s_visu
{
	char	*buf;
	char	**lines;
	int		n_lines;
	int		line;
	long	ants;
	t_vroom	*rooms;
	int		n_rooms;
	int		*table;
	int		table_size;
	int		*links;
	int		n_links;
	int		start;
	int		end;
	int		pending;
	int		first_move;
	int		n_turns;
	int		turn;
	int		*pos;
	int		*from;
	int		*stamp;
	long	launched;
	long	arrived;
	int		delay;
	int		started;
	t_scr	scr;
	char	out[OUT_SIZE];
	int		olen;
}	t_visu;

/* input */
void	v_read_input(t_visu *v);
void	v_parse_farm(t_visu *v);
int		v_parse_long(const char *s, int *i, long *out);

/* rooms */
int		v_find_room(t_visu *v, const char *name, int len);
int		v_add_room(t_visu *v, char *name, int len);
void	v_alloc_rooms(t_visu *v);

/* animation */
void	v_apply_turn(t_visu *v, char *line);
void	v_setup_screen(t_visu *v);
void	v_put_cell(t_scr *s, t_pt p, char c, char color);
void	v_draw_line(t_scr *s, t_pt a, t_pt b);
void	v_render(t_visu *v, int step);
void	v_run(t_visu *v);

/* utils */
void	*v_malloc(t_visu *v, size_t size);
void	v_die(t_visu *v, const char *msg);
void	v_free(t_visu *v);
void	v_out(t_visu *v, const char *s, int len);
void	v_out_nbr(t_visu *v, long n);
void	v_puts(t_visu *v, const char *s);
void	v_flush(t_visu *v);

#endif
