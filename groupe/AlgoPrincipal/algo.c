#include "algo.h"


// Fonction pour comparer deux chemins
int chemins_identiques(int **chemin1, int taille1, int **chemin2, int taille2)
{
    if (taille1 != taille2)
        return 0;

    for (int i = 0; i < taille1; i++)
    {
        if (chemin1[i][0] != chemin2[i][0] || chemin1[i][1] != chemin2[i][1])
        {
            return 0;
        }
    }
    return 1;
}

// Fonction pour copier un chemin
void copier_chemin(int **source, int taille_source, int ***destination, int *taille_dest)
{
    // Libérer l'ancien chemin si il existe
    if (*destination != NULL)
    {
        for (int i = 0; i < *taille_dest; i++)
        {
            free((*destination)[i]);
        }
        free(*destination);
    }

    // Allouer le nouveau chemin
    *destination = malloc(taille_source * sizeof(int *));
    for (int i = 0; i < taille_source; i++)
    {
        (*destination)[i] = malloc(2 * sizeof(int));
        (*destination)[i][0] = source[i][0];
        (*destination)[i][1] = source[i][1];
    }
    *taille_dest = taille_source;
}

// Fonction pour enregistrer le chemin suivi
void enregistrer_chemin_suivi(int **mur_reel, int **mur_connu, int nbligne, int nbcol,
                              int x_start, int y_start, int x_dest, int y_dest)
{
    (void)mur_reel;
    // Calculer le chemin optimal avec les connaissances actuelles
    int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);

    if (path[x_dest][y_dest] == -1)
    {
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
        return;
    }

    // Créer un tableau pour marquer les cases du chemin
    int **chemin_marque = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        chemin_marque[i] = calloc(nbcol, sizeof(int));
    }

    // Reconstruire le chemin depuis la destination vers le départ
    int chemin_temp[nbligne * nbcol][2];
    int taille_temp = 0;

    int current_x = x_dest, current_y = y_dest;
    chemin_temp[taille_temp][0] = current_x;
    chemin_temp[taille_temp][1] = current_y;
    chemin_marque[current_x][current_y] = 1;
    taille_temp++;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};

    while (!(current_x == x_start && current_y == y_start))
    {
        int found = 0;
        int best_distance = path[current_x][current_y];
        int next_x = current_x, next_y = current_y;

        // Chercher la case voisine avec la plus petite distance
        for (int d = 0; d < 4; d++)
        {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
            {
                // Vérifier qu'il n'y a pas de mur entre les cases
                if (!(mur_connu[current_x][current_y] & murs_dir[d]))
                {
                    // Cette case doit être sur le chemin optimal
                    if (path[nx][ny] < best_distance && path[nx][ny] != -1)
                    {
                        best_distance = path[nx][ny];
                        next_x = nx;
                        next_y = ny;
                        found = 1;
                    }
                }
            }
        }

        if (!found)
        {
            break;
        }

        current_x = next_x;
        current_y = next_y;
        chemin_temp[taille_temp][0] = current_x;
        chemin_temp[taille_temp][1] = current_y;
        chemin_marque[current_x][current_y] = 1;
        taille_temp++;
    }

    // Inverser le chemin (pour avoir départ -> destination)
    if (chemin_actuel != NULL)
    {
        for (int i = 0; i < taille_chemin_actuel; i++)
        {
            free(chemin_actuel[i]);
        }
        free(chemin_actuel);
    }

    chemin_actuel = malloc(taille_temp * sizeof(int *));
    for (int i = 0; i < taille_temp; i++)
    {
        chemin_actuel[i] = malloc(2 * sizeof(int));
        chemin_actuel[i][0] = chemin_temp[taille_temp - 1 - i][0];
        chemin_actuel[i][1] = chemin_temp[taille_temp - 1 - i][1];
    }
    taille_chemin_actuel = taille_temp;

    // Libérer la mémoire
    for (int i = 0; i < nbligne; i++)
    {
        free(chemin_marque[i]);
        free(path[i]);
    }
    free(chemin_marque);
    free(path);
}

