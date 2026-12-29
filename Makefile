NAME		= so_long
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Wunreachable-code -Ofast
RM			= rm -rf

SRC_DIR		= src
INC_DIR		= include
BUILD_DIR	= build
LIB_DIR		= lib/libft
GNL_DIR		= lib/get_next_line
MLX_DIR		= lib/MLX42

LIBFT		= $(LIB_DIR)/libft
GNL			= $(GNL_DIR)/get_next_line
MLX_LIB		= $(MLX_DIR)/build/libmlx42.a
MLX_FLAGS	= $(MLX_LIB) -ldl -lglfw -pthread -lm

INC			= -I$(INC_DIR) -I$(LIB_DIR)/includes -I$(GNL_DIR)/includes -I$(MLX_DIR)/include

HEADERS		= $(addprefix $(INC_DIR)/, so_long.h config.h player.h map.h game.h)

FILES		= main/main.c \
			  parse/args.c \
			  parse/reader.c \
			  parse/validate.c \
			  parse/flood_fill.c \
			  render/window.c \
			  render/draw.c \
			  game/input.c \
			  game/movement.c \
			  utils/init.c \
			  utils/cleanup.c

OBJS		= $(addprefix $(BUILD_DIR)/, $(FILES:.c=.o))

all: $(NAME)

$(LIBFT):
	@$(MAKE) -sC $(LIB_DIR)

$(GNL):
	@$(MAKE) -sC $(GNL_DIR)

$(MLX_LIB):
	@cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	@$(MAKE) -sC $(MLX_DIR)/build

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(NAME): $(LIBFT) $(GNL) $(MLX_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX_FLAGS) -o $(NAME)

clean:
	$(RM) $(BUILD_DIR)
	@$(MAKE) -sC $(LIB_DIR) clean
	@$(MAKE) -sC $(GNL_DIR) clean

fclean: clean
	$(RM) $(NAME) $(MLX_DIR)/build
	@$(MAKE) -sC $(LIB_DIR) fclean
	@$(MAKE) -sC $(GNL_DIR) fclean

re: fclean all

test: $(NAME)
	@./tests/test_maps.sh

.PHONY: all clean fclean re test
