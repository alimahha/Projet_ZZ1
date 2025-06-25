CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -D_GNU_SOURCE
LDFLAGS = -lSDL2 -lSDL2_image -lm

# Fichiers sources

SRCS = main.c ../graphes/partition.c ../graphes/graphe_adjacence.c ../graphes/graphe_aretes.c ../graphes/affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c ../Transformation/complexes.c ../AlgoPrincipal/algo.c ../AlgoPrincipal/algo2.c ../structures/abr.c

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
