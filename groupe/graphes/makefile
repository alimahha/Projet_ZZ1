CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11

# Fichiers sources
SRCS = main.c partition.c graphe_adjacence.c graphe_aretes.c

# Fichiers objets
OBJS = $(SRCS:.c=.o)

# Nom de l'exécutable
TARGET = graphe

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.dot

