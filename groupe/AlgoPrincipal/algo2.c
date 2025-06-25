#include "algo.h"
#include "../structures/abr.h"

int coords_to_key(int x, int y, int nbcol)
{
    return x * nbcol + y;
}

void key_to_coords(int key, int nbcol, int *x, int *y)
{
    *x = key / nbcol;
    *y = key % nbcol;
}

int est_dans_O(struct bst *O, int x, int y, int nbcol)
{
    int key = coords_to_key(x, y, nbcol);
    struct bst *current = O;
    while (current != NULL)
    {
        if (current->key == key)
            return 1;
        current = (key < current->key) ? current->left : current->right;
    }
    return 0;
}

void parcourir_O_helper(struct bst *node, int **dist, int nbcol, int nbligne,
                        int *min_dist, int *proche_x, int *proche_y, int *trouve)
{
    if (node == NULL)
        return;

    int x, y;
    key_to_coords(node->key, nbcol, &x, &y);

    if (x >= 0 && x < nbligne && y >= 0 && y < nbcol &&
        dist[x][y] < *min_dist && dist[x][y] != INF)
    {
        *min_dist = dist[x][y];
        *proche_x = x;
        *proche_y = y;
        *trouve = 1;
    }

    parcourir_O_helper(node->left, dist, nbcol, nbligne, min_dist, proche_x, proche_y, trouve);
    parcourir_O_helper(node->right, dist, nbcol, nbligne, min_dist, proche_x, proche_y, trouve);
}

int trouver_plus_proche_dans_O_abr(int **mur_connu, struct bst *O,
                                   int pos_x, int pos_y, int nbligne, int nbcol,
                                   int *proche_x, int *proche_y)
{
    if (O == NULL)
        return 0;

    int **dist = dijkstra(mur_connu, nbligne, nbcol, pos_x, pos_y);
    if (dist == NULL)
        return 0;

    int min_dist = INF, trouve = 0;

    parcourir_O_helper(O, dist, nbcol, nbligne, &min_dist, proche_x, proche_y, &trouve);

    for (int i = 0; i < nbligne; i++)
        free(dist[i]);
    free(dist);

    return trouve;
}

int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y, int nbligne, int nbcol)
{
    if (*pos_x == cible_x && *pos_y == cible_y)
        return 1;

    int **chemin = chemin_dijkstra2(mur_connu, nbligne, nbcol, *pos_x, *pos_y, cible_x, cible_y);
    if (chemin[cible_x][cible_y] == -1)
    {
        for (int i = 0; i < nbligne; i++)
            free(chemin[i]);
        free(chemin);
        return 0;
    }

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT}, opp[] = {BAS, HAUT, DROIT, GAUCHE};
    int etape_actuelle = chemin[*pos_x][*pos_y];

    for (int d = 0; d < 4; d++)
    {
        int nx = *pos_x + dx[d], ny = *pos_y + dy[d];
        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol && chemin[nx][ny] == etape_actuelle + 1)
        {
            if (mur_reel[*pos_x][*pos_y] & murs_dir[d])
            {
                mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                mur_connu[nx][ny] |= opp[d];
                for (int i = 0; i < nbligne; i++)
                    free(chemin[i]);
                free(chemin);
                return 0;
            }
            else
            {
                *pos_x = nx;
                *pos_y = ny;
                compteur_traversees[nx][ny]++;
                for (int i = 0; i < nbligne; i++)
                    free(chemin[i]);
                free(chemin);
                return 2;
            }
        }
    }
    for (int i = 0; i < nbligne; i++)
        free(chemin[i]);
    free(chemin);
    return 0;
}

