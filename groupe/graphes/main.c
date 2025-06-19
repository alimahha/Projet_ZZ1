#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "partition.h"
#include "graphe_adjacence.h"
#include "graphe_aretes.h"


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
    if (g)
    {
        genere_graphe_aretes(g);
    }

    partition *part2 = trouver_composantes_aretes(g);
    if (part2)
    {
        genere_graphe_avec_composantes(part2, n, "g2.dot");
        libere_partition(part2);
    }

    if (g)
    {
        int nb_res;
        arete *arbre_couvrant = Kruskal(g, &nb_res);

        if (arbre_couvrant)
        {
            printf("\n--- Arêtes de l'arbre couvrant obtenu par Kruskal (aléatoire) ---\n");
            for (int i = 0; i < nb_res; i++)
            {
                printf("  %d -- %d\n", arbre_couvrant[i].a, arbre_couvrant[i].b);
            }
            free(arbre_couvrant);
        }
    }

    libere_graphe_aretes(g);
    return 0;
}
