#include "algo.h"
#include "../structures/abr.h"

// Fonction pour convertir coordonn�es (x,y) en cl� unique pour l'ABR
int coords_to_key(int x, int y, int nbcol) {
    return x * nbcol + y;
}

// Fonction pour convertir cl� ABR en coordonn�es (x,y)
void key_to_coords(int key, int nbcol, int *x, int *y) {
    *x = key / nbcol;
    *y = key % nbcol;
}

// Fonction pour v�rifier si un noeud est dans l'ABR O
int est_dans_O(struct bst *O, int x, int y, int nbcol) {
    int key = coords_to_key(x, y, nbcol);
    struct bst *current = O;
    
    while (current != NULL) {
        if (current->key == key) {
            return 1;
        } else if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return 0;
}

// Fonction pour trouver le noeud non visit� le plus proche dans O (version ABR)
int trouver_plus_proche_dans_O_abr(int **mur_connu, struct bst *O, int **visite,
                                   int pos_x, int pos_y, int nbligne, int nbcol,
                                   int *proche_x, int *proche_y) {
    if (O == NULL) return 0;
    
    int **dist = dijkstra(mur_connu, nbligne, nbcol, pos_x, pos_y);
    if (dist == NULL) return 0;
    
    int min_dist = INF;
    int trouve = 0;
    
    // Fonction r�cursive pour parcourir l'ABR O
    void parcourir_O(struct bst *node) {
        if (node == NULL) return;
        
        int x, y;
        key_to_coords(node->key, nbcol, &x, &y);
        
        // V�rifier que les coordonn�es sont valides
        if (x >= 0 && x < nbligne && y >= 0 && y < nbcol) {
            if (dist[x][y] < min_dist && dist[x][y] != INF) {
                min_dist = dist[x][y];
                *proche_x = x;
                *proche_y = y;
                trouve = 1;
            }
        }
        
        parcourir_O(node->left);
        parcourir_O(node->right);
    }
    
    parcourir_O(O);
    
    // Lib�rer la matrice de distances
    for (int i = 0; i < nbligne; i++) {
        free(dist[i]);
    }
    free(dist);
    
    return trouve;
}

// Fonction pour se d�placer d'un pas vers une case cible
int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y,
                                  int nbligne, int nbcol) {
    
    // Si on est d�j� � la destination
    if (*pos_x == cible_x && *pos_y == cible_y) {
        return 1;
    }
    
    int **chemin = chemin_dijkstra2(mur_connu, nbligne, nbcol, *pos_x, *pos_y, cible_x, cible_y);
    
    if (chemin[cible_x][cible_y] == -1) {
        // Pas de chemin possible
        for (int i = 0; i < nbligne; i++) free(chemin[i]);
        free(chemin);
        return 0;
    }
    
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[] = {BAS, HAUT, DROIT, GAUCHE};
    
    int etape_actuelle = chemin[*pos_x][*pos_y];
    int prochaine_etape = etape_actuelle + 1;
    
    for (int d = 0; d < 4; d++) {
        int nx = *pos_x + dx[d];
        int ny = *pos_y + dy[d];
        
        if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol) {
            if (chemin[nx][ny] == prochaine_etape) {
                // V�rifier s'il y a un mur
                if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
                    // D�couvrir le mur
                    mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                    mur_connu[nx][ny] |= opp[d];
                    
                    for (int i = 0; i < nbligne; i++) free(chemin[i]);
                    free(chemin);
                    return 0; // Mur d�couvert, il faut recalculer
                } else {
                    // Se d�placer d'un pas seulement
                    *pos_x = nx;
                    *pos_y = ny;
                    compteur_traversees[nx][ny]++;
                    
                    for (int i = 0; i < nbligne; i++) free(chemin[i]);
                    free(chemin);
                    return 2; // D�placement r�ussi, continue vers la cible
                }
            }
        }
    }
    
    for (int i = 0; i < nbligne; i++) free(chemin[i]);
    free(chemin);
    return 0; // Impossible de se d�placer
}

