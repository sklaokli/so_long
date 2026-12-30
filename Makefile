NAME		= so_long
BONUS_NAME	= so_long_bonus
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Wunreachable-code -fno-builtin -Ofast
RM			= rm -rf

SRC_DIR		= src
BONUS_DIR	= src_bonus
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
B_HEADERS	= $(HEADERS) $(INC_DIR)/so_long_bonus.h

MAND_SRCS	= main.c \
			  map/args.c \
			  map/loader.c \
			  map/validate.c \
			  map/bfs.c \
			  gfx/window.c \
			  gfx/scene.c \
			  game/lifecycle.c \
			  game/input.c \
			  game/move.c \
			  utils/mem.c \
			  utils/str.c \
			  utils/io.c

BONUS_SRCS	= main.c \
			  map/args.c \
			  map/loader.c \
			  map/validate.c \
			  map/bfs.c \
			  gfx/window.c \
			  gfx/scene.c \
			  gfx/backdrop.c \
			  gfx/sprites.c \
			  gfx/coin.c \
			  gfx/hud.c \
			  game/lifecycle.c \
			  game/input.c \
			  game/move.c \
			  game/loop.c \
			  game/restart.c \
			  enemy/enemy_init.c \
			  enemy/enemy.c \
			  menu/levels.c \
			  menu/menu.c \
			  utils/mem.c \
			  utils/str.c \
			  utils/io.c

MAND_OBJS	= $(addprefix $(BUILD_DIR)/, $(MAND_SRCS:.c=.o))
BONUS_OBJS	= $(addprefix $(BUILD_DIR)/bonus/, $(BONUS_SRCS:.c=.o))

all: $(NAME)

bonus: $(BONUS_NAME)

$(MLX_HDR):
	@$(RM) $(MLX_DIR)
	@mkdir -p $(dir $(MLX_DIR))
	git clone --depth 1 --branch $(MLX_TAG) $(MLX_REPO) $(MLX_DIR)

$(MLX_LIB): $(MLX_HDR)
	@cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	@$(MAKE) -sC $(MLX_DIR)/build

$(BUILD_DIR)/bonus/%.o: $(BONUS_DIR)/%.c $(B_HEADERS) | $(MLX_HDR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(MLX_HDR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(NAME): $(MLX_LIB) $(MAND_OBJS)
	$(CC) $(CFLAGS) $(MAND_OBJS) $(MLX_FLAGS) -o $(NAME)

$(BONUS_NAME): $(MLX_LIB) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(MLX_FLAGS) -o $(BONUS_NAME)

clean:
	$(RM) $(BUILD_DIR)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME) $(MLX_DIR)/build

distclean: fclean
	$(RM) $(MLX_DIR)

re: fclean all

test: $(NAME) $(BONUS_NAME)
	@./tests/run_tests.sh

leak: $(BONUS_NAME)
	valgrind --leak-check=full --show-leak-kinds=all \
		--errors-for-leak-kinds=all --suppressions=tests/valgrind.supp \
		./$(BONUS_NAME) $(MAP)

.PHONY: all bonus clean fclean distclean re test leak
