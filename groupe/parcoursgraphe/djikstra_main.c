#include "Djikstra.h"

#define LIGNES 5
#define COLONNES 5

int main() {
    int nbcol = COLONNES;
    int nbligne = LIGNES;

    // Remplacement ici
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);

    genere_graphe_aretes(g);

    printf("Graphe généré avec %d sommets et %d arêtes.\n", g->nb_sommets, g->nb_aretes);

    int **mur = Creatematrix(g, nbcol, nbligne);

    // Ajouter les terrains (ROUTE, HERBE, EAU)
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    // Calcul des distances pondérées
    int **dist = dijkstra(mur, nbligne, nbcol, 0, 0);

    // Affichage de la matrice des distances
    printf("\nMatrice des distances pondérées depuis (0,0) :\n");
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (dist[i][j] == INF) {
                printf(" ∞ ");
            } else {
                printf("%2d ", dist[i][j]);
            }
        }
        printf("\n");
    }

    // Libération mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(dist[i]);
    }
    free(mur);
    free(dist);
    libere_graphe_aretes(g);

    return 0;
}

