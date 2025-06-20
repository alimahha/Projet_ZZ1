#include <stdio.h>
#include <stdlib.h>
#include "../structures/tas.h"
#include "../graphes/graphe_aretes.h"
#include "../graphes/affichage.h"

#define INF 999999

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
    int start = x_start * nbcol + y_start;
    dist[x_start][y_start] = 0;
    inserer_tas(tas, start);

    while (!estVideTas(tas)) {
        int u = extraire_min(tas);
        int i = u / nbcol;
        int j = u % nbcol;
        if (visited[i][j]) continue;
        visited[i][j] = 1;

        int voisins[4][2] = {
            {i, j - 1}, // gauche
            {i, j + 1}, // droite
            {i + 1, j}, // bas
            {i - 1, j}  // haut
        };
        int murs[4] = {1, 8, 4, 2};

        for (int d = 0; d < 4; d++) {
            int ni = voisins[d][0];
            int nj = voisins[d][1];
            if (ni >= 0 && ni < nbligne && nj >= 0 && nj < nbcol && !(mur[i][j] & murs[d]) && !visited[ni][nj]) {
                int new_dist = dist[i][j] + 1;
                if (new_dist < dist[ni][nj]) {
                    dist[ni][nj] = new_dist;
                    inserer_tas(tas, ni * nbcol + nj);
                }
            }
        }
    }

    for (int i = 0; i < nbligne; i++) free(visited[i]);
    free(visited);
    free(tas->tableau);
    free(tas);

    return dist;
}


void affiche(int **t, int nbcol, int nbligne) {
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (t[i][j] == 999999) printf("∞ ");
            else printf("%d ", t[i][j]);
        }
        puts("");
    }
}

int main() {
    int nbcol = 5, nbligne = 5;
    int x1 = 0, y1 = 0, x2 = 4, y2 = 4;

    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal(g, &g->nb_aretes);
    afficheMatriceUTF8(g, nbcol, nbligne, x1, y1);

    int **mur = Creatematrix(g, nbcol, nbligne);
    int **dist = dijkstra(mur, nbligne, nbcol, x1, y1);

    printf("\n--- Distances depuis (%d,%d) ---\n", x1, y1);
    affiche(dist, nbcol, nbligne);

    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(dist[i]);
    }
    free(mur);
    free(dist);
    libere_graphe_aretes(g);
    return 0;
}
