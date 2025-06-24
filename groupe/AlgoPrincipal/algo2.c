#include "algo.h"

// Fonction pour trouver le noeud non visité le plus proche dans O
int trouver_plus_proche_dans_O(int **mur_connu, int **O, int **visite,
                               int pos_x, int pos_y, int nbligne, int nbcol,
                               int *proche_x, int *proche_y) {
    int **dist = dijkstra(mur_connu, nbligne, nbcol, pos_x, pos_y);
    
    int min_dist = INF;
    int trouve = 0;
    
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (O[i][j] == 1 && dist[i][j] < min_dist) {
                min_dist = dist[i][j];
                *proche_x = i;
                *proche_y = j;
                trouve = 1;
            }
        }
    }
    
    // Libérer la matrice de distances
    for (int i = 0; i < nbligne; i++) {
        free(dist[i]);
    }
    free(dist);
    
    return trouve;
}

// Fonction pour se déplacer d'un pas vers une case cible
int se_deplacer_un_pas_vers_cible(int **mur_reel, int **mur_connu, int **compteur_traversees,
                                  int *pos_x, int *pos_y, int cible_x, int cible_y,
                                  int nbligne, int nbcol) {
    
    // Si on est déjà à la destination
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
                // Vérifier s'il y a un mur
                if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
                    // Découvrir le mur
                    mur_connu[*pos_x][*pos_y] |= murs_dir[d];
                    mur_connu[nx][ny] |= opp[d];
                    
                    for (int i = 0; i < nbligne; i++) free(chemin[i]);
                    free(chemin);
                    return 0; // Mur découvert, il faut recalculer
                } else {
                    // Se déplacer d'un pas seulement
                    *pos_x = nx;
                    *pos_y = ny;
                    compteur_traversees[nx][ny]++;
                    
                    for (int i = 0; i < nbligne; i++) free(chemin[i]);
                    free(chemin);
                    return 2; // Déplacement réussi, continue vers la cible
                }
            }
        }
    }
    
    for (int i = 0; i < nbligne; i++) free(chemin[i]);
    free(chemin);
    return 0; // Impossible de se déplacer
}

// Fonction principale du DFS adapté
int dfs_adapte_exploration(int **mur_reel, int **mur_connu, int **visite, 
                          int **compteur_traversees, int **O,
                          int nbligne, int nbcol, int x_dest, int y_dest,
                          int *pos_x, int *pos_y, SDL_Renderer *renderer) {
    
    // Si on est déjà à la destination
    if (*pos_x == x_dest && *pos_y == y_dest) {
        return 1;
    }
    
    // Marquer la position actuelle comme visitée
    visite[*pos_x][*pos_y] = 1;
    O[*pos_x][*pos_y] = 0; // Retirer de O (on ne cherche plus à l'atteindre)
    
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    int murs_dir[] = {HAUT, BAS, GAUCHE, DROIT};
    int opp[] = {BAS, HAUT, DROIT, GAUCHE};
    
    // Mélanger l'ordre des directions pour plus de variété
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
        
        // Vérifier les limites
        if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol) continue;
        
        // Vérifier s'il y a un mur
        if (mur_reel[*pos_x][*pos_y] & murs_dir[d]) {
            // Découvrir le mur
            mur_connu[*pos_x][*pos_y] |= murs_dir[d];
            mur_connu[nx][ny] |= opp[d];
            continue;
        }
        
        // Si le voisin n'a pas été visité
        if (visite[nx][ny] == 0) {
            // L'ajouter à O s'il n'y est pas déjà
            O[nx][ny] = 1;
            
            // Choisir le premier voisin accessible comme suivant
            if (!trouve_voisin_accessible) {
                suivant_x = nx;
                suivant_y = ny;
                trouve_voisin_accessible = 1;
            }
        }
    }
    
    if (trouve_voisin_accessible) {
        // Se déplacer vers le voisin choisi
        *pos_x = suivant_x;
        *pos_y = suivant_y;
        compteur_traversees[*pos_x][*pos_y]++;
        return 0; // Continue l'exploration
    } else {
        // Tous les voisins ont été visités, chercher le plus proche dans O
        int proche_x, proche_y;
        if (trouver_plus_proche_dans_O(mur_connu, O, visite, *pos_x, *pos_y, 
                                      nbligne, nbcol, &proche_x, &proche_y)) {
            // Se déplacer d'un pas vers le noeud le plus proche
            int resultat_deplacement = se_deplacer_un_pas_vers_cible(mur_reel, mur_connu, compteur_traversees,
                                                                     pos_x, pos_y, proche_x, proche_y, nbligne, nbcol);
            if (resultat_deplacement == 0) {
                // Mur découvert ou problème, on recalculera au prochain appel
                return 0;
            } else if (resultat_deplacement == 1) {
                // Arrivé à la cible, continuer l'exploration depuis cette position
                return 0;
            } else {
                // Déplacement réussi, continuer vers la cible
                return 0;
            }
        } else {
            // Aucun noeud accessible dans O, exploration terminée sans trouver la destination
            return -1;
        }
    }
}

