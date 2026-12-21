NAME		= codexion
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
CFLAGS      += -Wdouble-promotion
SANFLAGS 	= -fsanitize=thread,undefined -fno-omit-frame-pointer -g3 -fno-sanitize-recover=all

SRCS		= $(wildcard *.c)
OBJS		= $(SRCS:.c=.o)
HEADERS		= $(wildcard *.h)

TEST_SRCS	= $(wildcard tests/test_*.c)
TEST_BINS	= $(TEST_SRCS:.c=)
TEST_HEADERS	= $(wildcard tests/*.h)
LIB_SRCS	= $(filter-out codexion.c,$(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_BINS): %: %.c $(LIB_SRCS) $(HEADERS) $(TEST_HEADERS)
	$(CC) $(CFLAGS) $(SANFLAGS) -I. $< $(LIB_SRCS) -o $@ && $@ --report-error || exit 1;

test: $(TEST_BINS)
	@for t in $(TEST_BINS); do \
		echo "==> $$t"; \
		./$$t || { echo "FAILED: $$t"; exit 1; }; \
	done

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) $(TEST_BINS)

re: fclean all

.PHONY: all test clean fclean re
