#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"
#include "affichage.h"

int main()
{
    srand(time(NULL));
    int n = 15;
    
    int **mat = matrice_adjacence(n);
    partition *part = trouver_composantes_adjacence(mat, n);

    if (part)
    {
        genere_graphe_adjacence(mat, n);
        genere_graphe_avec_composantes(part, n, "g1.dot");
        libere_partition(part);
    }

    libere_matrice(mat, n);

    graphe_aretes *g = generer_graphe_aretes(n);
    if (!g)
    {
        fprintf(stderr, "Erreur de génération du graphe.\n");
        return 1;
    }

    genere_graphe_aretes(g);

    printf("\n--- Arêtes du graphe initial ---\n");
    for (int i = 0; i < g->nb_aretes; i++)
    {
        printf("  %d -- %d\n", g->aretes[i].a, g->aretes[i].b);
    }

    int nb_res = 0;
    arete *arbre_couvrant = Kruskal(g, &nb_res);

    if (!arbre_couvrant)
    {
        fprintf(stderr, "Erreur dans Kruskal.\n");
        libere_graphe_aretes(g);
        return 1;
    }

    printf("\n--- Arêtes de l’arbre (ou forêt) couvrant résultant de Kruskal ---\n");
    for (int i = 0; i < nb_res; i++)
    {
        printf("  %d -- %d\n", arbre_couvrant[i].a, arbre_couvrant[i].b);
    }
    graphe_aretes* graphe = genere_graphe_laby(5,3);
    graphe->aretes=Kruskal(graphe,&graphe->nb_aretes);
    genere_graphe_aretes(graphe);
    affichedroite(graphe,5,3);
    free(arbre_couvrant);
    libere_graphe_aretes(g);

    return 0;
}
