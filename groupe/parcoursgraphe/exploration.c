#include "Djikstra.h"
#include "affichage.h"
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

// Fonction d'affichage pour l'exploration
void afficher_exploration(int **mur_connu, int **mur_reel, int nbligne, int nbcol,
                         int pos_x, int pos_y, int dest_x, int dest_y, int **dist,
                         SDL_Renderer *renderer, int w, int h) {
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;
    
    // Fond blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    // Dessiner les cases
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            SDL_Rect rect = {j * cell_width + 1, i * cell_height + 1, 
                           cell_width - 2, cell_height - 2};
            
            if (i == pos_x && j == pos_y) {
                // Position actuelle en vert
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            } else if (i == dest_x && j == dest_y) {
                // Destination en rouge
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            } else if (dist[i][j] < INF) {
                // Couleur selon la distance (bleu plus foncé = plus proche)
                int intensity = 255 - (dist[i][j] * 15) % 200;
                if (intensity < 50) intensity = 50;
                SDL_SetRenderDrawColor(renderer, 150, 150, intensity, 255);
            } else {
                // Inaccessible en gris
                SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
            }
            
            SDL_RenderFillRect(renderer, &rect);
        }
    }
    
    // Dessiner les murs connus en noir épais
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x = j * cell_width;
            int y = i * cell_height;
            
            if (mur_connu[i][j] & GAUCHE)
                drawline(renderer, x, y, x, y + cell_height, 4);
            if (mur_connu[i][j] & HAUT)
                drawline(renderer, x, y, x + cell_width, y, 4);
            if (mur_connu[i][j] & BAS)
                drawline(renderer, x, y + cell_height, x + cell_width, y + cell_height, 4);
            if (mur_connu[i][j] & DROIT)
                drawline(renderer, x + cell_width, y, x + cell_width, y + cell_height, 4);
        }
    }
    
    // Dessiner les murs réels non découverts en pointillés rouges (pour debug)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 100);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x = j * cell_width;
            int y = i * cell_height;
            
            // Afficher les murs non encore découverts en pointillés
            if ((mur_reel[i][j] & GAUCHE) && !(mur_connu[i][j] & GAUCHE)) {
                for (int k = 0; k < cell_height; k += 4) {
                    SDL_RenderDrawPoint(renderer, x, y + k);
                    SDL_RenderDrawPoint(renderer, x + 1, y + k);
                }
            }
            if ((mur_reel[i][j] & HAUT) && !(mur_connu[i][j] & HAUT)) {
                for (int k = 0; k < cell_width; k += 4) {
                    SDL_RenderDrawPoint(renderer, x + k, y);
                    SDL_RenderDrawPoint(renderer, x + k, y + 1);
                }
            }
            if ((mur_reel[i][j] & BAS) && !(mur_connu[i][j] & BAS)) {
                for (int k = 0; k < cell_width; k += 4) {
                    SDL_RenderDrawPoint(renderer, x + k, y + cell_height);
                    SDL_RenderDrawPoint(renderer, x + k, y + cell_height - 1);
                }
            }
            if ((mur_reel[i][j] & DROIT) && !(mur_connu[i][j] & DROIT)) {
                for (int k = 0; k < cell_height; k += 4) {
                    SDL_RenderDrawPoint(renderer, x + cell_width, y + k);
                    SDL_RenderDrawPoint(renderer, x + cell_width - 1, y + k);
                }
            }
        }
    }
    
    SDL_RenderPresent(renderer);
}