// Fonction principale du DFS adapt� avec ABR
int dfs_adapte_exploration_abr(int **mur_reel, int **mur_connu, int **visite, 
                              int **compteur_traversees, struct bst **O,
                              int nbligne, int nbcol, int x_dest, int y_dest,
                              int *pos_x, int *pos_y, SDL_Renderer *renderer) {
    
    // Si on est d�j� � la destination
    if (*pos_x == x_dest && *pos_y == y_dest) {
        return 1;
    }
    
    // Marquer la position actuelle comme visit�e
    visite[*pos_x][*pos_y] = 1;
    
    // Retirer la position actuelle de O
    int current_key = coords_to_key(*pos_x, *pos_y, nbcol);
    *O = bstDelete(*O, current_key);
    
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[] = {BAS, HAUT, DROIT, GAUCHE};
    
    // M�langer l'ordre des directions pour plus de vari�t�
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
    
    int suivant_x = -1, suivant_y = -1;
    int trouve_voisin_accessible = 0;
    
    // Explorer les voisins
    for (int idx = 0; idx < 4; idx++) {
        int d = directions[idx];
        int nx = *pos_x + dx[d];
        int ny = *pos_y + dy[d];
        
        // V�rifier les limites
        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol) continue;
        
        // V�rifier s'il y a un mur
        if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
            // D�couvrir le mur
            mur_connu[*pos_x][*pos_y] |= murs_dir[d];
            mur_connu[nx][ny] |= opp[d];
            continue;
        }
        
        // Si le voisin n'a pas �t� visit�
        if (visite[nx][ny] == 0) {
            // L'ajouter � O s'il n'y est pas d�j�
            if (!est_dans_O(*O, nx, ny, nbcol)) {
                int neighbor_key = coords_to_key(nx, ny, nbcol);
                *O = bstInsert(*O, neighbor_key);
            }
            
            // Choisir le premier voisin accessible comme suivant
            if (!trouve_voisin_accessible) {
                suivant_x = nx;
                suivant_y = ny;
                trouve_voisin_accessible = 1;
            }
        }
    }
    
    if (trouve_voisin_accessible) {
        // Se d�placer vers le voisin choisi
        *pos_x = suivant_x;
        *pos_y = suivant_y;
        compteur_traversees[*pos_x][*pos_y]++;
        return 0; // Continue l'exploration
    } else {
        // Tous les voisins ont �t� visit�s, chercher le plus proche dans O
        if (*O == NULL) {
            // Plus rien dans O, exploration termin�e
            return -1;
        }
        
        int proche_x, proche_y;
        if (trouver_plus_proche_dans_O_abr(mur_connu, *O, visite, *pos_x, *pos_y, 
                                          nbligne, nbcol, &proche_x, &proche_y)) {
            // Se d�placer d'un pas vers le noeud le plus proche
            int resultat_deplacement = se_deplacer_un_pas_vers_cible(mur_reel, mur_connu, compteur_traversees,
                                                                     pos_x, pos_y, proche_x, proche_y, nbligne, nbcol);
            if (resultat_deplacement == 0) {
                // Mur d�couvert ou probl�me, on recalculera au prochain appel
                return 0;
            } else if (resultat_deplacement == 1) {
                // Arriv� � la cible, continuer l'exploration depuis cette position
                return 0;
            } else {
                // D�placement r�ussi, continuer vers la cible
                return 0;
            }
        } else {
            // Aucun noeud accessible dans O, exploration termin�e sans trouver la destination
            return -1;
        }
    }
}

