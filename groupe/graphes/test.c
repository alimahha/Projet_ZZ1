#include <SDL2/SDL.h>
#include <stdio.h>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return 1;
    }

    // 👇 Fait AVANT toute création de fenêtre
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");

    // Liste des renderers disponibles
    int n = SDL_GetNumRenderDrivers();
    SDL_RendererInfo info;
    printf("Renderers disponibles :\n");
    for (int i = 0; i < n; ++i) {
        SDL_GetRenderDriverInfo(i, &info);
        printf("  %d: %s\n", i, info.name);
    }

    SDL_Window *win = SDL_CreateWindow("Test SDL", 100, 100, 300, 300, SDL_WINDOW_SHOWN);
    if (!win) {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        return 1;
    }

    SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
    SDL_RenderClear(ren);
    SDL_RenderPresent(ren);

    SDL_Delay(2000);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
