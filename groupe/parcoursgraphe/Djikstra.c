#include "Djikstra.h"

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

            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;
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

int **chemin_dijkstra(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2) {
    int **dist = dijkstra(mur, nbligne, nbcol, x1, y1);
    int **path = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++) {
        path[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++) {
            path[i][j] = -1;
        }
    }
    while (dist[x2][y2] != 0) {
        path[x2][y2] = dist[x2][y2];
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int d = 0; d < 4; d++) {
            int nx = x2 + dx[d];
            int ny = y2 + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol) {
                if (dist[nx][ny] == dist[x2][y2] - getPoids(mur[x2][y2])) {
                    if (nx == x2) {
                        if (ny > y2 && !(mur[x2][y2] & DROIT)) {
                            x2 = nx;
                            y2 = ny;
                            break;
                        } else if (ny < y2 && !(mur[x2][y2] & GAUCHE)) {
                            x2 = nx;
                            y2 = ny;
                            break;
                        }
                    } else {
                        if (nx > x2 && !(mur[x2][y2] & BAS)) {
                            x2 = nx;
                            y2 = ny;
                            break;
                        } else if (nx < x2 && !(mur[x2][y2] & HAUT)) {
                            x2 = nx;
                            y2 = ny;
                            break;
                        }
                    }
                }
            }
        }
    }
    path[x2][y2] = 0;

    for (int i = 0; i < nbligne; i++)
        free(dist[i]);
    free(dist);
    return path;
}
