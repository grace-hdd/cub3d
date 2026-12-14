
NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror -std=gnu17

SRC_DIR = src
BONUS_DIR = bonus
OBJ_DIR = obj

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

MLX_DIR = minilibx-linux
MLX = $(MLX_DIR)/libmlx.a

INCLUDES = -Iinc -I$(LIBFT_DIR) -I$(MLX_DIR)
BONUS_INCLUDES = $(INCLUDES) -I$(BONUS_DIR)/inc

LDFLAGS = $(LIBFT) $(MLX) -lXext -lX11 -lm

HEADERS = inc/cub3d.h
BONUS_HEADERS = $(HEADERS) $(BONUS_DIR)/inc/cub3d_bonus.h

COMMON = main.c \
	parsing/check_args.c parsing/read_file.c parsing/parse_texture.c \
	parsing/parse_color.c parsing/parse_elements.c parsing/parse_utils.c \
	parsing/parse_map.c parsing/parse_map_utils.c parsing/parse_player.c parsing/parse_element_checks.c \
	parsing/check_map.c \
	render/player_view.c render/window.c render/textures.c render/input.c render/background.c render/walls.c render/wall_texture.c render/raycast.c \
	utils/error.c utils/get_next_line.c utils/get_next_line_utils.c

SRCS = $(COMMON) render/events.c render/move.c parsing/map_chars.c render/map_cells.c
BONUS_SRCS = render/events_bonus.c render/move_bonus.c render/minimap_bonus.c render/mouse_bonus.c \
	parsing/map_chars_bonus.c render/map_cells_bonus.c render/door_bonus.c \
	render/sprite_bonus.c render/sprite_load_bonus.c \
	render/sprite_kind_bonus.c render/gems_bonus.c

OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
BONUS_OBJS = $(addprefix $(OBJ_DIR)/, $(COMMON:.c=.o)) \
	$(addprefix $(OBJ_DIR)/$(BONUS_DIR)/, $(BONUS_SRCS:.c=.o))

ifeq ($(wildcard $(NAME)),)
$(shell rm -f $(OBJ_DIR)/.mandatory $(OBJ_DIR)/.bonus)
endif

all: $(OBJ_DIR)/.mandatory

$(NAME): $(OBJ_DIR)/.mandatory

$(OBJ_DIR)/.mandatory: $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)
	@rm -f $(OBJ_DIR)/.bonus
	@touch $@

bonus: $(OBJ_DIR)/.bonus

$(OBJ_DIR)/.bonus: $(LIBFT) $(MLX) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LDFLAGS) -o $(NAME)
	@rm -f $(OBJ_DIR)/.mandatory
	@touch $@

$(OBJ_DIR)/$(BONUS_DIR)/%.o: $(BONUS_DIR)/src/%.c $(BONUS_HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(BONUS_INCLUDES) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR) CC="cc -std=gnu17"

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(MLX_DIR) clean
	rm -rf $(OBJ_DIR)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