int **chemin_dijkstra2(int **mur, int nbligne, int nbcol, int x1, int y1, int x2, int y2)
{
    int current_x = x2, current_y = y2, step_number = 0;
    int **dist = dijkstra(mur, nbligne, nbcol, x1, y1);

    if (dist[x2][y2] == INF)
    {
        for (int i = 0; i < nbligne; i++)
            free(dist[i]);
        free(dist);

        int **path = malloc(nbligne * sizeof(int *));
        for (int i = 0; i < nbligne; i++)
        {
            path[i] = malloc(nbcol * sizeof(int));
            for (int j = 0; j < nbcol; j++)
                path[i][j] = -1;
        }
        return path;
    }

    int **path = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++)
    {
        path[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++)
            path[i][j] = -1;
    }

    path[current_x][current_y] = step_number;

    while (!(current_x == x1 && current_y == y1))
    {
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
        int found = 0;

        for (int d = 0; d < 4; d++)
        {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];

            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol)
            {
                if (!(mur[current_x][current_y] & murs_dir[d]))
                {
                    int cout_vers_current = getPoids(mur[current_x][current_y]);

                    if (dist[nx][ny] + cout_vers_current == dist[current_x][current_y])
                    {
                        current_x = nx;
                        current_y = ny;
                        step_number++;
                        path[current_x][current_y] = step_number;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (!found)
            break;
    }

    int max_step = step_number;
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (path[i][j] != -1)
                path[i][j] = max_step - path[i][j];
        }
    }

    for (int i = 0; i < nbligne; i++)
        free(dist[i]);
    free(dist);
    return path;
}

void copier_terrains(int **mur_source, int **mur_dest, int nbligne, int nbcol)
{
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            mur_dest[i][j] |= mur_source[i][j] & (HERBE | EAU);
        }
    }
}

void afficher_exploration_avec_optimal(int **mur_connu, int **visite, int nbligne, int nbcol,
                                       int x_start, int y_start, int x_dest, int y_dest,
                                       int pos_x, int pos_y, SDL_Renderer *renderer)
{
    int cell_w = LARGEUR_FENETRE / nbcol;
    int cell_h = HAUTEUR_FENETRE / nbligne;

    // Fond blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Grille
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i <= nbligne; i++)
        SDL_RenderDrawLine(renderer, 0, i * cell_h, LARGEUR_FENETRE, i * cell_h);
    for (int j = 0; j <= nbcol; j++)
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, HAUTEUR_FENETRE);

    // Chemin optimal en vert (si trouvé)
    if (chemin_optimal_trouve && chemin_optimal != NULL)
    {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (int i = 0; i < taille_chemin_precedent; i++)
        {
            int x = chemin_optimal[i][0];
            int y = chemin_optimal[i][1];
            if (x >= 0 && x < nbligne && y >= 0 && y < nbcol)
            {
                SDL_Rect r = {y * cell_w + 1, x * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    // Cases visitées (bleu clair) - seulement si pas dans le chemin optimal
    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (visite[i][j])
            {
                // Vérifier si cette case fait partie du chemin optimal
                int dans_chemin_optimal = 0;
                if (chemin_optimal_trouve && chemin_optimal != NULL)
                {
                    for (int k = 0; k < taille_chemin_precedent; k++)
                    {
                        if (chemin_optimal[k][0] == i && chemin_optimal[k][1] == j)
                        {
                            dans_chemin_optimal = 1;
                            break;
                        }
                    }
                }

                if (!dans_chemin_optimal)
                {
                    SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                    SDL_RenderFillRect(renderer, &r);
                }
            }
        }
    }

    // Point de départ (vert foncé)
    SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
    SDL_Rect rs = {y_start * cell_w + 1, x_start * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rs);

    // Destination (rouge)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rd = {y_dest * cell_w + 1, x_dest * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rd);

    // Position actuelle (jaune)
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect rc = {pos_y * cell_w + cell_w / 4, pos_x * cell_h + cell_h / 4, cell_w / 2, cell_h / 2};
    SDL_RenderFillRect(renderer, &rc);

    // Murs découverts
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            int x0 = j * cell_w, y0 = i * cell_h;
            if (mur_connu[i][j] & GAUCHE)
                drawline(renderer, x0, y0, x0, y0 + cell_h, 4);
            if (mur_connu[i][j] & HAUT)
                drawline(renderer, x0, y0, x0 + cell_w, y0, 4);
            if (mur_connu[i][j] & BAS)
                drawline(renderer, x0, y0 + cell_h, x0 + cell_w, y0 + cell_h, 4);
            if (mur_connu[i][j] & DROIT)
                drawline(renderer, x0 + cell_w, y0, x0 + cell_w, y0 + cell_h, 4);
        }
    }

    SDL_RenderPresent(renderer);
}

