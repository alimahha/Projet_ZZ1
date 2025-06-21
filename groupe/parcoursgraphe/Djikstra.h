#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <stdlib.h>
#include "../structures/tas.h"
#include "../graphes/affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../structures/file.h"
#include "../graphes/partition.h"

#define INF 999999
#define COLONNES 5
#define LIGNES 5

int getPoids(int val);
int **dijkstra(int **mur, int nbligne, int nbcol, int x_start, int y_start);
int **chemin_dijkstra(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2);
int **dijkstra(int **mur, int nbligne, int nbcol, int x_start, int y_start);

#endif
