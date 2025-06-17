#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main(int argc, char *argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Parallax 3 Couches",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT,
                                          SDL_WINDOW_SHOWN);
    if (!window)
    {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1,
                                                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        SDL_DestroyWindow(window);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Chargement des surfaces
    SDL_Surface *clouds = IMG_Load("kenney_background-elements-redux/Backgrounds/Elements/cloudLayerB1.png");
    SDL_Surface *mountains = IMG_Load("kenney_background-elements-redux/Backgrounds/Elements/mountains.png");
    SDL_Surface *hills = IMG_Load("kenney_background-elements-redux/Backgrounds/Elements/hills.png");

    if (!clouds || !mountains || !hills)
    {
        printf("IMG_Load Error: %s\n", IMG_GetError());
        SDL_FreeSurface(clouds);
        SDL_FreeSurface(mountains);
        SDL_FreeSurface(hills);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Création des textures
    SDL_Texture *cloudsTex = SDL_CreateTextureFromSurface(renderer, clouds);
    SDL_Texture *mountainsTex = SDL_CreateTextureFromSurface(renderer, mountains);
    SDL_Texture *hillsTex = SDL_CreateTextureFromSurface(renderer, hills);
    SDL_FreeSurface(clouds);
    SDL_FreeSurface(mountains);
    SDL_FreeSurface(hills);

    // Configuration des blend modes et alpha
    SDL_SetTextureBlendMode(cloudsTex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(cloudsTex, 100);      // plus transparent
    SDL_SetTextureColorMod(hillsTex, 0, 200, 0); // teinte verte

    int cloudsW, cloudsH, mountainsW, mountainsH, hillsW, hillsH;
    SDL_QueryTexture(cloudsTex, NULL, NULL, &cloudsW, &cloudsH);
    SDL_QueryTexture(mountainsTex, NULL, NULL, &mountainsW, &mountainsH);
    SDL_QueryTexture(hillsTex, NULL, NULL, &hillsW, &hillsH);

    float cameraX = 0.0f;
    float cameraSpeedPerFrame = 2.0f;

    bool running = true;

    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        cameraX += cameraSpeedPerFrame;

        int cloudsOffset = ((int)(cameraX * 0.2f)) % cloudsW;
        int mountainsOffset = ((int)(cameraX * 0.5f)) % mountainsW;
        int hillsOffset = ((int)(cameraX * 1.0f)) % hillsW;

        SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255); // ciel bleu clair
        SDL_RenderClear(renderer);

        // Nuages (haut)
        for (int i = -1; i <= 1; ++i)
        {
            SDL_Rect dst = {-cloudsOffset + i * cloudsW, 0, cloudsW, cloudsH};
            SDL_RenderCopy(renderer, cloudsTex, NULL, &dst);
        }

        // Montagnes (milieu)
        for (int i = -1; i <= 1; ++i)
        {
            SDL_Rect dst = {-mountainsOffset + i * mountainsW, WINDOW_HEIGHT - mountainsH - 100, mountainsW, mountainsH};
            SDL_RenderCopy(renderer, mountainsTex, NULL, &dst);
        }

        // Collines (premier plan) réduites à 80% de leur hauteur
        int hillsHeightScaled = hillsH * 0.8;
        for (int i = -1; i <= 1; ++i)
        {
            SDL_Rect dst = {-hillsOffset + i * hillsW, WINDOW_HEIGHT - hillsHeightScaled, hillsW, hillsHeightScaled};
            SDL_RenderCopy(renderer, hillsTex, NULL, &dst);
        }
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyTexture(cloudsTex);
    SDL_DestroyTexture(mountainsTex);
    SDL_DestroyTexture(hillsTex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}