#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int a;
    int b;
} arete;

typedef struct
{
    int nb_sommets;
    int nb_aretes;
    arete *aretes;
} graphe_aretes;

void effaceMur(arete monarete, int coord, int nbcolonne, SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    if (abs(monarete.a - monarete.b) == 1)
    {
        int gauche = monarete.a < monarete.b ? monarete.a : monarete.b;
        int x = (gauche % nbcolonne + 1) * coord;
        int y = (gauche / nbcolonne) * coord;
        SDL_RenderDrawLine(renderer, x, y, x, y + coord);
    }
    else if (abs(monarete.a - monarete.b) == nbcolonne)
    {
        int haut = monarete.a < monarete.b ? monarete.a : monarete.b;
        int x = (haut % nbcolonne) * coord;
        int y = (haut / nbcolonne + 1) * coord;
        SDL_RenderDrawLine(renderer, x, y, x + coord, y);
    }
}


SDL_Renderer* dessineTousLesMurs(int nb_sommets, int coord, int nbcolonne, SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // murs blancs
    int w = 0, h = 0;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    for (int i = 1; i < nbcolonne;i++){
        SDL_RenderDrawLine(renderer,coord*i,0,coord*i,h); //affiche les lignes verticale
        SDL_RenderDrawLine(renderer,0,coord*i,w,coord*i); //affiche ligne horizontale
    }
    return renderer;
}

void afficheLaby(graphe_aretes *g, SDL_Renderer *renderer)
{
    int w = 0, h = 0;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    int nbcolonne = (int)sqrt(g->nb_sommets);
    int coord = w / nbcolonne;

    // 1. Dessine tous les murs
    dessineTousLesMurs(g->nb_sommets, coord, nbcolonne, renderer);

    // 2. Efface les murs correspondant aux arêtes (passages)
    for (int i = 0; i < g->nb_aretes; i++)
    {
        effaceMur(g->aretes[i], coord, nbcolonne, renderer);
    }
}

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Labyrinthe",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          1000, 1000, SDL_WINDOW_SHOWN);
    if (!window)
    {
        printf("Erreur création fenêtre: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur création renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        return 1;
    }

    // Exemple : 100 sommets pour un carré 10x10
    graphe_aretes g;
    g.nb_sommets = 9;
    g.nb_aretes = 2;
    g.aretes = malloc(g.nb_aretes * sizeof(arete));
    g.aretes[0].a=1;
    g.aretes[0].b=2;
    g.aretes[1].a=4;
    g.aretes[1].b=7;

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
