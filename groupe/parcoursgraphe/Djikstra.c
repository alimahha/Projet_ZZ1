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
            path[i][j] = -1; // initialisation à -1 (pas sur le chemin)
        }
    }
    
    if (dist[x2][y2] == INF) {
        for (int i = 0; i < nbligne; i++) free(dist[i]);
        free(dist);
        return path; // Aucun chemin possible
    }
    
    // Calculer la longueur du chemin pour numéroter correctement
    int chemin_longueur = dist[x2][y2] / getPoids(mur[x1][y1]); // approximation
    
    // On part de la destination et on remonte vers la source
    int current_x = x2, current_y = y2;
    int step_number = chemin_longueur;
    path[current_x][current_y] = step_number--;
    
    while (!(current_x == x1 && current_y == y1)) {
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int found = 0;
        
        for (int d = 0; d < 4; d++) {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];
            
            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol) {
                if (dist[nx][ny] == dist[current_x][current_y] - getPoids(mur[current_x][current_y])) {
                    // Vérifie qu'il n'y a pas de mur entre les deux cases
                    if ((d == 0 && !(mur[current_x][current_y] & HAUT)) ||
                        (d == 1 && !(mur[current_x][current_y] & BAS)) ||
                        (d == 2 && !(mur[current_x][current_y] & GAUCHE)) ||
                        (d == 3 && !(mur[current_x][current_y] & DROIT))) {
                        current_x = nx;
                        current_y = ny;
                        path[current_x][current_y] = step_number--;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (!found) break; // Cas de blocage (mur inconnu ou bug)
    }
    
    // S'assurer que le point de départ est bien à 0
    path[x1][y1] = 0;
    
    for (int i = 0; i < nbligne; i++) free(dist[i]);
    free(dist);
    return path;
}


