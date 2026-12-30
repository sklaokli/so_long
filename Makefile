NAME		= so_long
BONUS_NAME	= so_long_bonus
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Wunreachable-code -Ofast
RM			= rm -rf

SRC_DIR		= src
INC_DIR		= include
BUILD_DIR	= build

MLX_REPO	= https://github.com/codam-coding-college/MLX42.git
MLX_TAG		= v2.4.1
MLX_DIR		= lib/MLX42
MLX_LIB		= $(MLX_DIR)/build/libmlx42.a
MLX_FLAGS	= $(MLX_LIB) -ldl -lglfw -pthread -lm

INC			= -I$(INC_DIR) -I$(MLX_DIR)/include
HEADERS		= $(addprefix $(INC_DIR)/, config.h types.h so_long.h)
B_HEADERS	= $(HEADERS) $(INC_DIR)/so_long_bonus.h

CORE_SRCS	= utils/mem.c \
			  utils/str.c \
			  utils/io.c \
			  map/args.c \
			  map/loader.c \
			  map/validate.c \
			  map/bfs.c \
			  gfx/window.c \
			  gfx/scene.c \
			  game/lifecycle.c \
			  game/move.c

MAND_SRCS	= $(CORE_SRCS) \
			  main.c \
			  game/input.c

BONUS_SRCS	= $(CORE_SRCS) \
			  bonus/main_bonus.c \
			  bonus/input_bonus.c \
			  bonus/anim_bonus.c \
			  bonus/hud_bonus.c \
			  bonus/restart_bonus.c \
			  bonus/enemy_init_bonus.c \
			  bonus/enemy_bonus.c

MAND_OBJS	= $(addprefix $(BUILD_DIR)/, $(MAND_SRCS:.c=.o))
BONUS_OBJS	= $(addprefix $(BUILD_DIR)/, $(BONUS_SRCS:.c=.o))

all: $(NAME)

bonus: $(BONUS_NAME)

$(MLX_DIR):
	@mkdir -p $(dir $(MLX_DIR))
	git clone --depth 1 --branch $(MLX_TAG) $(MLX_REPO) $(MLX_DIR)

$(MLX_LIB): | $(MLX_DIR)
	@cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	@$(MAKE) -sC $(MLX_DIR)/build

$(BUILD_DIR)/bonus/%.o: $(SRC_DIR)/bonus/%.c $(B_HEADERS) | $(MLX_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(MLX_DIR)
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

.PHONY: all bonus clean fclean distclean re test
