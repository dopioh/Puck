CC      = cc
CFLAGS  = -Wall -Wextra -std=c11 -g -MMD -MP

NAME    = puck
SRC     = $(wildcard *.c)
OBJ     = $(SRC:.c=.o)
DEP     = $(OBJ:.o=.d)

.PHONY: all run clean re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(NAME)
	./$(NAME)

clean:
	rm -f $(OBJ) $(DEP) $(NAME)

re: clean
	$(MAKE) all
	./$(NAME)

-include $(DEP)
