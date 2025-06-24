CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lSDL2 -lSDL2_image -lm

# Fichiers sources
SRCS = djikstra_main.c ../graphes/partition.c ../graphes/graphe_aretes.c ../structures/tas_a_star.c Djikstra.c ../parcoursgraphe/bfs.c ../structures/file.c ../graphes/affichage.c
OBJS = $(SRCS:.c=.o)

# Nom de l'exécutable
TARGET = main

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.dot