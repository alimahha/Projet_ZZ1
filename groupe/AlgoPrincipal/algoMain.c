#include "algo.h"

// Variables globales pour stocker les chemins
int **chemin_precedent = NULL;
int **chemin_actuel = NULL;
int **chemin_optimal = NULL;
int taille_chemin_precedent = 0;
int taille_chemin_actuel = 0;
int chemin_optimal_trouve = 0;

// Fonction pour comparer deux chemins
int chemins_identiques(int **chemin1, int taille1, int **chemin2, int taille2) {
    if (taille1 != taille2) return 0;
    
    for (int i = 0; i < taille1; i++) {
        if (chemin1[i][0] != chemin2[i][0] || chemin1[i][1] != chemin2[i][1]) {
            return 0;
        }
    }
    return 1;
}

// Fonction pour copier un chemin
void copier_chemin(int **source, int taille_source, int ***destination, int *taille_dest) {
    // Libérer l'ancien chemin si il existe
    if (*destination != NULL) {
        for (int i = 0; i < *taille_dest; i++) {
            free((*destination)[i]);
        }
        free(*destination);
    }
    
    // Allouer le nouveau chemin
    *destination = malloc(taille_source * sizeof(int *));
    for (int i = 0; i < taille_source; i++) {
        (*destination)[i] = malloc(2 * sizeof(int));
        (*destination)[i][0] = source[i][0];
        (*destination)[i][1] = source[i][1];
    }
    *taille_dest = taille_source;
}

