#ifndef GRAPHE_ARETES_H
#define GRAPHE_ARETES_H
#include "partition.h"

typedef struct
{
    int a;
    int b;
} arete;

typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

graphe_aretes *generer_graphe_aretes(int n);
graphe_aretes* genere_graphe_laby(int n,int p);
partition *trouver_composantes_aretes(graphe_aretes *g);
void genere_graphe_aretes(graphe_aretes *g);
void libere_graphe_aretes(graphe_aretes *g);
void Fisher_Yates(arete *aretes, int nb_aretes);
void Kruskal(graphe_aretes *g, int *nb_resultat);
void Kruskal_p(graphe_aretes *g, int *nb_resultat, float p);
#endif