int dfs_adapte_exploration_abr(int **mur_reel, int **mur_connu, int **visite, int **compteur_traversees,
                               struct bst **O, int nbligne, int nbcol, int x_dest, int y_dest,
                               int *pos_x, int *pos_y, __attribute__((unused)) SDL_Renderer *renderer)
{
    if (*pos_x == x_dest && *pos_y == y_dest)
        return 1;

    visite[*pos_x][*pos_y] = 1;
    *O = bstDelete(*O, coords_to_key(*pos_x, *pos_y, nbcol));

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT}, opp[] = {BAS, HAUT, DROIT, GAUCHE};
    int directions[4] = {0, 1, 2, 3};

    for (int i = 0; i < 4; i++)
    {
        int j = rand() % 4, temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    int suivant_x = -1, suivant_y = -1, trouve = 0;
    for (int idx = 0; idx < 4; idx++)
    {
        int d = directions[idx], nx = *pos_x + dx[d], ny = *pos_y + dy[d];
        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
            continue;

        if (mur_reel[*pos_x][*pos_y] & murs_dir[d])
        {
            mur_connu[*pos_x][*pos_y] |= murs_dir[d];
            mur_connu[nx][ny] |= opp[d];
            continue;
        }

        if (visite[nx][ny] == 0)
        {
            if (!est_dans_O(*O, nx, ny, nbcol))
            {
                *O = bstInsert(*O, coords_to_key(nx, ny, nbcol));
            }
            if (!trouve)
            {
                suivant_x = nx;
                suivant_y = ny;
                trouve = 1;
            }
        }
    }

    if (trouve)
    {
        *pos_x = suivant_x;
        *pos_y = suivant_y;
        compteur_traversees[*pos_x][*pos_y]++;
        return 0;
    }
    else
    {
        if (*O == NULL)
            return -1;
        int proche_x, proche_y;
        if (trouver_plus_proche_dans_O_abr(mur_connu, *O, *pos_x, *pos_y, nbligne, nbcol, &proche_x, &proche_y))
        {
            int resultat = se_deplacer_un_pas_vers_cible(mur_reel, mur_connu, compteur_traversees, pos_x, pos_y, proche_x, proche_y, nbligne, nbcol);
            return (resultat == 0) ? 0 : 0;
        }
        return -1;
    }
}

void afficher_exploration_avec_compteur(int **mur_connu, int **visite, int **compteur_traversees,
                                        int nbligne, int nbcol, int x_start, int y_start,
                                        int x_dest, int y_dest, int pos_x, int pos_y, SDL_Renderer *renderer)
{
    int cell_w = LARGEUR_FENETRE / nbcol, cell_h = HAUTEUR_FENETRE / nbligne;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i <= nbligne; i++)
        SDL_RenderDrawLine(renderer, 0, i * cell_h, LARGEUR_FENETRE, i * cell_h);
    for (int j = 0; j <= nbcol; j++)
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, HAUTEUR_FENETRE);

    for (int i = 0; i < nbligne; i++)
    {
        for (int j = 0; j < nbcol; j++)
        {
            if (visite[i][j] || compteur_traversees[i][j] > 0)
            {
                if (compteur_traversees[i][j] == 1)
                    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
                else if (compteur_traversees[i][j] == 2)
                    SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                else if (compteur_traversees[i][j] == 3)
                    SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
                else if (compteur_traversees[i][j] < 10)
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                else if (compteur_traversees[i][j] >= 10)
                    SDL_SetRenderDrawColor(renderer, 139, 0, 0, 255);
                else
                    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
                SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_Rect rs = {y_start * cell_w + 1, x_start * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rs);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rd = {y_dest * cell_w + 1, x_dest * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rd);

    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect rc = {pos_y * cell_w + cell_w / 4, pos_x * cell_h + cell_h / 4, cell_w / 2, cell_h / 2};
    SDL_RenderFillRect(renderer, &rc);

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


int effectuer_mouvement_voiture(int **mur_reel, int **mur_connu, int **visite,
                                int **compteur_traversees, struct bst **O,
                                int nbligne, int nbcol, int x_dest, int y_dest,
                                int *pos_x, int *pos_y, SDL_Renderer *renderer)
{
    if (*pos_x == x_dest && *pos_y == y_dest)
        return 1;

    // Effectue un pas d'exploration adapté
    int res = dfs_adapte_exploration_abr(mur_reel, mur_connu, visite,
                                         compteur_traversees, O,
                                         nbligne, nbcol, x_dest, y_dest,
                                         pos_x, pos_y, NULL);
    // 1 : destination atteinte (terminé)
    // 0 : mouvement effectué
    // -1 : bloqué (aucun chemin possible)
    return res;
}
