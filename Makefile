NAME	=	my_radar

CC	=	clang

CFLAGS	=	-I./include -Wall -Wextra -Werror

LIBS	=	-lm -lcsfml-graphics -lcsfml-system -lcsfml-window -lcsfml-audio

ifdef DEBUG
CFLAGS += -g3
endif

SRC	=	src/main.c					\
        src/help.c					\
		src/ecs/vec2.c 				\
		src/ecs/ecs.c				\
		src/ui/ui_load.c			\
		src/ui/ui_load_textures.c   \
		src/utils/my_strlen.c		\
		src/utils/my_strcmp.c		\
		src/utils/my_putstr.c		\
		src/utils/print_error.c		\
		src/utils/metrics_to_str.c	\
		src/parser/parse_number.c	\
		src/parser/parse_line.c		\
		src/parser/script.c			\
		src/parser/script_load.c	\
		src/parser/parser_error.c	\
		src/controller/controller.c \
		src/controller/rendering.c \
		src/controller/rendering_qt.c \
		src/controller/input.c \
		src/controller/update.c \
		src/collision/rect.c \
		src/collision/quadtree_mem_handling.c \
		src/collision/quadtree_handling.c \
		src/collision/quadtree_insert.c \
		src/collision/quadtree_query.c \
		src/collision/control_area.c \
		src/collision/overlap.c \
		src/controller/collision_setup.c \
		src/controller/collisions.c \

OBJ	=	$(SRC:.c=.o)

all: $(NAME)

$(NAME):	$(OBJ)
	$(CC) -O2 $(CFLAGS) $(OBJ) -o $(NAME) $(LIBS)

clean:
	rm -f $(OBJ)

fclean: clean tests_clean
	rm -f $(NAME)

re: fclean all

# --- Unit tests (Criterion) ---

TEST_SRC	=	src/utils/my_strlen.c	\
			src/utils/my_strcmp.c	\
			src/utils/my_putstr.c	\
			src/parser/parse_number.c	\
			src/parser/parse_line.c	\
			src/parser/script.c	\
			src/parser/script_load.c	\
			src/parser/parser_error.c

TEST_FILES	=	tests/test_utils.c	\
			tests/test_parser.c

TEST_BIN	=	unit_tests

tests_run:
	$(CC) -I./include -Wall -Wextra $(DEBUG) --coverage \
		$(TEST_SRC) $(TEST_FILES) -o $(TEST_BIN) -lcriterion -lgcov
	./$(TEST_BIN)

tests_clean:
	rm -f $(TEST_BIN) *.gcno *.gcda

# --- Memory leaks ----
mem_leaks:
	valgrind --leak-check=full --show-leak-kinds=definite,indirect --undef-value-errors=no ./my_radar $(SCRIPT)

.PHONY: all clean fclean re tests_run tests_clean
