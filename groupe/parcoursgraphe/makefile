CC = gcc
CFLAGS = -Wall -Wextra -I../structures -I../graphes

SRCS = a_star.c Djikstra.c tas_a_star.c
OBJS = $(SRCS:.c=.o)

TARGET = mon_programme

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
