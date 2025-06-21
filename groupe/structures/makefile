CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

SRC = main.c abr.c file.c tas.c tas_a_star.c
OBJ = $(SRC:.c=.o)
EXEC = main

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(EXEC)

.PHONY: all clean
