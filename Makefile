NAME		= so_long
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Wunreachable-code -Ofast
RM			= rm -rf

SRC_DIR		= src
INC_DIR		= include
BUILD_DIR	= build

MLX_REPO	= https://github.com/codam-coding-college/MLX42.git
MLX_TAG		= v2.4.1
MLX_DIR		= lib/MLX42
MLX_HDR		= $(MLX_DIR)/include/MLX42/MLX42.h
MLX_LIB		= $(MLX_DIR)/build/libmlx42.a
MLX_FLAGS	= $(MLX_LIB) -ldl -lglfw -pthread -lm

INC			= -I$(INC_DIR) -I$(MLX_DIR)/include
HEADERS		= $(addprefix $(INC_DIR)/, config.h types.h so_long.h)

SRCS		= main.c \
			  map/args.c \
			  map/loader.c \
			  map/validate.c \
			  map/bfs.c \
			  gfx/backdrop.c \
			  gfx/window.c \
			  gfx/scene.c \
			  gfx/coin.c \
			  gfx/hud.c \
			  game/lifecycle.c \
			  game/input.c \
			  game/move.c \
			  game/loop.c \
			  game/restart.c \
			  menu/levels.c \
			  menu/menu.c \
			  enemy/init.c \
			  enemy/patrol.c \
			  utils/mem.c \
			  utils/str.c \
			  utils/io.c

OBJS		= $(addprefix $(BUILD_DIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(MLX_HDR):
	@$(RM) $(MLX_DIR)
	@mkdir -p $(dir $(MLX_DIR))
	git clone --depth 1 --branch $(MLX_TAG) $(MLX_REPO) $(MLX_DIR)

$(MLX_LIB): $(MLX_HDR)
	@cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	@$(MAKE) -sC $(MLX_DIR)/build

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(MLX_HDR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(NAME): $(MLX_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)

clean:
	$(RM) $(BUILD_DIR)

fclean: clean
	$(RM) $(NAME) $(MLX_DIR)/build

distclean: fclean
	$(RM) $(MLX_DIR)

re: fclean all

test: $(NAME)
	@./tests/run_tests.sh

leak: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all \
		--errors-for-leak-kinds=all --suppressions=tests/valgrind.supp \
		./$(NAME) $(MAP)

.PHONY: all clean fclean distclean re test leak
