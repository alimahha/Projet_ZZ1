#ifndef GRAPHE_ADJACENCE_H
#define GRAPHE_ADJACENCE_H
int** matrice_adjacence(int n);

#include "partition.h"
partition* trouver_composantes_adjacence(int** mat, int n);

void genere_graphe_adjacence(int** mat, int n);
void libere_matrice(int** mat, int n);

#endif
