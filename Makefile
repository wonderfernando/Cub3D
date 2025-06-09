# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/08 17:40:26 by ferda-si          #+#    #+#              #
#    Updated: 2025/06/09 14:43:00 by cgouveia         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

FILES = src/check_map.c \
		src/get_next_line.c \
        src/get_next_line_utils.c \
		src/main.c \
        src/verify_params.c \
        src/verify_interior.c \
        src/utils.c \
        src/valide_map.c \
        src/utils_two.c \
        src/utils_validate.c \
		src/utils_map_three.c \
		src/utils_four.c \
		src/utils_five.c \
		src/utils_six.c \
		src/mlx.c \
		src/moves.c \
		src/render_funcs_two.c \
		src/render_funcs.c \
		src/calc.c \
		src/calc_one.c \
		src/mlx_two.c \
		src/mlx_utils.c \
		src/calc_two.c \
		src/moving.c \
		


OBJS = $(FILES:src/%.c=objs/%.o)

CFLAGS          = -Wall -Werror -Wextra
MLXFLAGS = -L ./minilibx-linux -lmlx -Ilmlx -lXext -lX11 -lm
NAME = cub3d

LIBFT = ./libft/libft.a

OBJS_PATH = objs/
FILES_PATH = src/

all: $(NAME) $(OBJS)

$(NAME): $(OBJS)
	@$(MAKE) --no-print-directory -C ./libft
	@$(MAKE) --no-print-directory -C ./minilibx-linux
	cc $(CFLAGS) -I headers $(OBJS) $(LIBFT) $(MLXFLAGS) -o $(NAME)

$(OBJS_PATH)%.o: $(FILES_PATH)%.c
	@mkdir -p objs
	cc $(CFLAGS) -I headers -c $< -o $@

clean:
	rm -f $(OBJS)
	rm -rf $(OBJS_PATH)
	@$(MAKE) clean -C ./libft

fclean: clean
	rm -f $(NAME)
	rm -rf $(OBJS_PATH)
	@$(MAKE) fclean -C ./libft

re: fclean clean all