// Affichage avec le chemin tracé
void afficher_avec_chemin(int **mur, int nbligne, int nbcol,
                         int pos_x, int pos_y, int dest_x, int dest_y, int **path,
                         SDL_Renderer *renderer, int w, int h) {
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    // Dessiner les cases et le chemin
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            SDL_Rect rect = {j * cell_width + 2, i * cell_height + 2, 
                           cell_width - 4, cell_height - 4};
            
            if (i == pos_x && j == pos_y) {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Vert
            } else if (i == dest_x && j == dest_y) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Rouge
            } else if (path[i][j] != -1) {
                SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255); // Bleu clair pour le chemin
            } else {
                SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255); // Gris clair
            }
            
            SDL_RenderFillRect(renderer, &rect);
        }
    }
    
    // Dessiner les murs
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x = j * cell_width;
            int y = i * cell_height;
            
            if (mur[i][j] & GAUCHE)
                drawline(renderer, x, y, x, y + cell_height, 3);
            if (mur[i][j] & HAUT)
                drawline(renderer, x, y, x + cell_width, y, 3);
            if (mur[i][j] & BAS)
                drawline(renderer, x, y + cell_height, x + cell_width, y + cell_height, 3);
            if (mur[i][j] & DROIT)
                drawline(renderer, x + cell_width, y, x + cell_width, y + cell_height, 3);
        }
    }
    
    SDL_RenderPresent(renderer);
}

// Fonction pour explorer le labyrinthe avec destination connue
void explorer_labyrinthe_destination_connue(int **mur_reel, int nbligne, int nbcol,
                                          int x_start, int y_start, int x_dest, int y_dest,
                                          SDL_Renderer *renderer, int w, int h) {
    // Créer une copie du labyrinthe pour la connaissance actuelle (sans murs au début)
    int **mur_connu = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++) {
            // On garde seulement les types de terrain (HERBE, EAU) mais pas les murs
            mur_connu[i][j] = mur_reel[i][j] & (HERBE | EAU);
        }
    }
    
    int pos_x = x_start;
    int pos_y = y_start;
    int nb_updates = 0;
    int running = 1;
    SDL_Event e;
    
    while (running) {
        // Gestion des événements
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
                break;
            }
        }
        
        // Si on est arrivé à destination, on a fini ce run
        if (pos_x == x_dest && pos_y == y_dest) {
            printf("Destination atteinte après %d mises à jour!\n", nb_updates);
            // On pourrait téléporter au début ici pour un nouveau run
            pos_x = x_start;
            pos_y = y_start;
            SDL_Delay(1000); // Pause pour visualiser
            continue;
        }
        
        // Calculer le chemin depuis la destination vers tous les points
        int **dist = dijkstra(mur_connu, nbligne, nbcol, x_dest, y_dest);
        
        // Trouver le meilleur voisin selon notre connaissance actuelle
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs[] = {HAUT, BAS, GAUCHE, DROIT};
        
        int best_x = pos_x;
        int best_y = pos_y;
        int best_dist = INF;
        int best_dir = -1;
        
        for (int d = 0; d < 4; d++) {
            int nx = pos_x + dx[d];
            int ny = pos_y + dy[d];
            
            // Vérifier les limites
            if (nx < 0 || nx >= nbligne || ny < 0 || ny >= nbcol)
                continue;
                
            // Vérifier si on pense qu'il n'y a pas de mur
            if (mur_connu[pos_x][pos_y] & murs[d])
                continue;
                
            // Choisir le voisin avec la plus petite distance
            if (dist[nx][ny] < best_dist) {
                best_dist = dist[nx][ny];
                best_x = nx;
                best_y = ny;
                best_dir = d;
            }
        }
        
        // Vérifier si on peut vraiment y aller (mur réel)
        if (best_dir != -1 && (mur_reel[pos_x][pos_y] & murs[best_dir])) {
            // On a découvert un mur ! Mettre à jour notre connaissance
            mur_connu[pos_x][pos_y] |= murs[best_dir];
            
            // Mettre aussi à jour le mur correspondant de l'autre côté
            int murs_opposes[] = {BAS, HAUT, DROIT, GAUCHE};
            mur_connu[best_x][best_y] |= murs_opposes[best_dir];
            
            nb_updates++;
            printf("Mur découvert en (%d,%d) direction %d\n", pos_x, pos_y, murs[best_dir]);
        } else if (best_dir != -1) {
            // Pas de mur, on peut bouger
            pos_x = best_x;
            pos_y = best_y;
        }
        
        // Affichage
        afficher_exploration(mur_connu, mur_reel, nbligne, nbcol, pos_x, pos_y, 
                           x_dest, y_dest, dist, renderer, w, h);
        
        // Libérer la mémoire de dist
        for (int i = 0; i < nbligne; i++) {
            free(dist[i]);
        }
        free(dist);
        
        SDL_Delay(200); // Pour visualiser le mouvement
    }
    
    // Libération mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur_connu[i]);
    }
    free(mur_connu);
}