// Fonction d'affichage avec compteur de travers�es
void afficher_exploration_avec_compteur(int **mur_connu, int **visite, int **compteur_traversees,
                                       int nbligne, int nbcol, int x_start, int y_start,
                                       int x_dest, int y_dest, int pos_x, int pos_y,
                                       SDL_Renderer *renderer) {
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
    
    // Colorier les cases selon le nombre de travers�es et si elles sont visit�es
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (visite[i][j] || compteur_traversees[i][j] > 0) {
                if (compteur_traversees[i][j] == 1) {
                    // Une seule travers�e : bleu clair
                    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
                } else if (compteur_traversees[i][j] == 2) {
                    // Deux travers�es : violet
                    SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                } else if (compteur_traversees[i][j] == 3) {
                    // Trois travers�es : orange
                    SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
                } else if (compteur_traversees[i][j] >= 4 && compteur_traversees[i][j] < 10) {
                    // Quatre � neuf travers�es : rouge
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                } else if (compteur_traversees[i][j] >= 10) {
                    // Dix travers�es ou plus : rouge tr�s fonc�
                    SDL_SetRenderDrawColor(renderer, 139, 0, 0, 255);
                } else {
                    // Cases visit�es mais jamais travers�es (ne devrait pas arriver)
                    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
                }
                SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }
    
    // Point de d�part (vert)
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_Rect rs = {y_start * cell_w + 1, x_start * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rs);
    
    // Destination (rouge)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rd = {y_dest * cell_w + 1, x_dest * cell_h + 1, cell_w - 2, cell_h - 2};
    SDL_RenderFillRect(renderer, &rd);
    
    // Position actuelle (jaune)
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect rc = {pos_y * cell_w + cell_w/4, pos_x * cell_h + cell_h/4, cell_w/2, cell_h/2};
    SDL_RenderFillRect(renderer, &rc);
    
    // Murs d�couverts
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

// Main adapt� pour le DFS avec ABR
int main() {
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;
    
    // G�n�ration du labyrinthe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    int x_start, y_start, x_dest, y_dest;
    
    // G�n�rer un point de d�part al�atoire
    x_start = rand() % nbligne;
    y_start = rand() % nbcol;
    
    // G�n�rer un point d'arriv�e al�atoire diff�rent du d�part
    do {
        x_dest = rand() % nbligne;
        y_dest = rand() % nbcol;
    } while (x_dest == x_start && y_dest == y_start);
    
    printf("Point de d�part: (%d, %d)\n", x_start, y_start);
    printf("Destination: (%d, %d)\n", x_dest, y_dest);
    
    // Initialisation des matrices
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    int **compteur_traversees = malloc(nbligne * sizeof(int *));
    
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
        compteur_traversees[i] = calloc(nbcol, sizeof(int));
    }
    
    // Initialisation de l'ABR O
    struct bst *O = NULL;
    
    copier_terrains(mur, mur_connu, nbligne, nbcol);
    
    // Initialisation SDL
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("DFS Adapt� avec ABR - Destination Inconnue",
                                         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                         LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    int pos_x = x_start, pos_y = y_start;
    compteur_traversees[x_start][y_start] = 1;
    
    // Ajouter le point de d�part � O
    int start_key = coords_to_key(x_start, y_start, nbcol);
    O = bstInsert(O, start_key);
    
    SDL_Event e;
    int running = 1;
    int exploration_terminee = 0;
    int apprentissage_termine = 0;
    int cycles_apprentissage = 0;
    int destination_x = -1, destination_y = -1;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE) {
                // Red�marrer l'exploration avec de nouveaux points al�atoires
                
                // G�n�rer de nouveaux points al�atoires
                x_start = rand() % nbligne;
                y_start = rand() % nbcol;
                
                do {
                    x_dest = rand() % nbligne;
                    y_dest = rand() % nbcol;
                } while (x_dest == x_start && y_dest == y_start);
                
                printf("\n=== NOUVELLE EXPLORATION ===\n");
                printf("Nouveau point de d�part: (%d, %d)\n", x_start, y_start);
                printf("Nouvelle destination: (%d, %d)\n", x_dest, y_dest);
                
                // Lib�rer l'ancien ABR O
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
                
                // R�initialiser l'ABR O avec le point de d�part
                start_key = coords_to_key(x_start, y_start, nbcol);
                O = bstInsert(O, start_key);
                
                exploration_terminee = 0;
                apprentissage_termine = 0;
                cycles_apprentissage = 0;
            }
        }
        
        if (!exploration_terminee) {
            // PHASE 1: EXPLORATION avec ABR
            int resultat = dfs_adapte_exploration_abr(mur, mur_connu, visite, compteur_traversees, &O,
                                                     nbligne, nbcol, x_dest, y_dest, &pos_x, &pos_y, renderer);
            
            if (resultat == 1) {
                printf("Destination trouv�e � (%d, %d) !\n", pos_x, pos_y);
                
                // Afficher les statistiques de la phase d'exploration
                printf("\n=== PHASE 1: EXPLORATION (DFS adapt� avec ABR) ===\n");
                int total_traversees_exploration = 0;
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        if (compteur_traversees[i][j] > 0) {
                            total_traversees_exploration += compteur_traversees[i][j];
                        }
                    }
                }
                printf("Total de d�placements pour trouver la destination: %d\n", total_traversees_exploration - 1);
                
                // Sauvegarder les coordonn�es de la destination trouv�e
                destination_x = pos_x;
                destination_y = pos_y;
                
                printf("\n=== PHASE 2: APPRENTISSAGE DU CHEMIN OPTIMAL ===\n");
                printf("T�l�portation au point de d�part avec la connaissance des murs...\n");
                printf("D�but de l'apprentissage du chemin optimal vers (%d, %d)...\n", destination_x, destination_y);
                
                // Se t�l�porter au d�part (on garde mur_connu)
                pos_x = x_start;
                pos_y = y_start;
                
                // R�initialiser seulement la matrice visite pour l'apprentissage
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        visite[i][j] = 0;
                    }
                }
                visite[x_start][y_start] = 1;
                
                exploration_terminee = 1;
            } else if (resultat == -1) {
                printf("Exploration termin�e sans trouver la destination.\n");
                exploration_terminee = 1;
                apprentissage_termine = 1; // Pas d'apprentissage si pas de destination
            }
        } else if (!apprentissage_termine) {
            // PHASE 2: APPRENTISSAGE
            
            // Red�marrer si destination atteinte
            if (pos_x == destination_x && pos_y == destination_y) {
                cycles_apprentissage++;
                printf("Cycle d'apprentissage %d termin� ! Retour au d�part...\n", cycles_apprentissage);
                pos_x = x_start;
                pos_y = y_start;
                // R�initialiser la matrice visite pour le prochain essai
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        visite[i][j] = 0;
                    }
                }
                visite[x_start][y_start] = 1;
                
                // Apr�s quelques cycles, on passe � la boucle infinie
                if (cycles_apprentissage >= 3) {
                    printf("=== PHASE 3: BOUCLE OPTIMALE INFINIE ===\n");
                    printf("Apprentissage termin� ! D�but de la boucle optimale infinie...\n");
                    apprentissage_termine = 1;
                }
            } else {
                // Continuer l'apprentissage
                explorer_pour_chemin_optimal(mur, mur_connu, visite, nbligne, nbcol,
                                            destination_x, destination_y, &pos_x, &pos_y);
                compteur_traversees[pos_x][pos_y]++;
            }
            
            SDL_Delay(100); // Plus rapide pour l'apprentissage
        } else {
            // PHASE 3: BOUCLE OPTIMALE INFINIE
            
            // Red�marrer si destination atteinte (comme dans votre exemple)
            if (pos_x == destination_x && pos_y == destination_y) {
                pos_x = x_start;
                pos_y = y_start;
                // Pas besoin de r�initialiser visite car on garde la connaissance des murs
            }
            
            // Utiliser la m�me fonction que dans votre exemple
            explorer_pour_chemin_optimal(mur, mur_connu, visite, nbligne, nbcol,
                                        destination_x, destination_y, &pos_x, &pos_y);
            
            compteur_traversees[pos_x][pos_y]++;
            
            SDL_Delay(150); // Vitesse normale pour la boucle optimale
        }
        
        afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                          x_start, y_start, x_dest, y_dest, pos_x, pos_y, renderer);
        
        if (!apprentissage_termine && exploration_terminee) {
            // Pendant l'apprentissage, affichage plus rapide
            continue;
        } else if (!exploration_terminee) {
            SDL_Delay(200); // Exploration normale
        }
    }
    
    // Nettoyage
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
    
    // Lib�rer l'ABR O
    if (O != NULL) {
        bstFree(O);
    }
    
    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}