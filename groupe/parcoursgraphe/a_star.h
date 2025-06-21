#ifndef A_STAR_H
#define A_STAR_H
#include "../structures/tas_a_star.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"
#include "Djikstra.h"

int **a_star(int **mur, int nbligne, int nbcol, int x_start, int y_start, int x_goal, int y_goal);
int heuristique(int x1, int y1, int x2, int y2);

#endif