// Fonction d'affichage avec compteur de traversées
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
    
    // Colorier les cases selon le nombre de traversées et si elles sont visitées
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (visite[i][j]) {
                if (compteur_traversees[i][j] == 1) {
                    // Une seule traversée : bleu clair
                    SDL_SetRenderDrawColor(renderer, 173, 216, 230, 255);
                } else if (compteur_traversees[i][j] == 2) {
                    // Deux traversées : violet
                    SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                } else if (compteur_traversees[i][j] == 3) {
                    // Trois traversées : orange
                    SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
                } else if (compteur_traversees[i][j] >= 4) {
                    // Quatre traversées ou plus : rouge intense
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                } else {
                    // Cases visitées mais jamais traversées (ne devrait pas arriver)
                    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
                }
                SDL_Rect r = {j * cell_w + 1, i * cell_h + 1, cell_w - 2, cell_h - 2};
                SDL_RenderFillRect(renderer, &r);
            }
        }
    }
    
    // Point de départ (vert)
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

// Main adapté pour le DFS avec destination inconnue
int main() {
    srand(time(NULL));
    int nbligne = 10, nbcol = 10;
    
    // Génération du labyrinthe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.3);
    int **mur = Creatematrix(g, nbcol, nbligne);
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    int x_start, y_start, x_dest, y_dest;
    
    // Générer un point de départ aléatoire
    x_start = rand() % nbligne;
    y_start = rand() % nbcol;
    
    // Générer un point d'arrivée aléatoire différent du départ
    do {
        x_dest = rand() % nbligne;
        y_dest = rand() % nbcol;
    } while (x_dest == x_start && y_dest == y_start);
    
    printf("Point de départ: (%d, %d)\n", x_start, y_start);
    printf("Destination: (%d, %d)\n", x_dest, y_dest);
    
    // Initialisation des matrices
    int **mur_connu = malloc(nbligne * sizeof(int *));
    int **visite = malloc(nbligne * sizeof(int *));
    int **compteur_traversees = malloc(nbligne * sizeof(int *));
    int **O = malloc(nbligne * sizeof(int *)); // Matrice des noeuds découverts non visités
    
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = calloc(nbcol, sizeof(int));
        visite[i] = calloc(nbcol, sizeof(int));
        compteur_traversees[i] = calloc(nbcol, sizeof(int));
        O[i] = calloc(nbcol, sizeof(int));
    }
    
    copier_terrains(mur, mur_connu, nbligne, nbcol);
    
    // Initialisation SDL
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("DFS Adapté - Destination Inconnue",
                                         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                         LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    int pos_x = x_start, pos_y = y_start;
    compteur_traversees[x_start][y_start] = 1;
    O[x_start][y_start] = 1; // Ajouter le point de départ à O
    
    SDL_Event e;
    int running = 1;
    int exploration_terminee = 0;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE) {
                // Redémarrer l'exploration avec de nouveaux points aléatoires
                
                // Générer de nouveaux points aléatoires
                x_start = rand() % nbligne;
                y_start = rand() % nbcol;
                
                do {
                    x_dest = rand() % nbligne;
                    y_dest = rand() % nbcol;
                } while (x_dest == x_start && y_dest == y_start);
                
                printf("\n=== NOUVELLE EXPLORATION ===\n");
                printf("Nouveau point de départ: (%d, %d)\n", x_start, y_start);
                printf("Nouvelle destination: (%d, %d)\n", x_dest, y_dest);
                
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        visite[i][j] = 0;
                        compteur_traversees[i][j] = 0;
                        O[i][j] = 0;
                        mur_connu[i][j] = 0;
                    }
                }
                copier_terrains(mur, mur_connu, nbligne, nbcol);
                pos_x = x_start;
                pos_y = y_start;
                compteur_traversees[x_start][y_start] = 1;
                O[x_start][y_start] = 1;
                exploration_terminee = 0;
            }
        }
        
        if (!exploration_terminee) {
            int resultat = dfs_adapte_exploration(mur, mur_connu, visite, compteur_traversees, O,
                                                 nbligne, nbcol, x_dest, y_dest, &pos_x, &pos_y, renderer);
            
            if (resultat == 1) {
                printf("Destination trouvée à (%d, %d) !\n", pos_x, pos_y);
                
                // Afficher les statistiques de la phase d'exploration
                printf("\n=== PHASE 1: EXPLORATION (DFS adapté) ===\n");
                int total_traversees_exploration = 0;
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        if (compteur_traversees[i][j] > 0) {
                            total_traversees_exploration += compteur_traversees[i][j];
                        }
                    }
                }
                printf("Total de déplacements pour trouver la destination: %d\n", total_traversees_exploration - 1);
                
                // Sauvegarder les coordonnées de la destination trouvée
                int destination_x = pos_x;
                int destination_y = pos_y;
                
                // PHASE 2: Apprentissage du chemin optimal comme dans votre exemple
                printf("\n=== PHASE 2: APPRENTISSAGE DU CHEMIN OPTIMAL ===\n");
                printf("Téléportation au point de départ avec la connaissance des murs...\n");
                printf("Début de l'apprentissage du chemin optimal vers (%d, %d)...\n", destination_x, destination_y);
                
                // Se téléporter au départ (on garde mur_connu)
                pos_x = x_start;
                pos_y = y_start;
                
                // Réinitialiser seulement la matrice visite pour l'apprentissage
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        visite[i][j] = 0;
                    }
                }
                visite[x_start][y_start] = 1;
                
                // Boucle d'apprentissage comme dans votre exemple de référence
                int apprentissage_en_cours = 1;
                while (apprentissage_en_cours) {
                    // Redémarrer si destination atteinte (comme dans votre exemple)
                    if (pos_x == destination_x && pos_y == destination_y) {
                        printf("Chemin optimal trouvé ! Retour au départ pour continuer l'apprentissage...\n");
                        pos_x = x_start;
                        pos_y = y_start;
                        // Réinitialiser la matrice visite pour le prochain essai
                        for (int i = 0; i < nbligne; i++) {
                            for (int j = 0; j < nbcol; j++) {
                                visite[i][j] = 0;
                            }
                        }
                        visite[x_start][y_start] = 1;
                        
                        // Après quelques cycles, on peut considérer l'apprentissage terminé
                        // Pour cette demo, on fait juste quelques cycles
                        static int cycles_apprentissage = 0;
                        cycles_apprentissage++;
                        if (cycles_apprentissage >= 3) {
                            printf("Apprentissage terminé après %d cycles.\n", cycles_apprentissage);
                            apprentissage_en_cours = 0;
                            cycles_apprentissage = 0; // Reset pour la prochaine exploration
                            break;
                        }
                    }
                    
                    if (apprentissage_en_cours) {
                        explorer_pour_chemin_optimal(mur, mur_connu, visite, nbligne, nbcol,
                                                    destination_x, destination_y, &pos_x, &pos_y);
                        
                        compteur_traversees[pos_x][pos_y]++; // Compter les traversées de l'apprentissage
                        
                        // Affichage pendant l'apprentissage (plus rapide)
                        afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                                          x_start, y_start, destination_x, destination_y, pos_x, pos_y, renderer);
                        SDL_Delay(100); // Plus rapide pour l'apprentissage
                        
                        // Gérer les événements SDL pendant l'apprentissage
                        SDL_Event apprentissage_event;
                        while (SDL_PollEvent(&apprentissage_event)) {
                            if (apprentissage_event.type == SDL_QUIT) {
                                running = 0;
                                apprentissage_en_cours = 0;
                            }
                        }
                    }
                }
                
                // Statistiques finales
                printf("\n=== STATISTIQUES FINALES ===\n");
                int total_traversees_final = 0;
                int cases_revisitees = 0;
                
                for (int i = 0; i < nbligne; i++) {
                    for (int j = 0; j < nbcol; j++) {
                        if (compteur_traversees[i][j] > 0) {
                            total_traversees_final += compteur_traversees[i][j];
                            if (compteur_traversees[i][j] > 1) {
                                cases_revisitees++;
                                printf("Case (%d,%d): %d traversées\n", i, j, compteur_traversees[i][j]);
                            }
                        }
                    }
                }
                
                printf("Total de déplacements (exploration + apprentissage): %d\n", total_traversees_final - 1);
                printf("Déplacements supplémentaires pour l'apprentissage: %d\n", 
                       total_traversees_final - total_traversees_exploration);
                printf("Nombre de cases revisitées: %d\n", cases_revisitees);
                
                exploration_terminee = 1;
                
            } else if (resultat == -1) {
                printf("Exploration terminée sans trouver la destination.\n");
                exploration_terminee = 1;
            }
        }
        
        afficher_exploration_avec_compteur(mur_connu, visite, compteur_traversees, nbligne, nbcol,
                                          x_start, y_start, x_dest, y_dest, pos_x, pos_y, renderer);
        
        SDL_Delay(200);
    }
    
    // Nettoyage
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(mur_connu[i]);
        free(visite[i]);
        free(compteur_traversees[i]);
        free(O[i]);
    }
    free(mur);
    free(mur_connu);
    free(visite);
    free(compteur_traversees);
    free(O);
    
    libere_graphe_aretes(g);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}