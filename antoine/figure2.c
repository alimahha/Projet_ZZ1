#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

typedef struct
{
    float x, y;
    float vx, vy;
    int rayon;
} cercle;

void draw_circle(SDL_Renderer *renderer, int cx, int cy, int radius)
{
    for (int y = -radius; y <= radius; y++)
    {
        for (int x = -radius; x <= radius; x++)
        {
            if (x * x + y * y <= radius * radius)
            {
                SDL_RenderDrawPoint(renderer, cx + x, cy + y);
            }
        }
    }
}

int main(int argc, char *argv[])
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur d'initialisation de SDL: %s\n", SDL_GetError());
        return 1;
    }
    window = SDL_CreateWindow("Dessin avec SDL2",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              800, 600,
                              SDL_WINDOW_SHOWN);

    if (!window)
    {
        printf("Erreur de création de la fenêtre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur de création du renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // couleur de fond
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // couleur de dessin
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    // Dessiner un cercle noir
    draw_circle(renderer, 100, 100, 15);

    // Afficher le rendu
    SDL_RenderPresent(renderer);
    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;
    int posx, posy;
    cercle c = {50, 50, 0, 0.5, 40};    // cercle de centre (50,50) et de rayon 40 avec vitesse de 0 en x et 0.5 en y -> la balle tombe vers la bas au départ
    float gravityX = 0, gravityY = 0; // gravité
    float speedLimit = 5;             // vitesse maximale de la balle
    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                program_on = SDL_FALSE;
                break;

            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    c.vy+=-0.5;
                    break;
                case SDLK_DOWN:
                    c.vy+=0.5;
                    break;
                case SDLK_LEFT:
                    c.vx+=-0.5;
                    break;
                case SDLK_RIGHT:
                    c.vx+=0.5;
                    break;
                case SDLK_ESCAPE:
                    program_on = SDL_FALSE;
                    break;
                }
                break;
            }
        }

        SDL_Delay(16);
    }
    // Nettoyage
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}