#include "Djikstra.h"

int getPoids(int val) {
    if (val & EAU) return 5;
    if (val & HERBE) return 2;
    if (val >= 1000) return 1000;
    return 1;
}

int **dijkstra(int **mur, int nbligne, int nbcol, int x_start, int y_start) {
    // Allocation des matrices de distance et de visite
    int **dist = malloc(nbligne * sizeof(int *));
    int **visited = malloc(nbligne * sizeof(int *));
    
    // Tableau 1D pour les distances (nécessaire pour le tas)
    int *dist_array = malloc(nbligne * nbcol * sizeof(int));
    
    for (int i = 0; i < nbligne; i++) {
        dist[i] = malloc(nbcol * sizeof(int));
        visited[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++) {
            dist[i][j] = INF;
            visited[i][j] = 0;
            dist_array[i * nbcol + j] = INF;
        }
    }
    
    // Création du tas avec le tableau de distances
    TasMinA *tas = creer_tasA(nbligne * nbcol);
    
    // Initialisation du point de départ
    dist[x_start][y_start] = 0;
    dist_array[x_start * nbcol + y_start] = 0;
    inserer_tasA(tas, x_start * nbcol + y_start, dist_array);
    
    // Directions et murs correspondants
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs[] = {HAUT, BAS, GAUCHE, DROIT};
    
    while (!estVideTasA(tas)) {
        // Extraction du nœud avec la plus petite distance
        int current = extraire_minA(tas, dist_array);
        int x = current / nbcol;
        int y = current % nbcol;
        
        if (visited[x][y]) continue;
        visited[x][y] = 1;
        
        // Exploration des voisins
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            
            // Vérification des limites
            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;
                
            // Vérification des murs
            if (mur[x][y] & murs[d])
                continue;
            
            // Calcul de la nouvelle distance
            // Le coût est le poids de la case de destination
            int poids_destination = getPoids(mur[nx][ny]);
            int nouvelle_dist = dist[x][y] + poids_destination;
            
            // Mise à jour si on trouve un chemin plus court
            if (nouvelle_dist < dist[nx][ny]) {
                dist[nx][ny] = nouvelle_dist;
                dist_array[nx * nbcol + ny] = nouvelle_dist;
                inserer_tasA(tas, nx * nbcol + ny, dist_array);
            }
        }
    }
    
    // Nettoyage
    for (int i = 0; i < nbligne; i++)
        free(visited[i]);
    free(visited);
    free(dist_array);
    liberer_tasA(tas);
    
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
    
    // Premier passage : reconstruire le chemin et compter les étapes
    int temp_path[nbligne * nbcol][2]; // stockage temporaire des coordonnées
    int current_x = x2, current_y = y2;
    int step_count = 0;
    
    // Stocker le chemin temporairement
    temp_path[step_count][0] = current_x;
    temp_path[step_count][1] = current_y;
    step_count++;
    
    while (!(current_x == x1 && current_y == y1)) {
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs[] = {HAUT, BAS, GAUCHE, DROIT};
        int found = 0;
        
        for (int d = 0; d < 4; d++) {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];
            
            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol) {
                // Vérifier qu'il n'y a pas de mur entre les cases
                if (!(mur[current_x][current_y] & murs[d])) {
                    // Vérifier que c'est bien le prédécesseur dans le plus court chemin
                    if (dist[nx][ny] + getPoids(mur[current_x][current_y]) == dist[current_x][current_y]) {
                        current_x = nx;
                        current_y = ny;
                        temp_path[step_count][0] = current_x;
                        temp_path[step_count][1] = current_y;
                        step_count++;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (!found) break; // Cas d'erreur
    }
    
    // Deuxième passage : numéroter correctement le chemin
    for (int i = 0; i < step_count; i++) {
        int x = temp_path[i][0];
        int y = temp_path[i][1];
        path[x][y] = step_count - 1 - i; // numérotation inverse
    }
    
    for (int i = 0; i < nbligne; i++) free(dist[i]);
    free(dist);
    return path;
}

