#include "Djikstra.h"

#define LIGNES 5
#define COLONNES 5

int main() {
    int nbcol = COLONNES;
    int nbligne = LIGNES;

    // Génération du graphe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    genere_graphe_aretes(g);

    // Création de la matrice de murs
    int **mur = Creatematrix(g, nbcol, nbligne);

    // Ajout des types de terrain (ROUTE, HERBE, EAU)
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    // Affichage de la matrice des murs et des types de terrain
    printf("\nMatrice des murs et terrains :\n");
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            printf("%3d ", mur[i][j]);
        }
        printf("\n");
    }

    // Point de départ et d'arrivée pour le chemin
    int x_start = 0, y_start = 0;
    int x_end = 4, y_end = 4;

    // Calcul du plus court chemin avec Dijkstra
    int **path = chemin_dijkstra(mur, nbligne, nbcol, x_start, y_start, x_end, y_end);

    // Affichage du chemin
    printf("\nMatrice du plus court chemin de (%d,%d) à (%d,%d) :\n", x_start, y_start, x_end, y_end);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (path[i][j] == -1) {
                printf("  . ");
            } else {
                printf("%3d ", path[i][j]);
            }
        }
        printf("\n");
    }

    // Libération de la mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(path[i]);
    }
    free(mur);
    free(path);
    libere_graphe_aretes(g);

    return 0;
}
