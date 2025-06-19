#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int a;
    int b;
}arete;

typedef struct {
    int nb_sommets;
    int nb_aretes;
    arete * aretes;
}graphe_aretes;

void afficheLaby(graphe_aretes * g){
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
    int w,h;
    SDL_GetWindowSize(window,&w,&h);
    int nbcolonne=(int)sqrt(g->nb_sommets);
    int coordx=w/nbcolonne;
    int coordy=h/nbcolonne;
    for (int i=1;i<=nbcolonne;i++){
        SDL_RenderDrawLine(renderer, i*coordx, 0, i*coordx, 100);
        SDL_RenderDrawLine(renderer, 0, i*coordy, 100, i*coordy);
    }
    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}







int main(){

    return 0;
}