#include <stdio.h>
#include "a_star.h"

#define LIGNES 5
#define COLONNES 5

void drawline_astar(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int thickness)
{
    if (x1 == x2) // ligne verticale
    {
        SDL_Rect rect = {x1 - thickness / 2, y1, thickness, y2 - y1};
        if (rect.h < 0)
        {
            rect.y += rect.h;
            rect.h = -rect.h;
        }
        SDL_RenderFillRect(renderer, &rect);
    }
    else if (y1 == y2) // ligne horizontale
    {
        SDL_Rect rect = {x1, y1 - thickness / 2, x2 - x1, thickness};
        if (rect.w < 0)
        {
            rect.x += rect.w;
            rect.w = -rect.w;
        }
        SDL_RenderFillRect(renderer, &rect);
    }
}

SDL_Renderer *affichedroite_astar(graphe_aretes *g, int nbcol, int nbligne, SDL_Renderer *renderer,
                                 int w, int h, int *visited, int **chemin)
{
    int **tab = Creatematrix(g, nbcol, nbligne);
    int cell_width = w / nbcol;
    int cell_height = h / nbligne;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // fond blanc
    SDL_RenderClear(renderer);

    // --- 1. Nœuds visités : en bleu
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (visited[i * nbcol + j]) {
                SDL_Rect rect = {j * cell_width, i * cell_height, cell_width, cell_height};
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    // --- 2. Chemin final : en rouge (prioritaire sur le bleu)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            if (chemin[i][j] != -1) {
                SDL_Rect rect = {j * cell_width, i * cell_height, cell_width, cell_height};
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    // --- 3. Murs (noirs)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            int x = j * cell_width;
            int y = i * cell_height;

            if (tab[i][j] & GAUCHE)
                drawline_astar(renderer, x, y, x, y + cell_height, 3);
            if (tab[i][j] & HAUT)
                drawline_astar(renderer, x, y, x + cell_width, y, 3);
            if (tab[i][j] & BAS)
                drawline_astar(renderer, x, y + cell_height, x + cell_width, y + cell_height, 3);
            if (tab[i][j] & DROIT)
                drawline_astar(renderer, x + cell_width, y, x + cell_width, y + cell_height, 3);
        }
    }

    for (int i = 0; i < nbligne; i++)
        free(tab[i]);
    free(tab);

    return renderer;
}



int main() {
    srand(time(NULL));
    int nbcol = 10;
    int nbligne = 10;

    // Génération du graphe labyrinthique
    graphe_aretes *g = genere_graphe_laby(nbcol, nbligne);
    Kruskal_p(g, &g->nb_aretes, 0.4);
    genere_graphe_aretes(g);

    // Création de la matrice de murs et terrains
    int **mur = Creatematrix(g, nbcol, nbligne);

    // Ajout des poids terrains (ROUTE, HERBE, EAU, etc.)
    ajouterPoidsTerrain(mur, nbligne, nbcol);

/*
    // Affichage matrice murs + poids terrains (optionnel)
    printf("\nMatrice des murs et terrains :\n");
    for (int i = 0; i < nbligne; i++) {
        for (int j = 0; j < nbcol; j++) {
            printf("%3d ", mur[i][j]);
        }
        printf("\n");
    }
    */

    // Coordonnées du départ et de l'arrivée
    int x_start = 0, y_start = 0;
    int x_goal = 9, y_goal = 9;

    // Variables pour récupérer les matrices des noeuds visités
    int *visited1 = NULL;
    int *visited2 = NULL;
    int *visited3 = NULL;

    // Calcul des chemins avec A* et récupération des noeuds visités
    int **path1 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal, heuristique_euclidienne, &visited1);
    int **path2 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal, heuristique_manhattan, &visited2);
    int **path3 = a_star(mur, nbligne, nbcol, x_start, y_start, x_goal, y_goal, heuristique_tchebychev, &visited3);

    // Initialisation SDL
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("A* Visualisation",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          800, 800, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Affichage avec affichedroite pour le premier chemin
    affichedroite_astar(g, nbcol, nbligne, renderer, 800, 800, visited1, path1);
    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    // Affichage pour le deuxième chemin
    affichedroite_astar(g, nbcol, nbligne, renderer, 800, 800, visited2, path2);
    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    // Affichage pour le troisième chemin
    affichedroite_astar(g, nbcol, nbligne, renderer, 800, 800, visited3, path3);
    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    // Nettoyage SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    // Libération mémoire
    for (int i = 0; i < nbligne; i++) {
        free(mur[i]);
        free(path1[i]);
        free(path2[i]);
        free(path3[i]);
    }
    free(mur);
    free(path1);
    free(path2);
    free(path3);

    free(visited1);
    free(visited2);
    free(visited3);

    libere_graphe_aretes(g);

    return 0;
}

