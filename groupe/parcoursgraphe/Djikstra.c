#include <stdlib.h>
#include "../structures/tas.h"
#include "../graphes/affichage.h"
#include "../parcoursgraphe/bfs.h"
#include "../structures/file.h"
#include "../graphes/partition.h"
#define LIGNES 5
#define COLONNES 5
#define INF 999999


int getPoids(int val) {
    if (val & EAU) return 5;
    if (val & HERBE) return 2;
    return 1;
}

int **dijkstra(int **mur, int nbligne, int nbcol, int x_start, int y_start) {
    int **dist = malloc(nbligne * sizeof(int *));
    int **visited = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++) {
        dist[i] = malloc(nbcol * sizeof(int));
        visited[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++) {
            dist[i][j] = INF;
            visited[i][j] = 0;
        }
    }

    TasMin *tas = creer_tas(nbligne * nbcol);
    dist[x_start][y_start] = 0;
    inserer_tas(tas, x_start * nbcol + y_start);

    // Déplacements et directions
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs[] = {HAUT, BAS, GAUCHE, DROIT};

    while (!estVideTas(tas)) {
        int current = extraire_min(tas);
        int x = current / nbcol;
        int y = current % nbcol;

        if (visited[x][y]) continue;
        visited[x][y] = 1;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            // Hors limites
            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;

            // Vérifie que le mur ne bloque pas
            if (mur[x][y] & murs[d])
                continue;

            int poids = getPoids(mur[nx][ny]);
            int nouvelle_dist = dist[x][y] + poids;

            if (nouvelle_dist < dist[nx][ny]) {
                dist[nx][ny] = nouvelle_dist;
                inserer_tas(tas, nx * nbcol + ny);
            }
        }
    }

    for (int i = 0; i < nbligne; i++)
        free(visited[i]);
    free(visited);
    liberer_tas(tas);

    return dist;
}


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
