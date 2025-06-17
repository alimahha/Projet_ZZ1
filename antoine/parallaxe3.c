#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <stdio.h>

void ajoutefond(
    int *scroll_x,
    int speed,
    int posxsrc, int posysrc,
    int widthsrc, int heightsrc,
    int heightdest, // -> hauteur Y du sprite a ajouter 
    SDL_Texture *sprite,
    SDL_Renderer *renderer,
    Uint8 r, Uint8 g, Uint8 b)
{
    *scroll_x += speed;
    if (*scroll_x >= widthsrc)
    {
        *scroll_x = 0;
    }

    SDL_SetTextureColorMod(sprite, r, g, b);

    SDL_Rect src1 = {*scroll_x, posysrc, widthsrc - *scroll_x, heightsrc};
    SDL_Rect dest1 = {0, heightdest, widthsrc - *scroll_x, heightsrc};
    SDL_RenderCopy(renderer, sprite, &src1, &dest1);

    if (*scroll_x > 0)
    {
        SDL_Rect src2 = {0, posysrc, *scroll_x, heightsrc};
        SDL_Rect dest2 = {widthsrc - *scroll_x, heightdest, *scroll_x, heightsrc};
        SDL_RenderCopy(renderer, sprite, &src2, &dest2);
    }
}

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());
        return 1;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        SDL_Log("Erreur IMG_Init: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window_1 = SDL_CreateWindow(
        "ma window", 100, 100, 800, 600, SDL_WINDOW_SHOWN);

    if (!window_1)
    {
        SDL_Log("Error : SDL window creation - %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window_1, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        printf("Erreur de création du renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window_1);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *background = IMG_LoadTexture(renderer, "bgElements_spritesheet.png");
    if (!background)
    {
        printf("Erreur chargement sprite : %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window_1);
        SDL_Quit();
        return 1;
    }

    int bg_1 = 0; // couche avant
    int bg_2 = 0; // couche arrière
    int bg_3 = 0; // nuages

    SDL_bool program_on = SDL_TRUE;
    SDL_Event event;

    while (program_on)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE))
                program_on = SDL_FALSE;
        }

        SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
        SDL_RenderClear(renderer);
        ajoutefond(&bg_3, 1, 0, 380, 1000, 120, 420, background, renderer, 200, 200, 200);
        ajoutefond(&bg_2, 2, 0, 380, 1000, 120, 440, background, renderer, 0, 200, 0);
        ajoutefond(&bg_1, 4, 0, 380, 1000, 120, 480, background, renderer, 0, 255, 0);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    SDL_DestroyTexture(background);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_1);
    SDL_Quit();
    return 0;
}
