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


typedef struct {
    arete **arbres;
    int *tailles;
    int nb_arbres;
} foret_couvrante;

#include "partition.h"

graphe_aretes* generer_graphe_aretes(int n);
partition* trouver_composantes_aretes(graphe_aretes* g);
void genere_graphe_aretes(graphe_aretes* g);
void libere_graphe_aretes(graphe_aretes* g);
void Fisher_Yates(arete *aretes, int nb_aretes);
arete *Kruskal(graphe_aretes *g, int *nb_aretes_resultat, partition **out_part);

#endif
