/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 23:50:50 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 18:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <math.h>
# include "libft.h"
# include <fcntl.h>
# include <stdio.h>
# include "mlx.h"
# include <sys/time.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define WIN_W 1280
# define WIN_H 720
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define NB_TEX 4
# define NO 0
# define SO 1
# define WE 2
# define EA 3
# define MOVE_SPEED 3.0
# define MARGIN 0.2
# define ROT_SPEED 2.0
# define NB_SPR_TEX 10

typedef struct s_config
{
	char	*tex[NB_TEX];
	int		floor;
	int		ceiling;
}			t_config;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}			t_map;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	char	spawn;
}			t_player;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}			t_img;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp_dist;
}			t_ray;

typedef struct s_sprite
{
	double	x;
	double	y;
	double	dist;
	int		tex;
	int		nb_frames;
}			t_sprite;

typedef struct s_input
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
	int	mouse;
	int	mouse_x;
	int	door;
	int	door_held;
}			t_input;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		img;
	t_img		textures[NB_TEX];
	t_img		door;
	t_img		spr_tex[NB_SPR_TEX];
	t_sprite	*sprites;
	int			nb_sprites;
	int			gems;
	int			nb_gems;
	double		zbuf[WIN_W];
	t_config	cfg;
	t_map		map;
	t_player	player;
	char		**lines;
	int			nb_lines;
	int			map_start;
	t_input		input;
	double		last_time;
}				t_game;

typedef struct s_slice
{
	t_img	*tex;
	double	line_h;
	double	top;
	int		start;
	int		end;
	int		tex_x;
	double	step;
	double	tex_pos;
}	t_slice;

/* utils */
int		print_error(char *msg);
void	free_game(t_game *game);
void	init_game(t_game *game);

/* parsing */
int		check_args(int argc, char **argv);
int		read_file(char *path, t_game *game);
int		parse_texture(char *line, t_game *game);
int		parse_elements(t_game *game);
int		parse_color(char *line, t_game *game);
int		parse_map(t_game *game);
int		parse_player(t_game *game);
int		check_map_closed(t_game *game);
int		is_space(char c);
int		is_blank(char *line);
int		valid_line(char *line);
int		map_end(t_game *game);
int		map_width(t_game *game, int end);
void	copy_row(t_game *game, int row, int width);
int		is_element_line(char *line);
int		is_map_char(char c);
int		check_doors(t_game *game);

/* render */
void	init_player_view(t_game *game);
int		init_mlx(t_game *game);
int		init_window(t_game *game);
void	put_pixel(t_img *img, int x, int y, int color);
void	destroy_window(t_game *game);
int		load_textures(t_game *game);
int		wall_texture_index(t_ray *ray);
t_img	*wall_texture(t_game *game, t_ray *ray);
int		load_bonus_textures(t_game *game);
int		texture_pixel(t_img *tex, int x, int y);
int		close_game(t_game *game);
int		key_press(int keycode, t_game *game);
int		key_release(int keycode, t_game *game);
int		focus_lost(t_game *game);
void	run_game(t_game *game);
void	draw_background(t_game *game);
void	draw_walls(t_game *game);
void	cast_ray(t_game *game, int x, t_ray *ray);
int		is_wall(t_game *game, int x, int y);
void	move_player(t_game *game, double dt);

/* get_next_line */
char	*get_next_line(int fd);
char	*ft_strjoin_gnl(char *s1, char const *s2);

#endif