int explorer_pour_chemin_optimal(int **mur_reel, int **mur_connu, int **visite,
                                 int nbligne, int nbcol, int x_dest, int y_dest,
                                 int *pos_x, int *pos_y)
{
    if (*pos_x == x_dest && *pos_y == y_dest)
        return 1;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    int murs_dir[4] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[4] = {BAS, HAUT, DROIT, GAUCHE};

    int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol, *pos_x, *pos_y, x_dest, y_dest);

    if (path[x_dest][y_dest] == -1)
    {
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
        return -1;
    }

    int current_step = path[*pos_x][*pos_y];
    int next_step = current_step + 1;

    for (int d = 0; d < 4; d++)
    {
        int nx = *pos_x + dx[d];
        int ny = *pos_y + dy[d];

        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
            continue;

        if (path[nx][ny] == next_step)
        {
            if (mur_reel[*pos_x][*pos_y] & murs_dir[d])
            {
                mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                mur_connu[nx][ny] |= opp[d];
            }
            else
            {
                *pos_x = nx;
                *pos_y = ny;
                visite[nx][ny] = 1;
                for (int i = 0; i < nbligne; i++)
                    free(path[i]);
                free(path);
                return 0;
            }
            break;
        }
    }

    for (int i = 0; i < nbligne; i++)
        free(path[i]);
    free(path);
    return -1;
}

int explorer_une_iteration(int **mur_reel, int **mur_connu, int **visite,
                           int nbligne, int nbcol, int x_dest, int y_dest,
                           car *mycar)
{
    // Si on est déjà à destination
    if (mycar->x == x_dest && mycar->y == y_dest)
        return 1;

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    int murs_dir[4] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[4] = {BAS, HAUT, DROIT, GAUCHE};

    // Calculer le chemin optimal avec les connaissances actuelles
    int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol, mycar->x, mycar->y, x_dest, y_dest);

    // Si aucun chemin n'est trouvé avec les connaissances actuelles
    if (path[x_dest][y_dest] == -1)
    {
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
        return -1; // Pas de chemin connu
    }

    // Trouver le prochain pas optimal
    int current_step = path[mycar->x][mycar->y];
    int next_step = current_step + 1;

    // Chercher la prochaine case dans le chemin optimal
    for (int d = 0; d < 4; d++)
    {
        int nx = mycar->x + dx[d];
        int ny = mycar->y + dy[d];

        // Vérifier les limites
        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
            continue;

        // Si cette case est la suivante dans le chemin optimal
        if (path[nx][ny] == next_step)
        {
            // Vérifier s'il y a un mur
            if (mur_reel[mycar->x][mycar->y] & murs_dir[d])
            {
                // Découvrir le mur
                mur_connu[mycar->x][mycar->y] |= murs_dir[d];
                mur_connu[nx][ny] |= opp[d];

                // Libérer la mémoire et retourner
                for (int i = 0; i < nbligne; i++)
                    free(path[i]);
                free(path);
                return 2; // Mur découvert, pas de mouvement
            }
            else
            {
                // Utilisation correcte de start_move avec les bonnes directions
                int direction;
                if (dx[d] == -1)
                    direction = 0; // Nord
                else if (dx[d] == 1)
                    direction = 2; // Sud
                else if (dy[d] == -1)
                    direction = 1; // Ouest
                else
                    direction = 3; // Est

                // Démarrer l'animation de mouvement
                start_move(mycar, direction, mur_reel, nbligne, nbcol);

                // Marquer la case de destination comme visitée
                visite[nx][ny] = 1;

                // Libérer la mémoire et retourner
                for (int i = 0; i < nbligne; i++)
                    free(path[i]);
                free(path);
                return 0; // Mouvement initié
            }
        }
    }

    for (int i = 0; i < nbligne; i++)
        free(path[i]);
    free(path);
    return -1; // Aucun mouvement possible
}