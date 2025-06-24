#include "algo.h"
#include "../structures/abr.h"

int coords_to_key(int x, int y, int nbcol) {
    return x * nbcol + y;
}

void key_to_coords(int key, int nbcol, int *x, int *y) {
    *x = key / nbcol;
    *y = key % nbcol;
}

int est_dans_O(struct bst *O, int x, int y, int nbcol) {
    int key = coords_to_key(x, y, nbcol);
    struct bst *current = O;
    while (current != NULL) {
        if (current->key == key) return 1;
        current = (key < current->key) ? current->left : current->right;
    }
    return 0;
}

int trouver_plus_proche_dans_O_abr(int **mur_connu, struct bst *O, __attribute__((unused)) int **visite,
                                   int pos_x, int pos_y, int nbligne, int nbcol, int *proche_x, int *proche_y) {
    if (O == NULL) return 0;
    int **dist = dijkstra(mur_connu, nbligne, nbcol, pos_x, pos_y);
    if (dist == NULL) return 0;
    
    int min_dist = INF, trouve = 0;
    void parcourir_O(struct bst *node) {
        if (node == NULL) return;
        int x, y;
        key_to_coords(node->key, nbcol, &x, &y);
        if (x >= 0 && x < nbligne && y >= 0 && y < nbcol && dist[x][y] < min_dist && dist[x][y] != INF) {
            min_dist = dist[x][y];
            *proche_x = x;
            *proche_y = y;
            trouve = 1;
        }
        parcourir_O(node->left);
        parcourir_O(node->right);
    }
    parcourir_O(O);
    for (int i = 0; i < nbligne; i++) free(dist[i]);
    free(dist);
    return trouve;
}

int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y, int nbligne, int nbcol) {
    if (*pos_x == cible_x && *pos_y == cible_y) return 1;
    
    int **chemin = chemin_dijkstra2(mur_connu, nbligne, nbcol, *pos_x, *pos_y, cible_x, cible_y);
    if (chemin[cible_x][cible_y] == -1) {
        for (int i = 0; i < nbligne; i++) free(chemin[i]);
        free(chemin);
        return 0;
    }
    
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT}, opp[] = {BAS, HAUT, DROIT, GAUCHE};
    int etape_actuelle = chemin[*pos_x][*pos_y];
    
    for (int d = 0; d < 4; d++) {
        int nx = *pos_x + dx[d], ny = *pos_y + dy[d];
        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol && chemin[nx][ny] == etape_actuelle + 1) {
            if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
                mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                mur_connu[nx][ny] |= opp[d];
                for (int i = 0; i < nbligne; i++) free(chemin[i]);
                free(chemin);
                return 0;
            } else {
                *pos_x = nx;
                *pos_y = ny;
                compteur_traversees[nx][ny]++;
                for (int i = 0; i < nbligne; i++) free(chemin[i]);
                free(chemin);
                return 2;
            }
        }
    }
    for (int i = 0; i < nbligne; i++) free(chemin[i]);
    free(chemin);
    return 0;
}

int dfs_adapte_exploration_abr(int **mur_reel, int **mur_connu, int **visite, int **compteur_traversees,
                              struct bst **O, int nbligne, int nbcol, int x_dest, int y_dest,
                              int *pos_x, int *pos_y, __attribute__((unused)) SDL_Renderer *renderer) {
    if (*pos_x == x_dest && *pos_y == y_dest) return 1;
    
    visite[*pos_x][*pos_y] = 1;
    *O = bstDelete(*O, coords_to_key(*pos_x, *pos_y, nbcol));
    
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT}, opp[] = {BAS, HAUT, DROIT, GAUCHE};
    int directions[4] = {0, 1, 2, 3};
    
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4, temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
    
    int suivant_x = -1, suivant_y = -1, trouve = 0;
    for (int idx = 0; idx < 4; idx++) {
        int d = directions[idx], nx = *pos_x + dx[d], ny = *pos_y + dy[d];
        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol) continue;
        
        if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
            mur_connu[*pos_x][*pos_y] |= murs_dir[d];
            mur_connu[nx][ny] |= opp[d];
            continue;
        }
        
        if (visite[nx][ny] == 0) {
            if (!est_dans_O(*O, nx, ny, nbcol)) {
                *O = bstInsert(*O, coords_to_key(nx, ny, nbcol));
            }
            if (!trouve) {
                suivant_x = nx;
                suivant_y = ny;
                trouve = 1;
            }
        }
    }
    
    if (trouve) {
        *pos_x = suivant_x;
        *pos_y = suivant_y;
        compteur_traversees[*pos_x][*pos_y]++;
        return 0;
    } else {
        if (*O == NULL) return -1;
        int proche_x, proche_y;
        if (trouver_plus_proche_dans_O_abr(mur_connu, *O, visite, *pos_x, *pos_y, nbligne, nbcol, &proche_x, &proche_y)) {
            int resultat = se_deplacer_un_pas_vers_cible(mur_reel, mur_connu, compteur_traversees, pos_x, pos_y, proche_x, proche_y, nbligne, nbcol);
            return (resultat == 0) ? 0 : 0;
        }
        return -1;
    }
}

