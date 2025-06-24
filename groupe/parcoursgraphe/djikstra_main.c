#include "Djikstra.h"
#include <time.h>

#define LARGEUR_FENETRE 800
#define HAUTEUR_FENETRE 800


// Fonction pour afficher le labyrinthe avec les distances et le chemin
void afficher_dijkstra(int **mur, int **distances, int **chemin, int nbligne, int nbcol,
                      int x_start, int y_start, int x_dest, int y_dest, SDL_Renderer *renderer)
{
    int cell_w = LARGEUR_FENETRE / nbcol;
    int cell_h = HAUTEUR_FENETRE / nbligne;
    
    // Fond blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    
    // Coloration des cases selon le type de terrain
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            SDL_Rect cell = {j * cell_w + 2, i * cell_h + 2, cell_w - 4, cell_h - 4};
            
            // Couleur selon le type de terrain
            if (mur[i][j] & EAU) {
                SDL_SetRenderDrawColor(renderer, 100, 150, 255, 255); // Bleu pour l'eau
            } else if (mur[i][j] & HERBE) {
                SDL_SetRenderDrawColor(renderer, 144, 238, 144, 255); // Vert clair pour l'herbe
            } else {
                SDL_SetRenderDrawColor(renderer, 245, 245, 220, 255); // Beige pour terrain normal
            }
            SDL_RenderFillRect(renderer, &cell);
        }
    }
    
    // Affichage du chemin optimal (en jaune)
    if (chemin != NULL) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 200); // Jaune semi-transparent
        for (int i = 0; i < nbligne; i++) {
            for (int j = 0; j < nbcol; j++) {
                if (chemin[i][j] >= 0) {
                    SDL_Rect cell = {j * cell_w + 5, i * cell_h + 5, cell_w - 10, cell_h - 10};
                    SDL_RenderFillRect(renderer, &cell);
                }
            }
        }
    }
    
    // Point de départ (vert)
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_Rect start_rect = {y_start * cell_w + cell_w/4, x_start * cell_h + cell_h/4, 
                          cell_w/2, cell_h/2};
    SDL_RenderFillRect(renderer, &start_rect);
    
    // Destination (rouge)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect dest_rect = {y_dest * cell_w + cell_w/4, x_dest * cell_h + cell_h/4, 
                         cell_w/2, cell_h/2};
    SDL_RenderFillRect(renderer, &dest_rect);
    
    // Affichage des murs
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x0 = j * cell_w;
            int y0 = i * cell_h;
            
            if (mur[i][j] & GAUCHE)
                drawline(renderer, x0, y0, x0, y0 + cell_h, 3);
            if (mur[i][j] & HAUT)
                drawline(renderer, x0, y0, x0 + cell_w, y0, 3);
            if (mur[i][j] & BAS)
                drawline(renderer, x0, y0 + cell_h, x0 + cell_w, y0 + cell_h, 3);
            if (mur[i][j] & DROIT)
                drawline(renderer, x0 + cell_w, y0, x0 + cell_w, y0 + cell_h, 3);
        }
    }
    
    // Grille légère
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    for (int i = 0; i <= nbligne; i++)
        SDL_RenderDrawLine(renderer, 0, i * cell_h, LARGEUR_FENETRE, i * cell_h);
    for (int j = 0; j <= nbcol; j++)
        SDL_RenderDrawLine(renderer, j * cell_w, 0, j * cell_w, HAUTEUR_FENETRE);
    
    SDL_RenderPresent(renderer);
}

// Fonction pour afficher les informations dans la console
void afficher_infos_dijkstra(int **distances, int **chemin, int nbligne, int nbcol, 
                            int x_dest, int y_dest) {
    printf("\n=== INFORMATIONS DIJKSTRA ===\n");
    printf("Distance minimale vers la destination (%d,%d): %d\n", 
           x_dest, y_dest, distances[x_dest][y_dest]);
    
    if (distances[x_dest][y_dest] == INF) {
        printf("Aucun chemin possible vers la destination!\n");
        return;
    }
    
    printf("\nChemin optimal:\n");
    // Compter le nombre d'étapes
    int nb_etapes = 0;
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (chemin[i][j] >= 0) {
                nb_etapes++;
            }
        }
    }
    
    // Afficher le chemin dans l'ordre
    for (int etape = 0; etape < nb_etapes; etape++) {
        for (int i = 0; i < nbligne; i++) {
            for (int j = 0; j < nbcol; j++) {
                if (chemin[i][j] == etape) {
                    printf("Étape %d: (%d,%d)\n", etape, i, j);
                    break;
                }
            }
        }
    }
    printf("Nombre total d'étapes: %d\n", nb_etapes);
}

