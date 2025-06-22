#include "Djikstra.h"

#define LIGNES 5
#define COLONNES 5
#define LARGEUR_FENETRE 600
#define HAUTEUR_FENETRE 600


SDL_Renderer *affichedroite2(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer, int w, int h,
                             int startx, int starty, int endx, int endy, int **path)
{
    int **tab = Creatematrix(g, nbcol, nbligne);
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;

    // Efface avec fond rouge
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // fond rouge
    SDL_RenderClear(renderer);

    // Dessin des cases
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            SDL_Rect rect = {j * cell_width, i * cell_height, cell_width, cell_height};

            if ((i == startx && j == starty) || (i == endx && j == endy)) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // ✅ Départ ou arrivée : bleu
            }
            else if (path != NULL && path[i][j] != -1) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);   // ✅ Chemin : noir
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // ✅ Fond : rouge
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    // Dessin des murs en blanc
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // ✅ Murs : blanc
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x = j * cell_width;
            int y = i * cell_height;

            if (tab[i][j] & GAUCHE)
                drawline(renderer, x, y, x, y + cell_height, 3);
            if (tab[i][j] & HAUT)
                drawline(renderer, x, y, x + cell_width, y, 3);
            if (tab[i][j] & BAS)
                drawline(renderer, x, y + cell_width, x + cell_width, y + cell_height, 3);
            if (tab[i][j] & DROIT)
                drawline(renderer, x + cell_width, y, x + cell_width, y + cell_height, 3);
        }
    }

    SDL_RenderPresent(renderer);

    // Libérations
    for (int i = 0; i < nbligne; i++) {
        free(tab[i]);
    }
    free(tab);

    return renderer;
}





int main() {
    int nbligne = LIGNES;
    int nbcol = COLONNES;

    // Initialisation du graphe
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal(g, &g->nb_aretes);
    genere_graphe_aretes(g);

    // Génération de la matrice de murs
    int **mur = Creatematrix(g, nbcol, nbligne);

    // Ajout aléatoire de poids de terrain (ROUTE, HERBE, EAU)
    ajouterPoidsTerrain(mur, nbligne, nbcol);

    // Définir le point de départ et d’arrivée
    int x_start = 0, y_start = 0;
    int x_end = nbligne - 1, y_end = nbcol - 1;

    // Calcul du plus court chemin avec Dijkstra
    int **path = chemin_dijkstra(mur, nbligne, nbcol, x_start, y_start, x_end, y_end);

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Chemin Dijkstra avec SDL",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          LARGEUR_FENETRE, HAUTEUR_FENETRE,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Erreur SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Affichage SDL du labyrinthe et du chemin
    affichedroite2(g, nbcol, nbligne, renderer, LARGEUR_FENETRE, HAUTEUR_FENETRE,
                  x_start, y_start, x_end, y_end, path);

    // Boucle événementielle (attente fermeture fenêtre)
    SDL_Event e;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;
        }
        SDL_Delay(10);
    }

    // Libération de la mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(path[i]);
    }
    free(mur);
    free(path);
    libere_graphe_aretes(g);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}