// Version qui utilise chemin_dijkstra pour tracer le chemin optimal connu
void explorer_avec_chemin(int **mur_reel, int nbligne, int nbcol,
                         int x_start, int y_start, int x_dest, int y_dest,
                         SDL_Renderer *renderer, int w, int h) {
    // Créer la connaissance initiale (sans murs)
    int **mur_connu = malloc(nbligne * sizeof(int *));
    for (int i = 0; i < nbligne; i++) {
        mur_connu[i] = malloc(nbcol * sizeof(int));
        for (int j = 0; j < nbcol; j++) {
            mur_connu[i][j] = mur_reel[i][j] & (HERBE | EAU);
        }
    }
    
    int pos_x = x_start;
    int pos_y = y_start;
    int nb_updates = 0;
    int running = 1;
    int auto_mode = 1;
    SDL_Event e;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
                break;
            } else if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_SPACE) {
                    auto_mode = !auto_mode;
                }
            }
        }
        
        if (!auto_mode) {
            SDL_Delay(10);
            continue;
        }
        
        // Calculer le chemin optimal selon notre connaissance
        int **path = chemin_dijkstra(mur_connu, nbligne, nbcol, pos_x, pos_y, x_dest, y_dest);
        
        // Suivre le chemin jusqu'à rencontrer un obstacle
        int moved = 0;
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        int murs[] = {HAUT, BAS, GAUCHE, DROIT};
        
        // Trouver la prochaine case sur le chemin
        for (int d = 0; d < 4; d++) {
            int nx = pos_x + dx[d];
            int ny = pos_y + dy[d];
            
            if (nx >= 0 && nx < nbligne && ny >= 0 && ny < nbcol && path[nx][ny] != -1) {
                // C'est la prochaine case sur le chemin
                if (mur_reel[pos_x][pos_y] & murs[d]) {
                    // Il y a un mur ! Le découvrir
                    mur_connu[pos_x][pos_y] |= murs[d];
                    int murs_opposes[] = {BAS, HAUT, DROIT, GAUCHE};
                    mur_connu[nx][ny] |= murs_opposes[d];
                    nb_updates++;
                    printf("Mur découvert en (%d,%d)\n", pos_x, pos_y);
                } else {
                    // Pas de mur, on avance
                    pos_x = nx;
                    pos_y = ny;
                    moved = 1;
                }
                break;
            }
        }
        
        // Affichage avec le chemin
        afficher_avec_chemin(mur_connu, nbligne, nbcol, pos_x, pos_y, 
                           x_dest, y_dest, path, renderer, w, h);
        
        // Si on est arrivé
        if (pos_x == x_dest && pos_y == y_dest) {
            printf("Destination atteinte avec %d découvertes de murs!\n", nb_updates);
            pos_x = x_start;
            pos_y = y_start;
            SDL_Delay(1000);
        }
        
        // Libérer la mémoire
        for (int i = 0; i < nbligne; i++) {
            free(path[i]);
        }
        free(path);
        
        SDL_Delay(moved ? 100 : 300); // Plus lent quand on découvre un mur
    }
    
    // Libération
    for (int i = 0; i < nbligne; i++) {
        free(mur_connu[i]);
    }
    free(mur_connu);
}