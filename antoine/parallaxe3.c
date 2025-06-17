#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <stdio.h>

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
        "ma window",
        100, 100,
        800, 600,
        SDL_WINDOW_SHOWN);

    if (window_1 == NULL)
    {
        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());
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

    // Scroll conservé entre les frames
    float bg_scroll = 0.0f;
    float bg_scroll_speed = 7;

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

        // --- couche arrière, plus lente, plus transparente ---
        static float bg_scroll_back = 0.0f;
        float bg_scroll_speed_back = 2.0f; // plus lente que la première (7)
        bg_scroll_back += bg_scroll_speed_back;
        if (bg_scroll_back >= 1000)
            bg_scroll_back = 0;

        SDL_SetTextureColorMod(background, 0, 240, 0); // vert
        // SDL_SetTextureAlphaMod(background, 80);        // plus transparente (~30%)

        SDL_Rect src_back1 = {(int)bg_scroll_back, 380, 1000 - (int)bg_scroll_back, 120};
        SDL_Rect dest_back1 = {0, 500, 1000 - (int)bg_scroll_back, 120}; // un peu plus bas (y=500)

        SDL_RenderCopy(renderer, background, &src_back1, &dest_back1);

        if (bg_scroll_back > 0)
        {
            SDL_Rect src_back2 = {0, 380, (int)bg_scroll_back, 120};
            SDL_Rect dest_back2 = {1000 - (int)bg_scroll_back, 500, (int)bg_scroll_back, 120};
            SDL_RenderCopy(renderer, background, &src_back2, &dest_back2);
        }

        // --- couche avant, plus rapide, moins transparente ---
        static float bg_scroll_front = 0.0f;
        float bg_scroll_speed_front = 7.0f; // vitesse initiale
        bg_scroll_front += bg_scroll_speed_front;
        if (bg_scroll_front >= 1000)
            bg_scroll_front = 0;

        // SDL_SetTextureAlphaMod(background, 128); // moins transparent (~50%)

        SDL_Rect src_front1 = {(int)bg_scroll_front, 380, 1000 - (int)bg_scroll_front, 120};
        SDL_Rect dest_front1 = {0, 480, 1000 - (int)bg_scroll_front, 120};

        SDL_RenderCopy(renderer, background, &src_front1, &dest_front1);

        if (bg_scroll_front > 0)
        {
            SDL_Rect src_front2 = {0, 380, (int)bg_scroll_front, 120};
            SDL_Rect dest_front2 = {1000 - (int)bg_scroll_front, 480, (int)bg_scroll_front, 120};
            SDL_RenderCopy(renderer, background, &src_front2, &dest_front2);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }
    SDL_DestroyTexture(background);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_1);
    SDL_Quit();
    return 0;
}
