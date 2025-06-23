#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "a_star.h"

int heuristique_manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

int heuristique_euclidienne(int x1, int y1, int x2, int y2)
{
    return (int)sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int heuristique_tchebychev(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) > abs(y1 - y2) ? abs(x1 - x2) : abs(y1 - y2);
}

int **a_star(int **mur, int nbligne, int nbcol, int x_start, int y_start, int x_goal, int y_goal, Heuristique heuristique, int **visited_out)
{
    int taille = nbligne * nbcol;
    int *fscore = malloc(taille * sizeof(int));
    int *gscore = malloc(taille * sizeof(int));
    int *visited = calloc(taille, sizeof(int));
    int *came_from = malloc(taille * sizeof(int));
    for (int i = 0; i < taille; i++)
    {
        fscore[i] = INF;
        gscore[i] = INF;
        came_from[i] = -1;
    }

    int start = x_start * nbcol + y_start;
    int goal = x_goal * nbcol + y_goal;
    gscore[start] = 0;
    fscore[start] = heuristique(x_start, y_start, x_goal, y_goal);

    TasMinA *tas = creer_tasA(taille);
    inserer_tasA(tas, start, fscore);

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs[] = {HAUT, BAS, GAUCHE, DROIT};

    while (!estVideTasA(tas))
    {
        int current = extraire_minA(tas, fscore);
        int x = current / nbcol;
        int y = current % nbcol;

        if (current == goal)
            break;

        visited[current] = 1;

        for (int d = 0; d < 4; d++)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];
            int next = nx * nbcol + ny;

            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;
            if (mur[x][y] & murs[d])
                continue;
            if (visited[next])
                continue;

            int tentative_g = gscore[current] + getPoids(mur[nx][ny]);
            if (tentative_g < gscore[next])
            {
                came_from[next] = current;
                gscore[next] = tentative_g;
                fscore[next] = tentative_g + heuristique(nx, ny, x_goal, y_goal);
                inserer_tasA(tas, next, fscore);
            }
        }
    }

    // Reconstruction du chemin sous forme de matrice de distances (étapes depuis le départ)
    int **chemin = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        chemin[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            chemin[i][j] = -1; // initialisation à -1 partout
        }
    }

    // On remonte le chemin depuis l’arrivée jusqu’au départ
    int courant = goal;
    int distance = 0;
    if (came_from[goal] != -1 || goal == start)
    { // chemin trouvé
        while (courant != -1)
        {
            int cx = courant / nbcol;
            int cy = courant % nbcol;
            chemin[cx][cy] = distance;
            distance++;
            courant = came_from[courant];
        }
    }

    // Sinon chemin non trouvé, chemin reste tout à -1

    *visited_out = visited;

    free(fscore);
    free(gscore);
    free(came_from);
    liberer_tasA(tas);

    return chemin;
}