// Fonction modifiée pour afficher avec le chemin optimal en vert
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
    if (chemin_optimal_trouve && chemin_optimal != NULL) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (int i = 0; i < taille_chemin_precedent; i++) {
            int x = chemin_optimal[i][0];
            int y = chemin_optimal[i][1];
            if (x >= 0 && x < nbligne && y >= 0 && y < nbcol) {
                SDL_Rect r = {y * cell_w + 1, x * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }

    // Cases visitées (bleu clair) - seulement si pas dans le chemin optimal
    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (visite[i][j]) {
                // Vérifier si cette case fait partie du chemin optimal
                int dans_chemin_optimal = 0;
                if (chemin_optimal_trouve && chemin_optimal != NULL) {
                    for (int k = 0; k < taille_chemin_precedent; k++) {
                        if (chemin_optimal[k][0] == i && chemin_optimal[k][1] == j) {
                            dans_chemin_optimal = 1;
                            break;
                        }
                    }
                }
                
                if (!dans_chemin_optimal) {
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
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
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

// Fonction pour enregistrer le chemin suivi
void enregistrer_chemin_suivi(int **mur_reel, int **mur_connu, int nbligne, int nbcol,
                              int x_start, int y_start, int x_dest, int y_dest) {
    // Calculer le chemin optimal avec les connaissances actuelles
    int **path = chemin_dijkstra2(mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
    
    if (path[x_dest][y_dest] == -1) {
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
        return;
    }
    
    // Créer un tableau pour marquer les cases du chemin
    int **chemin_marque = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++) {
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
    
    while (!(current_x == x_start && current_y == y_start)) {
        int found = 0;
        int best_distance = path[current_x][current_y];
        int next_x = current_x, next_y = current_y;
        
        // Chercher la case voisine avec la plus petite distance
        for (int d = 0; d < 4; d++) {
            int nx = current_x + dx[d];
            int ny = current_y + dy[d];
            
            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol) {
                // Vérifier qu'il n'y a pas de mur entre les cases
                if (!(mur_connu[current_x][current_y] & murs_dir[d])) {
                    // Cette case doit être sur le chemin optimal
                    if (path[nx][ny] < best_distance && path[nx][ny] != -1) {
                        best_distance = path[nx][ny];
                        next_x = nx;
                        next_y = ny;
                        found = 1;
                    }
                }
            }
        }
        
        if (!found) {
            printf("Erreur: impossible de reconstruire le chemin\n");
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
    if (chemin_actuel != NULL) {
        for (int i = 0; i < taille_chemin_actuel; i++) {
            free(chemin_actuel[i]);
        }
        free(chemin_actuel);
    }
    
    chemin_actuel = malloc(taille_temp * sizeof(int *));
    for (int i = 0; i < taille_temp; i++) {
        chemin_actuel[i] = malloc(2 * sizeof(int));
        chemin_actuel[i][0] = chemin_temp[taille_temp - 1 - i][0];
        chemin_actuel[i][1] = chemin_temp[taille_temp - 1 - i][1];
    }
    taille_chemin_actuel = taille_temp;
    
    // Afficher le chemin pour debug
    printf("Chemin enregistré (taille %d): ", taille_temp);
    for (int i = 0; i < taille_temp; i++) {
        printf("(%d,%d) ", chemin_actuel[i][0], chemin_actuel[i][1]);
    }
    printf("\n");
    
    // Libérer la mémoire
    for (int i = 0; i < nbligne; i++) {
        free(chemin_marque[i]);
        free(path[i]);
    }
    free(chemin_marque);
    free(path);
}

int explorer_pour_chemin_optimal_avec_detection(int **mur_reel, int **mur_connu, int **visite,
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

    if (path[x_dest][y_dest] == -1) {
        for (int i = 0; i < nbligne; i++)
            free(path[i]);
        free(path);
        return -1;
    }

    int current_step = path[*pos_x][*pos_y];
    int next_step = current_step + 1;

    for (int d = 0; d < 4; d++) {
        int nx = *pos_x + dx[d];
        int ny = *pos_y + dy[d];

        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
            continue;

        if (path[nx][ny] == next_step) {
            if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
                mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                mur_connu[nx][ny] |= opp[d];
            }
            else {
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

int main()
{
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;
    
    // Génération du labyrinthe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    int x_start = 0, y_start = 0;
    int x_dest = nbligne - 1, y_dest = nbcol - 1;
    
    // Initialisation des matrices
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
    }
    
    copier_terrains(mur, mur_connu, nbligne, nbcol);
    
    // Initialisation SDL
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Exploration Labyrinthe - Détection Chemin Optimal",
                                        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                        LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    int pos_x = x_start, pos_y = y_start;
    visite[x_start][y_start] = 1;
    
    SDL_Event e;
    int running = 1;
    int iteration = 0;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
        }
        
        // Redémarrer si destination atteinte
        if (pos_x == x_dest && pos_y == y_dest) {
            iteration++;
            
            // Enregistrer le chemin suivi
            enregistrer_chemin_suivi(mur, mur_connu, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
            
            // Comparer avec le chemin précédent
            if (iteration >= 2 && chemin_precedent != NULL && chemin_actuel != NULL) {
                if (chemins_identiques(chemin_precedent, taille_chemin_precedent, 
                                     chemin_actuel, taille_chemin_actuel)) {
                    // Chemin optimal trouvé !
                    if (!chemin_optimal_trouve) {
                        // Utiliser la bonne variable pour la taille
                        copier_chemin(chemin_actuel, taille_chemin_actuel, &chemin_optimal, &taille_chemin_precedent);
                        chemin_optimal_trouve = 1;
                        printf("Chemin optimal détecté à l'itération %d ! (taille: %d)\n", iteration, taille_chemin_actuel);
                    }
                }
            }
            
            // Sauvegarder le chemin actuel comme précédent
            if (chemin_actuel != NULL) {
                copier_chemin(chemin_actuel, taille_chemin_actuel, &chemin_precedent, &taille_chemin_precedent);
            }
            
            pos_x = x_start;
            pos_y = y_start;
            visite[x_start][y_start] = 1;
            
            // Afficher et passer au cycle suivant
            afficher_exploration_avec_optimal(mur_connu, visite, nbligne, nbcol,
                                            x_start, y_start, x_dest, y_dest,
                                            pos_x, pos_y, renderer);
            SDL_Delay(500); // Pause plus longue pour voir le résultat
            continue;
        }
        
        explorer_pour_chemin_optimal_avec_detection(mur, mur_connu, visite, nbligne, nbcol,
                                                   x_dest, y_dest, &pos_x, &pos_y);
        
        afficher_exploration_avec_optimal(mur_connu, visite, nbligne, nbcol,
                                        x_start, y_start, x_dest, y_dest,
                                        pos_x, pos_y, renderer);
        SDL_Delay(200);
    }
    
    // Nettoyage
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);
    
    // Nettoyer les chemins
    if (chemin_precedent != NULL) {
        for (int i = 0; i < taille_chemin_precedent; i++) {
            free(chemin_precedent[i]);
        }
        free(chemin_precedent);
    }
    
    if (chemin_actuel != NULL) {
        for (int i = 0; i < taille_chemin_actuel; i++) {
            free(chemin_actuel[i]);
        }
        free(chemin_actuel);
    }
    
    if (chemin_optimal != NULL) {
        for (int i = 0; i < taille_chemin_precedent; i++) {
            free(chemin_optimal[i]);
        }
        free(chemin_optimal);
    }
    
    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}