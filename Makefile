NAME		= lem-in
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -O2 -fno-builtin
INCLUDES	= -I includes -I libft

# macOS only: some Command Line Tools ship a default SDK that their own
# linker cannot read ("ld: tapi error"). If a test link fails, use the newest
# installed SDK that links. Linux and working Macs skip this entirely.
ifeq ($(shell uname -s),Darwin)
TEST_SRC	= printf 'int main(void){return (0);}'
TEST_LINK	= $(CC) -x c - -o /dev/null 2>/dev/null
ifneq ($(shell $(TEST_SRC) | $(TEST_LINK) && echo ok),ok)
export SDKROOT := $(shell for s in $$(ls -dr \
	/Library/Developer/CommandLineTools/SDKs/MacOSX[0-9]*.sdk); do \
	$(TEST_SRC) | SDKROOT=$$s $(TEST_LINK) && echo $$s && break; done)
endif
endif

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= src/main.c \
			  src/parsing/read_input.c \
			  src/parsing/parse.c \
			  src/parsing/parse_room.c \
			  src/graph/room_table.c \
			  src/graph/links.c \
			  src/graph/build_graph.c \
			  src/pathfinding/heap.c \
			  src/pathfinding/dijkstra.c \
			  src/pathfinding/solve.c \
			  src/pathfinding/paths.c \
			  src/pathfinding/evaluate.c \
			  src/simulation/distribute.c \
			  src/simulation/simulate.c \
			  src/utils/memory.c \
			  src/utils/output.c

NAME_BONUS	= visu-hex
SRCS_BONUS	= bonus/src/visu_main.c \
			  bonus/src/visu_read.c \
			  bonus/src/visu_parse.c \
			  bonus/src/visu_rooms.c \
			  bonus/src/visu_moves.c \
			  bonus/src/visu_layout.c \
			  bonus/src/visu_draw.c \
			  bonus/src/visu_render.c \
			  bonus/src/visu_run.c \
			  bonus/src/visu_utils.c

OBJ_DIR		= obj
OBJS		= $(SRCS:src/%.c=$(OBJ_DIR)/%.o)
OBJS_BONUS	= $(SRCS_BONUS:bonus/src/%.c=$(OBJ_DIR)/bonus/%.o)
HEADERS		= includes/lem_in.h libft/libft.h
HEADERS_B	= bonus/includes/visu.h libft/libft.h

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(NAME) $(NAME_BONUS)

$(NAME_BONUS): $(LIBFT) $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(LIBFT) -o $(NAME_BONUS)

$(LIBFT): FORCE
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(OBJ_DIR)/%.o: src/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/bonus/%.o: bonus/src/%.c $(HEADERS_B)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I bonus/includes -I libft -c $< -o $@

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	rm -rf $(OBJ_DIR)

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	rm -f $(NAME) $(NAME_BONUS)

re: fclean all

FORCE:

.PHONY: all bonus clean fclean re FORCE