int main() {
    srand(time(NULL));
    
    // Paramètres du labyrinthe
    int nbligne = 15, nbcol = 15;
    
    printf("Génération du labyrinthe %dx%d...\n", nbligne, nbcol);
    
    // Génération du labyrinthe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    
    // Appliquer Kruskal avec un seuil pour créer des murs
    Kruskal_p(g, &g->nb_aretes, 0.4); // 40% des arêtes supprimées
    
    genere_graphe_aretes(g);
    int **mur = Creatematrix(g, nbcol, nbligne);
    
    // Ajouter différents types de terrain
    ajouterPoidsTerrain(mur, nbligne, nbcol);
    
    // Points de départ et d'arrivée
    int x_start = 0, y_start = 0;
    int x_dest = nbligne - 1, y_dest = nbcol - 1;
    
    printf("Point de départ: (%d,%d)\n", x_start, y_start);
    printf("Destination: (%d,%d)\n", x_dest, y_dest);
    
    // Calcul des distances avec Dijkstra
    printf("\nCalcul des distances avec Dijkstra...\n");
    int **distances = dijkstra(mur, nbligne, nbcol, x_start, y_start);
    
    // Calcul du chemin optimal
    printf("Calcul du chemin optimal...\n");
    int **chemin = chemin_dijkstra(mur, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
    
    // Affichage des informations
    afficher_infos_dijkstra(distances, chemin, nbligne, nbcol, x_dest, y_dest);
    
    // Initialisation SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    
    SDL_Window *window = SDL_CreateWindow("Test Dijkstra - Chemin optimal",
                                         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                         LARGEUR_FENETRE, HAUTEUR_FENETRE, SDL_WINDOW_SHOWN);
    
    if (!window) {
        printf("Erreur création fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    printf("\nFenêtre SDL ouverte. Appuyez sur ESPACE pour recalculer, ESC pour quitter.\n");
    printf("Légende des couleurs:\n");
    printf("- Beige: Terrain normal (coût 1)\n");
    printf("- Vert clair: Herbe (coût 2)\n");
    printf("- Bleu: Eau (coût 5)\n");
    printf("- Jaune: Chemin optimal\n");
    printf("- Vert: Point de départ\n");
    printf("- Rouge: Destination\n");
    
    SDL_Event e;
    int running = 1;
    
    // Affichage initial
    afficher_dijkstra(mur, distances, chemin, nbligne, nbcol, 
                     x_start, y_start, x_dest, y_dest, renderer);
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            } else if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = 0;
                        break;
                        
                    case SDLK_SPACE:
                        // Régénérer le labyrinthe
                        printf("\nRégénération du labyrinthe...\n");
                        
                        // Libération mémoire
                        for (int i = 0; i < nbligne; i++) {
                            free(mur[i]);
                            free(distances[i]);
                            free(chemin[i]);
                        }
                        free(mur);
                        free(distances);
                        free(chemin);
                        libere_graphe_aretes(g);
                        
                        // Nouvelle génération
                        g = genere_graphe_laby(nbcol, nbligne);
                        Kruskal_p(g, &g->nb_aretes, 0.3 + (rand() % 30) / 100.0);
                        genere_graphe_aretes(g);
                        mur = Creatematrix(g, nbcol, nbligne);
                        ajouterPoidsTerrain(mur, nbligne, nbcol);
                        
                        // Nouveau calcul
                        distances = dijkstra(mur, nbligne, nbcol, x_start, y_start);
                        chemin = chemin_dijkstra(mur, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
                        
                        afficher_infos_dijkstra(distances, chemin, nbligne, nbcol, x_dest, y_dest);
                        break;
                        
                    case SDLK_r:
                        // Nouveau calcul avec points aléatoires
                        x_start = rand() % nbligne;
                        y_start = rand() % nbcol;
                        x_dest = rand() % nbligne;
                        y_dest = rand() % nbcol;
                        
                        printf("\nNouveaux points: départ (%d,%d), destination (%d,%d)\n", 
                               x_start, y_start, x_dest, y_dest);
                        
                        // Libération et recalcul
                        for (int i = 0; i < nbligne; i++) {
                            free(distances[i]);
                            free(chemin[i]);
                        }
                        free(distances);
                        free(chemin);
                        
                        distances = dijkstra(mur, nbligne, nbcol, x_start, y_start);
                        chemin = chemin_dijkstra(mur, nbligne, nbcol, x_start, y_start, x_dest, y_dest);
                        
                        afficher_infos_dijkstra(distances, chemin, nbligne, nbcol, x_dest, y_dest);
                        break;
                }
            }
        }
        
        // Affichage continu
        afficher_dijkstra(mur, distances, chemin, nbligne, nbcol, 
                         x_start, y_start, x_dest, y_dest, renderer);
        
        SDL_Delay(50); // Délai pour éviter une consommation CPU excessive
    }
    
    // Nettoyage final
    printf("\nNettoyage et fermeture...\n");
    
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(distances[i]);
        free(chemin[i]);
    }
    free(mur);
    free(distances);
    free(chemin);
    libere_graphe_aretes(g);
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    printf("Programme terminé.\n");
    return 0;
}