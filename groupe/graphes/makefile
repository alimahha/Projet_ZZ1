CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lSDL2 -lSDL2_image -lm

# Fichiers sources
#SRCS = automaticarbfs.c partition.c graphe_adjacence.c graphe_aretes.c affichage.c ../parcoursgraphe/bfs.c ../structures/file.c
#SRCS = automaticar_aetoile.c partition.c graphe_adjacence.c graphe_aretes.c affichage.c ../parcoursgraphe/a_star.c ../structures/tas_a_star.c ../parcoursgraphe/Djikstra.c ../structures/tas.c ../parcoursgraphe/bfs.c ../structures/file.c
# SRCS = main.c partition.c graphe_adjacence.c graphe_aretes.c affichage.c ../parcoursgraphe/bfs.c ../structures/file.c
SRCS = automaticar_dijkstra.c partition.c graphe_adjacence.c graphe_aretes.c affichage.c ../parcoursgraphe/bfs.c ../structures/file.c ../parcoursgraphe/Djikstra.c ../structures/tas_a_star.c
# Fichiers objets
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
