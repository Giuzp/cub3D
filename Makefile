# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jturrel <jturrel@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/05 16:33:55 by dcresce           #+#    #+#              #
#    Updated: 2026/12/05 00:09:18 by jturrel          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Colors
GREEN	= \033[0;32m
RED		= \033[0;31m
YELLOW	= \033[0;33m
RESET	= \033[0m

#Standard

.DEFAULT_GOAL := all

NAME		= cub3D
INC_DIR		= inc
SRCS_DIR 	= ./
OBJS_DIR 	= obj/
CC 			= gcc
RM 			= rm -f
CFLAGS 		= -Wall -Wextra -Werror -std=c99 -D_POSIX_C_SOURCE=200809L -g -O2 #-fsanitize=address

#Valgrind
MAP ?= maps/test.cub
VALGRIND_FLAGS ?= --track-origins=yes --leak-check=full --show-leak-kinds=all

#mlx
MLX_DIR = minilibx
MLX_LIB = $(MLX_DIR)/libmlx.a
MLX_INC = -I$(MLX_DIR)
MLX_LNK = -L$(MLX_DIR) -lXrandr -lXext -lX11 -lm -lbsd

#libft
LIBFT_PATH = libft/
LIBFT = $(LIBFT_PATH)libft.a

#Sources

MAIN = src/main

PARS_DIR = src/parsing/
PARS = get_config store_map validate_map validate_map_helpers \
read_store_cubfile \
utils_parsing \
checking_parsing \
check_map_is_ok texture_identifiers \
config_init parsing_helpers

MLX_SRC_DIR = src/mlx/
MLX = mlx_init mlx_keys mlx_loop mlx_draw mlx_monitor_selection_bonus \
player_movement

MINIMAP_DIR = src/minimap/
MINIMAP = minimap minimap_helpers

CLEANING_DIR = src/cleaning/
CLEANING = clean_exit clean_helpers

RAYCAST_DIR = src/raycasting/
RAYCAST = raycasting 

RAY_BACK_DIR = src/raycasting/backend/
RAY_BACK = calculate_dist dda camera_plane

RAY_FRONT_DIR = src/raycasting/frontend/
RAY_FRONT = init_texture_image \
getpixel \
draw_background \
draw_column \

SRC_FILES += $(MAIN)
SRC_FILES += $(addprefix $(PARS_DIR),$(PARS))
SRC_FILES += $(addprefix $(CLEANING_DIR),$(CLEANING))
SRC_FILES += $(addprefix $(MLX_SRC_DIR),$(MLX))
SRC_FILES += $(addprefix $(MINIMAP_DIR),$(MINIMAP))
SRC_FILES += $(addprefix $(RAYCAST_DIR),$(RAYCAST))
SRC_FILES += $(addprefix $(RAY_BACK_DIR),$(RAY_BACK))
SRC_FILES += $(addprefix $(RAY_FRONT_DIR),$(RAY_FRONT))

SRCS = $(addprefix $(SRCS_DIR), $(addsuffix .c, $(SRC_FILES)))
OBJS = $(addprefix $(OBJS_DIR), $(addsuffix .o, $(SRC_FILES)))
DEPS = $(OBJS:.o=.d)

-include $(DEPS)

###

OBJSF 		= .cache_exists
INCLUDES 	= -I$(INC_DIR) -I$(LIBFT_PATH) $(MLX_INC)

$(MLX_LIB):
	@$(MAKE) -C $(MLX_DIR) CC=gcc CFLAGS="-O3 -std=gnu89 -I.."
	@echo "mlx compiled"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH) all

all: $(MLX_LIB) ${NAME}

$(NAME): $(LIBFT) $(MLX_LIB) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(MLX_LIB) $(MLX_LNK) $(LIBFT) -o $(NAME)
	@echo -e "$(GREEN)✓ Build OK: $(NAME)$(RESET)"

$(OBJS_DIR)%.o : $(SRCS_DIR)%.c | $(OBJSF)
	@$(CC) $(CFLAGS) -MMD -MP $(INCLUDES) -c $< -o $@

$(OBJSF):
	@mkdir -p $(OBJS_DIR)
	@mkdir -p $(OBJS_DIR)$(PARS_DIR)
	@mkdir -p $(OBJS_DIR)$(CLEANING_DIR)
	@mkdir -p $(OBJS_DIR)$(MLX_SRC_DIR)
	@mkdir -p $(OBJS_DIR)$(MINIMAP_DIR)
	@mkdir -p $(OBJS_DIR)$(RAYCAST_DIR)
	@mkdir -p $(OBJS_DIR)$(RAY_BACK_DIR)
	@mkdir -p $(OBJS_DIR)$(RAY_FRONT_DIR)

clean:
	@$(RM) -rf $(OBJS_DIR)
	@$(RM) -f $(OBJSF)
	@$(MAKE) -C $(LIBFT_PATH) clean
	@$(MAKE) -C $(MLX_DIR) clean
	@echo -e "$(RED)✗ Objects removed$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_PATH) fclean 
	@$(MAKE) -C $(MLX_DIR) clean 
	@echo -e "$(RED)✗ $(NAME) removed$(RESET)"

re: fclean all

valgrind: $(NAME) minilibx.supp
	valgrind $(VALGRIND_FLAGS) --suppressions=minilibx.supp ./$(NAME) "$(MAP)"

.PHONY : all clean fclean re valgrind
