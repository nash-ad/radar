NAME	=	my_radar

CC	=	gcc

CFLAGS	=	-I./include -Wall -Wextra -Werror -lm

DEBUG	=	-g3

SRC	=	src/main.c				\
		src/ecs/vec2.c 			\
		src/utils/my_strlen.c	\
		src/utils/my_strcmp.c	\
		src/utils/my_putstr.c	\

OBJ	=	$(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean tests_clean
	rm -f $(NAME)

re: fclean all

# --- Unit tests (Criterion) ---

TEST_SRC	=	src/utils/my_strlen.c	\
			src/utils/my_strcmp.c	\
			src/utils/my_putstr.c

TEST_FILES	=	tests/test_utils.c

TEST_BIN	=	unit_tests

tests_run:
	$(CC) -I./include -Wall -Wextra $(DEBUG) --coverage \
		$(TEST_SRC) $(TEST_FILES) -o $(TEST_BIN) -lcriterion -lgcov
	./$(TEST_BIN)

tests_clean:
	rm -f $(TEST_BIN) *.gcno *.gcda

.PHONY: all clean fclean re tests_run tests_clean
