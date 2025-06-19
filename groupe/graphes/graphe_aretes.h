#ifndef GRAPHE_ARETES_H
#define GRAPHE_ARETES_H

typedef struct {
    int a;
    int b;
} arete;

typedef struct {
    int nb_sommets;
    int nb_aretes;
    arete* aretes;
} graphe_aretes;

#include "partition.h"

graphe_aretes* generer_graphe_aretes(int n);
partition* trouver_composantes_aretes(graphe_aretes* g);
void genere_graphe_aretes(graphe_aretes* g);
void libere_graphe_aretes(graphe_aretes* g);

#endif
