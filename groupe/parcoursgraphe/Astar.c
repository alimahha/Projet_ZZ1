#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../structures/tas.h"
#include "../graphes/graphe_aretes.h"
#include "dijkstra.h"
#include "a_star.h"

static int heuristique_euclidienne(int i, int j, int x_goal, int y_goal) {
    double dx = x_goal - i;
    double dy = y_goal - j;
    return (int)(sqrt(dx * dx + dy * dy));
}

int **a_star(int **mur, int nbligne, int nbcol,
             int x_start, int y_start, int x_goal, int y_goal) {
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
    int h0 = heuristique_euclidienne(x_start, y_start, x_goal, y_goal);
    inserer_tas_avec_prio(tas, x_start * nbcol + y_start, h0);

    while (!estVideTas(tas)) {
        int u = extraire_min(tas);
        int i = u / nbcol;
        int j = u % nbcol;

        if (visited[i][j]) continue;
        visited[i][j] = 1;

        if (i == x_goal && j == y_goal) break;

        int voisins[4][2] = {
            {i, j - 1}, {i, j + 1}, {i + 1, j}, {i - 1, j}
        };
        int murs[4] = {1, 8, 4, 2};

        for (int d = 0; d < 4; d++) {
            int ni = voisins[d][0];
            int nj = voisins[d][1];

            if (ni >= 0 && ni < nbligne && nj >= 0 && nj < nbcol &&
                !(mur[i][j] & murs[d]) && !visited[ni][nj]) {

                int new_dist = dist[i][j] + 1;
                if (new_dist < dist[ni][nj]) {
                    dist[ni][nj] = new_dist;
                    int h = heuristique_euclidienne(ni, nj, x_goal, y_goal);
                    inserer_tas_avec_prio(tas, ni * nbcol + nj, new_dist + h);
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
