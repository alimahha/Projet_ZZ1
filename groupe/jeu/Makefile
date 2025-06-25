CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lSDL2 -lSDL2_image -lm

# Fichiers sources

#SRCS = jeu.c ../graphes/partition.c ../graphes/graphe_adjacence.c ../graphes/graphe_aretes.c ../graphes/affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c
SRCS = jeutxt.c jeu.c ../AlgoPrincipal/algo.c ../AlgoPrincipal/algo2.c ../graphes/partition.c ../graphes/graphe_adjacence.c ../graphes/graphe_aretes.c ../graphes/affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../structures/abr.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c
#SRCS = jeu.c ../graphes/partition.c ../graphes/graphe_adjacence.c ../graphes/graphe_aretes.c ../graphes/affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c
#SRCS = jeutxt.c jeu.c ../graphes/partition.c ../graphes/graphe_adjacence.c ../graphes/graphe_aretes.c ../graphes/affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c
OBJS = $(SRCS:.c=.o)

# Nom de l'exécutable
TARGET = graphe

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.dot