void afficher_exploration_avec_compteur(int **mur_connu, int **visite, int **compteur_traversees,
                                       int nbligne, int nbcol, int x_start, int y_start,
                                       int x_dest, int y_dest, int pos_x, int pos_y, SDL_Renderer *renderer) {
    int cell_w = LARGEUR_FENETRE / nbcol, cell_h = HAUTEUR_FENETRE / nbligne;
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i <= nbligne; i++)
        SDL_RenderDrawLine(renderer, 0, i * cell_h, LARGEUR_FENETRE, i * cell_h);
    for (int j = 0; j <= nbcol; j++)
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, HAUTEUR_FENETRE);
    
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (visite[i][j] || compteur_traversees[i][j] > 0) {
                if (compteur_traversees[i][j] == 1) SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
                else if (compteur_traversees[i][j] == 2) SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                else if (compteur_traversees[i][j] == 3) SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
                else if (compteur_traversees[i][j] < 10) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                else if (compteur_traversees[i][j] >= 10) SDL_SetRenderDrawColor(renderer, 139, 0, 0, 255);
                else SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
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
    SDL_Rect rc = {pos_y * cell_w + cell_w/4, pos_x * cell_h + cell_h/4, cell_w/2, cell_h/2};
    SDL_RenderFillRect(renderer, &rc);
    
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x0 = j * cell_w, y0 = i * cell_h;
            if (mur_connu[i][j] & GAUCHE) drawline(renderer, x0, y0, x0, y0 + cell_h, 4);
            if (mur_connu[i][j] & HAUT) drawline(renderer, x0, y0, x0 + cell_w, y0, 4);
            if (mur_connu[i][j] & BAS) drawline(renderer, x0, y0 + cell_h, x0 + cell_w, y0 + cell_h, 4);
            if (mur_connu[i][j] & DROIT) drawline(renderer, x0 + cell_w, y0, x0 + cell_w, y0 + cell_h, 4);
        }
    }
    SDL_RenderPresent(renderer);
}

int main() {
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;
    
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    int x_start = rand() % nbligne, y_start = rand() % nbcol, x_dest, y_dest;
    do {
        x_dest = rand() % nbligne;
        y_dest = rand() % nbcol;
    } while (x_dest == x_start && y_dest == y_start);
    
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    int **compteur_traversees = malloc(nbligne * sizeof(int *));
    
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
        compteur_traversees[i] = calloc(nbcol, sizeof(int));
    }
    
    struct bst *O = NULL;
    copier_terrains(mur, mur_connu, nbligne, nbcol);
    
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("DFS ABR", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                         LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    int pos_x = x_start, pos_y = y_start, exploration_terminee = 0, destination_x = -1, destination_y = -1;
    compteur_traversees[x_start][y_start] = 1;
    O = bstInsert(O, coords_to_key(x_start, y_start, nbcol));
    
    SDL_Event e;
    int running = 1;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE) {
                x_start = rand() % nbligne;
                y_start = rand() % nbcol;
                do {
                    x_dest = rand() % nbligne;
                    y_dest = rand() % nbcol;
                } while (x_dest == x_start && y_dest == y_start);
                
                if (O != NULL) {
                    bstFree(O);
                    O = NULL;
                }
                
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        visite[i][j] = 0;
                        compteur_traversees[i][j] = 0;
                        mur_connu[i][j] = 0;
                    }
                }
                copier_terrains(mur, mur_connu, nbligne, nbcol);
                pos_x = x_start;
                pos_y = y_start;
                compteur_traversees[x_start][y_start] = 1;
                O = bstInsert(O, coords_to_key(x_start, y_start, nbcol));
                exploration_terminee = 0;
            }
        }
        
        if (!exploration_terminee) {
            int resultat = dfs_adapte_exploration_abr(mur, mur_connu, visite, compteur_traversees, &O,
                                                     nbligne, nbcol, x_dest, y_dest, &pos_x, &pos_y, renderer);
            if (resultat == 1) {
                destination_x = pos_x;
                destination_y = pos_y;
                pos_x = x_start;
                pos_y = y_start;
                exploration_terminee = 1;
            } else if (resultat == -1) {
                exploration_terminee = 1;
            }
        } else {
            if (pos_x == destination_x && pos_y == destination_y) {
                pos_x = x_start;
                pos_y = y_start;
            }
            
            int **visite_temp = malloc(nbligne * sizeof(int *));
            for (int i = 0; i < nbligne; i++) {
                visite_temp[i] = calloc(nbcol, sizeof(int));
            }
            visite_temp[pos_x][pos_y] = 1;
            
            explorer_pour_chemin_optimal(mur, mur_connu, visite_temp, nbligne, nbcol,
                                        destination_x, destination_y, &pos_x, &pos_y);
            
            for (int i = 0; i < nbligne; i++) {
                free(visite_temp[i]);
            }
            free(visite_temp);
            SDL_Delay(500);
        }
        
        afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                          x_start, y_start, x_dest, y_dest, pos_x, pos_y, renderer);
        
        if (!exploration_terminee) SDL_Delay(150);
    }
    
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
        free(compteur_traversees[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);
    free(compteur_traversees);
    
    if (O != NULL) bstFree(O);
    
    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}