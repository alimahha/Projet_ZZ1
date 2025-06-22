#include "bfs.h"
void bfsrec(int **mur, int **dist, int **visited, int nbcol, int nbligne, file *f)
{ // Mur est le tableau des murs,dist est le tableau que l'on creer,visited est le tableau qui sait si un noeud a deja ete visité,f file des noeuds a regarder
    if (estVide(f))
    {
        return;
    }
    int x = defiler(f);
    visited[x / nbcol][x % nbcol] = 1;
    int i = x / nbcol;
    int j = x % nbcol;
    if (!(mur[i][j] & GAUCHE) && visited[i][j - 1] == 0)
    { // si le point n'a pas de mur gauche et donc un passage a gauche
        dist[i][j - 1] = dist[i][j] + 1;
        enfiler(f, x - 1);
        visited[i][j-1]=1;
    }
    if (!(mur[i][j] & DROIT) && visited[i][j + 1] == 0)
    { // si le point n'a pas de mur droit et donc un passage a droit
        dist[i][j + 1] = dist[i][j] + 1;
        enfiler(f, x + 1);
        visited[i][j+1]=1;
    }
    if (!(mur[i][j] & BAS) && visited[i + 1][j] == 0)
    { // si le point n'a pas de mur bas et donc un passage a bas
        dist[i + 1][j] = dist[i][j] + 1;
        enfiler(f, x + nbcol);
        visited[i+1][j]=1;
    }
    if (!(mur[i][j] & HAUT) && visited[i - 1][j] == 0)
    { // si le point n'a pas de mur haut et donc un passage a haut
        dist[i - 1][j] = dist[i][j] + 1;
        enfiler(f, x - nbcol);
        visited[i-1][j]=1;
    }
    bfsrec(mur, dist, visited, nbcol, nbligne, f);
}

int **createdist(int **mur, int nbligne, int nbcol, int startx, int starty)
{
    int **dist = malloc(nbligne * sizeof(int *));
    int **visited = malloc(nbligne * sizeof(int *));

    for (int i = 0; i < nbligne; i++)
    {
        dist[i] = malloc(nbcol * sizeof(int));
        visited[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            dist[i][j] = 0;
            visited[i][j] = 0;
        }
    }
    file *f = creerFile();
    enfiler(f, startx * nbcol + starty);
    bfsrec(mur, dist, visited, nbcol, nbligne, f);

    for (int i = 0; i < nbligne; i++)
    {
        free(visited[i]);
    }
    free(visited);
    return dist;
}

int **getpath(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2)
{
    int **dist = createdist(mur, nbligne, nbcol, x1, y1);
    int **path = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        path[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
        {
            path[i][j] = -1;
        }
    }
    while (dist[x2][y2] != 0)
    {
        path[x2][y2] = dist[x2][y2];
        // Quel est le voisin de dist[x2][y2]-1?
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int d = 0; d < 4; d++)
        {
            int nx = x2 + dx[d];
            int ny = y2 + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
            {
                if (dist[nx][ny] == dist[x2][y2] - 1)
                {
                    if (nx == x2)
                    {
                        if (ny > y2)
                        {
                            if (!(mur[x2][y2] & DROIT))
                            {
                                x2 = nx;
                                y2 = ny;
                                break;
                            }
                        }else{
                            if (!(mur[x2][y2] & GAUCHE)){
                                x2 = nx;
                                y2 = ny;
                                break;
                            }
                        }
                    }else{
                        if (nx > x2)
                        {
                            if (!(mur[x2][y2] & BAS))
                            {
                                x2 = nx;
                                y2 = ny;
                                break;
                            }
                        }else{
                            if (!(mur[x2][y2] & HAUT)){
                                x2 = nx;
                                y2 = ny;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    path[x2][y2] = 0;
    for (int i = 0; i < nbligne; i++)
    {
        free(dist[i]);
    }
    free(dist);
    return path;
}