#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h> // pour sqrt

typedef struct {
    int a;
    int b;
} arete;

typedef struct {
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

SDL_Renderer *afficheLaby(graphe_aretes *g, SDL_Renderer *renderer) {
    int w = 0, h = 0;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    int nbcolonne = (int)sqrt(g->nb_sommets);
    int coord = w / nbcolonne;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int i = 1; i < g->nb_aretes; i++) {
        renderer=tracedroite(g->aretes[i],coord,renderer);
    }

    return renderer;
}
SDL_Renderer *afficheLaby(arete monarete,int coord,SDL_Renderer * renderer){

    return renderer;
}
int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Labyrinthe",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          1000, 1000, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Erreur création fenêtre: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        return 1;
    }

    // Exemple : 100 sommets pour un carré 10x10
    graphe_aretes g;
    g.nb_sommets = 100;
    g.nb_aretes = 10;
    g.aretes =malloc(sizeof(graphe_aretes));

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // fond noir
    SDL_RenderClear(renderer);

    afficheLaby(&g, renderer);

    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
