#ifndef ALGO_H
#define ALGO_H

#include "../parcoursgraphe/Djikstra.h"


int **chemin_dijkstra2(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2);
void copier_trajet(int **source, int **destination, int nbligne, int nbcol);
int comparer_trajets(int **trajet1, int **trajet2, int nbligne, int nbcol);
int chemin_optimal_trouve(int **mur_connu, int **mur_reel, int nbligne, int nbcol,
                          int x_start, int y_start, int x_dest, int y_dest);

#endif