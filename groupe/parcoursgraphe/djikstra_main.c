#include "Djikstra.h"

#define LIGNES 5
#define COLONNES 5
#define LARGEUR_FENETRE 600
#define HAUTEUR_FENETRE 600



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
    affichedroiteDijkstra(g, nbcol, nbligne, renderer, LARGEUR_FENETRE, HAUTEUR_FENETRE,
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

